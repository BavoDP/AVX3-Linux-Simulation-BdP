/// Parameter Group struct declaration for IPC Protocol.
/// Protocol Version = 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.h.tmpl -o ./Interface/IPCProtocol/Protocol.h -d ../../Platform/IPCTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///



#pragma once

// Includes

#include "HamRTime/Collections/Blob.h"
#include "HJDataUtilities/IPackable.h"
#include "HJDataUtilities/BaseTypes.h"

#include "BaseProtocol/FormattedMessage.h"

#include "IPCTypes/Types.h"

#include "IPCProtocol/ProtocolDefinitions.h"

// Defines

// Types
namespace HamJet::Protocols::IPCProtocol
{
static constexpr const char* Version = "0.0";




//////////////////////////////////////////////////////////////////////////////
//  A generic message with data. Used by type-agnostic layers
//////////////////////////////////////////////////////////////////////////////
struct GenericPipeMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint8_t DataLength = HamJet::Types::Default<uint8_t>();
    uint8_t Data[128] = {};

    static const uint32_t DataCapacity = 128;

    /// Create a new, unfilled formatted message
    GenericPipeMessage();

    /// Create a new formatted message filled with the given values
    GenericPipeMessage(uint8_t datalength, const uint8_t* data, uint32_t numData);

    static constexpr uint32_t MaxEncodedSize = 137;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const GenericPipeMessage& other) const;

    bool operator!=(const GenericPipeMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A single CAN frame
//////////////////////////////////////////////////////////////////////////////
struct CANMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint32_t Arbitrator = HamJet::Types::Default<uint32_t>();
    uint32_t DLC = HamJet::Types::Default<uint32_t>();
    uint8_t Data[8] = {};
    uint32_t TimeStamp = HamJet::Types::Default<uint32_t>();

    static const uint32_t DataCapacity = 8;

    /// Create a new, unfilled formatted message
    CANMessage();

    /// Create a new formatted message filled with the given values
    CANMessage(uint32_t arbitrator, uint32_t dlc, const uint8_t* data, uint32_t numData, uint32_t timestamp);

    static constexpr uint32_t MaxEncodedSize = 28;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const CANMessage& other) const;

    bool operator!=(const CANMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A reading on a single ADC channel on a single ADC port
//////////////////////////////////////////////////////////////////////////////
struct ADCMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    uint16_t Channel = HamJet::Types::Default<uint16_t>();
    uint16_t Value = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    ADCMessage();

    /// Create a new formatted message filled with the given values
    ADCMessage(uint16_t port, uint16_t channel, uint16_t value);

    static constexpr uint32_t MaxEncodedSize = 14;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const ADCMessage& other) const;

    bool operator!=(const ADCMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A reading on a single GPIO pin on a single GPIO port
//////////////////////////////////////////////////////////////////////////////
struct IOPinMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    uint16_t Channel = HamJet::Types::Default<uint16_t>();
    bool IsSet = HamJet::Types::Default<bool>();


    /// Create a new, unfilled formatted message
    IOPinMessage();

    /// Create a new formatted message filled with the given values
    IOPinMessage(uint16_t port, uint16_t channel, bool isset);

    static constexpr uint32_t MaxEncodedSize = 13;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const IOPinMessage& other) const;

    bool operator!=(const IOPinMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A PWM demand on a single PWM channel
//////////////////////////////////////////////////////////////////////////////
struct PWMMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    uint16_t Channel = HamJet::Types::Default<uint16_t>();
    bool Enabled = HamJet::Types::Default<bool>();
    uint16_t Frequency = HamJet::Types::Default<uint16_t>();
    uint16_t Duty = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    PWMMessage();

    /// Create a new formatted message filled with the given values
    PWMMessage(uint16_t port, uint16_t channel, bool enabled, uint16_t frequency, uint16_t duty);

    static constexpr uint32_t MaxEncodedSize = 17;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const PWMMessage& other) const;

    bool operator!=(const PWMMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A block of UART data
//////////////////////////////////////////////////////////////////////////////
struct UARTMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint32_t Port = HamJet::Types::Default<uint32_t>();
    HamJet::Types::IPCTypes::FrameType Frame = HamJet::Types::Default<HamJet::Types::IPCTypes::FrameType>();
    uint8_t DataLength = HamJet::Types::Default<uint8_t>();
    uint8_t Data[128] = {};

    static const uint32_t DataCapacity = 128;

    /// Create a new, unfilled formatted message
    UARTMessage();

    /// Create a new formatted message filled with the given values
    UARTMessage(uint32_t port, HamJet::Types::IPCTypes::FrameType frame, uint8_t datalength, const uint8_t* data, uint32_t numData);

    static constexpr uint32_t MaxEncodedSize = 142;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const UARTMessage& other) const;

    bool operator!=(const UARTMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A block of SPI data
//////////////////////////////////////////////////////////////////////////////
struct SPIMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    uint16_t DataLength = HamJet::Types::Default<uint16_t>();
    uint8_t Data[128] = {};

    static const uint32_t DataCapacity = 128;

    /// Create a new, unfilled formatted message
    SPIMessage();

    /// Create a new formatted message filled with the given values
    SPIMessage(uint16_t port, uint16_t datalength, const uint8_t* data, uint32_t numData);

    static constexpr uint32_t MaxEncodedSize = 140;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const SPIMessage& other) const;

    bool operator!=(const SPIMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A frame of I2C data
//////////////////////////////////////////////////////////////////////////////
struct I2CMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    uint16_t SlaveAddress = HamJet::Types::Default<uint16_t>();
    uint8_t DataLength = HamJet::Types::Default<uint8_t>();
    uint8_t Data[16] = {};

    static const uint32_t DataCapacity = 16;

    /// Create a new, unfilled formatted message
    I2CMessage();

    /// Create a new formatted message filled with the given values
    I2CMessage(uint16_t port, uint16_t slaveaddress, uint8_t datalength, const uint8_t* data, uint32_t numData);

    static constexpr uint32_t MaxEncodedSize = 29;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const I2CMessage& other) const;

    bool operator!=(const I2CMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A frame of ConstantCurrent data
//////////////////////////////////////////////////////////////////////////////
struct ConstantCurrentMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    uint16_t Channel = HamJet::Types::Default<uint16_t>();
    uint16_t CurrentMilliamps = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    ConstantCurrentMessage();

    /// Create a new formatted message filled with the given values
    ConstantCurrentMessage(uint16_t port, uint16_t channel, uint16_t currentmilliamps);

    static constexpr uint32_t MaxEncodedSize = 14;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const ConstantCurrentMessage& other) const;

    bool operator!=(const ConstantCurrentMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A DAC demand on a single DAC channel
//////////////////////////////////////////////////////////////////////////////
struct DACMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    uint16_t Channel = HamJet::Types::Default<uint16_t>();
    uint16_t Value = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    DACMessage();

    /// Create a new formatted message filled with the given values
    DACMessage(uint16_t port, uint16_t channel, uint16_t value);

    static constexpr uint32_t MaxEncodedSize = 14;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const DACMessage& other) const;

    bool operator!=(const DACMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A set of Capture events on a single Capture channel
//////////////////////////////////////////////////////////////////////////////
struct CaptureMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    uint16_t Channel = HamJet::Types::Default<uint16_t>();
    uint16_t NumberOfCounts = HamJet::Types::Default<uint16_t>();
    uint16_t Counts[8] = {};

    static const uint32_t CountsCapacity = 8;

    /// Create a new, unfilled formatted message
    CaptureMessage();

    /// Create a new formatted message filled with the given values
    CaptureMessage(uint16_t port, uint16_t channel, uint16_t numberofcounts, const uint16_t* counts, uint32_t numCounts);

    static constexpr uint32_t MaxEncodedSize = 30;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const CaptureMessage& other) const;

    bool operator!=(const CaptureMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A AAC configuration on a single AAC channel
//////////////////////////////////////////////////////////////////////////////
struct AACMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    uint16_t Channel = HamJet::Types::Default<uint16_t>();
    uint16_t Mode = HamJet::Types::Default<uint16_t>();
    bool Enable = HamJet::Types::Default<bool>();


    /// Create a new, unfilled formatted message
    AACMessage();

    /// Create a new formatted message filled with the given values
    AACMessage(uint16_t port, uint16_t channel, uint16_t mode, bool enable);

    static constexpr uint32_t MaxEncodedSize = 15;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const AACMessage& other) const;

    bool operator!=(const AACMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A message describing the Power Train state
//////////////////////////////////////////////////////////////////////////////
struct PowerTrainMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t EngineSpeed = HamJet::Types::Default<uint16_t>();
    uint16_t ShaftSpeed = HamJet::Types::Default<uint16_t>();
    uint8_t GearboxState = HamJet::Types::Default<uint8_t>();


    /// Create a new, unfilled formatted message
    PowerTrainMessage();

    /// Create a new formatted message filled with the given values
    PowerTrainMessage(uint16_t enginespeed, uint16_t shaftspeed, uint8_t gearboxstate);

    static constexpr uint32_t MaxEncodedSize = 13;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const PowerTrainMessage& other) const;

    bool operator!=(const PowerTrainMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A frame of VRU data
//////////////////////////////////////////////////////////////////////////////
struct VRUMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    int16_t AccelerationX = HamJet::Types::Default<int16_t>();
    int16_t AccelerationY = HamJet::Types::Default<int16_t>();
    int16_t AccelerationZ = HamJet::Types::Default<int16_t>();
    int16_t OrientationRoll = HamJet::Types::Default<int16_t>();
    int16_t OrientationPitch = HamJet::Types::Default<int16_t>();
    int16_t OrientationYaw = HamJet::Types::Default<int16_t>();
    int16_t VelocityRoll = HamJet::Types::Default<int16_t>();
    int16_t VelocityPitch = HamJet::Types::Default<int16_t>();
    int16_t VelocityYaw = HamJet::Types::Default<int16_t>();


    /// Create a new, unfilled formatted message
    VRUMessage();

    /// Create a new formatted message filled with the given values
    VRUMessage(uint16_t port, int16_t accelerationx, int16_t accelerationy, int16_t accelerationz, int16_t orientationroll, int16_t orientationpitch, int16_t orientationyaw, int16_t velocityroll, int16_t velocitypitch, int16_t velocityyaw);

    static constexpr uint32_t MaxEncodedSize = 28;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const VRUMessage& other) const;

    bool operator!=(const VRUMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A Potentiometer demand on a single Potentiometer channel
//////////////////////////////////////////////////////////////////////////////
struct PotentiometerMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    uint16_t Channel = HamJet::Types::Default<uint16_t>();
    uint16_t Value = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    PotentiometerMessage();

    /// Create a new formatted message filled with the given values
    PotentiometerMessage(uint16_t port, uint16_t channel, uint16_t value);

    static constexpr uint32_t MaxEncodedSize = 14;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const PotentiometerMessage& other) const;

    bool operator!=(const PotentiometerMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A transport for PDUs directly over IPC. Sized to match what we currently support
//  over CAN (1785 with ISO11783 Connected Mode).
//  PENDING: Check this works in all target environments.
//  PENDING: If we don't ever need this much, consider reducing or adding variable sized arrays
//  to this Protocol to reduce the memory and CPU requirements.
//////////////////////////////////////////////////////////////////////////////
struct PDUMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint32_t PGN = HamJet::Types::Default<uint32_t>();
    uint8_t DestinationAddress = HamJet::Types::Default<uint8_t>();
    uint8_t SourceAddress = HamJet::Types::Default<uint8_t>();
    uint16_t DataLength = HamJet::Types::Default<uint16_t>();
    uint8_t Data[1785] = {};

    static const uint32_t DataCapacity = 1785;

    /// Create a new, unfilled formatted message
    PDUMessage();

    /// Create a new formatted message filled with the given values
    PDUMessage(uint32_t pgn, uint8_t destinationaddress, uint8_t sourceaddress, uint16_t datalength, const uint8_t* data, uint32_t numData);

    static constexpr uint32_t MaxEncodedSize = 1801;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const PDUMessage& other) const;

    bool operator!=(const PDUMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used to command an input axis to a given value, e.g. in a HW Emulator
//////////////////////////////////////////////////////////////////////////////
struct AxisInputMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint8_t Identifier = HamJet::Types::Default<uint8_t>();
    int16_t Input = HamJet::Types::Default<int16_t>();


    /// Create a new, unfilled formatted message
    AxisInputMessage();

    /// Create a new formatted message filled with the given values
    AxisInputMessage(uint8_t identifier, int16_t input);

    static constexpr uint32_t MaxEncodedSize = 11;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const AxisInputMessage& other) const;

    bool operator!=(const AxisInputMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used to trigger a button push for a given time (in ms). Setting
//  PressTime to zero will cancel any existing push.
//////////////////////////////////////////////////////////////////////////////
struct ButtonPressMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint8_t Identifier = HamJet::Types::Default<uint8_t>();
    uint16_t PressTime = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    ButtonPressMessage();

    /// Create a new formatted message filled with the given values
    ButtonPressMessage(uint8_t identifier, uint16_t presstime);

    static constexpr uint32_t MaxEncodedSize = 11;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const ButtonPressMessage& other) const;

    bool operator!=(const ButtonPressMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A Pulse In input on a single Pulse In channel
//////////////////////////////////////////////////////////////////////////////
struct PulseInMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    uint16_t Channel = HamJet::Types::Default<uint16_t>();
    uint32_t Frequency = HamJet::Types::Default<uint32_t>();
    uint16_t DutyCycle = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    PulseInMessage();

    /// Create a new formatted message filled with the given values
    PulseInMessage(uint16_t port, uint16_t channel, uint32_t frequency, uint16_t dutycycle);

    static constexpr uint32_t MaxEncodedSize = 18;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const PulseInMessage& other) const;

    bool operator!=(const PulseInMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  A Pulse Out pattern on a single Pulse Out Port
//////////////////////////////////////////////////////////////////////////////
struct PulseOutMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Port = HamJet::Types::Default<uint16_t>();
    int32_t Frequency = HamJet::Types::Default<int32_t>();


    /// Create a new, unfilled formatted message
    PulseOutMessage();

    /// Create a new formatted message filled with the given values
    PulseOutMessage(uint16_t port, int32_t frequency);

    static constexpr uint32_t MaxEncodedSize = 14;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const PulseOutMessage& other) const;

    bool operator!=(const PulseOutMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used to communicate a digital level between a Level Source and Level Sink Wire.
//////////////////////////////////////////////////////////////////////////////
struct LevelWireMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Identifier = HamJet::Types::Default<uint16_t>();
    bool IsHigh = HamJet::Types::Default<bool>();


    /// Create a new, unfilled formatted message
    LevelWireMessage();

    /// Create a new formatted message filled with the given values
    LevelWireMessage(uint16_t identifier, bool ishigh);

    static constexpr uint32_t MaxEncodedSize = 11;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const LevelWireMessage& other) const;

    bool operator!=(const LevelWireMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used to communicate an analog voltage level between a Voltage Source and Voltage Sink Wire.
//////////////////////////////////////////////////////////////////////////////
struct VoltageWireMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Identifier = HamJet::Types::Default<uint16_t>();
    uint16_t MilliVolts = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    VoltageWireMessage();

    /// Create a new formatted message filled with the given values
    VoltageWireMessage(uint16_t identifier, uint16_t millivolts);

    static constexpr uint32_t MaxEncodedSize = 12;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const VoltageWireMessage& other) const;

    bool operator!=(const VoltageWireMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used to communicate an analog current level between a Current Source and Current Sink Wire.
//////////////////////////////////////////////////////////////////////////////
struct CurrentWireMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Identifier = HamJet::Types::Default<uint16_t>();
    uint32_t MicroAmps = HamJet::Types::Default<uint32_t>();


    /// Create a new, unfilled formatted message
    CurrentWireMessage();

    /// Create a new formatted message filled with the given values
    CurrentWireMessage(uint16_t identifier, uint32_t microamps);

    static constexpr uint32_t MaxEncodedSize = 14;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const CurrentWireMessage& other) const;

    bool operator!=(const CurrentWireMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used to communicate a pulse train between a Pulse Source and Pulse Sink Wire.
//////////////////////////////////////////////////////////////////////////////
struct PulseWireMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Identifier = HamJet::Types::Default<uint16_t>();
    int32_t MilliHertz = HamJet::Types::Default<int32_t>();


    /// Create a new, unfilled formatted message
    PulseWireMessage();

    /// Create a new formatted message filled with the given values
    PulseWireMessage(uint16_t identifier, int32_t millihertz);

    static constexpr uint32_t MaxEncodedSize = 14;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const PulseWireMessage& other) const;

    bool operator!=(const PulseWireMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used to communicate led status message for automation.
//////////////////////////////////////////////////////////////////////////////
struct LEDStatusMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Identifier = HamJet::Types::Default<uint16_t>();
    uint8_t LedState = HamJet::Types::Default<uint8_t>();


    /// Create a new, unfilled formatted message
    LEDStatusMessage();

    /// Create a new formatted message filled with the given values
    LEDStatusMessage(uint16_t identifier, uint8_t ledstate);

    static constexpr uint32_t MaxEncodedSize = 11;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const LEDStatusMessage& other) const;

    bool operator!=(const LEDStatusMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used to communicate an voltage level for automation.
//////////////////////////////////////////////////////////////////////////////
struct VoltageLevelMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Identifier = HamJet::Types::Default<uint16_t>();
    uint16_t MilliVolts = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    VoltageLevelMessage();

    /// Create a new formatted message filled with the given values
    VoltageLevelMessage(uint16_t identifier, uint16_t millivolts);

    static constexpr uint32_t MaxEncodedSize = 12;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const VoltageLevelMessage& other) const;

    bool operator!=(const VoltageLevelMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used for emulation of Shore Charging systems
//////////////////////////////////////////////////////////////////////////////
struct ShoreChargingDemandMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Voltage = HamJet::Types::Default<uint16_t>();
    bool SwitchState = HamJet::Types::Default<bool>();
    uint16_t Current = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    ShoreChargingDemandMessage();

    /// Create a new formatted message filled with the given values
    ShoreChargingDemandMessage(uint16_t voltage, bool switchstate, uint16_t current);

    static constexpr uint32_t MaxEncodedSize = 13;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const ShoreChargingDemandMessage& other) const;

    bool operator!=(const ShoreChargingDemandMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used for emulation of Shore Charging systems
//////////////////////////////////////////////////////////////////////////////
struct ShoreChargingFeedbackMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t InletVoltage = HamJet::Types::Default<uint16_t>();
    uint16_t DCLinkVoltage = HamJet::Types::Default<uint16_t>();
    bool SwitchState = HamJet::Types::Default<bool>();
    uint16_t Current = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    ShoreChargingFeedbackMessage();

    /// Create a new formatted message filled with the given values
    ShoreChargingFeedbackMessage(uint16_t inletvoltage, uint16_t dclinkvoltage, bool switchstate, uint16_t current);

    static constexpr uint32_t MaxEncodedSize = 15;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const ShoreChargingFeedbackMessage& other) const;

    bool operator!=(const ShoreChargingFeedbackMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used to set input state of a Digital Input
//////////////////////////////////////////////////////////////////////////////
struct DigitalInputMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Identifier = HamJet::Types::Default<uint16_t>();
    uint16_t InputIsActive = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    DigitalInputMessage();

    /// Create a new formatted message filled with the given values
    DigitalInputMessage(uint16_t identifier, uint16_t inputisactive);

    static constexpr uint32_t MaxEncodedSize = 12;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const DigitalInputMessage& other) const;

    bool operator!=(const DigitalInputMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used for requesting output state of a Digital Output
//////////////////////////////////////////////////////////////////////////////
struct DigitalOutputMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Identifier = HamJet::Types::Default<uint16_t>();
    uint16_t DigitalOutput = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    DigitalOutputMessage();

    /// Create a new formatted message filled with the given values
    DigitalOutputMessage(uint16_t identifier, uint16_t digitaloutput);

    static constexpr uint32_t MaxEncodedSize = 12;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const DigitalOutputMessage& other) const;

    bool operator!=(const DigitalOutputMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Used for setting single analogue Input
//////////////////////////////////////////////////////////////////////////////
struct AnalogueInputMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Identifier = HamJet::Types::Default<uint16_t>();
    uint32_t AnalogInput = HamJet::Types::Default<uint32_t>();


    /// Create a new, unfilled formatted message
    AnalogueInputMessage();

    /// Create a new formatted message filled with the given values
    AnalogueInputMessage(uint16_t identifier, uint32_t analoginput);

    static constexpr uint32_t MaxEncodedSize = 14;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const AnalogueInputMessage& other) const;

    bool operator!=(const AnalogueInputMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Reading of a single analogue Output
//////////////////////////////////////////////////////////////////////////////
struct AnalogueOutputMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Identifier = HamJet::Types::Default<uint16_t>();
    uint32_t AnalogOutput = HamJet::Types::Default<uint32_t>();


    /// Create a new, unfilled formatted message
    AnalogueOutputMessage();

    /// Create a new formatted message filled with the given values
    AnalogueOutputMessage(uint16_t identifier, uint32_t analogoutput);

    static constexpr uint32_t MaxEncodedSize = 14;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const AnalogueOutputMessage& other) const;

    bool operator!=(const AnalogueOutputMessage& other) const { return !(*this == other); }
};



//////////////////////////////////////////////////////////////////////////////
//  Reading state of a Relay output
//////////////////////////////////////////////////////////////////////////////
struct RelayStateMessage : public HamJet::Protocols::BaseProtocol::FormattedMessage, public HamJet::Data::Utilities::IPackable
{
    /// Fields:
    uint16_t Identifier = HamJet::Types::Default<uint16_t>();
    uint16_t State = HamJet::Types::Default<uint16_t>();


    /// Create a new, unfilled formatted message
    RelayStateMessage();

    /// Create a new formatted message filled with the given values
    RelayStateMessage(uint16_t identifier, uint16_t state);

    static constexpr uint32_t MaxEncodedSize = 12;

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    bool operator==(const RelayStateMessage& other) const;

    bool operator!=(const RelayStateMessage& other) const { return !(*this == other); }
};



}

namespace HamJet::Protocols
{

}

