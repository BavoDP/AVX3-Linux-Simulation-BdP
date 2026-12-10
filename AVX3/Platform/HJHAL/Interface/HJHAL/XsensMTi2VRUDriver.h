/// Driver for an Xsens MTi-2 VRU
/// See "\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Implementation
/// \2018-06 Xsens Driver Development\MT Software Suite 4.8\Documentation\mti-1-series_datasheet.pdf"
/// And also "Advanced Controls.vsd" "Act ACU Orientation" and "Act Xsens Communication"
///

#pragma once

// Includes
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Math/Math.h"

#include "HJHAL/VRUDriver.h"
#include "HJHAL/SPIMasterDriver.h"
#include "HJHAL/GPIODriver.h"
#include "HJHAL/ExternalInterruptDriver.h"

#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Timing/Timer.h"
#include <stdint.h>

// Defines

// Types

/// Driver for an Xsens MTi-2 VRU
///
namespace HamJet {
namespace Drivers
{

// Forward declarations for things that we don't want to leak
// into the interface
struct XBusReducedFrame;
struct MTSSPPipeStatus;
struct MTSSPProtocolInfo;
class CommandXBusMessage;
enum XBusMessageID : uint8_t;

namespace XBusProtocol
{
    class MTData2;
}

class XsensMTi2VRUDriver : public VRUDriver
{

public:

    /// Construct and Initialise the Xsens MTi-2 driver.
    ///
    ///
    XsensMTi2VRUDriver( HamJet::Drivers::SPIMasterDriver* pspi,
                        GPIODriver* pcsPort, uint32_t csPin,
                        GPIODriver* presetPort, uint32_t resetPin,
                        ExternalInterruptDriver* pdrdyInterrupt, uint32_t drdyInput,
                        GPIODriver* psyncPort, uint32_t syncPin );

    /// @see IMUDriver::SetOrientation
    ///
    void SetOrientation( const HamJet::RTE::Math::Quaternion& orientation ) override;

    /// @see IMUDriver::HasData
    ///
    bool HasData() const override;

    ///  @see IMUDriver::UpdateAll
    ///
    void UpdateAll() override;

    ///  @see VRUDriver::UpdateAngularDisplacement
    ///
    void UpdateAngularDisplacement() override { UpdateAll(); };

    /// @see VRUDriver::ReadAngularDisplacement
    ///
    /// Calls Update first in an attempt to populate the values if possible.
    ///
    bool ReadAngularDisplacement( EulerAngles& displacement ) override;

    /// @see IMUDriver::UpdateAngularVelocity
    ///
    void UpdateAngularVelocity() override { UpdateAll(); };

    /// @see IMUDriver::ReadAngularVelocity
    ///
    /// Calls Update first in an attempt to populate the values if possible.
    ///
    bool ReadAngularVelocity( EulerAngles& velocity ) override;

    /// @see IMUDriver::UpdateAcceleration
    ///
    void UpdateAcceleration() override { UpdateAll(); };

    /// @see IMUDriver::ReadAcceleration
    ///
    /// Calls Update first in an attempt to populate the values if possible.
    ///
    bool ReadAcceleration( VesselAxes& acceleration ) override;

    /// @see VRUDriver::UpdateSoftwareVersion
    /// If the Software Version hasn't been received, it will return false.
    ///
    bool UpdateSoftwareVersion() override;

    /// @see IMUDriver::Status
    ///
    ErrorNo Status() const override;

    /// @see IMUDriver::UpdatesPerSecond
    ///
    uint32_t UpdatesPerSecond() const override;

    /// IMUDriverDiagnostics interface
    ///
    HamJet::Types::HJTypes::AccelerationBipolar AccelerationX() const override;
    HamJet::Types::HJTypes::AccelerationBipolar AccelerationY() const override;
    HamJet::Types::HJTypes::AccelerationBipolar AccelerationZ() const override;

    HamJet::Types::HJTypes::AngularVelocityBipolar RollVelocity() const override;
    HamJet::Types::HJTypes::AngularVelocityBipolar PitchVelocity() const override;
    HamJet::Types::HJTypes::AngularVelocityBipolar YawVelocity() const override;

    HamJet::Types::HJTypes::AngleDegreesBipolar RollAngle() const override;
    HamJet::Types::HJTypes::AngleDegreesBipolar PitchAngle() const override;
    HamJet::Types::HJTypes::AngleDegreesBipolar YawAngle() const override;


private:

    enum class DeviceState : uint8_t
    {
        Unknown,
        InReset,
        WakingUp,
        EnteringConfig,
        SettingOptionFlags,
        SettingSyncSettings,
        SettingOutputConfig,
        SettingLocalFrameOrientation,
        SettingDeviceOrientation,
        GettingFirmwareRevision,
        EnteringMeasurement,
        InMeasurement,
        // NOTE: Update Status() with changes to the DeviceStates
    };

    enum class MTSSPOperation : uint8_t
    {
        None,
        ReadPipeStatus,
        WriteControlPipe,
        ReadNotificationPipe,
        ReadMeasurementPipe
    };

    /// Initialisation & Setup Steps
    ///
    bool ExitReset();
    bool EnterReset();
    bool GoToConfig();
    bool SetOptionFlags();
    bool SetSyncSettings();
    bool SetOutputConfig();
    bool SetLocalFrameOrientation();
    bool SetDeviceOrientation();
    bool GetFirmwareRevision();
    bool GoToMeasurement();
    void OnError();

    /// Low level communication methods
    /// These are all run asynchronously - the Start methods start asynchronous SPI
    /// operations, with the Handle methods handling the completion of the operation
    ///
    void StartReadPipeStatus();
    bool StartReadNotificationPipe( uint16_t messageLength );
    bool StartReadMeasurementPipe( uint16_t messageLength );
    bool StartWriteControlPipe( const CommandXBusMessage& commandXBusMessage );
    bool StartMTSSPOperation( MTSSPOperation operation, uint8_t* pdata, uint16_t readLen );
    void StartReadPipeData( bool headerWriteSuccess );
    void StartWritePipeData( bool headerWriteSuccess );
    void HandleDataReady( uint32_t input );
    void HandlePipeStatus();
    void HandleReadNotificationPipe();
    void HandleReadMeasurementPipe();
    void HandleMTSSPOperationComplete( bool success );

    /// Recovery
    void OnResponseTimeout();

    /// Device orientation
    HamJet::RTE::Math::Quaternion _deviceOrientation;

    /// Driver configuration
    HamJet::Drivers::SPIMasterDriver* _pspi;
    HamJet::Drivers::GPIODriver* _presetPort;
    uint32_t _resetPin;
    HamJet::Drivers::GPIODriver* _pcsPort;
    uint32_t _csPin;
    HamJet::Drivers::ExternalInterruptDriver* _pdrdyInterrupt;
    uint32_t _drdyInput;
    HamJet::Drivers::GPIODriver* _psyncPort;
    uint32_t _syncPin;

    /// Device & Driver State
    DeviceState _deviceState;
    MTSSPOperation _pendingMTSSPOperation;

    /// Buffer for sending MTSSP headers
    /// Needs to be a class member as used in asynchronous operations
    static const uint32_t _MTSSPHeaderLength = 4;
    uint8_t _mtsspHeader[_MTSSPHeaderLength];

    /// Pointer to and length of data to be sent / received
    uint8_t* _prxTxData;
    uint16_t _rxTxDataLength;

    /// Measurement state
    static const uint32_t _MessageTimeout = 3000;
    HamJet::RTE::Timing::ExpiryTimer _mtData2MessageTimer;

    /// Response timeouts

    /// Timeout for receiving the Wakeup Ack after taking the device out of Reset.
    /// Set to 1 s as usually the device sends the wakeup within 350 ms.
    /// If a response is not received within this time the driver will Reset the device.
    static const uint32_t _ResponseTimeoutWakeup = 1000;

    /// Timeout for receiving an Ack after sending a Configuration Command.
    /// Set to 100 ms as the delay between sending a Command and receiving the Ack is around 1 ms,
    /// apart from the GoToMeasurement command which takes around 25 ms to Ack.
    /// If a response is not received within this time the driver will Reset the device.
    static const uint32_t _ResponseTimeoutConfig = 100;

    /// Timeout for receiving the measurement message in normal operation.
    /// Set to 30 ms as we will pulse the sync pin every 10ms, and this allows a couple of retries
    /// in the event we miss a transaction (the usual delay between toggling the Sync pin and reading
    /// the measurement message is around 700 us)
    /// If a response is not received within this time the driver will Reset the device.
    static const uint32_t _ResponseTimeoutMeasurement = 30;

    /// For ticket #7229 it has been noted that there are currently two MTi 1-series hardware revisions,
/// running various firmware versions.
/// The v2 hardware fails to get a timely measurement response immediately after being reset by setting
/// the orientation, so at least the first attempt after reset we'd like to wait longer before
/// triggering a Motion Sensor Input fault
    bool _requiresExtendedResponseTimeout;
    ///  In Milliseconds
    static const uint32_t _ExtendedReponseTimeoutMeasurement = 200;

    HamJet::RTE::Timing::Timer _responseTimer;

    /// Should be used to block more than one DataReady being processed simultaneously at MTSSPOperationComplete
    /// Should only be set True and False ONCE
    ///
    bool _dataReadyBlock;

    /// Functors for SPI / External Interrupt callbacks
    HamJet::RTE::Patterns::Functor<XsensMTi2VRUDriver, void, bool> _mttspOperationCompleteCallback;
    HamJet::RTE::Patterns::Functor<XsensMTi2VRUDriver, void, bool> _readPipeDataCallback;
    HamJet::RTE::Patterns::Functor<XsensMTi2VRUDriver, void, bool> _writePipeDataCallback;
    HamJet::RTE::Patterns::Functor<XsensMTi2VRUDriver, void, uint32_t> _drdyCallback;
    HamJet::RTE::Patterns::Functor<XsensMTi2VRUDriver, void> _responseTimeoutCallback;
};

}
}
// namespace HamJet::Drivers
