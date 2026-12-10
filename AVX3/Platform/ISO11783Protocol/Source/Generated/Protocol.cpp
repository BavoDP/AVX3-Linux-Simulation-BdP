/// Packing, unpacking and initialisation of structs for ISO11783 Protocol.
/// Protocol Version = 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cpp.tmpl -o ./Source/Generated/Protocol.cpp -d ../../Platform/ISO11783Types/Definitions/Types.xml Definitions/Protocol.xml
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

#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "ISO11783Protocol/Protocol.h"


// Defines & Macros

// Types

// Local functions

using namespace HamJet::Protocols;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Data::Utilities;

bool HamJet::Protocols::ISO11783Protocol::IsFastPacketPGN( PGNumber PGN )
{
    // We could use a switch here but we need multiple PGNs in the PGNumber enum with the same value:
    if (PGN == PGNAddressClaimed)
    {
        return false;
    }
    if (PGN == PGNRequest)
    {
        return false;
    }
    if (PGN == PGNAcknowledgementMessage)
    {
        return false;
    }
    if (PGN == PGNConnectionModeRequestToSend)
    {
        return false;
    }
    if (PGN == PGNConnectionModeClearToSend)
    {
        return false;
    }
    if (PGN == PGNEndOfMessageAcknowledgement)
    {
        return false;
    }
    if (PGN == PGNConnectionAbort)
    {
        return false;
    }
    if (PGN == PGNTransportProtocolDataTransfer)
    {
        return false;
    }
    if (PGN == PGNTimeDate)
    {
        return false;
    }
    if (PGN == PGNComponentIdentification)
    {
        return false;
    }
    if (PGN == PGNSoftwareIdentification)
    {
        return false;
    }
    // default:
    return false;
}

//////////////////////////////////////////////////////////////////////////////
//  Notifies the other nodes which NAME has claimed an address.
//  Used for self-configuring nodes.: 0xee00
//////////////////////////////////////////////////////////////////////////////

ISO11783Protocol::AddressClaimed::AddressClaimed(HamJet::Types::ISO11783Types::ManufacturerCode manufacturercode, HamJet::Types::ISO11783Types::IdentityNumber identitynumber, HamJet::Types::ISO11783Types::ECUInstance ecuinstance, HamJet::Types::ISO11783Types::FunctionInstance functioninstance, HamJet::Types::ISO11783Types::Function function, bool reserved, HamJet::Types::ISO11783Types::DeviceClass deviceclass, HamJet::Types::ISO11783Types::DeviceClassInstance deviceclassinstance, HamJet::Types::ISO11783Types::IndustryGroup industrygroup, bool arbitraryaddresscapable)
{
    ManufacturerCode = manufacturercode;
    IdentityNumber = identitynumber;
    ECUInstance = ecuinstance;
    FunctionInstance = functioninstance;
    Function = function;
    Reserved = reserved;
    DeviceClass = deviceclass;
    DeviceClassInstance = deviceclassinstance;
    IndustryGroup = industrygroup;
    ArbitraryAddressCapable = arbitraryaddresscapable;
}

/// Encode the packable struct into a buffer.
///
int32_t ISO11783Protocol::AddressClaimed::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( ManufacturerCode, packer );
        HamJet::Types::PackInto( IdentityNumber, packer );
        HamJet::Types::PackInto( ECUInstance, packer );
        HamJet::Types::PackInto( FunctionInstance, packer );
        HamJet::Types::PackInto( Function, packer );
        HamJet::Types::PackInto<bool, 1>( Reserved, packer );
        HamJet::Types::PackInto( DeviceClass, packer );
        HamJet::Types::PackInto( DeviceClassInstance, packer );
        HamJet::Types::PackInto( IndustryGroup, packer );
        HamJet::Types::PackInto<bool, 1>( ArbitraryAddressCapable, packer );
        static_assert( ( 64 % 8 ) == 0, "AddressClaimed: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool ISO11783Protocol::AddressClaimed::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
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

    ManufacturerCode = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::ManufacturerCode>( unpacker );
    IdentityNumber = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::IdentityNumber>( unpacker );
    ECUInstance = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::ECUInstance>( unpacker );
    FunctionInstance = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::FunctionInstance>( unpacker );
    Function = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::Function>( unpacker );
    Reserved = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    DeviceClass = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::DeviceClass>( unpacker );
    DeviceClassInstance = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::DeviceClassInstance>( unpacker );
    IndustryGroup = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::IndustryGroup>( unpacker );
    ArbitraryAddressCapable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    return true;
}
bool ISO11783Protocol::AddressClaimed::operator==( const ISO11783Protocol::AddressClaimed& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->ManufacturerCode == other.ManufacturerCode);
    isEqual = isEqual && (this->IdentityNumber == other.IdentityNumber);
    isEqual = isEqual && (this->ECUInstance == other.ECUInstance);
    isEqual = isEqual && (this->FunctionInstance == other.FunctionInstance);
    isEqual = isEqual && (this->Function == other.Function);
    isEqual = isEqual && (this->Reserved == other.Reserved);
    isEqual = isEqual && (this->DeviceClass == other.DeviceClass);
    isEqual = isEqual && (this->DeviceClassInstance == other.DeviceClassInstance);
    isEqual = isEqual && (this->IndustryGroup == other.IndustryGroup);
    isEqual = isEqual && (this->ArbitraryAddressCapable == other.ArbitraryAddressCapable);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent to a node to request a Parameter Group from that node.: 0xea00
//////////////////////////////////////////////////////////////////////////////

ISO11783Protocol::Request::Request(uint32_t requestedpgn)
{
    RequestedPGN = requestedpgn;
}

/// Encode the packable struct into a buffer.
///
int32_t ISO11783Protocol::Request::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint32_t, 24>( RequestedPGN, packer );
        static_assert( ( 24 % 8 ) == 0, "Request: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool ISO11783Protocol::Request::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 3 )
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

    RequestedPGN = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    return true;
}
bool ISO11783Protocol::Request::operator==( const ISO11783Protocol::Request& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->RequestedPGN == other.RequestedPGN);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used to provide a handshaking mechanism between transmitting
//  and receiving devices.: 0xe800
//////////////////////////////////////////////////////////////////////////////

ISO11783Protocol::AcknowledgementMessage::AcknowledgementMessage(HamJet::Types::ISO11783Types::AcknowledgementType controlbyte, uint8_t groupfunctionvalue, uint8_t addressacknowledged, uint32_t requestedpgn)
{
    ControlByte = controlbyte;
    GroupFunctionValue = groupfunctionvalue;
    AddressAcknowledged = addressacknowledged;
    RequestedPGN = requestedpgn;
}

/// Encode the packable struct into a buffer.
///
int32_t ISO11783Protocol::AcknowledgementMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( ControlByte, packer );
        HamJet::Types::PackInto<uint8_t, 8>( GroupFunctionValue, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        HamJet::Types::PackInto<uint8_t, 8>( AddressAcknowledged, packer );
        HamJet::Types::PackInto<uint32_t, 24>( RequestedPGN, packer );
        static_assert( ( 64 % 8 ) == 0, "AcknowledgementMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool ISO11783Protocol::AcknowledgementMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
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

    ControlByte = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::AcknowledgementType>( unpacker );
    GroupFunctionValue = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    AddressAcknowledged = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    RequestedPGN = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    return true;
}
bool ISO11783Protocol::AcknowledgementMessage::operator==( const ISO11783Protocol::AcknowledgementMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->ControlByte == other.ControlByte);
    isEqual = isEqual && (this->GroupFunctionValue == other.GroupFunctionValue);
    isEqual = isEqual && (this->AddressAcknowledged == other.AddressAcknowledged);
    isEqual = isEqual && (this->RequestedPGN == other.RequestedPGN);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  The "Transport Protocol - Connection Management" group function is used for the transfer
//  of Parameter Groups that have 9 or more bytes of data. The specific function is defined
//  by the value of the first field.
//  0x10 (TP.CM_RTS): Connection Mode Request to Send
//  0x11 (TP.CM_CTS): Connection Mode Clear to Send
//  0x13 (TP.CM_EndOfMsgACK): End of Message Acknowledgement
//  0xFF (TP.Conn_Abort): Connection Abort
//  0x20 (TP.CM_BAM): Broadcast Announce Message (Not currently implemented): 0xec00
//////////////////////////////////////////////////////////////////////////////

ISO11783Protocol::ConnectionModeRequestToSend::ConnectionModeRequestToSend(uint16_t totalmessagesize, uint8_t totalnumberofpackets, uint32_t packetedpgn)
{
    TotalMessageSize = totalmessagesize;
    TotalNumberOfPackets = totalnumberofpackets;
    PacketedPGN = packetedpgn;
}

/// Encode the packable struct into a buffer.
///
int32_t ISO11783Protocol::ConnectionModeRequestToSend::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( ControlByte, packer );
        HamJet::Types::PackInto<uint16_t, 16>( TotalMessageSize, packer );
        HamJet::Types::PackInto<uint8_t, 8>( TotalNumberOfPackets, packer );
        HamJet::Types::PackInto<uint8_t, 8>( RESERVED, packer );
        HamJet::Types::PackInto<uint32_t, 24>( PacketedPGN, packer );
        static_assert( ( 64 % 8 ) == 0, "ConnectionModeRequestToSend: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool ISO11783Protocol::ConnectionModeRequestToSend::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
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

    ControlByte = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::GroupFunction>( unpacker );
    TotalMessageSize = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    TotalNumberOfPackets = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    RESERVED = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    PacketedPGN = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    return true;
}
bool ISO11783Protocol::ConnectionModeRequestToSend::operator==( const ISO11783Protocol::ConnectionModeRequestToSend& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->ControlByte == other.ControlByte);
    isEqual = isEqual && (this->TotalMessageSize == other.TotalMessageSize);
    isEqual = isEqual && (this->TotalNumberOfPackets == other.TotalNumberOfPackets);
    isEqual = isEqual && (this->RESERVED == other.RESERVED);
    isEqual = isEqual && (this->PacketedPGN == other.PacketedPGN);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  @see ConnectionModeRequestToSend: 0xec00
//////////////////////////////////////////////////////////////////////////////

ISO11783Protocol::ConnectionModeClearToSend::ConnectionModeClearToSend(uint8_t numberofpackets, uint8_t nextpacket, uint32_t packetedpgn)
{
    NumberOfPackets = numberofpackets;
    NextPacket = nextpacket;
    PacketedPGN = packetedpgn;
}

/// Encode the packable struct into a buffer.
///
int32_t ISO11783Protocol::ConnectionModeClearToSend::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( ControlByte, packer );
        HamJet::Types::PackInto<uint8_t, 8>( NumberOfPackets, packer );
        HamJet::Types::PackInto<uint8_t, 8>( NextPacket, packer );
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto<uint8_t, 8>( RESERVED[i], packer );
        }
        HamJet::Types::PackInto<uint32_t, 24>( PacketedPGN, packer );
        static_assert( ( 64 % 8 ) == 0, "ConnectionModeClearToSend: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool ISO11783Protocol::ConnectionModeClearToSend::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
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

    ControlByte = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::GroupFunction>( unpacker );
    NumberOfPackets = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    NextPacket = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 8 ) ); i++)
    {
         RESERVED[i] = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    }
    PacketedPGN = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    return true;
}
bool ISO11783Protocol::ConnectionModeClearToSend::operator==( const ISO11783Protocol::ConnectionModeClearToSend& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->ControlByte == other.ControlByte);
    isEqual = isEqual && (this->NumberOfPackets == other.NumberOfPackets);
    isEqual = isEqual && (this->NextPacket == other.NextPacket);
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->RESERVED[i] == other.RESERVED[i]);
    }
    isEqual = isEqual && (this->PacketedPGN == other.PacketedPGN);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  @see ConnectionModeRequestToSend: 0xec00
//////////////////////////////////////////////////////////////////////////////

ISO11783Protocol::EndOfMessageAcknowledgement::EndOfMessageAcknowledgement(uint16_t totalmessagesize, uint8_t totalnumberofpackets, uint32_t packetedpgn)
{
    TotalMessageSize = totalmessagesize;
    TotalNumberOfPackets = totalnumberofpackets;
    PacketedPGN = packetedpgn;
}

/// Encode the packable struct into a buffer.
///
int32_t ISO11783Protocol::EndOfMessageAcknowledgement::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( ControlByte, packer );
        HamJet::Types::PackInto<uint16_t, 16>( TotalMessageSize, packer );
        HamJet::Types::PackInto<uint8_t, 8>( TotalNumberOfPackets, packer );
        HamJet::Types::PackInto<uint8_t, 8>( RESERVED, packer );
        HamJet::Types::PackInto<uint32_t, 24>( PacketedPGN, packer );
        static_assert( ( 64 % 8 ) == 0, "EndOfMessageAcknowledgement: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool ISO11783Protocol::EndOfMessageAcknowledgement::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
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

    ControlByte = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::GroupFunction>( unpacker );
    TotalMessageSize = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    TotalNumberOfPackets = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    RESERVED = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    PacketedPGN = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    return true;
}
bool ISO11783Protocol::EndOfMessageAcknowledgement::operator==( const ISO11783Protocol::EndOfMessageAcknowledgement& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->ControlByte == other.ControlByte);
    isEqual = isEqual && (this->TotalMessageSize == other.TotalMessageSize);
    isEqual = isEqual && (this->TotalNumberOfPackets == other.TotalNumberOfPackets);
    isEqual = isEqual && (this->RESERVED == other.RESERVED);
    isEqual = isEqual && (this->PacketedPGN == other.PacketedPGN);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  @see ConnectionModeRequestToSend: 0xec00
//////////////////////////////////////////////////////////////////////////////

ISO11783Protocol::ConnectionAbort::ConnectionAbort(uint32_t packetedpgn)
{
    PacketedPGN = packetedpgn;
}

/// Encode the packable struct into a buffer.
///
int32_t ISO11783Protocol::ConnectionAbort::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( ControlByte, packer );
        for (uint32_t i = 0; i < 4; i++)
        {
            HamJet::Types::PackInto<uint8_t, 8>( RESERVED[i], packer );
        }
        HamJet::Types::PackInto<uint32_t, 24>( PacketedPGN, packer );
        static_assert( ( 64 % 8 ) == 0, "ConnectionAbort: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool ISO11783Protocol::ConnectionAbort::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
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

    ControlByte = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::GroupFunction>( unpacker );
    for (uint32_t i = 0; ( ( i < 4 ) && ( (unpacker.RemainingBits()) >= 8 ) ); i++)
    {
         RESERVED[i] = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    }
    PacketedPGN = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    return true;
}
bool ISO11783Protocol::ConnectionAbort::operator==( const ISO11783Protocol::ConnectionAbort& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->ControlByte == other.ControlByte);
    for (uint32_t i = 0; i < 4 && isEqual; i++)
    {
        isEqual = isEqual && (this->RESERVED[i] == other.RESERVED[i]);
    }
    isEqual = isEqual && (this->PacketedPGN == other.PacketedPGN);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  An individual packet of a multi-packet message transfer.: 0xeb00
//////////////////////////////////////////////////////////////////////////////

ISO11783Protocol::TransportProtocolDataTransfer::TransportProtocolDataTransfer(uint8_t sequencenumber, const uint8_t* packetiseddata, uint32_t numPacketisedData)
{
    uint32_t toCopy;
    SequenceNumber = sequencenumber;
    toCopy = numPacketisedData;
    if (numPacketisedData > 7)
    {
        toCopy = 7;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        PacketisedData[i] = packetiseddata[i];
    }
}

/// Encode the packable struct into a buffer.
///
int32_t ISO11783Protocol::TransportProtocolDataTransfer::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 8>( SequenceNumber, packer );
        for (uint32_t i = 0; i < 7; i++)
        {
            HamJet::Types::PackInto<uint8_t, 8>( PacketisedData[i], packer );
        }
        static_assert( ( 64 % 8 ) == 0, "TransportProtocolDataTransfer: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool ISO11783Protocol::TransportProtocolDataTransfer::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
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

    SequenceNumber = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    for (uint32_t i = 0; ( ( i < 7 ) && ( (unpacker.RemainingBits()) >= 8 ) ); i++)
    {
         PacketisedData[i] = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    }
    return true;
}
bool ISO11783Protocol::TransportProtocolDataTransfer::operator==( const ISO11783Protocol::TransportProtocolDataTransfer& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->SequenceNumber == other.SequenceNumber);
    for (uint32_t i = 0; i < 7 && isEqual; i++)
    {
        isEqual = isEqual && (this->PacketisedData[i] == other.PacketisedData[i]);
    }
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Provides Coordinated Universal Time (UTC) and local-offset information for clock synchronisation.
//  Default transmission mode is “on-request”.: 0xfee6
//////////////////////////////////////////////////////////////////////////////

ISO11783Protocol::TimeDate::TimeDate(HamJet::Types::ISO11783Types::Seconds seconds, HamJet::Types::ISO11783Types::Minutes minutes, HamJet::Types::ISO11783Types::Hours hours, HamJet::Types::ISO11783Types::Month month, HamJet::Types::ISO11783Types::DayOfMonth day, HamJet::Types::ISO11783Types::Year year, HamJet::Types::ISO11783Types::LocalMinuteOffset localminuteoffset, HamJet::Types::ISO11783Types::LocalHourOffset localhouroffset)
{
    Seconds = seconds;
    Minutes = minutes;
    Hours = hours;
    Month = month;
    Day = day;
    Year = year;
    LocalMinuteOffset = localminuteoffset;
    LocalHourOffset = localhouroffset;
}

/// Encode the packable struct into a buffer.
///
int32_t ISO11783Protocol::TimeDate::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Seconds, packer );
        HamJet::Types::PackInto( Minutes, packer );
        HamJet::Types::PackInto( Hours, packer );
        HamJet::Types::PackInto( Month, packer );
        HamJet::Types::PackInto( Day, packer );
        HamJet::Types::PackInto( Year, packer );
        HamJet::Types::PackInto( LocalMinuteOffset, packer );
        HamJet::Types::PackInto( LocalHourOffset, packer );
        static_assert( ( 64 % 8 ) == 0, "TimeDate: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool ISO11783Protocol::TimeDate::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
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

    Seconds = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::Seconds>( unpacker );
    Minutes = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::Minutes>( unpacker );
    Hours = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::Hours>( unpacker );
    Month = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::Month>( unpacker );
    Day = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::DayOfMonth>( unpacker );
    Year = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::Year>( unpacker );
    LocalMinuteOffset = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::LocalMinuteOffset>( unpacker );
    LocalHourOffset = HamJet::Types::UnpackFrom<HamJet::Types::ISO11783Types::LocalHourOffset>( unpacker );
    return true;
}
bool ISO11783Protocol::TimeDate::operator==( const ISO11783Protocol::TimeDate& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Seconds == other.Seconds);
    isEqual = isEqual && (this->Minutes == other.Minutes);
    isEqual = isEqual && (this->Hours == other.Hours);
    isEqual = isEqual && (this->Month == other.Month);
    isEqual = isEqual && (this->Day == other.Day);
    isEqual = isEqual && (this->Year == other.Year);
    isEqual = isEqual && (this->LocalMinuteOffset == other.LocalMinuteOffset);
    isEqual = isEqual && (this->LocalHourOffset == other.LocalHourOffset);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Identification of the component split into make, model, serial number, and unit number components separated by '`*`'.
//  For blueARROW, the format is: `HAMJT*blue ARROW module-type*serial-number**`. An example is `HAMJT*blue ARROW JIM*B204050030600245-3**`.
//  For AVX, the format is: `HAMJT*AVX unit-type*serial-number**`. An example is `HAMJT*AVX JCU*021123000345**`.: 0xfeeb
//////////////////////////////////////////////////////////////////////////////

ISO11783Protocol::ComponentIdentification::ComponentIdentification(HamJet::RTE::Collections::Blob* identification)
{
    if ( identification != nullptr )
    {
        Identification.Set( identification->WritableData(), identification->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t ISO11783Protocol::ComponentIdentification::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        if ( !Identification.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Identification.Count(); i++ )
            {
                packer.Add( Identification.Byte(i), 8 );
            }
        }
        static_assert( ( 0 % 8 ) == 0, "ComponentIdentification: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool ISO11783Protocol::ComponentIdentification::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    Unpacker unpacker(pbuffer, bufferLength);

    if ( !Identification.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Identification.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Identification.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Identification.Truncate( count );
    }
    else
    {
        Identification.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool ISO11783Protocol::ComponentIdentification::operator==( const ISO11783Protocol::ComponentIdentification& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && this->Identification.Count() == other.Identification.Count();
    isEqual = isEqual && ( memcmp( this->Identification.Data(), other.Identification.Data(), this->Identification.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Software Identification with formatting as:
//  blueARROW - `normal-version*backup-version*boot-block-version*protocol-version*`;
//  MECS - `software-version**protocol-version*`;
//  AVX - `package-version*application-version*bootloader-version*protocol-version*`.
//  The protocol version is optional but required for any gateways.
//  An example identification for a blueARROW JIM is `1.1B-5678*1.1C-5700*1.0-1234**`. Note the blank protocol version.
//  An example identification for a MECS ACI is `5.4.0*2.0*`. ACI software v5.4.0 with XCP protocol version 2.0.
//  An example identification for a AVX XCI is `12.345.1*2.5.12345.0.*5.9.3456.0*1.5*`.: 0xfeda
//////////////////////////////////////////////////////////////////////////////

ISO11783Protocol::SoftwareIdentification::SoftwareIdentification(uint8_t numberoffields, HamJet::RTE::Collections::Blob* identification)
{
    NumberOfFields = numberoffields;
    if ( identification != nullptr )
    {
        Identification.Set( identification->WritableData(), identification->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t ISO11783Protocol::SoftwareIdentification::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 8>( NumberOfFields, packer );
        if ( !Identification.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Identification.Count(); i++ )
            {
                packer.Add( Identification.Byte(i), 8 );
            }
        }
        static_assert( ( 8 % 8 ) == 0, "SoftwareIdentification: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool ISO11783Protocol::SoftwareIdentification::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 1 )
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

    NumberOfFields = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    if ( !Identification.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Identification.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Identification.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Identification.Truncate( count );
    }
    else
    {
        Identification.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool ISO11783Protocol::SoftwareIdentification::operator==( const ISO11783Protocol::SoftwareIdentification& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->NumberOfFields == other.NumberOfFields);
    isEqual = isEqual && this->Identification.Count() == other.Identification.Count();
    isEqual = isEqual && ( memcmp( this->Identification.Data(), other.Identification.Data(), this->Identification.Count() ) == 0 );
    return isEqual;
}



