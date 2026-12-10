/// Packing, unpacking and initialisation of structs for IPC Protocol.
/// Protocol Version = 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cpp.tmpl -o ./Source/Generated/Protocol.cpp -d ../../Platform/IPCTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///

// Includes

#include <stdint.h>
#include <cstring>

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/BitConverter.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"
#include "HJDataUtilities/BitArithmetic.h"

#include "IPCProtocol/ProtocolDefinitions.h"
#include "IPCProtocol/Protocol.h"


// Defines & Macros

// Types

// Local functions

using namespace HamJet::Protocols;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Data::Utilities;



//////////////////////////////////////////////////////////////////////////////
//  A generic message with data. Used by type-agnostic layers
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::GenericPipeMessage::GenericPipeMessage(): FormattedMessage(137, MessageFormat::Invalid)
{
}

IPCProtocol::GenericPipeMessage::GenericPipeMessage(uint8_t datalength, const uint8_t* data, uint32_t numData): FormattedMessage(137, MessageFormat::Invalid)
{
    uint32_t toCopy;
    DataLength = datalength;
    toCopy = numData;
    if (numData > 128)
    {
        toCopy = 128;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        Data[i] = data[i];
    }
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::GenericPipeMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint8_t, 8>( DataLength, packer );
        for (uint32_t i = 0; i < 128; i++)
        {
            HamJet::Types::PackInto<uint8_t, 8>( Data[i], packer );
        }
        static_assert( ( 1096 % 8 ) == 0, "GenericPipeMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::GenericPipeMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 137 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    DataLength = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    for (uint32_t i = 0; ( ( i < 128 ) && ( (unpacker.RemainingBits()) >= 8 ) ); i++)
    {
         Data[i] = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    }
    return true;
}

bool IPCProtocol::GenericPipeMessage::operator==( const IPCProtocol::GenericPipeMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->DataLength == other.DataLength);
    for (uint32_t i = 0; i < 128 && isEqual; i++)
    {
        isEqual = isEqual && (this->Data[i] == other.Data[i]);
    }
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A single CAN frame
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::CANMessage::CANMessage(): FormattedMessage(28, MessageFormat::CAN)
{
}

IPCProtocol::CANMessage::CANMessage(uint32_t arbitrator, uint32_t dlc, const uint8_t* data, uint32_t numData, uint32_t timestamp): FormattedMessage(28, MessageFormat::CAN)
{
    uint32_t toCopy;
    Arbitrator = arbitrator;
    DLC = dlc;
    toCopy = numData;
    if (numData > 8)
    {
        toCopy = 8;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        Data[i] = data[i];
    }
    TimeStamp = timestamp;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::CANMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint32_t, 32>( Arbitrator, packer );
        HamJet::Types::PackInto<uint32_t, 32>( DLC, packer );
        for (uint32_t i = 0; i < 8; i++)
        {
            HamJet::Types::PackInto<uint8_t, 8>( Data[i], packer );
        }
        HamJet::Types::PackInto<uint32_t, 32>( TimeStamp, packer );
        static_assert( ( 224 % 8 ) == 0, "CANMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::CANMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 28 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Arbitrator = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    DLC = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    for (uint32_t i = 0; ( ( i < 8 ) && ( (unpacker.RemainingBits()) >= 8 ) ); i++)
    {
         Data[i] = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    }
    TimeStamp = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    return true;
}

bool IPCProtocol::CANMessage::operator==( const IPCProtocol::CANMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Arbitrator == other.Arbitrator);
    isEqual = isEqual && (this->DLC == other.DLC);
    for (uint32_t i = 0; i < 8 && isEqual; i++)
    {
        isEqual = isEqual && (this->Data[i] == other.Data[i]);
    }
    isEqual = isEqual && (this->TimeStamp == other.TimeStamp);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A reading on a single ADC channel on a single ADC port
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::ADCMessage::ADCMessage(): FormattedMessage(14, MessageFormat::ADC)
{
}

IPCProtocol::ADCMessage::ADCMessage(uint16_t port, uint16_t channel, uint16_t value): FormattedMessage(14, MessageFormat::ADC)
{
    Port = port;
    Channel = channel;
    Value = value;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::ADCMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Channel, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Value, packer );
        static_assert( ( 112 % 8 ) == 0, "ADCMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::ADCMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 14 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Channel = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Value = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::ADCMessage::operator==( const IPCProtocol::ADCMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->Channel == other.Channel);
    isEqual = isEqual && (this->Value == other.Value);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A reading on a single GPIO pin on a single GPIO port
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::IOPinMessage::IOPinMessage(): FormattedMessage(13, MessageFormat::IOPin)
{
}

IPCProtocol::IOPinMessage::IOPinMessage(uint16_t port, uint16_t channel, bool isset): FormattedMessage(13, MessageFormat::IOPin)
{
    Port = port;
    Channel = channel;
    IsSet = isset;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::IOPinMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Channel, packer );
        HamJet::Types::PackInto<bool, 1>( IsSet, packer );
        // 7 bit fill
        packer.Add( 0xFFFFFFFFuL, 7 );
        static_assert( ( 104 % 8 ) == 0, "IOPinMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::IOPinMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 13 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Channel = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    IsSet = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 7 bit fill
    unpacker.Skip(7);
    return true;
}

bool IPCProtocol::IOPinMessage::operator==( const IPCProtocol::IOPinMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->Channel == other.Channel);
    isEqual = isEqual && (this->IsSet == other.IsSet);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A PWM demand on a single PWM channel
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::PWMMessage::PWMMessage(): FormattedMessage(17, MessageFormat::PWM)
{
}

IPCProtocol::PWMMessage::PWMMessage(uint16_t port, uint16_t channel, bool enabled, uint16_t frequency, uint16_t duty): FormattedMessage(17, MessageFormat::PWM)
{
    Port = port;
    Channel = channel;
    Enabled = enabled;
    Frequency = frequency;
    Duty = duty;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::PWMMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Channel, packer );
        HamJet::Types::PackInto<bool, 1>( Enabled, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Frequency, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Duty, packer );
        // 7 bit fill
        packer.Add( 0xFFFFFFFFuL, 7 );
        static_assert( ( 136 % 8 ) == 0, "PWMMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::PWMMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 17 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Channel = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Enabled = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    Frequency = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Duty = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    // 7 bit fill
    unpacker.Skip(7);
    return true;
}

bool IPCProtocol::PWMMessage::operator==( const IPCProtocol::PWMMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->Channel == other.Channel);
    isEqual = isEqual && (this->Enabled == other.Enabled);
    isEqual = isEqual && (this->Frequency == other.Frequency);
    isEqual = isEqual && (this->Duty == other.Duty);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A block of UART data
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::UARTMessage::UARTMessage(): FormattedMessage(142, MessageFormat::UART)
{
}

IPCProtocol::UARTMessage::UARTMessage(uint32_t port, HamJet::Types::IPCTypes::FrameType frame, uint8_t datalength, const uint8_t* data, uint32_t numData): FormattedMessage(142, MessageFormat::UART)
{
    uint32_t toCopy;
    Port = port;
    Frame = frame;
    DataLength = datalength;
    toCopy = numData;
    if (numData > 128)
    {
        toCopy = 128;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        Data[i] = data[i];
    }
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::UARTMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint32_t, 32>( Port, packer );
        HamJet::Types::PackInto( Frame, packer );
        HamJet::Types::PackInto<uint8_t, 8>( DataLength, packer );
        for (uint32_t i = 0; i < 128; i++)
        {
            HamJet::Types::PackInto<uint8_t, 8>( Data[i], packer );
        }
        static_assert( ( 1136 % 8 ) == 0, "UARTMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::UARTMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 142 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Frame = HamJet::Types::UnpackFrom<HamJet::Types::IPCTypes::FrameType>( unpacker );
    DataLength = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    for (uint32_t i = 0; ( ( i < 128 ) && ( (unpacker.RemainingBits()) >= 8 ) ); i++)
    {
         Data[i] = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    }
    return true;
}

bool IPCProtocol::UARTMessage::operator==( const IPCProtocol::UARTMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->Frame == other.Frame);
    isEqual = isEqual && (this->DataLength == other.DataLength);
    for (uint32_t i = 0; i < 128 && isEqual; i++)
    {
        isEqual = isEqual && (this->Data[i] == other.Data[i]);
    }
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A block of SPI data
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::SPIMessage::SPIMessage(): FormattedMessage(140, MessageFormat::SPI)
{
}

IPCProtocol::SPIMessage::SPIMessage(uint16_t port, uint16_t datalength, const uint8_t* data, uint32_t numData): FormattedMessage(140, MessageFormat::SPI)
{
    uint32_t toCopy;
    Port = port;
    DataLength = datalength;
    toCopy = numData;
    if (numData > 128)
    {
        toCopy = 128;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        Data[i] = data[i];
    }
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::SPIMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<uint16_t, 16>( DataLength, packer );
        for (uint32_t i = 0; i < 128; i++)
        {
            HamJet::Types::PackInto<uint8_t, 8>( Data[i], packer );
        }
        static_assert( ( 1120 % 8 ) == 0, "SPIMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::SPIMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 140 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    DataLength = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    for (uint32_t i = 0; ( ( i < 128 ) && ( (unpacker.RemainingBits()) >= 8 ) ); i++)
    {
         Data[i] = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    }
    return true;
}

bool IPCProtocol::SPIMessage::operator==( const IPCProtocol::SPIMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->DataLength == other.DataLength);
    for (uint32_t i = 0; i < 128 && isEqual; i++)
    {
        isEqual = isEqual && (this->Data[i] == other.Data[i]);
    }
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A frame of I2C data
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::I2CMessage::I2CMessage(): FormattedMessage(29, MessageFormat::I2C)
{
}

IPCProtocol::I2CMessage::I2CMessage(uint16_t port, uint16_t slaveaddress, uint8_t datalength, const uint8_t* data, uint32_t numData): FormattedMessage(29, MessageFormat::I2C)
{
    uint32_t toCopy;
    Port = port;
    SlaveAddress = slaveaddress;
    DataLength = datalength;
    toCopy = numData;
    if (numData > 16)
    {
        toCopy = 16;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        Data[i] = data[i];
    }
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::I2CMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<uint16_t, 16>( SlaveAddress, packer );
        HamJet::Types::PackInto<uint8_t, 8>( DataLength, packer );
        for (uint32_t i = 0; i < 16; i++)
        {
            HamJet::Types::PackInto<uint8_t, 8>( Data[i], packer );
        }
        static_assert( ( 232 % 8 ) == 0, "I2CMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::I2CMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 29 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    SlaveAddress = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    DataLength = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    for (uint32_t i = 0; ( ( i < 16 ) && ( (unpacker.RemainingBits()) >= 8 ) ); i++)
    {
         Data[i] = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    }
    return true;
}

bool IPCProtocol::I2CMessage::operator==( const IPCProtocol::I2CMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->SlaveAddress == other.SlaveAddress);
    isEqual = isEqual && (this->DataLength == other.DataLength);
    for (uint32_t i = 0; i < 16 && isEqual; i++)
    {
        isEqual = isEqual && (this->Data[i] == other.Data[i]);
    }
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A frame of ConstantCurrent data
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::ConstantCurrentMessage::ConstantCurrentMessage(): FormattedMessage(14, MessageFormat::ConstantCurrent)
{
}

IPCProtocol::ConstantCurrentMessage::ConstantCurrentMessage(uint16_t port, uint16_t channel, uint16_t currentmilliamps): FormattedMessage(14, MessageFormat::ConstantCurrent)
{
    Port = port;
    Channel = channel;
    CurrentMilliamps = currentmilliamps;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::ConstantCurrentMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Channel, packer );
        HamJet::Types::PackInto<uint16_t, 16>( CurrentMilliamps, packer );
        static_assert( ( 112 % 8 ) == 0, "ConstantCurrentMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::ConstantCurrentMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 14 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Channel = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    CurrentMilliamps = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::ConstantCurrentMessage::operator==( const IPCProtocol::ConstantCurrentMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->Channel == other.Channel);
    isEqual = isEqual && (this->CurrentMilliamps == other.CurrentMilliamps);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A DAC demand on a single DAC channel
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::DACMessage::DACMessage(): FormattedMessage(14, MessageFormat::DAC)
{
}

IPCProtocol::DACMessage::DACMessage(uint16_t port, uint16_t channel, uint16_t value): FormattedMessage(14, MessageFormat::DAC)
{
    Port = port;
    Channel = channel;
    Value = value;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::DACMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Channel, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Value, packer );
        static_assert( ( 112 % 8 ) == 0, "DACMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::DACMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 14 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Channel = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Value = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::DACMessage::operator==( const IPCProtocol::DACMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->Channel == other.Channel);
    isEqual = isEqual && (this->Value == other.Value);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A set of Capture events on a single Capture channel
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::CaptureMessage::CaptureMessage(): FormattedMessage(30, MessageFormat::Capture)
{
}

IPCProtocol::CaptureMessage::CaptureMessage(uint16_t port, uint16_t channel, uint16_t numberofcounts, const uint16_t* counts, uint32_t numCounts): FormattedMessage(30, MessageFormat::Capture)
{
    uint32_t toCopy;
    Port = port;
    Channel = channel;
    NumberOfCounts = numberofcounts;
    toCopy = numCounts;
    if (numCounts > 8)
    {
        toCopy = 8;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        Counts[i] = counts[i];
    }
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::CaptureMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Channel, packer );
        HamJet::Types::PackInto<uint16_t, 16>( NumberOfCounts, packer );
        for (uint32_t i = 0; i < 8; i++)
        {
            HamJet::Types::PackInto<uint16_t, 16>( Counts[i], packer );
        }
        static_assert( ( 240 % 8 ) == 0, "CaptureMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::CaptureMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 30 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Channel = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    NumberOfCounts = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    for (uint32_t i = 0; ( ( i < 8 ) && ( (unpacker.RemainingBits()) >= 16 ) ); i++)
    {
         Counts[i] = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    }
    return true;
}

bool IPCProtocol::CaptureMessage::operator==( const IPCProtocol::CaptureMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->Channel == other.Channel);
    isEqual = isEqual && (this->NumberOfCounts == other.NumberOfCounts);
    for (uint32_t i = 0; i < 8 && isEqual; i++)
    {
        isEqual = isEqual && (this->Counts[i] == other.Counts[i]);
    }
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A AAC configuration on a single AAC channel
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::AACMessage::AACMessage(): FormattedMessage(15, MessageFormat::AAC)
{
}

IPCProtocol::AACMessage::AACMessage(uint16_t port, uint16_t channel, uint16_t mode, bool enable): FormattedMessage(15, MessageFormat::AAC)
{
    Port = port;
    Channel = channel;
    Mode = mode;
    Enable = enable;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::AACMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Channel, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Mode, packer );
        HamJet::Types::PackInto<bool, 1>( Enable, packer );
        // 7 bit fill
        packer.Add( 0xFFFFFFFFuL, 7 );
        static_assert( ( 120 % 8 ) == 0, "AACMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::AACMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 15 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Channel = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Mode = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Enable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 7 bit fill
    unpacker.Skip(7);
    return true;
}

bool IPCProtocol::AACMessage::operator==( const IPCProtocol::AACMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->Channel == other.Channel);
    isEqual = isEqual && (this->Mode == other.Mode);
    isEqual = isEqual && (this->Enable == other.Enable);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A message describing the Power Train state
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::PowerTrainMessage::PowerTrainMessage(): FormattedMessage(13, MessageFormat::PowerTrain)
{
}

IPCProtocol::PowerTrainMessage::PowerTrainMessage(uint16_t enginespeed, uint16_t shaftspeed, uint8_t gearboxstate): FormattedMessage(13, MessageFormat::PowerTrain)
{
    EngineSpeed = enginespeed;
    ShaftSpeed = shaftspeed;
    GearboxState = gearboxstate;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::PowerTrainMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( EngineSpeed, packer );
        HamJet::Types::PackInto<uint16_t, 16>( ShaftSpeed, packer );
        HamJet::Types::PackInto<uint8_t, 8>( GearboxState, packer );
        static_assert( ( 104 % 8 ) == 0, "PowerTrainMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::PowerTrainMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 13 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    EngineSpeed = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    ShaftSpeed = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    GearboxState = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    return true;
}

bool IPCProtocol::PowerTrainMessage::operator==( const IPCProtocol::PowerTrainMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EngineSpeed == other.EngineSpeed);
    isEqual = isEqual && (this->ShaftSpeed == other.ShaftSpeed);
    isEqual = isEqual && (this->GearboxState == other.GearboxState);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A frame of VRU data
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::VRUMessage::VRUMessage(): FormattedMessage(28, MessageFormat::VRU)
{
}

IPCProtocol::VRUMessage::VRUMessage(uint16_t port, int16_t accelerationx, int16_t accelerationy, int16_t accelerationz, int16_t orientationroll, int16_t orientationpitch, int16_t orientationyaw, int16_t velocityroll, int16_t velocitypitch, int16_t velocityyaw): FormattedMessage(28, MessageFormat::VRU)
{
    Port = port;
    AccelerationX = accelerationx;
    AccelerationY = accelerationy;
    AccelerationZ = accelerationz;
    OrientationRoll = orientationroll;
    OrientationPitch = orientationpitch;
    OrientationYaw = orientationyaw;
    VelocityRoll = velocityroll;
    VelocityPitch = velocitypitch;
    VelocityYaw = velocityyaw;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::VRUMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<int16_t, 16>( AccelerationX, packer );
        HamJet::Types::PackInto<int16_t, 16>( AccelerationY, packer );
        HamJet::Types::PackInto<int16_t, 16>( AccelerationZ, packer );
        HamJet::Types::PackInto<int16_t, 16>( OrientationRoll, packer );
        HamJet::Types::PackInto<int16_t, 16>( OrientationPitch, packer );
        HamJet::Types::PackInto<int16_t, 16>( OrientationYaw, packer );
        HamJet::Types::PackInto<int16_t, 16>( VelocityRoll, packer );
        HamJet::Types::PackInto<int16_t, 16>( VelocityPitch, packer );
        HamJet::Types::PackInto<int16_t, 16>( VelocityYaw, packer );
        static_assert( ( 224 % 8 ) == 0, "VRUMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::VRUMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 28 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    AccelerationX = HamJet::Types::UnpackFrom<int16_t, 16>( unpacker );
    AccelerationY = HamJet::Types::UnpackFrom<int16_t, 16>( unpacker );
    AccelerationZ = HamJet::Types::UnpackFrom<int16_t, 16>( unpacker );
    OrientationRoll = HamJet::Types::UnpackFrom<int16_t, 16>( unpacker );
    OrientationPitch = HamJet::Types::UnpackFrom<int16_t, 16>( unpacker );
    OrientationYaw = HamJet::Types::UnpackFrom<int16_t, 16>( unpacker );
    VelocityRoll = HamJet::Types::UnpackFrom<int16_t, 16>( unpacker );
    VelocityPitch = HamJet::Types::UnpackFrom<int16_t, 16>( unpacker );
    VelocityYaw = HamJet::Types::UnpackFrom<int16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::VRUMessage::operator==( const IPCProtocol::VRUMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->AccelerationX == other.AccelerationX);
    isEqual = isEqual && (this->AccelerationY == other.AccelerationY);
    isEqual = isEqual && (this->AccelerationZ == other.AccelerationZ);
    isEqual = isEqual && (this->OrientationRoll == other.OrientationRoll);
    isEqual = isEqual && (this->OrientationPitch == other.OrientationPitch);
    isEqual = isEqual && (this->OrientationYaw == other.OrientationYaw);
    isEqual = isEqual && (this->VelocityRoll == other.VelocityRoll);
    isEqual = isEqual && (this->VelocityPitch == other.VelocityPitch);
    isEqual = isEqual && (this->VelocityYaw == other.VelocityYaw);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A Potentiometer demand on a single Potentiometer channel
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::PotentiometerMessage::PotentiometerMessage(): FormattedMessage(14, MessageFormat::Potentiometer)
{
}

IPCProtocol::PotentiometerMessage::PotentiometerMessage(uint16_t port, uint16_t channel, uint16_t value): FormattedMessage(14, MessageFormat::Potentiometer)
{
    Port = port;
    Channel = channel;
    Value = value;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::PotentiometerMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Channel, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Value, packer );
        static_assert( ( 112 % 8 ) == 0, "PotentiometerMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::PotentiometerMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 14 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Channel = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Value = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::PotentiometerMessage::operator==( const IPCProtocol::PotentiometerMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->Channel == other.Channel);
    isEqual = isEqual && (this->Value == other.Value);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A transport for PDUs directly over IPC. Sized to match what we currently support
//  over CAN (1785 with ISO11783 Connected Mode).
//  PENDING: Check this works in all target environments.
//  PENDING: If we don't ever need this much, consider reducing or adding variable sized arrays
//  to this Protocol to reduce the memory and CPU requirements.
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::PDUMessage::PDUMessage(): FormattedMessage(1801, MessageFormat::PDU)
{
}

IPCProtocol::PDUMessage::PDUMessage(uint32_t pgn, uint8_t destinationaddress, uint8_t sourceaddress, uint16_t datalength, const uint8_t* data, uint32_t numData): FormattedMessage(1801, MessageFormat::PDU)
{
    uint32_t toCopy;
    PGN = pgn;
    DestinationAddress = destinationaddress;
    SourceAddress = sourceaddress;
    DataLength = datalength;
    toCopy = numData;
    if (numData > 1785)
    {
        toCopy = 1785;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        Data[i] = data[i];
    }
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::PDUMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint32_t, 32>( PGN, packer );
        HamJet::Types::PackInto<uint8_t, 8>( DestinationAddress, packer );
        HamJet::Types::PackInto<uint8_t, 8>( SourceAddress, packer );
        HamJet::Types::PackInto<uint16_t, 16>( DataLength, packer );
        for (uint32_t i = 0; i < 1785; i++)
        {
            HamJet::Types::PackInto<uint8_t, 8>( Data[i], packer );
        }
        static_assert( ( 14408 % 8 ) == 0, "PDUMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::PDUMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 1801 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    PGN = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    DestinationAddress = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    SourceAddress = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    DataLength = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    for (uint32_t i = 0; ( ( i < 1785 ) && ( (unpacker.RemainingBits()) >= 8 ) ); i++)
    {
         Data[i] = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    }
    return true;
}

bool IPCProtocol::PDUMessage::operator==( const IPCProtocol::PDUMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->PGN == other.PGN);
    isEqual = isEqual && (this->DestinationAddress == other.DestinationAddress);
    isEqual = isEqual && (this->SourceAddress == other.SourceAddress);
    isEqual = isEqual && (this->DataLength == other.DataLength);
    for (uint32_t i = 0; i < 1785 && isEqual; i++)
    {
        isEqual = isEqual && (this->Data[i] == other.Data[i]);
    }
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used to command an input axis to a given value, e.g. in a HW Emulator
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::AxisInputMessage::AxisInputMessage(): FormattedMessage(11, MessageFormat::AxisInput)
{
}

IPCProtocol::AxisInputMessage::AxisInputMessage(uint8_t identifier, int16_t input): FormattedMessage(11, MessageFormat::AxisInput)
{
    Identifier = identifier;
    Input = input;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::AxisInputMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint8_t, 8>( Identifier, packer );
        HamJet::Types::PackInto<int16_t, 16>( Input, packer );
        static_assert( ( 88 % 8 ) == 0, "AxisInputMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::AxisInputMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 11 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    Input = HamJet::Types::UnpackFrom<int16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::AxisInputMessage::operator==( const IPCProtocol::AxisInputMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->Input == other.Input);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used to trigger a button push for a given time (in ms). Setting
//  PressTime to zero will cancel any existing push.
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::ButtonPressMessage::ButtonPressMessage(): FormattedMessage(11, MessageFormat::ButtonPress)
{
}

IPCProtocol::ButtonPressMessage::ButtonPressMessage(uint8_t identifier, uint16_t presstime): FormattedMessage(11, MessageFormat::ButtonPress)
{
    Identifier = identifier;
    PressTime = presstime;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::ButtonPressMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint8_t, 8>( Identifier, packer );
        HamJet::Types::PackInto<uint16_t, 16>( PressTime, packer );
        static_assert( ( 88 % 8 ) == 0, "ButtonPressMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::ButtonPressMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 11 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    PressTime = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::ButtonPressMessage::operator==( const IPCProtocol::ButtonPressMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->PressTime == other.PressTime);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A Pulse In input on a single Pulse In channel
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::PulseInMessage::PulseInMessage(): FormattedMessage(18, MessageFormat::PulseIn)
{
}

IPCProtocol::PulseInMessage::PulseInMessage(uint16_t port, uint16_t channel, uint32_t frequency, uint16_t dutycycle): FormattedMessage(18, MessageFormat::PulseIn)
{
    Port = port;
    Channel = channel;
    Frequency = frequency;
    DutyCycle = dutycycle;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::PulseInMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Channel, packer );
        HamJet::Types::PackInto<uint32_t, 32>( Frequency, packer );
        HamJet::Types::PackInto<uint16_t, 16>( DutyCycle, packer );
        static_assert( ( 144 % 8 ) == 0, "PulseInMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::PulseInMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 18 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Channel = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Frequency = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    DutyCycle = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::PulseInMessage::operator==( const IPCProtocol::PulseInMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->Channel == other.Channel);
    isEqual = isEqual && (this->Frequency == other.Frequency);
    isEqual = isEqual && (this->DutyCycle == other.DutyCycle);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A Pulse Out pattern on a single Pulse Out Port
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::PulseOutMessage::PulseOutMessage(): FormattedMessage(14, MessageFormat::PulseOut)
{
}

IPCProtocol::PulseOutMessage::PulseOutMessage(uint16_t port, int32_t frequency): FormattedMessage(14, MessageFormat::PulseOut)
{
    Port = port;
    Frequency = frequency;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::PulseOutMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Port, packer );
        HamJet::Types::PackInto<int32_t, 32>( Frequency, packer );
        static_assert( ( 112 % 8 ) == 0, "PulseOutMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::PulseOutMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 14 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Port = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Frequency = HamJet::Types::UnpackFrom<int32_t, 32>( unpacker );
    return true;
}

bool IPCProtocol::PulseOutMessage::operator==( const IPCProtocol::PulseOutMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Port == other.Port);
    isEqual = isEqual && (this->Frequency == other.Frequency);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used to communicate a digital level between a Level Source and Level Sink Wire.
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::LevelWireMessage::LevelWireMessage(): FormattedMessage(11, MessageFormat::LevelWire)
{
}

IPCProtocol::LevelWireMessage::LevelWireMessage(uint16_t identifier, bool ishigh): FormattedMessage(11, MessageFormat::LevelWire)
{
    Identifier = identifier;
    IsHigh = ishigh;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::LevelWireMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Identifier, packer );
        HamJet::Types::PackInto<bool, 1>( IsHigh, packer );
        // 7 bit fill
        packer.Add( 0xFFFFFFFFuL, 7 );
        static_assert( ( 88 % 8 ) == 0, "LevelWireMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::LevelWireMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 11 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    IsHigh = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 7 bit fill
    unpacker.Skip(7);
    return true;
}

bool IPCProtocol::LevelWireMessage::operator==( const IPCProtocol::LevelWireMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->IsHigh == other.IsHigh);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used to communicate an analog voltage level between a Voltage Source and Voltage Sink Wire.
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::VoltageWireMessage::VoltageWireMessage(): FormattedMessage(12, MessageFormat::VoltageWire)
{
}

IPCProtocol::VoltageWireMessage::VoltageWireMessage(uint16_t identifier, uint16_t millivolts): FormattedMessage(12, MessageFormat::VoltageWire)
{
    Identifier = identifier;
    MilliVolts = millivolts;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::VoltageWireMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Identifier, packer );
        HamJet::Types::PackInto<uint16_t, 16>( MilliVolts, packer );
        static_assert( ( 96 % 8 ) == 0, "VoltageWireMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::VoltageWireMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 12 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    MilliVolts = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::VoltageWireMessage::operator==( const IPCProtocol::VoltageWireMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->MilliVolts == other.MilliVolts);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used to communicate an analog current level between a Current Source and Current Sink Wire.
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::CurrentWireMessage::CurrentWireMessage(): FormattedMessage(14, MessageFormat::CurrentWire)
{
}

IPCProtocol::CurrentWireMessage::CurrentWireMessage(uint16_t identifier, uint32_t microamps): FormattedMessage(14, MessageFormat::CurrentWire)
{
    Identifier = identifier;
    MicroAmps = microamps;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::CurrentWireMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Identifier, packer );
        HamJet::Types::PackInto<uint32_t, 32>( MicroAmps, packer );
        static_assert( ( 112 % 8 ) == 0, "CurrentWireMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::CurrentWireMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 14 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    MicroAmps = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    return true;
}

bool IPCProtocol::CurrentWireMessage::operator==( const IPCProtocol::CurrentWireMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->MicroAmps == other.MicroAmps);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used to communicate a pulse train between a Pulse Source and Pulse Sink Wire.
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::PulseWireMessage::PulseWireMessage(): FormattedMessage(14, MessageFormat::PulseWire)
{
}

IPCProtocol::PulseWireMessage::PulseWireMessage(uint16_t identifier, int32_t millihertz): FormattedMessage(14, MessageFormat::PulseWire)
{
    Identifier = identifier;
    MilliHertz = millihertz;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::PulseWireMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Identifier, packer );
        HamJet::Types::PackInto<int32_t, 32>( MilliHertz, packer );
        static_assert( ( 112 % 8 ) == 0, "PulseWireMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::PulseWireMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 14 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    MilliHertz = HamJet::Types::UnpackFrom<int32_t, 32>( unpacker );
    return true;
}

bool IPCProtocol::PulseWireMessage::operator==( const IPCProtocol::PulseWireMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->MilliHertz == other.MilliHertz);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used to communicate led status message for automation.
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::LEDStatusMessage::LEDStatusMessage(): FormattedMessage(11, MessageFormat::LEDStatus)
{
}

IPCProtocol::LEDStatusMessage::LEDStatusMessage(uint16_t identifier, uint8_t ledstate): FormattedMessage(11, MessageFormat::LEDStatus)
{
    Identifier = identifier;
    LedState = ledstate;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::LEDStatusMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Identifier, packer );
        HamJet::Types::PackInto<uint8_t, 8>( LedState, packer );
        static_assert( ( 88 % 8 ) == 0, "LEDStatusMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::LEDStatusMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 11 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    LedState = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    return true;
}

bool IPCProtocol::LEDStatusMessage::operator==( const IPCProtocol::LEDStatusMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->LedState == other.LedState);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used to communicate an voltage level for automation.
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::VoltageLevelMessage::VoltageLevelMessage(): FormattedMessage(12, MessageFormat::VoltageLevel)
{
}

IPCProtocol::VoltageLevelMessage::VoltageLevelMessage(uint16_t identifier, uint16_t millivolts): FormattedMessage(12, MessageFormat::VoltageLevel)
{
    Identifier = identifier;
    MilliVolts = millivolts;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::VoltageLevelMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Identifier, packer );
        HamJet::Types::PackInto<uint16_t, 16>( MilliVolts, packer );
        static_assert( ( 96 % 8 ) == 0, "VoltageLevelMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::VoltageLevelMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 12 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    MilliVolts = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::VoltageLevelMessage::operator==( const IPCProtocol::VoltageLevelMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->MilliVolts == other.MilliVolts);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used for emulation of Shore Charging systems
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::ShoreChargingDemandMessage::ShoreChargingDemandMessage(): FormattedMessage(13, MessageFormat::ShoreChargingDemand)
{
}

IPCProtocol::ShoreChargingDemandMessage::ShoreChargingDemandMessage(uint16_t voltage, bool switchstate, uint16_t current): FormattedMessage(13, MessageFormat::ShoreChargingDemand)
{
    Voltage = voltage;
    SwitchState = switchstate;
    Current = current;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::ShoreChargingDemandMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Voltage, packer );
        HamJet::Types::PackInto<bool, 1>( SwitchState, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Current, packer );
        // 7 bit fill
        packer.Add( 0xFFFFFFFFuL, 7 );
        static_assert( ( 104 % 8 ) == 0, "ShoreChargingDemandMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::ShoreChargingDemandMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 13 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Voltage = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    SwitchState = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    Current = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    // 7 bit fill
    unpacker.Skip(7);
    return true;
}

bool IPCProtocol::ShoreChargingDemandMessage::operator==( const IPCProtocol::ShoreChargingDemandMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Voltage == other.Voltage);
    isEqual = isEqual && (this->SwitchState == other.SwitchState);
    isEqual = isEqual && (this->Current == other.Current);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used for emulation of Shore Charging systems
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::ShoreChargingFeedbackMessage::ShoreChargingFeedbackMessage(): FormattedMessage(15, MessageFormat::ShoreChargingFeedback)
{
}

IPCProtocol::ShoreChargingFeedbackMessage::ShoreChargingFeedbackMessage(uint16_t inletvoltage, uint16_t dclinkvoltage, bool switchstate, uint16_t current): FormattedMessage(15, MessageFormat::ShoreChargingFeedback)
{
    InletVoltage = inletvoltage;
    DCLinkVoltage = dclinkvoltage;
    SwitchState = switchstate;
    Current = current;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::ShoreChargingFeedbackMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( InletVoltage, packer );
        HamJet::Types::PackInto<uint16_t, 16>( DCLinkVoltage, packer );
        HamJet::Types::PackInto<bool, 1>( SwitchState, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Current, packer );
        // 7 bit fill
        packer.Add( 0xFFFFFFFFuL, 7 );
        static_assert( ( 120 % 8 ) == 0, "ShoreChargingFeedbackMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::ShoreChargingFeedbackMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 15 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    InletVoltage = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    DCLinkVoltage = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    SwitchState = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    Current = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    // 7 bit fill
    unpacker.Skip(7);
    return true;
}

bool IPCProtocol::ShoreChargingFeedbackMessage::operator==( const IPCProtocol::ShoreChargingFeedbackMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->InletVoltage == other.InletVoltage);
    isEqual = isEqual && (this->DCLinkVoltage == other.DCLinkVoltage);
    isEqual = isEqual && (this->SwitchState == other.SwitchState);
    isEqual = isEqual && (this->Current == other.Current);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used to set input state of a Digital Input
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::DigitalInputMessage::DigitalInputMessage(): FormattedMessage(12, MessageFormat::DigitalInput)
{
}

IPCProtocol::DigitalInputMessage::DigitalInputMessage(uint16_t identifier, uint16_t inputisactive): FormattedMessage(12, MessageFormat::DigitalInput)
{
    Identifier = identifier;
    InputIsActive = inputisactive;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::DigitalInputMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Identifier, packer );
        HamJet::Types::PackInto<uint16_t, 16>( InputIsActive, packer );
        static_assert( ( 96 % 8 ) == 0, "DigitalInputMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::DigitalInputMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 12 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    InputIsActive = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::DigitalInputMessage::operator==( const IPCProtocol::DigitalInputMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->InputIsActive == other.InputIsActive);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used for requesting output state of a Digital Output
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::DigitalOutputMessage::DigitalOutputMessage(): FormattedMessage(12, MessageFormat::DigitalOutput)
{
}

IPCProtocol::DigitalOutputMessage::DigitalOutputMessage(uint16_t identifier, uint16_t digitaloutput): FormattedMessage(12, MessageFormat::DigitalOutput)
{
    Identifier = identifier;
    DigitalOutput = digitaloutput;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::DigitalOutputMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Identifier, packer );
        HamJet::Types::PackInto<uint16_t, 16>( DigitalOutput, packer );
        static_assert( ( 96 % 8 ) == 0, "DigitalOutputMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::DigitalOutputMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 12 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    DigitalOutput = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::DigitalOutputMessage::operator==( const IPCProtocol::DigitalOutputMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->DigitalOutput == other.DigitalOutput);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used for setting single analogue Input
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::AnalogueInputMessage::AnalogueInputMessage(): FormattedMessage(14, MessageFormat::AnalogueInput)
{
}

IPCProtocol::AnalogueInputMessage::AnalogueInputMessage(uint16_t identifier, uint32_t analoginput): FormattedMessage(14, MessageFormat::AnalogueInput)
{
    Identifier = identifier;
    AnalogInput = analoginput;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::AnalogueInputMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Identifier, packer );
        HamJet::Types::PackInto<uint32_t, 32>( AnalogInput, packer );
        static_assert( ( 112 % 8 ) == 0, "AnalogueInputMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::AnalogueInputMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 14 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    AnalogInput = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    return true;
}

bool IPCProtocol::AnalogueInputMessage::operator==( const IPCProtocol::AnalogueInputMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->AnalogInput == other.AnalogInput);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reading of a single analogue Output
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::AnalogueOutputMessage::AnalogueOutputMessage(): FormattedMessage(14, MessageFormat::AnalogueOutput)
{
}

IPCProtocol::AnalogueOutputMessage::AnalogueOutputMessage(uint16_t identifier, uint32_t analogoutput): FormattedMessage(14, MessageFormat::AnalogueOutput)
{
    Identifier = identifier;
    AnalogOutput = analogoutput;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::AnalogueOutputMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Identifier, packer );
        HamJet::Types::PackInto<uint32_t, 32>( AnalogOutput, packer );
        static_assert( ( 112 % 8 ) == 0, "AnalogueOutputMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::AnalogueOutputMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 14 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    AnalogOutput = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    return true;
}

bool IPCProtocol::AnalogueOutputMessage::operator==( const IPCProtocol::AnalogueOutputMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->AnalogOutput == other.AnalogOutput);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reading state of a Relay output
//////////////////////////////////////////////////////////////////////////////

IPCProtocol::RelayStateMessage::RelayStateMessage(): FormattedMessage(12, MessageFormat::RelayState)
{
}

IPCProtocol::RelayStateMessage::RelayStateMessage(uint16_t identifier, uint16_t state): FormattedMessage(12, MessageFormat::RelayState)
{
    Identifier = identifier;
    State = state;
}

/// Encode the packable struct into a buffer.
///
int32_t IPCProtocol::RelayStateMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 32>( Length, packer );
        HamJet::Types::PackInto( Format, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Identifier, packer );
        HamJet::Types::PackInto<uint16_t, 16>( State, packer );
        static_assert( ( 96 % 8 ) == 0, "RelayStateMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool IPCProtocol::RelayStateMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 12 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Length = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Format = HamJet::Types::UnpackFrom<BaseProtocol::MessageFormat>( unpacker );
    Identifier = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    State = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}

bool IPCProtocol::RelayStateMessage::operator==( const IPCProtocol::RelayStateMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Identifier == other.Identifier);
    isEqual = isEqual && (this->State == other.State);
    return isEqual;
}


