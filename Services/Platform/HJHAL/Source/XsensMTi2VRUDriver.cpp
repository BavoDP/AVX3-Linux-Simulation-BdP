/// Driver for an Xsens MTi-2 VRU
/// See \\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Implementation
/// \2018-06 Xsens Driver Development\mti-1-series_datasheet.pdf
/// And also "Advanced Controls.vsd" "Act ACU Orientation" and "Act Xsens Communication"
///

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Utilities/FIRFilter.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HJHAL/XsensMTi2VRUDriver.h"
#include "HJHAL/uPDriver.h"
#include "HJDataUtilities/Convert.h"

#include "MTSSProtocol.h"
#include "XBusReducedFrame.h"
#include "XBusProtocol.h"
#include "XBusMessageID.h"

using namespace HamJet::Drivers;
using namespace HamJet::Drivers::XBusProtocol;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;


namespace
{
    // These variables are in the anonymous namespace as we don't want to expose
    // the type in the header
    HamJet::Drivers::XBusReducedFrame frame;
    XBusProtocol::MTData2 mtData2;
    MTSSPPipeStatus pipeStatus;
    XBusProtocol::FirmwareRev firmwareRev;
    // Using the FIR filter takes up a lot of memory. each filter is using 124 Bytes, so 744 bytes total
    // is being used here to filter the IMU output
    FIRFilter pitchFilter( DefaultFIR29FilterTaps );
    FIRFilter rollFilter( DefaultFIR29FilterTaps );
    FIRFilter yawFilter( DefaultFIR29FilterTaps );
    FIRFilter pitchVelocityFilter( DefaultFIR29FilterTaps );
    FIRFilter rollVelocityFilter( DefaultFIR29FilterTaps );
    FIRFilter yawVelocityFilter( DefaultFIR29FilterTaps );
    uint32_t updateCount = 0;
    uint32_t lastUpdateSeconds = 0;
    uint32_t updatesPerSecond = 0;
}

XsensMTi2VRUDriver::XsensMTi2VRUDriver( HamJet::Drivers::SPIMasterDriver* pspi,
                                        GPIODriver* pcsPort, uint32_t csPin,
                                        GPIODriver* presetPort, uint32_t resetPin,
                                        ExternalInterruptDriver* pdrdyInterruptPort, uint32_t drdyInput,
                                        GPIODriver* psyncPort, uint32_t syncPin ) :
                                        VRUDriver(),
    _deviceOrientation{ 1, 0, 0, 0, },
    _pspi( pspi ),
    _presetPort( presetPort ),
    _resetPin( resetPin ),
    _pcsPort( pcsPort ),
    _csPin( csPin ),
    _pdrdyInterrupt( pdrdyInterruptPort ),
    _drdyInput( drdyInput ),
    _psyncPort( psyncPort ),
    _syncPin( syncPin ),
    _deviceState( DeviceState::InReset ),
    _pendingMTSSPOperation( MTSSPOperation::None ),
    _prxTxData( nullptr ),
    _rxTxDataLength( 0 ),
    _requiresExtendedResponseTimeout( false ),
    _responseTimer( _responseTimeoutCallback ),
    _dataReadyBlock( false ),
    _mttspOperationCompleteCallback( this, &XsensMTi2VRUDriver::HandleMTSSPOperationComplete ),
    _readPipeDataCallback( this, &XsensMTi2VRUDriver::StartReadPipeData ),
    _writePipeDataCallback( this, &XsensMTi2VRUDriver::StartWritePipeData ),
    _drdyCallback( this, &XsensMTi2VRUDriver::HandleDataReady ),
    _responseTimeoutCallback( this, &XsensMTi2VRUDriver::OnResponseTimeout )
{
    // Expire the message timer straight away
    _mtData2MessageTimer.Start(0);

    if ( ( _pspi == nullptr ) ||
         ( _pcsPort == nullptr ) ||
         ( _pdrdyInterrupt == nullptr ) ||
         ( _psyncPort == nullptr ) ||
         ( _presetPort == nullptr ) )
    {
        _deviceState = DeviceState::Unknown;
        return;
    }

    for ( uint32_t i = 0; i < _MTSSPHeaderLength; i++ )
    {
        _mtsspHeader[i] = 0x00;
    }

    _pdrdyInterrupt->Arm( drdyInput, _drdyCallback );

    // Take the device out of Reset. This also sets the Status and _deviceStatus
    ExitReset();

    // There is still a LOT of initialisation to do, but we can't do that until the device has woken up,
    // which takes around 340 ms. Initialisation will continue following a data ready interrupt.
}

/// @see IMUDriver::SetOrientation
///
void XsensMTi2VRUDriver::SetOrientation( const Quaternion& orientation )
{
    // The IMUDriver interface specifies that the "orientation" parameter is a quaternion
    // which rotates FROM the vessel axes TO the IMU's axes, but the Xsens wants a quaternion
    // to rotate FROM the IMU's axes (the Sensor or "S" frame in the documentation) TO the vessel frame
    // (the Local or "L" Frame in the documentation).
    // This is the inverse of the supplied parameter.
    _deviceOrientation = orientation.Inverse();

    // The orientation can only be set while the device is in Config mode.
    // It is possible to switch from Measurement mode to Config mode, do the orientation,
    // then return to Measurement mode, but this seemed to make the Xsens crash and reset (after 5s or so) around
    // 1 in 10 times. It seems to be reliable to just reset the device, and re-do the configuration including setting
    // the orientation.
    EnterReset();
    uPDriver::GetInstance()->Delay(100);
    ExitReset();
}

bool XsensMTi2VRUDriver::HasData() const
{
    return !_mtData2MessageTimer.IsExpired();
}

/// @see VRUDriver::ReadAngularDisplacement
///
bool XsensMTi2VRUDriver::ReadAngularDisplacement( EulerAngles & displacement )
{
    displacement.Roll = DegreesToRadians( rollFilter.Get() );
    displacement.Pitch = DegreesToRadians( pitchFilter.Get() );
    displacement.Yaw = DegreesToRadians( yawFilter.Get() );
    displacement.Singularity = false;

    return true;
}

/// @see VRUDriver::ReadAngularVelocity
///
bool XsensMTi2VRUDriver::ReadAngularVelocity( EulerAngles & velocity )
{
    velocity.Roll = rollVelocityFilter.Get();
    velocity.Pitch = pitchVelocityFilter.Get();
    velocity.Yaw = yawVelocityFilter.Get();
    velocity.Singularity = false;

    return true;
}

/// @see VRUDriver::ReadAcceleration
///
bool XsensMTi2VRUDriver::ReadAcceleration( VesselAxes & acceleration )
{
    if ( ( mtData2.IsDecoded() ) &&
         ( !_mtData2MessageTimer.IsExpired() ) &&
         ( ( mtData2.StatusWord.Status & MTData2Packet::StatusWord::ClipflagAccX ) == 0 ) &&
         ( ( mtData2.StatusWord.Status & MTData2Packet::StatusWord::ClipflagAccY ) == 0 ) &&
         ( ( mtData2.StatusWord.Status & MTData2Packet::StatusWord::ClipflagAccZ ) == 0 ) )
    {
        acceleration.X = mtData2.Acceleration.X;
        acceleration.Y = mtData2.Acceleration.Y;
        acceleration.Z = mtData2.Acceleration.Z;

        return true;
    }
    else
    {
        // Don't modify the input argument
        return false;
    }
}

ErrorNo XsensMTi2VRUDriver::Status() const
{
    if ( _deviceState == DeviceState::Unknown )
    {
        return ErrorNo::ErrorInvalid;
    }
    else if ( _deviceState == DeviceState::InReset )
    {
        return ErrorNo::ErrorDevice;
    }
    else if ( ( _deviceState == DeviceState::WakingUp ) ||
              ( _deviceState == DeviceState::EnteringConfig ) ||
              ( _deviceState == DeviceState::SettingOptionFlags ) ||
              ( _deviceState == DeviceState::SettingSyncSettings ) ||
              ( _deviceState == DeviceState::SettingOutputConfig ) ||
              ( _deviceState == DeviceState::SettingLocalFrameOrientation ) ||
              ( _deviceState == DeviceState::SettingDeviceOrientation ) ||
              ( _deviceState == DeviceState::GettingFirmwareRevision ) ||
              ( _deviceState == DeviceState::EnteringMeasurement ) )
    {
        return ErrorNo::ErrorNotInitialised;
    }
    else if ( _mtData2MessageTimer.IsExpired() )
    {
        return ErrorNo::ErrorAgain;
    }
    else if ( !mtData2.IsDecoded() ||
              !IsFinite( mtData2.EulerAngles.Roll ) ||
              !IsFinite( mtData2.EulerAngles.Pitch ) ||
              !IsFinite( mtData2.EulerAngles.Yaw ) ||
              !IsFinite( mtData2.RateOfTurn.X ) ||
              !IsFinite( mtData2.RateOfTurn.Y ) ||
              !IsFinite( mtData2.RateOfTurn.Z ) ||
              !IsFinite( mtData2.Acceleration.X ) ||
              !IsFinite( mtData2.Acceleration.Y ) ||
              !IsFinite( mtData2.Acceleration.Z ) ||
              ( ( mtData2.StatusWord.Status & MTData2Packet::StatusWord::ClippingIndication ) != 0 ) )
    {
        return ErrorNo::ErrorInvalidDevice;
    }
    else
    {
        return ErrorNo::ErrorOK;
    }
}

uint32_t XsensMTi2VRUDriver::UpdatesPerSecond() const
{
    return updatesPerSecond;
}

/// Update the Software Version
/// If the Software Version hasn't been received, it will return false.
///
bool XsensMTi2VRUDriver::UpdateSoftwareVersion()
{
    // If the device state hasn't reached InMeasurement, the firmware version will not have been
    // received from the Xsens yet - initialisation is still in progress
    if ( _deviceState != DeviceState::InMeasurement )
    {
        return false;
    }

    _softwareVersion.Major = firmwareRev.Major;
    _softwareVersion.Minor = firmwareRev.Minor;
    _softwareVersion.Revision = firmwareRev.Rev;
    _softwareVersion.BuildNumber = firmwareRev.BuildNumber;
    _softwareVersion.SvnRevision = firmwareRev.SVNRevision;

    return true;
}

/// IMUDriverDiagnostics Interface
///
/// Acceleration Values - X
HJTypes::AccelerationBipolar XsensMTi2VRUDriver::AccelerationX() const
{
    return mtData2.IsDecoded() ?
                Convert::FloatTo<HJTypes::AccelerationBipolar>( mtData2.Acceleration.X ) :
                HJTypes::AccelerationBipolar::Error;
}

/// Acceleration Values - Y
///
HJTypes::AccelerationBipolar XsensMTi2VRUDriver::AccelerationY() const
{
    return mtData2.IsDecoded() ?
                Convert::FloatTo<HJTypes::AccelerationBipolar>( mtData2.Acceleration.Y ) :
                HJTypes::AccelerationBipolar::Error;
}

/// Acceleration Values - Z
///
HJTypes::AccelerationBipolar XsensMTi2VRUDriver::AccelerationZ() const
{
    return mtData2.IsDecoded() ?
                Convert::FloatTo<HJTypes::AccelerationBipolar>( mtData2.Acceleration.Z ) :
                HJTypes::AccelerationBipolar::Error;
}

/// Rotational Velocities - Roll
///
HJTypes::AngularVelocityBipolar XsensMTi2VRUDriver::RollVelocity() const
{
    return Convert::FloatTo<HJTypes::AngularVelocityBipolar>( rollVelocityFilter.Get() );
}

/// Rotational Velocities - Pitch
///
HJTypes::AngularVelocityBipolar XsensMTi2VRUDriver::PitchVelocity() const
{
    return Convert::FloatTo<HJTypes::AngularVelocityBipolar>( pitchVelocityFilter.Get() );
}

/// Rotational Velocities - Yaw
///
HJTypes::AngularVelocityBipolar XsensMTi2VRUDriver::YawVelocity() const
{
    return Convert::FloatTo<HJTypes::AngularVelocityBipolar>( yawVelocityFilter.Get() );
}

/// Rotational Angles - Roll
///
HJTypes::AngleDegreesBipolar XsensMTi2VRUDriver::RollAngle() const
{
    return Convert::FloatTo<HJTypes::AngleDegreesBipolar>( rollFilter.Get() );
}

/// Rotational Angles - Pitch
///
HJTypes::AngleDegreesBipolar XsensMTi2VRUDriver::PitchAngle() const
{
    return Convert::FloatTo<HJTypes::AngleDegreesBipolar>( pitchFilter.Get() );
}

/// Rotational Angles - Yaw
///
HJTypes::AngleDegreesBipolar XsensMTi2VRUDriver::YawAngle() const
{
    return Convert::FloatTo<HJTypes::AngleDegreesBipolar>( yawFilter.Get() );
}


/// Request updated measurements from the Xsens. Does NOT block.
/// When the measurement is ready an interrupt will be generated on the
/// DataReady external interrupt.
///
void XsensMTi2VRUDriver::UpdateAll()
{
    if ( _deviceState == DeviceState::InReset )
    {
        // Bump out of reset
        ExitReset();
    }
    else if ( _deviceState == DeviceState::Unknown )
    {
        // Something is wrong!
        _DEBUG_ASSERT_( false );
    }
    else if ( _deviceState == DeviceState::InMeasurement )
    {
        uint32_t timeout = _requiresExtendedResponseTimeout ? _ExtendedReponseTimeoutMeasurement : _ResponseTimeoutMeasurement;

        _responseTimer.StartOneShot( timeout );

        _requiresExtendedResponseTimeout = false;

        // Toggle the Sync pin to command the Xsens to send the measurements
        // The delay between toggling the Sync pin and DataIsReady being set was
        // measured to be about 130 us.
        _psyncPort->Write( _syncPin, true );
        // PENDING - This delay isn't actually specified in the data sheet, and the Xsens
        // works fine without it - but leaving it in to be on the safe side.
        uPDriver::GetInstance()->Delay( 1 );
        _psyncPort->Write( _syncPin, false );
    }
    else
    {
        // Not in a state where we can request measurement OR attempt recovery.
        // Either a measurement request is in progress, or setup is still in progress,
    }
}

/// Take the Xsens out of Reset, and set Status to ErrorNotInitialised
/// and _deviceState to WakingUp
///
bool XsensMTi2VRUDriver::ExitReset()
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    if ( _presetPort == nullptr )
    {
        return false;
    }

    // Timer::StartOneShot() is thread safe.
    _responseTimer.StartOneShot( _ResponseTimeoutWakeup );

    // Take the Xsens out of reset
    bool success = _presetPort->Write( _resetPin, false );

    _deviceState = DeviceState::WakingUp;

    return success;
}

/// Put the Xsens into Reset, and set Status to ErrorDevice
/// and _deviceState to InReset
///
bool XsensMTi2VRUDriver::EnterReset()
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    if ( _presetPort == nullptr )
    {
        return false;
    }

    // Put the Xsens into reset
    bool success = _presetPort->Write( _resetPin, true );

    _deviceState = DeviceState::InReset;

    return success;
}

/// Send the GoToConfig command
/// Returns false if there is a communications problem
///
bool XsensMTi2VRUDriver::GoToConfig()
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    XBusProtocol::GoToConfig goToConfig;

    return StartWriteControlPipe( goToConfig );
}

/// Set the OptionFlags
/// Returns false if there is a communications problem
///
bool XsensMTi2VRUDriver::SetOptionFlags()
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    // Send the option flags
    XBusProtocol::SetOptionFlags setOptionFlags;
    setOptionFlags.SetFlags = XBusProtocol::SetOptionFlags::OptionFlags::DisableAutoStore |
                              XBusProtocol::SetOptionFlags::OptionFlags::DisableAutoMeasurement |
                              XBusProtocol::SetOptionFlags::OptionFlags::EnableAHS;
    setOptionFlags.ClearFlags = 0;

    return StartWriteControlPipe( setOptionFlags );
}

/// Set the SyncFlags
/// Returns false if there is a communications problem
///
bool XsensMTi2VRUDriver::SetSyncSettings()
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    // Send the sync settings
    XBusProtocol::SetSyncSettings syncSettings;
    syncSettings.Function = XBusProtocol::SetSyncSettings::SyncFunction::SendLatest;
    syncSettings.Line = XBusProtocol::SetSyncSettings::SyncLine::In1;
    syncSettings.Polarity = XBusProtocol::SetSyncSettings::SyncOutPolarity::PositivePulse;
    syncSettings.TriggerOnce = 1;
    syncSettings.SkipFirst = 0;
    syncSettings.SkipFactor = 0;
    syncSettings.PulseWidth = 1;
    syncSettings.Offset = 0;

    return StartWriteControlPipe( syncSettings );
}

/// Set the OutputConfig
/// Returns false if there is a communications problem
///
bool XsensMTi2VRUDriver::SetOutputConfig()
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    // Send the output configuration
    XBusProtocol::SetOutputConfiguration outputConfiguration;
    outputConfiguration.AddConfiguration( XDI_EulerAngles, 100 );
    outputConfiguration.AddConfiguration( XDI_Acceleration, 50 );
    outputConfiguration.AddConfiguration( XDI_RateOfTurn, 100 );
    outputConfiguration.AddConfiguration( XDI_StatusWord, 50 );

    return StartWriteControlPipe( outputConfiguration );
}

/// Set the AlignmentRotation for the earth-fixed local frame
/// Returns false if there is a communications problem
///
bool XsensMTi2VRUDriver::SetLocalFrameOrientation()
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    // Send the alignment rotation
    XBusProtocol::SetAlignmentRotation setAlignmentRotation;
    setAlignmentRotation.Type = XBusProtocol::SetAlignmentRotation::AlignmentType::Local;
    // Rotation needed to change the earth-fixed local frame to be NED
    setAlignmentRotation.Rotation.Qw = 0.0f;
    setAlignmentRotation.Rotation.Qx = 0.7071f;
    setAlignmentRotation.Rotation.Qy = 0.7071f;
    setAlignmentRotation.Rotation.Qz = 0.0f;

    return StartWriteControlPipe( setAlignmentRotation );
}

/// Set the AlignmentRotation for the device frame
/// Returns false if there is a communications problem
///
bool XsensMTi2VRUDriver::SetDeviceOrientation()
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    // Send the alignment rotation
    XBusProtocol::SetAlignmentRotation setAlignmentRotation;
    setAlignmentRotation.Type = XBusProtocol::SetAlignmentRotation::AlignmentType::Sensor;
    setAlignmentRotation.Rotation = _deviceOrientation;

    return StartWriteControlPipe( setAlignmentRotation );
}

/// Get the firmware revision
/// Returns false if there is a communications problem
///
bool XsensMTi2VRUDriver::GetFirmwareRevision()
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    // Send the alignment rotation
    XBusProtocol::ReqFWRev reqFirmwareRevision;

    return StartWriteControlPipe( reqFirmwareRevision );
}

/// Tells the device to go to measurement mode.
/// Returns false if there is a communications problem
///
bool XsensMTi2VRUDriver::GoToMeasurement()
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    // Send GoToMeasurement command.
    // The device takes around 23 ms to enter the measurement state and
    // send the GoToMeasurementAck
    XBusProtocol::GoToMeasurement goToMeasurement;
    return StartWriteControlPipe( goToMeasurement );
}

void XsensMTi2VRUDriver::OnResponseTimeout()
{
    OnError();
}

void XsensMTi2VRUDriver::OnError()
{
    // NOTE - This method is called from an interrupt.
    // Must return quickly!

    // Put the device into Reset. It will be taken out of Reset and restart the initialisation sequence
    // on the next call to Update.
    // PENDING - May need to use a Timer to enforce holding the device in Reset for a minimum time
    EnterReset();
}

void XsensMTi2VRUDriver::StartReadPipeStatus()
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    pipeStatus.MeasurementMessageSize = 0;
    pipeStatus.NotificationMessageSize = 0;

    _pendingMTSSPOperation = MTSSPOperation::ReadPipeStatus;
    StartMTSSPOperation( _pendingMTSSPOperation, (uint8_t*) &pipeStatus, (uint16_t) sizeof( MTSSPPipeStatus ) );
}

bool XsensMTi2VRUDriver::StartReadNotificationPipe( uint16_t messageLength )
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    // Check that messageLength is short enough to fit in a XBusReducedFrame
    _DEBUG_ASSERT_( messageLength <= sizeof(frame) );
    if ( messageLength > sizeof(frame) )
    {
        return false;
    }

    _pendingMTSSPOperation = MTSSPOperation::ReadNotificationPipe;
    return StartMTSSPOperation( _pendingMTSSPOperation, (uint8_t*) &frame, messageLength );
}

bool XsensMTi2VRUDriver::StartReadMeasurementPipe( uint16_t messageLength )
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    // Check that messageLength is short enough to fit in a XBusReducedFrame
    _DEBUG_ASSERT_( messageLength <= sizeof(frame) );
    if ( messageLength > sizeof(frame) )
    {
        return false;
    }

    _pendingMTSSPOperation = MTSSPOperation::ReadMeasurementPipe;
    return StartMTSSPOperation( _pendingMTSSPOperation, ( uint8_t* ) &frame, messageLength );
}

bool XsensMTi2VRUDriver::StartWriteControlPipe( const CommandXBusMessage& commandXBusMessage )
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    commandXBusMessage.Encode( frame );

    /// The delay between sending a command on the control pipe and DataIsReady being set was
    /// measured to be between ~200 us - 600 us, depending on the command.
    _pendingMTSSPOperation = MTSSPOperation::WriteControlPipe;

    // Timer::StartOneShot() is thread safe.
    _responseTimer.StartOneShot( _ResponseTimeoutConfig );

    return StartMTSSPOperation( _pendingMTSSPOperation, ( uint8_t* ) &frame, frame.TotalLength() );
}

/// Start an MTSSP Operation. If data is to be read or written, pdata should be a pointer to
/// the buffer to read/write from, which must be available for as long as the asynchronous operation
/// takes, and readWriteLen should be the number of bytes to read/write.
/// The operation is conducted as two asynchronous SPI operations - first this method starts an
/// asynchronous Tx sending the opCode and three dummy bytes as specified by the datasheet,
/// then the ReadPipeData or WritePipeData callback is called from the SPI completed interrupt,
/// and this starts an asynchronous SPI Rx / Tx.
///
bool XsensMTi2VRUDriver::StartMTSSPOperation( XsensMTi2VRUDriver::MTSSPOperation operation, uint8_t* pdata, uint16_t readWriteLen )
{
    // NOTE - This method may be called from an interrupt.
    // Must return quickly!

    const uint32_t bytesToRead = _MTSSPHeaderLength + readWriteLen;
    if ( ( _pspi == nullptr ) || ( _pcsPort == nullptr ) )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }

    // Set chip Select low
    bool written = _pcsPort->Write( _csPin, false );
    if ( !written )
    {
        return false;
    }

    // Set the data length and data pointer for the callback to use for the actual Rx / Tx.
    _rxTxDataLength = readWriteLen;
    _prxTxData = pdata;

    // Set the opCode and callback depending on the operation
    IFunctor1<void, bool>* pcallback;
    uint8_t opCode;
    switch ( operation )
    {
    case XsensMTi2VRUDriver::MTSSPOperation::ReadMeasurementPipe:
        opCode = (uint8_t) OpReadMeasurementPipe;
        pcallback = &_readPipeDataCallback;
        break;
    case XsensMTi2VRUDriver::MTSSPOperation::ReadNotificationPipe:
        opCode = (uint8_t) OpReadNotificationPipe;
        pcallback = &_readPipeDataCallback;
        break;
    case XsensMTi2VRUDriver::MTSSPOperation::ReadPipeStatus:
        opCode = (uint8_t) OpReadPipeStatus;
        pcallback = &_readPipeDataCallback;
        break;
    case XsensMTi2VRUDriver::MTSSPOperation::WriteControlPipe:
        opCode = (uint8_t) OpWriteControlPipe;
        pcallback = &_writePipeDataCallback;
        break;
    case XsensMTi2VRUDriver::MTSSPOperation::None:
    default:
        _DEBUG_ASSERT_(false);
        return false;
    }

    // Start header write
    _mtsspHeader[0] = opCode;

    return _pspi->Tx( _mtsspHeader, _MTSSPHeaderLength, pcallback );
}

/// Callback called after the SPI Tx operation writing the MTSSP header has completed.
/// This method starts the actual SPI Rx, using the data length and data pointer set up by the StartMTSSPOperation method
///
void XsensMTi2VRUDriver::StartReadPipeData( bool headerWriteSuccess )
{
    // NOTE - This method WILL be called from an interrupt.
    // Must return quickly!
    if ( headerWriteSuccess )
    {
        _pspi->Rx( _prxTxData, (uint32_t) _rxTxDataLength, &_mttspOperationCompleteCallback );
    }
}

/// Callback called after the SPI Tx operation writing the MTSSP header has completed.
/// This method starts the actual SPI Tx, using the data length and data pointer set up by the StartMTSSPOperation method
///
void XsensMTi2VRUDriver::StartWritePipeData( bool headerWriteSuccess )
{
    // NOTE - This method WILL be called from an interrupt.
    // Must return quickly!
    if ( headerWriteSuccess )
    {
        _pspi->Tx( _prxTxData, (uint32_t) _rxTxDataLength, &_mttspOperationCompleteCallback );
    }
}

/// Method called when the data ready external interrupt triggers
/// Starts a ReadPipeStatus operation to see what data is ready
///
void XsensMTi2VRUDriver::HandleDataReady( uint32_t input )
{
    // NOTE - This method is called from an interrupt.
    // Must return quickly!

    _DEBUG_ASSERT_( input == _drdyInput );
    if ( input != _drdyInput )
    {
        return;
    }
    if ( ( _pendingMTSSPOperation != MTSSPOperation::None ) || _dataReadyBlock )
    {
        // Already have a pending transaction - can't start another
        // PENDING - Possibly need to add a queue here to avoid missing messages
        // Did not see any missing messages when testing this driver for http://hamctl/trac/ticket/6237
        return;
    }

    StartReadPipeStatus();
}

/// Got PipeStatus - start a read of whichever pipe has data.
/// If both have data, read the notification pipe as notifications are more important.
/// Did not see any occurrences of this when testing this driver for http://hamctl/trac/ticket/6237
///
void XsensMTi2VRUDriver::HandlePipeStatus()
{
    // NOTE - This method is called from an interrupt.
    // Must return quickly!

    if ( pipeStatus.NotificationMessageSize > 0 )
    {
        StartReadNotificationPipe( pipeStatus.NotificationMessageSize );
    }
    else if ( pipeStatus.MeasurementMessageSize > 0 )
    {
        StartReadMeasurementPipe( pipeStatus.MeasurementMessageSize );
    }
    else
    {
        // No message after all...
    }
}

/// Handle notification message - generally an Ack from the device in response
/// to a command. This is what drives the initialisation sequence - we respond to
/// an Ack by starting the next command in the sequence.
///
void XsensMTi2VRUDriver::HandleReadNotificationPipe()
{
    // NOTE - This method is called from an interrupt.
    // Must return quickly!
    // This method looks long but it's just a giant switch

    // Disarm the response timer whether or not this was the expected message.
    // If it wasn't then treat it as an error and call OnError to force a Reset
    _responseTimer.Stop();

    switch ( _deviceState )
    {
    case DeviceState::InReset:
        // Should never happen
        _TRACE_ASSERT_(false);
        break;
    case DeviceState::WakingUp:
        if ( frame.Identifier == WakeUp )
        {
            _deviceState = DeviceState::EnteringConfig;
            GoToConfig();
        }
        else
        {
            OnError();
        }
        break;
    case DeviceState::EnteringConfig:
        if ( frame.Identifier == GoToConfigAck )
        {
            _deviceState = DeviceState::SettingOptionFlags;
            SetOptionFlags();
        }
        else
        {
            OnError();
        }
        break;
    case DeviceState::SettingOptionFlags:
        if ( frame.Identifier == SetOptionFlagsAck )
        {
            _deviceState = DeviceState::SettingSyncSettings;
            SetSyncSettings();
        }
        else
        {
            OnError();
        }
        break;
    case DeviceState::SettingSyncSettings:
        if ( frame.Identifier == SetSyncSettingsAck )
        {
            _deviceState = DeviceState::SettingOutputConfig;
            SetOutputConfig();
        }
        else
        {
            OnError();
        }
        break;
    case DeviceState::SettingOutputConfig:
        if ( frame.Identifier == SetOutputConfigAck )
        {
            _deviceState = DeviceState::SettingLocalFrameOrientation;
            SetLocalFrameOrientation();
        }
        else
        {
            OnError();
        }
        break;
    case DeviceState::SettingLocalFrameOrientation:
        if ( frame.Identifier == SetAlignmentRotationACK )
        {
            _deviceState = DeviceState::SettingDeviceOrientation;
            SetDeviceOrientation();
        }
        else
        {
            OnError();
        }
        break;
    case DeviceState::SettingDeviceOrientation:
        if ( frame.Identifier == SetAlignmentRotationACK )
        {
            _deviceState = DeviceState::GettingFirmwareRevision;
            GetFirmwareRevision();
        }
        else
        {
            OnError();
        }
        break;
    case DeviceState::GettingFirmwareRevision:
        if ( frame.Identifier == FirmwareRev )
        {
            firmwareRev.Decode( frame );
            _deviceState = DeviceState::EnteringMeasurement;
            GoToMeasurement();
        }
        else
        {
            OnError();
        }
        break;
    case DeviceState::EnteringMeasurement:
        if ( frame.Identifier == GoToMeasurementAck )
        {
            _deviceState = DeviceState::InMeasurement;
            _requiresExtendedResponseTimeout = true;
            // Note - UpdateSoftwareVersion() should work at this point
            // Finishes the chain of SPI comms to configure the device
        }
        else
        {
            OnError();
        }
        break;
    case DeviceState::InMeasurement:
        /// Don't expect any notifications in this state
        /// If we get one. we'll just ignore it
        break;
    case DeviceState::Unknown:
    default:
        // Shouldn't really ever get here
        _DEBUG_ASSERT_( false );
        break;
    }
}

void XsensMTi2VRUDriver::HandleReadMeasurementPipe()
{
    // NOTE - This method is called from an interrupt.
    // Must return quickly!

    // Disarm the response timer whether or not this was the expected message.
    _responseTimer.Stop();

    if ( frame.Identifier == XBusMessageID::MTData2 )
    {
        if ( mtData2.Decode( frame ) )
        {
            // The Step function for the FIR Filter only adds the value into the
            // filter, it does not do any calculations. If this changes reconsider
            // how it is used as interrupts must return quickly
            rollFilter.Step( mtData2.EulerAngles.Roll );
            pitchFilter.Step( mtData2.EulerAngles.Pitch );
            yawFilter.Step( mtData2.EulerAngles.Yaw );
            rollVelocityFilter.Step( mtData2.RateOfTurn.X );
            pitchVelocityFilter.Step( mtData2.RateOfTurn.Y );
            yawVelocityFilter.Step( mtData2.RateOfTurn.Z );
            ++updateCount;
            uint32_t updateSeconds = HamJet::RTE::Timing::SystemTick::GetTickCount() / 1000;
            if ( lastUpdateSeconds != updateSeconds )
            {
                lastUpdateSeconds = updateSeconds;
                updatesPerSecond = updateCount;
                updateCount = 0;
            }
            _mtData2MessageTimer.Start( _MessageTimeout );
        }
    }
}

/// Called when an MTSSP Operation (i.e. an SPI Write / Read) has completed.
/// Pulls the CS high to signal end of the operation.
/// Decides on the next operation depending on what type of transaction has completed
///
void XsensMTi2VRUDriver::HandleMTSSPOperationComplete( bool success )
{
    // NOTE - This method is called from an interrupt.
    // Must return quickly!

    // Block any DataReady interrupts acting on changing _pendingMTSSPOperation state
    //, as we may be about to start a further operation in one of the Handle...() calls below
    _dataReadyBlock = true;

    // First off pull the CS high to signal end of operation
    _pcsPort->Write( _csPin, true );

    // Figure out what to do next!
    MTSSPOperation completedTransaction = _pendingMTSSPOperation;
    _pendingMTSSPOperation = MTSSPOperation::None;
    switch ( completedTransaction )
    {
    case MTSSPOperation::ReadPipeStatus:
        HandlePipeStatus();
        break;
    case MTSSPOperation::WriteControlPipe:
        // No action required.
        // Next operation will be triggered off the data ready interrupt
        // once the device sends an Ack.
        // PENDING - Could impose a timeout for the Ack to be received, and
        // Reset if it doesn't appear.
        break;
    case MTSSPOperation::ReadNotificationPipe:
        HandleReadNotificationPipe();
        break;
    case MTSSPOperation::ReadMeasurementPipe:
        HandleReadMeasurementPipe();
        break;
    case MTSSPOperation::None:
    default:
        _DEBUG_ASSERT_( false );
        break;
    }

    _dataReadyBlock = false;
}
