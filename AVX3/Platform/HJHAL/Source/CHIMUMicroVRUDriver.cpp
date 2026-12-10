/// Driver for a Ryan Mechatronics CHIMU-JX.
///
/// Based off the ChimuIMU Driver in the CTL SKIM
///

// Includes
#include "HJHAL/CHIMUMicroVRUDriver.h"
#include "HJDataUtilities/DataHelpers.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/CRC32.h"
#include "HJDataUtilities/Convert.h"
#include <string.h>

using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

CHIMUMicroVRUDriver::CHIMUMicroVRUDriver( HamJet::Drivers::USARTDriver* pusart, uint8_t rate, uint8_t deviceID/*=BroadcastDeviceID*/ )
    : VRUDriver(), _pusart( pusart ), _Rate( rate ), _DeviceID( deviceID ),
    _haveVersion(false), _versionMajor(0), _versionMinor(0), _serialNumber(0),
    _messageErrorCount(0), _syncLostCount(0), _receivedCount(0),
    _writeIndex( 0 ), _messageLength( 0 ), _headerState( HeaderState::Waiting ), _synced( false )

{
    // Expire the message timers straight away
    _attitudeMessageTimer.Start(0);
    _imufpMessageTimer.Start(0);

    // Figure out the rate setting given the raw rate in Hertz
    enum class MessageRate : uint8_t
    {
        OneHertz = 0,
        FiveHertz = 1,
        TenHertz = 2,
        TwentyHertz = 3,
        TwentyFiveHertz = 4,
        FiftyHertz = 5,
        OneHundredHertz = 6,
    };
    MessageRate rateConfig = MessageRate::OneHertz;
    if ( _Rate >= 100 )
    {
        rateConfig = MessageRate::OneHundredHertz;
    }
    else if ( _Rate >= 50 )
    {
        rateConfig = MessageRate::FiftyHertz;
    }
    else if ( _Rate >= 25 )
    {
        rateConfig = MessageRate::TwentyFiveHertz;
    }
    else if ( _Rate >= 20 )
    {
        rateConfig = MessageRate::TwentyHertz;
    }
    else if ( _Rate >= 10 )
    {
        rateConfig = MessageRate::TenHertz;
    }
    else if ( _Rate >= 5 )
    {
        rateConfig = MessageRate::FiveHertz;
    }
    else
    {
        rateConfig = MessageRate::OneHertz;
    }
    _rateConfigByte = static_cast<uint8_t>( rateConfig );

    // CHIMU is setup to be used in poll mode. Message rate is set to maximum for fast response.
    // Turn off all output messages to avoid overfilling the UART buffer and keep the response 'pure'.
    // See CHIMU datasheet Rev G page 36 & 37 for more detail.
    StopContinuous();
}

void CHIMUMicroVRUDriver::SetOrientation( const Quaternion& orientation )
{
    // Note that the spec says 17!
    // To get it to work we need an extra 0 byte at the end for some reason...
    // This was in the SKIM ChimuIMU driver also and appears to work.
    uint8_t dataLength = 18;
    // 0x00 Read, 0x01 Write until next reset, 0x02 write to flash
    uint8_t configMode = 0x01;
    uint8_t header[] = { _HeaderByte, _HeaderByte, dataLength, _DeviceID,
        static_cast<uint8_t>( TXCommand::UserDefinedOrientation ),
        configMode };
    const uint8_t headerLength = NUM_ELEMS( header );

    // A Quaternion contains four floating point numbers
    // Use memcpy to reinterpret the struct as a uint8_t array.
    const uint32_t payloadLength = 16;
    uint8_t payload[payloadLength];
    memcpy( payload, &orientation, payloadLength );

    // Here's the non-spec zero byte!
    uint8_t extra = 0;

    HamJet::RTE::Utilities::CRC32 checksum( header, headerLength );
    checksum.ComputeHash( payload, payloadLength );
    checksum.ComputeHash( &extra, 1 );
    uint8_t check = static_cast<uint8_t>(checksum.Hash() & 0xFF);

    if ( _pusart != nullptr )
    {
        _pusart->Write( header, headerLength );
        _pusart->Write( payload, payloadLength );
        _pusart->Write( &extra, 1 );
        _pusart->Write( &check, 1 );
    }
}

bool CHIMUMicroVRUDriver::HasData() const
{
    return ( !_attitudeMessageTimer.IsExpired() &&
             !_imufpMessageTimer.IsExpired() );
}

void CHIMUMicroVRUDriver::UpdateAll()
{
    RequestMessage(RXCommand::Attitude);
    RequestMessage(RXCommand::IMUFP);
}

void CHIMUMicroVRUDriver::UpdateAngularDisplacement()
{
    // Angular displacement data lives in the attitude message
    RequestMessage(RXCommand::Attitude);
}

bool CHIMUMicroVRUDriver::ReadAngularDisplacement( EulerAngles& displacement )
{
    // Call Decode first to process the USART buffer
    // We'll either get a message with these values in it, or we'll use the last values we got
    Decode();
    return GetAngularDisplacement( displacement );
}

bool CHIMUMicroVRUDriver::GetAngularDisplacement( EulerAngles& displacement ) const
{
    if ( !_attitudeMessageTimer.IsExpired() &&
         IsValid( _angularDisplacement ) )
    {
        displacement = _angularDisplacement;
        return true;
    }
    return false;
}

void CHIMUMicroVRUDriver::UpdateAngularVelocity()
{
    // Angular velocity data lives in the attitude message
    RequestMessage(RXCommand::Attitude);
}

bool CHIMUMicroVRUDriver::ReadAngularVelocity( EulerAngles& velocity )
{
    // Call Decode first to process the USART buffer
    // We'll either get a message with these values in it, or we'll use the last values we got
    Decode();
    return GetAngularVelocity( velocity );
}

bool CHIMUMicroVRUDriver::GetAngularVelocity( EulerAngles& velocity ) const
{
    if ( !_attitudeMessageTimer.IsExpired() &&
         IsValid( _angularVelocity ) )
    {
        velocity = _angularVelocity;
        return true;
    }
    return false;
}

void CHIMUMicroVRUDriver::UpdateAcceleration()
{
    RequestMessage(RXCommand::IMUFP);
}

bool CHIMUMicroVRUDriver::ReadAcceleration( VesselAxes& acceleration )
{
    // Call Decode first to process the USART buffer
    // We'll either get a message with these values in it, or we'll use the last values we got
    Decode();
    return GetAcceleration( acceleration );
}

bool CHIMUMicroVRUDriver::GetAcceleration( VesselAxes& acceleration ) const
{
    if ( !_imufpMessageTimer.IsExpired() &&
         IsValid( _acceleration ) )
    {
        acceleration = _acceleration;
        return true;
    }
    return false;
}

bool CHIMUMicroVRUDriver::UpdateSoftwareVersion()
{
    // Call Decode first to check the buffer for any new messages
    Decode();

    if ( _haveVersion )
    {
        _softwareVersion.Major = _versionMajor;
        _softwareVersion.Minor = _versionMinor;
    }
    else
    {
        // After enough times calling this function we'll get it
        // PENDING: Do we want to add timers for each Request, and only re-request after timeout?
        RequestMessage( RXCommand::Ping );
    }

    return _haveVersion;
}


void CHIMUMicroVRUDriver::Decode()
{
    if ( _pusart == nullptr )
    {
        // No USART means no bytes in, no point updating.
        return;
    }

    const uint32_t MaximumReadCount = _pusart->GetRxSize();
    uint32_t read = 0;
    uint32_t totalRead = 0;
    // Read a byte at a time from the USART buffer, up to the maximum number of bytes or until there are no more bytes in the USART
    do
    {
        uint8_t byte = 0xFF;
        read = _pusart->Read( &byte, 1 );
        if ( read == 0 )
        {
            // No more data, the loop will stop
        }
        else
        {
            totalRead += read;
            if ( _writeIndex == 0 )
            {
                // Looking for the CHIMU two byte header
                if ( _headerState == HeaderState::Waiting )
                {
                    if ( byte == _HeaderByte )
                    {
                        _headerState = HeaderState::GotFirstByte;
                    }
                    else
                    {
                        // Keep looking
                        if ( _synced )
                        {
                            // Don't report every bad code as an error.  If we
                            // lose sync then all the intermediate bytes must
                            // be eaten up first
                            _syncLostCount++;
                            _synced = false;
                        }
                    }
                }
                else if ( _headerState == HeaderState::GotFirstByte )
                {
                    if ( byte == _HeaderByte )
                    {
                        _headerState = HeaderState::Complete;
                    }
                    else
                    {
                        _headerState = HeaderState::Waiting;
                    }
                }
                else if ( _headerState == HeaderState::Complete )
                {
                    // Got the whole header, start populating the message buffer
                    _messageBuffer[static_cast<uint8_t>( HeaderField::HeaderByte0 )] = _HeaderByte;
                    _messageBuffer[static_cast<uint8_t>( HeaderField::HeaderByte1 )] = _HeaderByte;
                    _messageBuffer[static_cast<uint8_t>( HeaderField::Length )] = byte;
                    _writeIndex = 3;
                    // The total message length is the length of the Header plus the length given plus the length of the checksum
                    _messageLength = _DataStartIndex + byte + 1;

                    if ( _messageLength > _MessageBufferSize )
                    {
                        // Give up on this message
                        _messageLength = 0;
                        _writeIndex = 0;
                        _headerState = HeaderState::Waiting;
                    }
                }
                else
                {
                    // Invalid Header State
                    _DEBUG_ASSERT_( false );
                    _headerState = HeaderState::Waiting;
                }
            }
            else
            {
                // We've got the entire header and are in the process of populating the message buffer
                _messageBuffer[_writeIndex] = byte;

                if ( _writeIndex == ( _messageLength - 1 ) )
                {
                    // The checksum is the last byte of the message
                    uint8_t theirChecksum = _messageBuffer[_writeIndex];
                    HamJet::RTE::Utilities::CRC32 ourChecksum( _messageBuffer, _writeIndex );
                    uint8_t check = static_cast<uint8_t>( ourChecksum.Hash() & 0xFF );

                    if ( theirChecksum != check )
                    {
                        // Checksum error
                        _messageErrorCount++;
                    }
                    else
                    {
                        uint8_t messageDeviceID = _messageBuffer[static_cast<uint8_t>( HeaderField::DeviceID )];
                        if ( ( _DeviceID != _BroadcastDeviceID ) && ( _DeviceID != messageDeviceID ) )
                        {
                            // We're not in broadcast mode and the message's device ID doesn't match ours.
                            // Ignore this message and continue
                        }
                        else
                        {
                            _synced = true;
                            RXCommand messageID = static_cast<RXCommand>( _messageBuffer[static_cast<uint8_t>( HeaderField::MessageID )] );
                            switch ( messageID )
                            {
                                case RXCommand::Ping:
                                    HandlePing();
                                    break;
                                case RXCommand::Attitude:
                                    HandleAttitude();
                                    break;
                                case RXCommand::IMUFP:
                                    HandleIMUFP();
                                    break;
                                case RXCommand::ModeBIT:
                                    // This can occur on boot, just ignore it
                                    break;
                                case RXCommand::UserOrientation:
                                case RXCommand::IMURaw:
                                case RXCommand::BiasAndScaleFactor:
                                case RXCommand::MagnetometerCal:
                                case RXCommand::GyroBias:
                                case RXCommand::TemperatureCalData:
                                case RXCommand::DACOffsets:
                                case RXCommand::UserPinSelectOptions:
                                case RXCommand::MagRefVector:
                                case RXCommand::ScaleFactorCheck:
                                    HamJet::RTE::Diagnostics::Trace::WriteLine( "CHIMU: Unexpected message %d", messageID );
                                    break;
                                default:
                                    // Maybe an implementation error, maybe an unlucky case where the checksum didn't catch the message
                                    // being bad. Count it as a message error
                                    HamJet::RTE::Diagnostics::Trace::WriteLine( "CHIMU: Unhandled message %d", messageID );
                                    _messageErrorCount++;
                                    break;
                            }
                        }
                    }

                    // Start waiting for the next message
                    _writeIndex = 0;
                    _headerState = HeaderState::Waiting;
                }
                else if ( _writeIndex >= _messageLength )
                {
                    // A coding error has allowed the write index to overrun the actual message length
                    _DEBUG_ASSERT_( false );
                    _writeIndex = 0;
                    _headerState = HeaderState::Waiting;
                }
                else
                {
                    // Continue
                    _writeIndex++;
                }
            }
        }
    } while ( ( read != 0 ) && ( totalRead < MaximumReadCount ) );
}

/// IMUDriverDiagnostics Interface
///

/// Acceleration Values - X
///
HJTypes::AccelerationBipolar CHIMUMicroVRUDriver::AccelerationX() const
{
    VesselAxes acceleration;

    if ( GetAcceleration( acceleration ) )
    {
        return Convert::FloatTo <HJTypes::AccelerationBipolar>( acceleration.X );
    }
    return HJTypes::AccelerationBipolar::Error;
}

/// Acceleration Values - Y
///
HJTypes::AccelerationBipolar CHIMUMicroVRUDriver::AccelerationY() const
{
    VesselAxes acceleration;

    if ( GetAcceleration( acceleration ) )
    {
        return Convert::FloatTo <HJTypes::AccelerationBipolar>( acceleration.Y );
    }
    return HJTypes::AccelerationBipolar::Error;

}

/// Acceleration Values - Z
///
HJTypes::AccelerationBipolar CHIMUMicroVRUDriver::AccelerationZ() const
{
    VesselAxes acceleration;

    if ( GetAcceleration( acceleration ) )
    {
        return Convert::FloatTo <HJTypes::AccelerationBipolar>( acceleration.Z );
    }
    return HJTypes::AccelerationBipolar::Error;
}


/// Rotational Velocities - Roll
///
HJTypes::AngularVelocityBipolar CHIMUMicroVRUDriver::RollVelocity() const
{
    EulerAngles velocity;

    if ( GetAngularVelocity( velocity ) )
    {
        return Convert::FloatTo<HJTypes::AngularVelocityBipolar>( velocity.Roll );
    }
    return HJTypes::AngularVelocityBipolar::Error;
}

/// Rotational Velocities - Pitch
///
HJTypes::AngularVelocityBipolar CHIMUMicroVRUDriver::PitchVelocity() const
{
    EulerAngles velocity;

    if ( GetAngularVelocity( velocity ) )
    {
        return Convert::FloatTo<HJTypes::AngularVelocityBipolar>( velocity.Pitch );
    }
    return HJTypes::AngularVelocityBipolar::Error;
}

/// Rotational Velocities - Yaw
///
HJTypes::AngularVelocityBipolar CHIMUMicroVRUDriver::YawVelocity() const
{
    EulerAngles velocity;

    if ( GetAngularVelocity( velocity ) )
    {
        return Convert::FloatTo<HJTypes::AngularVelocityBipolar>( velocity.Yaw );
    }
    return HJTypes::AngularVelocityBipolar::Error;
}


/// Rotational Angles - Roll
///
HJTypes::AngleDegreesBipolar CHIMUMicroVRUDriver::RollAngle() const
{
    EulerAngles displacement;

    if ( GetAngularDisplacement( displacement ) )
    {
        return Convert::FloatTo<HJTypes::AngleDegreesBipolar>( RadiansToDegrees( displacement.Roll ) );
    }
    return HJTypes::AngleDegreesBipolar::Error;
}

/// Rotational Angles - Pitch
///
HJTypes::AngleDegreesBipolar CHIMUMicroVRUDriver::PitchAngle() const
{
    EulerAngles displacement;

    if ( GetAngularDisplacement( displacement ) )
    {
        return Convert::FloatTo<HJTypes::AngleDegreesBipolar>( RadiansToDegrees( displacement.Pitch ) );
    }
    return HJTypes::AngleDegreesBipolar::Error;
}

/// Rotational Angles - Yaw
///
HJTypes::AngleDegreesBipolar CHIMUMicroVRUDriver::YawAngle() const
{
    EulerAngles displacement;

    if ( GetAngularDisplacement( displacement ) )
    {
        return Convert::FloatTo<HJTypes::AngleDegreesBipolar>( RadiansToDegrees( displacement.Yaw ) );
    }
    return HJTypes::AngleDegreesBipolar::Error;
}


float CHIMUMicroVRUDriver::GetFloatFromMessageBuffer( uint8_t offset )
{
    // We must have written at least 4 bytes from the offset given to be able to safely convert
    // to a float (note that the write index is not incremented until after all handling is done,
    // so _messageBuffer[_writeIndex] will be the last written byte (which will actually be the checksum).)
    //  ..., 10, 11, 12, 13, 14
    //[ ..., f0, f1, f2, f3, chk]
    // writeIndex = 14, DataStartIndex + offset = 10
    //
    float value = 0;
    if ( _DataStartIndex + offset + 4 > _writeIndex )
    {
        _DEBUG_ASSERT_( false );
    }
    else
    {
        // Use memcpy to read the four uint8_t from the message buffer into a float.
        // PENDING: Assuming Little-Endian byte order for the CHIMU
        // This is only true for newer CHIMU
        // From the user manual:
        // "UNLIKE prior CHIMU and CHIMU 2010 units which used a Big Endian output format, the
        // CHIMU-J units are Little Endian.This is a significant difference for legacy applications."
        const uint8_t* p = &( _messageBuffer[_DataStartIndex + offset] );
        memcpy( &value, p, 4 );
    }
    return value;
}

uint8_t CHIMUMicroVRUDriver::GetByteFromMessageBuffer( uint8_t offset )
{
    return( _messageBuffer[_DataStartIndex + offset] );
}

void CHIMUMicroVRUDriver::RequestMessage(RXCommand requestMessageID)
{
    uint8_t dataLength = 1;
    uint8_t message[] = {
                          _HeaderByte, _HeaderByte, dataLength, _DeviceID,
                          static_cast<uint8_t>( TXCommand::Ping ),
                          static_cast<uint8_t>( requestMessageID )
                         };
    const uint8_t messageLength = NUM_ELEMS( message );

    HamJet::RTE::Utilities::CRC32 checksum( message, messageLength );
    uint8_t check = static_cast<uint8_t>( checksum.Hash() & 0xFF );

    if ( _pusart != nullptr )
    {
        _pusart->Write( message, messageLength );
        _pusart->Write( &check, 1 );
    }
}

void CHIMUMicroVRUDriver::SendConfig( uint16_t mask )
{
    // 0x00 for clear, 0x01 for set until reset, 0xAB to save to flash
    uint8_t configMode = 0x01;
    uint8_t dataLength = 6;

    uint8_t message[] = { _HeaderByte, _HeaderByte, dataLength, _DeviceID,
                          static_cast<uint8_t>( TXCommand::UARTRateAndMaskSettings ),
                          _rateConfigByte,
                          (uint8_t)( mask >> 8 ), (uint8_t)( mask & 0xFF ),
                          0, 0, configMode };
    const uint8_t messageLength = NUM_ELEMS( message );

    HamJet::RTE::Utilities::CRC32 checksum( message, messageLength );
    uint8_t check = static_cast<uint8_t>( checksum.Hash() & 0xFF );

    if ( _pusart != nullptr )
    {
        _pusart->Write( message, messageLength );
        _pusart->Write( &check, 1 );
    }
}

void CHIMUMicroVRUDriver::StartContinuous()
{
    SendConfig( static_cast<uint16_t>( RXEnableBits::MsgIMUFP ) | static_cast<uint16_t>( RXEnableBits::MsgAttitude ) );
}

void CHIMUMicroVRUDriver::StopContinuous()
{
    SendConfig( static_cast<uint16_t>( RXEnableBits::MsgNone ) );
}

void CHIMUMicroVRUDriver::HandlePing()
{
    enum class VersionFields : uint8_t
    {
        Major = 1,
        Minor = 2,
        SerialNumber0 = 3,
        SerialNumber1 = 4
    };
    _versionMajor = GetByteFromMessageBuffer( static_cast<uint8_t>( VersionFields::Major ) );
    _versionMinor = GetByteFromMessageBuffer( static_cast<uint8_t>( VersionFields::Minor ) );
    _serialNumber = GetByteFromMessageBuffer( static_cast<uint8_t>( VersionFields::SerialNumber0 ) ) << 8;
    _serialNumber += GetByteFromMessageBuffer( static_cast<uint8_t>( VersionFields::SerialNumber1 ) );

    _haveVersion = true;
    _receivedCount++;
}

void CHIMUMicroVRUDriver::HandleAttitude()
{
    enum class AttitudeFields : uint8_t
    {
        RollAngle = 0,
        PitchAngle = 4,
        YawAngle = 8,
        RollAngleRate = 12,
        PitchAngleRate = 16,
        YawAngleRate = 20,
        // We don't unpack Quaternion values but kept here for completeness:
        QuaternionW = 24,
        QuaternionX = 28,
        QuaternionY = 32,
        QuaternionZ = 36,
        QuaternionWRate = 40,
        QuaternionXRate = 44,
        QuaternionYRate = 48,
        QuaternionZRate = 52,
        Calibration = 56,
        BuiltInTest = 57,
        Configuration = 58
    };

    // Check for the Singularity bit in the Built In Test byte
    const uint8_t SingularityTestBitMask = ( 0x02 );
    uint8_t testByte = GetByteFromMessageBuffer( static_cast<uint8_t>( AttitudeFields::BuiltInTest ) );
    bool singularity = (( testByte & SingularityTestBitMask ) != 0 );

    // Note that the User Manual seems to suggest that only one or the other of the Euler or Quaternion fields will be valid
    // This is not true any more. The Quaternion estimator is always used, but the Euler values are updated from that estimator too!
    _angularDisplacement.Roll = GetFloatFromMessageBuffer( static_cast<uint8_t>( AttitudeFields::RollAngle ) );
    _angularDisplacement.Pitch = GetFloatFromMessageBuffer( static_cast<uint8_t>( AttitudeFields::PitchAngle ) );
    _angularDisplacement.Yaw = GetFloatFromMessageBuffer( static_cast<uint8_t>( AttitudeFields::YawAngle ) );
    _angularDisplacement.Singularity = singularity;

    _angularVelocity.Roll = GetFloatFromMessageBuffer( static_cast<uint8_t>( AttitudeFields::RollAngleRate ) );
    _angularVelocity.Pitch = GetFloatFromMessageBuffer( static_cast<uint8_t>( AttitudeFields::PitchAngleRate ) );
    _angularVelocity.Yaw = GetFloatFromMessageBuffer( static_cast<uint8_t>( AttitudeFields::YawAngleRate ) );
    _angularVelocity.Singularity = singularity;

    _attitudeMessageTimer.Start( _MessageTimeout );
    _receivedCount++;
}

void CHIMUMicroVRUDriver::HandleIMUFP()
{
    enum class IMUFPFields : uint8_t
    {
        XAcceleration = 4,
        YAcceleration = 8,
        ZAcceleration = 12,
        // The below fields are not unpacked here, but included for completeness
        XGyro = 16,
        YGyro = 20,
        ZGyro = 24,
        XMagnetic = 28,
        YMagnetic = 32,
        ZMagnetic = 36,
        Spare = 40,
        Time = 44,
    };

    _acceleration.X = GetFloatFromMessageBuffer( static_cast<uint8_t>( IMUFPFields::XAcceleration ) );
    _acceleration.Y = GetFloatFromMessageBuffer( static_cast<uint8_t>( IMUFPFields::YAcceleration ) );
    _acceleration.Z = GetFloatFromMessageBuffer( static_cast<uint8_t>( IMUFPFields::ZAcceleration ) );

    _imufpMessageTimer.Start( _MessageTimeout );
    _receivedCount++;
}

ErrorNo CHIMUMicroVRUDriver::Status() const
{
    if ( _attitudeMessageTimer.IsExpired() &&
         _imufpMessageTimer.IsExpired() )
    {
        return ErrorNo::ErrorAgain;
    }
    else if ( _attitudeMessageTimer.IsExpired() ||
              _imufpMessageTimer.IsExpired() ||
              !IsValid( _angularDisplacement ) ||
              !IsValid( _angularVelocity ) ||
              !IsValid( _acceleration ) )
    {
        return ErrorNo::ErrorInvalidDevice;
    }
    else
    {
        return ErrorNo::ErrorOK;
    }
}
