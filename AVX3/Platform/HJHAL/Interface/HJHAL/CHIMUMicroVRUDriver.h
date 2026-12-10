/// Driver for a Ryan Mechatronics CHIMU-JX.
///
/// Based off the ChimuIMU Driver in the CTL SKIM
///

#pragma once

// Includes
#include "HJHAL/VRUDriver.h"
#include "HJHAL/USARTDriver.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include <stdint.h>

// Defines

// Types

/// Driver for a Ryan Mechatronics CHIMU-JX.
/// The CHIMU is an AHRS and is capable of implementing an AHRSDriver interface if it existed and was required.
/// For now it only implements a VRU interface.
///
namespace HamJet {
namespace Drivers
{
class CHIMUMicroVRUDriver : public VRUDriver
{
public:
    /// Construct and Initialise the ChimuVRU driver.
    /// This driver will send and receive only from the device with the device ID matching
    ///
    /// @param pusart   A pointer to the USART over which to communicate with the Chimu. If nullptr, this driver will always report the chip
    ///                 as missing, with all displacements, velocities and accelerations as 0.
    /// @param rate     The rate, in Hertz, at which the Chimu will continuously send. For the Chimu, valid rates are 1, 5, 10, 20, 50Hz.
    ///                 100Hz is also possible depending on the desired messages, but this is not supported by this driver.
    ///                 If the rate isn't supported, it will be configured at the fastest rate less than the one given.
    ///                 The rate should be chosen such that the total number of bytes received from the Chimu between calls to Update
    ///                 will be less than the RX Buffer size of the USART.
    ///
    /// @param deviceID Usually 0x01, but may be reprogrammed. 0xAA is a broadcast, so is safe to use when only one device is on the USART.
    ///
    CHIMUMicroVRUDriver( HamJet::Drivers::USARTDriver* pusart, uint8_t rate, uint8_t deviceID = _BroadcastDeviceID );

    /// @see IMUDriver::SetOrientation
    ///
    void SetOrientation( const HamJet::RTE::Math::Quaternion& orientation ) override;

    /// @see IMUDriver::HasData
    ///
    bool HasData() const override;

    ///  @see IMUDriver::UpdateAll
    ///  (See CHIMU datasheet Rev G page 37 for response time estimation.)
    ///
    void UpdateAll() override;

    ///  @see VRUDriver::UpdateAngularDisplacement
    ///  (See CHIMU datasheet Rev G page 37 for response time estimation.)
    ///
    void UpdateAngularDisplacement() override;

    /// @see VRUDriver::ReadAngularDisplacement
    ///
    /// Calls Update first in an attempt to populate the values if possible.
    ///
    bool ReadAngularDisplacement( EulerAngles& displacement ) override;

    /// @see IMUDriver::UpdateAngularVelocity
    /// (See CHIMU datasheet Rev G page 37 for response time estimation.)
    ///
    void UpdateAngularVelocity() override;

    /// @see IMUDriver::ReadAngularVelocity
    ///
    /// Calls Update first in an attempt to populate the values if possible.
    ///
    bool ReadAngularVelocity( EulerAngles& velocity ) override;

    /// @see IMUDriver::UpdateAcceleration
    /// (See CHIMU datasheet Rev G page 37 for response time estimation.)
    ///
    void UpdateAcceleration() override;

    /// @see IMUDriver::ReadAcceleration
    ///
    /// Calls Update first in an attempt to populate the values if possible.
    ///
    bool ReadAcceleration( VesselAxes& acceleration ) override;

    /// @see IMUDriver::Status
    ///
    ErrorNo Status() const override;

    /// Update the Software Version
    /// If the Software Version hasn't been received, it will return false.
    /// If Update isn't being called periodically, this should be polled at a reasonable rate until it returns true, at which point the version
    /// will be set correctly.
    ///
    bool UpdateSoftwareVersion() override;

    /// Check for any messages sitting in the buffer and decode them all.
    /// Should be called periodically at a reasonably high rate for best results.
    /// Automatically called on an attempt to get a value out of the driver,
    /// which may be good enough for some use cases.
    ///
    void Decode();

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

    bool GetAngularDisplacement( EulerAngles& displacement ) const;
    bool GetAngularVelocity( EulerAngles& displacement ) const;
    bool GetAcceleration( VesselAxes& acceleration ) const;

    /// These are the "Output Messages" we get from the CHIMU
    enum class RXCommand : uint8_t
    {
        Ping = 0x00,
        IMURaw = 0x01,
        IMUFP = 0x02,
        Attitude = 0x03,
        BiasAndScaleFactor = 0x04,
        ModeBIT = 0x05,
        MagnetometerCal = 0x06,
        GyroBias = 0x07,
        TemperatureCalData = 0x08,
        DACOffsets = 0x09,
        UserPinSelectOptions = 0x0A,
        MagRefVector = 0x0E,
        ScaleFactorCheck = 0x0F,
        UserOrientation = 0x11
    };

    /// The message enable bits
    enum class RXEnableBits : uint16_t
    {
        MsgNone = 0x0000,
        MsgPing = 0x0001,
        MsgIMURaw = 0x0002,
        MsgIMUFP = 0x0004,
        MsgAttitude = 0x0008,
        MsgBiasAndScaleFactor = 0x0010,
        MsgModeBIT = 0x0020,
        MsgMagnetometerCal = 0x0040,
        MsgGyroBias = 0x0080,
        MsgTemperatureCalData = 0x0100,
        MsgDACOffsets = 0x0200,
        MsgUserPinSelectOptions = 0x0400,
        MsgMagRefVector = 0x0800,
        MsgScaleFactorCheck = 0x1000,
        MsgUserOrientation = 0x4000
    };

    /// The command bytes.  Taken from the 'Command Set Summary' table
    /// These are the "Input Messages" we can send to the CHIMU
    enum class TXCommand : uint8_t
    {
        Ping = 0x00,
        BiasAndScaleFactor = 0x01,
        DACMode = 0x02,
        AccelerometerCalibration = 0x03,
        MagnetometerCalibration = 0x04,
        ConfigurationClear = 0x06,
        ConfigurationSet = 0x07,
        GyroBiasSave = 0x08,
        GyroSFCheck = 0x0A,
        CentripetalVelocity = 0x0B,
        DeviceIDChange = 0x0D,
        MagneticReferenceVector = 0x0E,
        Reset = 0x0F,
        UARTRateAndMaskSettings = 0x10,
        UserPinOptionSelect = 0x12,
        GPSSubstituteHeading = 0x13,
        AdvancedMagnetometerCalibration = 0x14,
        UserDefinedOrientation = 0x17
    };

    /// Get a Float from the data in the message buffer.
    /// The offset is the offset from the start of the data,
    /// the length of the header is taken into account internally.
    ///
    float GetFloatFromMessageBuffer( uint8_t offset );

    /// Get a byte from the data in the message buffer.
    /// The offset is the offset from the start of the data,
    /// the length of the header is taken into account internally.
    ///
    uint8_t GetByteFromMessageBuffer( uint8_t offset );

    /// Send a request for a ping message and an optional specific message. The response messages will be sent by the Chimu within 20ms
    /// Note: If Update isn't called while the ping response message is in the USART buffer, the ping response message will be missed.
    ///
    void RequestMessage(RXCommand requestMessageID);

    /// Set the Chimu config based off the mask given. Usually a mask of TXCommands that the Chimu will send
    /// periodically
    ///
    void SendConfig( uint16_t mask );

    /// Start the Chimu continuously sending the messages required for this driver.
    ///
    void StartContinuous();

    /// Stop the continuous send
    ///
    void StopContinuous();

    /// Handle the Ping message in the message buffer. This is sent only on response to a request, and contains the Software Version
    ///
    void HandlePing();

    /// Handle the Attitude message in the message buffer. It is sent periodically and contains the Angular Position and Velocity in both
    /// Euler and Quaternion formats. PENDING: The datasheet says it should only do one of these at a time...
    ///
    void HandleAttitude();

    /// Handle the IMUFP message in the message buffer. It is sent periodically and contains the raw Floating Point values from the IMU.
    ///
    void HandleIMUFP();

    /// Driver configuration
    HamJet::Drivers::USARTDriver* _pusart;
    const uint8_t _Rate;
    const uint8_t _DeviceID;
    uint8_t _rateConfigByte;

    /// Device State
    EulerAngles _angularDisplacement;
    EulerAngles _angularVelocity;
    VesselAxes _acceleration;

    /// Chimu Version
    bool _haveVersion;
    uint8_t _versionMajor;
    uint8_t _versionMinor;
    uint16_t _serialNumber;

    /// Comms state
    static const uint32_t _MessageTimeout = 3000;

    HamJet::RTE::Timing::ExpiryTimer _attitudeMessageTimer;
    HamJet::RTE::Timing::ExpiryTimer _imufpMessageTimer;

    // PENDING: Pull into a diagnostics interface?
    uint16_t _messageErrorCount;
    uint16_t _syncLostCount;
    uint16_t _receivedCount;

    /// Message unpacking
    /// The communication states
    enum class HeaderState : uint8_t
    {
        Waiting = 0,
        GotFirstByte,
        Complete
    };

    /// The message header specification:
    /// The header for all CHIMU messages is two of these bytes
    static const uint8_t _HeaderByte = 0xAE;

    enum class HeaderField : uint8_t
    {
        HeaderByte0 = 0,
        HeaderByte1,
        Length,
        DeviceID,
        MessageID,

        FieldCount
    };

    // Each field in the Header is one byte, so the first data byte index is just the count of fields of the Header
    static const uint8_t _DataStartIndex = static_cast<uint8_t>( HeaderField::FieldCount );

    /// The receive message buffer size.  Must hold the largest message we want to support.
    /// Any message that reports itself larger than this will be skipped.
    /// This is currently set to len(Header) + len(MsgBiasAndScaleFactor) + len(checkByte), which is the largest message in the current protocol
    static const uint16_t _MessageBufferSize = _DataStartIndex + 66 + 1;

    /// The device ID to use if we want to broadcast a message
    static const uint8_t _BroadcastDeviceID = 0xAA;

    /// The message buffer will be populated with a single message at a time
    /// The message will always start from 0 and be written to at the write index
    /// Once the write index hits the end of the message, one of the message handlers will be called.
    uint8_t _messageBuffer[_MessageBufferSize];
    uint8_t _writeIndex;
    // Although the valid message lengths are less than UINT8_MAX, the maximum possible
    // value of _messageLength (derived from a message) is UINT8_MAX + 6, therefore this needs to be uint16_t to avoid overflow.
    uint16_t _messageLength;
    HeaderState _headerState;
    bool _synced;

};

}
}
// namespace HamJet::Drivers
