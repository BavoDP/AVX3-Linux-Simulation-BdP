/// Parameter Group struct declaration for ISO11783 Protocol.
/// Protocol Version = 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.h.tmpl -o ./Interface/ISO11783Protocol/Protocol.h -d ../../Platform/ISO11783Types/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///



#pragma once

// Includes

#include "HamRTime/Collections/Blob.h"
#include "HJDataUtilities/IPackable.h"
#include "HJDataUtilities/BaseTypes.h"

#include "ISO11783Protocol/PGN.h"
#include "BaseProtocol/IParameterGroup.h"
#include "BaseProtocol/BaseParameterPairs.h"

#include "ISO11783Types/Types.h"

#include "ISO11783Protocol/ProtocolDefinitions.h"

// Defines

// Types
namespace HamJet::Protocols::ISO11783Protocol
{
static constexpr const char* Version = "0.0";


//////////////////////////////////////////////////////////////////////////////
//  Notifies the other nodes which NAME has claimed an address.
//  Used for self-configuring nodes.: 0xee00
//////////////////////////////////////////////////////////////////////////////
struct AddressClaimed : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAddressClaimed;

    /// Fields:
    HamJet::Types::ISO11783Types::ManufacturerCode ManufacturerCode = HamJet::Types::Default<HamJet::Types::ISO11783Types::ManufacturerCode>();
    HamJet::Types::ISO11783Types::IdentityNumber IdentityNumber = HamJet::Types::Default<HamJet::Types::ISO11783Types::IdentityNumber>();
    HamJet::Types::ISO11783Types::ECUInstance ECUInstance = HamJet::Types::Default<HamJet::Types::ISO11783Types::ECUInstance>();
    HamJet::Types::ISO11783Types::FunctionInstance FunctionInstance = HamJet::Types::Default<HamJet::Types::ISO11783Types::FunctionInstance>();
    HamJet::Types::ISO11783Types::Function Function = HamJet::Types::Default<HamJet::Types::ISO11783Types::Function>();
    bool Reserved = HamJet::Types::Default<bool>();
    HamJet::Types::ISO11783Types::DeviceClass DeviceClass = HamJet::Types::Default<HamJet::Types::ISO11783Types::DeviceClass>();
    HamJet::Types::ISO11783Types::DeviceClassInstance DeviceClassInstance = HamJet::Types::Default<HamJet::Types::ISO11783Types::DeviceClassInstance>();
    HamJet::Types::ISO11783Types::IndustryGroup IndustryGroup = HamJet::Types::Default<HamJet::Types::ISO11783Types::IndustryGroup>();
    bool ArbitraryAddressCapable = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AddressClaimed() = default;

    /// Create a new parameter group filled with the given values
    AddressClaimed(HamJet::Types::ISO11783Types::ManufacturerCode manufacturercode, HamJet::Types::ISO11783Types::IdentityNumber identitynumber, HamJet::Types::ISO11783Types::ECUInstance ecuinstance, HamJet::Types::ISO11783Types::FunctionInstance functioninstance, HamJet::Types::ISO11783Types::Function function, bool reserved, HamJet::Types::ISO11783Types::DeviceClass deviceclass, HamJet::Types::ISO11783Types::DeviceClassInstance deviceclassinstance, HamJet::Types::ISO11783Types::IndustryGroup industrygroup, bool arbitraryaddresscapable);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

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

    bool operator==(const AddressClaimed& other) const;

    bool operator!=(const AddressClaimed& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  Sent to a node to request a Parameter Group from that node.: 0xea00
//////////////////////////////////////////////////////////////////////////////
struct Request : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNRequest;

    /// Fields:
    uint32_t RequestedPGN = HamJet::Types::Default<uint32_t>();

    static constexpr uint32_t MaxRequestedPGN = 16777215;
    static constexpr uint32_t MinRequestedPGN = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    Request() = default;

    /// Create a new parameter group filled with the given values
    Request(uint32_t requestedpgn);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 3;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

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

    bool operator==(const Request& other) const;

    bool operator!=(const Request& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  Used to provide a handshaking mechanism between transmitting
//  and receiving devices.: 0xe800
//////////////////////////////////////////////////////////////////////////////
struct AcknowledgementMessage : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAcknowledgementMessage;

    /// Fields:
    HamJet::Types::ISO11783Types::AcknowledgementType ControlByte = HamJet::Types::Default<HamJet::Types::ISO11783Types::AcknowledgementType>();
    uint8_t GroupFunctionValue = HamJet::Types::Default<uint8_t>();
    uint8_t AddressAcknowledged = HamJet::Types::Default<uint8_t>();
    uint32_t RequestedPGN = HamJet::Types::Default<uint32_t>();

    static constexpr uint32_t MaxRequestedPGN = 16777215;
    static constexpr uint32_t MinRequestedPGN = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AcknowledgementMessage() = default;

    /// Create a new parameter group filled with the given values
    AcknowledgementMessage(HamJet::Types::ISO11783Types::AcknowledgementType controlbyte, uint8_t groupfunctionvalue, uint8_t addressacknowledged, uint32_t requestedpgn);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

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

    bool operator==(const AcknowledgementMessage& other) const;

    bool operator!=(const AcknowledgementMessage& other) const { return !(*this == other); }

};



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
struct ConnectionModeRequestToSend : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNConnectionModeRequestToSend;

    /// Fields:
    HamJet::Types::ISO11783Types::GroupFunction ControlByte = HamJet::Types::ISO11783Types::GroupFunction::ConnectionModeRequestToSend;
    uint16_t TotalMessageSize = HamJet::Types::Default<uint16_t>();
    uint8_t TotalNumberOfPackets = HamJet::Types::Default<uint8_t>();
    uint8_t RESERVED = 0xFF;
    uint32_t PacketedPGN = HamJet::Types::Default<uint32_t>();

    static constexpr uint32_t MaxPacketedPGN = 16777215;
    static constexpr uint32_t MinPacketedPGN = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ConnectionModeRequestToSend() = default;

    /// Create a new parameter group filled with the given values
    ConnectionModeRequestToSend(uint16_t totalmessagesize, uint8_t totalnumberofpackets, uint32_t packetedpgn);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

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

    bool operator==(const ConnectionModeRequestToSend& other) const;

    bool operator!=(const ConnectionModeRequestToSend& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  @see ConnectionModeRequestToSend: 0xec00
//////////////////////////////////////////////////////////////////////////////
struct ConnectionModeClearToSend : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNConnectionModeClearToSend;

    /// Fields:
    HamJet::Types::ISO11783Types::GroupFunction ControlByte = HamJet::Types::ISO11783Types::GroupFunction::ConnectionModeClearToSend;
    uint8_t NumberOfPackets = HamJet::Types::Default<uint8_t>();
    uint8_t NextPacket = HamJet::Types::Default<uint8_t>();
    uint8_t RESERVED[2] = { 0xFF, 0xFF };
    uint32_t PacketedPGN = HamJet::Types::Default<uint32_t>();

    static const uint32_t RESERVEDCapacity = 2;
    static constexpr uint32_t MaxPacketedPGN = 16777215;
    static constexpr uint32_t MinPacketedPGN = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ConnectionModeClearToSend() = default;

    /// Create a new parameter group filled with the given values
    ConnectionModeClearToSend(uint8_t numberofpackets, uint8_t nextpacket, uint32_t packetedpgn);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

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

    bool operator==(const ConnectionModeClearToSend& other) const;

    bool operator!=(const ConnectionModeClearToSend& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  @see ConnectionModeRequestToSend: 0xec00
//////////////////////////////////////////////////////////////////////////////
struct EndOfMessageAcknowledgement : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEndOfMessageAcknowledgement;

    /// Fields:
    HamJet::Types::ISO11783Types::GroupFunction ControlByte = HamJet::Types::ISO11783Types::GroupFunction::EndOfMessageAcknowledgement;
    uint16_t TotalMessageSize = HamJet::Types::Default<uint16_t>();
    uint8_t TotalNumberOfPackets = HamJet::Types::Default<uint8_t>();
    uint8_t RESERVED = 0xFF;
    uint32_t PacketedPGN = HamJet::Types::Default<uint32_t>();

    static constexpr uint32_t MaxPacketedPGN = 16777215;
    static constexpr uint32_t MinPacketedPGN = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EndOfMessageAcknowledgement() = default;

    /// Create a new parameter group filled with the given values
    EndOfMessageAcknowledgement(uint16_t totalmessagesize, uint8_t totalnumberofpackets, uint32_t packetedpgn);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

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

    bool operator==(const EndOfMessageAcknowledgement& other) const;

    bool operator!=(const EndOfMessageAcknowledgement& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  @see ConnectionModeRequestToSend: 0xec00
//////////////////////////////////////////////////////////////////////////////
struct ConnectionAbort : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNConnectionAbort;

    /// Fields:
    HamJet::Types::ISO11783Types::GroupFunction ControlByte = HamJet::Types::ISO11783Types::GroupFunction::ConnectionAbort;
    uint8_t RESERVED[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
    uint32_t PacketedPGN = HamJet::Types::Default<uint32_t>();

    static const uint32_t RESERVEDCapacity = 4;
    static constexpr uint32_t MaxPacketedPGN = 16777215;
    static constexpr uint32_t MinPacketedPGN = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ConnectionAbort() = default;

    /// Create a new parameter group filled with the given values
    ConnectionAbort(uint32_t packetedpgn);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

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

    bool operator==(const ConnectionAbort& other) const;

    bool operator!=(const ConnectionAbort& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  An individual packet of a multi-packet message transfer.: 0xeb00
//////////////////////////////////////////////////////////////////////////////
struct TransportProtocolDataTransfer : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNTransportProtocolDataTransfer;

    /// Fields:
    uint8_t SequenceNumber = HamJet::Types::Default<uint8_t>();
    uint8_t PacketisedData[7] = { HamJet::Types::Default<uint8_t>(),
        HamJet::Types::Default<uint8_t>(),
        HamJet::Types::Default<uint8_t>(),
        HamJet::Types::Default<uint8_t>(),
        HamJet::Types::Default<uint8_t>(),
        HamJet::Types::Default<uint8_t>(),
        HamJet::Types::Default<uint8_t>() };

    static const uint32_t PacketisedDataCapacity = 7;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    TransportProtocolDataTransfer() = default;

    /// Create a new parameter group filled with the given values
    TransportProtocolDataTransfer(uint8_t sequencenumber, const uint8_t* packetiseddata, uint32_t numPacketisedData);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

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

    bool operator==(const TransportProtocolDataTransfer& other) const;

    bool operator!=(const TransportProtocolDataTransfer& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  Provides Coordinated Universal Time (UTC) and local-offset information for clock synchronisation.
//  Default transmission mode is “on-request”.: 0xfee6
//////////////////////////////////////////////////////////////////////////////
struct TimeDate : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNTimeDate;

    /// Fields:
    HamJet::Types::ISO11783Types::Seconds Seconds = HamJet::Types::Default<HamJet::Types::ISO11783Types::Seconds>();
    HamJet::Types::ISO11783Types::Minutes Minutes = HamJet::Types::Default<HamJet::Types::ISO11783Types::Minutes>();
    HamJet::Types::ISO11783Types::Hours Hours = HamJet::Types::Default<HamJet::Types::ISO11783Types::Hours>();
    HamJet::Types::ISO11783Types::Month Month = HamJet::Types::Default<HamJet::Types::ISO11783Types::Month>();
    HamJet::Types::ISO11783Types::DayOfMonth Day = HamJet::Types::Default<HamJet::Types::ISO11783Types::DayOfMonth>();
    HamJet::Types::ISO11783Types::Year Year = HamJet::Types::Default<HamJet::Types::ISO11783Types::Year>();
    HamJet::Types::ISO11783Types::LocalMinuteOffset LocalMinuteOffset = HamJet::Types::Default<HamJet::Types::ISO11783Types::LocalMinuteOffset>();
    HamJet::Types::ISO11783Types::LocalHourOffset LocalHourOffset = HamJet::Types::Default<HamJet::Types::ISO11783Types::LocalHourOffset>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    TimeDate() = default;

    /// Create a new parameter group filled with the given values
    TimeDate(HamJet::Types::ISO11783Types::Seconds seconds, HamJet::Types::ISO11783Types::Minutes minutes, HamJet::Types::ISO11783Types::Hours hours, HamJet::Types::ISO11783Types::Month month, HamJet::Types::ISO11783Types::DayOfMonth day, HamJet::Types::ISO11783Types::Year year, HamJet::Types::ISO11783Types::LocalMinuteOffset localminuteoffset, HamJet::Types::ISO11783Types::LocalHourOffset localhouroffset);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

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

    bool operator==(const TimeDate& other) const;

    bool operator!=(const TimeDate& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  Identification of the component split into make, model, serial number, and unit number components separated by '`*`'.
//  For blueARROW, the format is: `HAMJT*blue ARROW module-type*serial-number**`. An example is `HAMJT*blue ARROW JIM*B204050030600245-3**`.
//  For AVX, the format is: `HAMJT*AVX unit-type*serial-number**`. An example is `HAMJT*AVX JCU*021123000345**`.: 0xfeeb
//////////////////////////////////////////////////////////////////////////////
struct ComponentIdentification : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNComponentIdentification;

    /// Fields:
    HamJet::RTE::Collections::Blob Identification;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ComponentIdentification() = default;

    /// Create a new parameter group filled with the given values
    ComponentIdentification(HamJet::RTE::Collections::Blob* identification);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    // ComponentIdentification is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 0;
        size += Identification.Count();
        return size;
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

    bool operator==(const ComponentIdentification& other) const;

    bool operator!=(const ComponentIdentification& other) const { return !(*this == other); }

};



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
struct SoftwareIdentification : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNSoftwareIdentification;

    /// Fields:
    uint8_t NumberOfFields = HamJet::Types::Default<uint8_t>();
    HamJet::RTE::Collections::Blob Identification;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    SoftwareIdentification() = default;

    /// Create a new parameter group filled with the given values
    SoftwareIdentification(uint8_t numberoffields, HamJet::RTE::Collections::Blob* identification);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    // SoftwareIdentification is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 1;
        size += Identification.Count();
        return size;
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

    bool operator==(const SoftwareIdentification& other) const;

    bool operator!=(const SoftwareIdentification& other) const { return !(*this == other); }

};



bool IsFastPacketPGN( PGNumber PGN );


}

namespace HamJet::Protocols
{
    inline bool IsValid( const ISO11783Protocol::AddressClaimed& value )
    {
        if ( !HamJet::Types::IsValid( value.ManufacturerCode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.IdentityNumber ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ECUInstance ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FunctionInstance ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Function ) )
        {
            return false;
        }
        // Reserved is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.DeviceClass ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DeviceClassInstance ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.IndustryGroup ) )
        {
            return false;
        }
        // ArbitraryAddressCapable is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const ISO11783Protocol::Request& value )
    {
        // RequestedPGN is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const ISO11783Protocol::AcknowledgementMessage& value )
    {
        if ( !HamJet::Types::IsValid( value.ControlByte ) )
        {
            return false;
        }
        // GroupFunctionValue is a built-in type and therefore always valid
        // AddressAcknowledged is a built-in type and therefore always valid
        // RequestedPGN is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const ISO11783Protocol::ConnectionModeRequestToSend& value )
    {
        if ( !HamJet::Types::IsValid( value.ControlByte ) )
        {
            return false;
        }
        // TotalMessageSize is a built-in type and therefore always valid
        // TotalNumberOfPackets is a built-in type and therefore always valid
        // RESERVED is a built-in type and therefore always valid
        // PacketedPGN is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const ISO11783Protocol::ConnectionModeClearToSend& value )
    {
        if ( !HamJet::Types::IsValid( value.ControlByte ) )
        {
            return false;
        }
        // NumberOfPackets is a built-in type and therefore always valid
        // NextPacket is a built-in type and therefore always valid
        // RESERVED is a built-in type and therefore always valid
        // PacketedPGN is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const ISO11783Protocol::EndOfMessageAcknowledgement& value )
    {
        if ( !HamJet::Types::IsValid( value.ControlByte ) )
        {
            return false;
        }
        // TotalMessageSize is a built-in type and therefore always valid
        // TotalNumberOfPackets is a built-in type and therefore always valid
        // RESERVED is a built-in type and therefore always valid
        // PacketedPGN is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const ISO11783Protocol::ConnectionAbort& value )
    {
        if ( !HamJet::Types::IsValid( value.ControlByte ) )
        {
            return false;
        }
        // RESERVED is a built-in type and therefore always valid
        // PacketedPGN is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const ISO11783Protocol::TransportProtocolDataTransfer& value )
    {
        // SequenceNumber is a built-in type and therefore always valid
        // PacketisedData is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const ISO11783Protocol::TimeDate& value )
    {
        if ( !HamJet::Types::IsValid( value.Seconds ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Minutes ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Hours ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Month ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Day ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Year ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LocalMinuteOffset ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LocalHourOffset ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const ISO11783Protocol::ComponentIdentification& value )
    {
        // Identification is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const ISO11783Protocol::SoftwareIdentification& value )
    {
        // NumberOfFields is a built-in type and therefore always valid
        // Identification is a built-in type and therefore always valid
        return true;
    }

}

