/// Parameter Group struct declaration for NMEA2000 Protocol.
/// Protocol Version = 2.101
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.h.tmpl -o ./Interface/NMEA2000Protocol/Protocol.h -d ../../Platform/NMEA2000Types/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///



#pragma once

// Includes

#include "HamRTime/Collections/Blob.h"
#include "HJDataUtilities/IPackable.h"
#include "HJDataUtilities/BaseTypes.h"

#include "NMEA2000Protocol/PGN.h"
#include "BaseProtocol/IParameterGroup.h"
#include "BaseProtocol/BaseParameterPairs.h"

#include "NMEA2000Types/Types.h"

#include "NMEA2000Protocol/ProtocolDefinitions.h"

// Defines

// Types
namespace HamJet::Protocols::NMEA2000Protocol
{
static constexpr const char* Version = "2.101";


//////////////////////////////////////////////////////////////////////////////
//  The Request / Command / Acknowledge Group type of function is defined by first field.  The message will be a Request, Command, or Acknowledge Group Function.  These are defined as follows:
//  Request Group Function ( 0 ): This message requests the transmission of a specific set of data in a Parameter Group by setting variable parameters within the Parameter Group specified by the field number.
//  Field number and parameter value may appear in any order in this message.  When multiple fields and parameters are specified the request is treated as an "AND" function.
//  This PGN may be used to set the transmission interval and the delay before the first transmission.
//  It is recommended that only a System Tool alters the values of transmission time and that they be maintained after power cycling.
//  All parameter value fields of this request must be padded if necessary to ensure byte boundaries are adhered to.
//  Command Group Function ( 1 ): This Command message is directed to a specific address, the Global Address (255) shall not be used.
//  This command sets the value of one, some or all parameters in a Parameter Group.
//  The number of parameters to set is in field 5, then follows the field number and the new value repeated for each of them.
//  A Parameter Group may contain one group of parameters out of multiple instances where the instance number of the group is given in one field.
//  A command to set any parameter of such a group must contain the field number and value of the group instance number.
//  Example is setting the name of a Tracked Target in PGN 128520, where the Target ID must be specified with the new Name.
//  The field number and value of the group instance is included in the number of parameters to set (field 5) and is listed together with them.
//  Field number and parameter value may appear in any order in this message, also all parameter value fields will be padded if necessary to ensure byte boundaries are adhered to.
//  Acknowledge Group Function ( 2 ):  The Acknowledgement Reply is transmitted in response to a Request or Command Group Function message.
//  In response to the Request Command, the Acknowledge is only required for a request that cannot be complied with.  All fields applicable to the requested message are transmitted,
//  fields where the error does not exist are set to 0x0 (No Error/Acknowledge).
//  Read Fields Group Function ( 3 ):  This Read Fields Group Function provides a means to read specific fields in a PGN.
//  The receiver of this message is expected to transmit to the sender a Read Fields Reply Group Function.
//  Read Fields Reply Group Function ( 4 ):  This Read Fields Reply Group Function is a reply to the Read Fields Group Function.
//  Write Fields Group Function ( 5 ): This Write Fields Group Function provides a means to write specific fields in a PGN.
//  The receiver of this message is expected to transmit to the sender a Write Fields Reply Group Function.
//  Write Fields Reply Group Function ( 6 ):  This Write Fields Reply Group Function is a reply to the Write Fields Group Function.: 0x1ed00
//////////////////////////////////////////////////////////////////////////////
struct RequestGroupFunction : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNRequestGroupFunction;

    /// Fields:
    HamJet::Types::NMEA2000Types::GroupFunction ComplexRequestGroupFunctionCode = HamJet::Types::NMEA2000Types::GroupFunction::RequestMessage;
    uint32_t RequestedPGN = HamJet::Types::Default<uint32_t>();
    uint32_t TransmissionInterval = HamJet::Types::Default<uint32_t>();
    uint16_t TransmissionIntervalOffset = HamJet::Types::Default<uint16_t>();
    uint8_t NumberOfPairsOfRequestParameters = HamJet::Types::Default<uint8_t>();
    HamJet::RTE::Collections::Blob Parameters;

    static constexpr uint32_t MaxRequestedPGN = 16777215;
    static constexpr uint32_t MinRequestedPGN = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    RequestGroupFunction() = default;

    /// Create a new parameter group filled with the given values
    RequestGroupFunction(uint32_t requestedpgn, uint32_t transmissioninterval, uint16_t transmissionintervaloffset, uint8_t numberofpairsofrequestparameters, HamJet::RTE::Collections::Blob* parameters);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    // RequestGroupFunction is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 11;
        size += Parameters.Count();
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

    bool operator==(const RequestGroupFunction& other) const;

    bool operator!=(const RequestGroupFunction& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  See Request Group Function for description.: 0x1ed00
//////////////////////////////////////////////////////////////////////////////
struct AcknowledgeGroupFunction : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAcknowledgeGroupFunction;

    /// Fields:
    HamJet::Types::NMEA2000Types::GroupFunction AcknowledgmentGroupFunctionCode = HamJet::Types::NMEA2000Types::GroupFunction::AcknowledgeMessage;
    uint32_t CommandedPGN = HamJet::Types::Default<uint32_t>();
    HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement PGNErrorCode = HamJet::Types::Default<HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement>();
    HamJet::Types::NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement TransmissionInterval_PriorityErrorCode = HamJet::Types::Default<HamJet::Types::NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement>();
    uint8_t NumberOfRequestedOrCommandedParameters = HamJet::Types::Default<uint8_t>();
    HamJet::RTE::Collections::Blob Parameters;

    static constexpr uint32_t MaxCommandedPGN = 16777215;
    static constexpr uint32_t MinCommandedPGN = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AcknowledgeGroupFunction() = default;

    /// Create a new parameter group filled with the given values
    AcknowledgeGroupFunction(uint32_t commandedpgn, HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement pgnerrorcode, HamJet::Types::NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement transmissioninterval_priorityerrorcode, uint8_t numberofrequestedorcommandedparameters, HamJet::RTE::Collections::Blob* parameters);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    // AcknowledgeGroupFunction is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 6;
        size += Parameters.Count();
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

    bool operator==(const AcknowledgeGroupFunction& other) const;

    bool operator!=(const AcknowledgeGroupFunction& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  See Request Group Function for description.: 0x1ed00
//////////////////////////////////////////////////////////////////////////////
struct CommandGroupFunction : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCommandGroupFunction;

    /// Fields:
    HamJet::Types::NMEA2000Types::GroupFunction CommandGroupFunctionCode = HamJet::Types::NMEA2000Types::GroupFunction::CommandMessage;
    uint32_t CommandedPGN = HamJet::Types::Default<uint32_t>();
    HamJet::Types::NMEA2000Types::PrioritySet PrioritySetting = HamJet::Types::Default<HamJet::Types::NMEA2000Types::PrioritySet>();
    uint8_t NumberOfPairsOfCommandedParameters = HamJet::Types::Default<uint8_t>();
    HamJet::RTE::Collections::Blob Parameters;

    static constexpr uint32_t MaxCommandedPGN = 16777215;
    static constexpr uint32_t MinCommandedPGN = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CommandGroupFunction() = default;

    /// Create a new parameter group filled with the given values
    CommandGroupFunction(uint32_t commandedpgn, HamJet::Types::NMEA2000Types::PrioritySet prioritysetting, uint8_t numberofpairsofcommandedparameters, HamJet::RTE::Collections::Blob* parameters);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    // CommandGroupFunction is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 6;
        size += Parameters.Count();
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

    bool operator==(const CommandGroupFunction& other) const;

    bool operator!=(const CommandGroupFunction& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  The list of PGNs transmitted or received by this module.
//  On J1939 networks, requesting this PGN will cause a receive list PGN and a separate
//  transmit list PGN to be transmitted. See the function code field for the type.: 0x1ee00
//////////////////////////////////////////////////////////////////////////////
struct PGNList : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNPGNList;

    /// Fields:
    HamJet::Types::NMEA2000Types::TransmittedPGNGroupFunctionCode GroupFunction = HamJet::Types::Default<HamJet::Types::NMEA2000Types::TransmittedPGNGroupFunctionCode>();
    HamJet::RTE::Collections::Blob ParameterGroupNumbers;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    PGNList() = default;

    /// Create a new parameter group filled with the given values
    PGNList(HamJet::Types::NMEA2000Types::TransmittedPGNGroupFunctionCode groupfunction, HamJet::RTE::Collections::Blob* parametergroupnumbers);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    // PGNList is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 1;
        size += ParameterGroupNumbers.Count();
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

    bool operator==(const PGNList& other) const;

    bool operator!=(const PGNList& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  This PGN provides a regular transmission of UTC time and
//  date, as well as a synchronising mechanism for measurement data.: 0x1f010
//////////////////////////////////////////////////////////////////////////////
struct SystemTime : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNSystemTime;

    /// Fields:
    HamJet::Types::NMEA2000Types::SequenceID SID = HamJet::Types::Default<HamJet::Types::NMEA2000Types::SequenceID>();
    HamJet::Types::NMEA2000Types::TimeSource Source = HamJet::Types::Default<HamJet::Types::NMEA2000Types::TimeSource>();
    HamJet::Types::NMEA2000Types::GenericDate Date = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericDate>();
    HamJet::Types::NMEA2000Types::GenericTimeOfDay Time = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericTimeOfDay>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    SystemTime() = default;

    /// Create a new parameter group filled with the given values
    SystemTime(HamJet::Types::NMEA2000Types::SequenceID sid, HamJet::Types::NMEA2000Types::TimeSource source, HamJet::Types::NMEA2000Types::GenericDate date, HamJet::Types::NMEA2000Types::GenericTimeOfDay time);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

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

    bool operator==(const SystemTime& other) const;

    bool operator!=(const SystemTime& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  This PGN shall be transmitted by all NMEA devices.
//  Reception of this PGN confirms that a device is still present on the network.
//  Reception of this PGN may also be used to maintain an address to NAME association table within the receiving device.
//  The transmission interval may be used by the receiving unit to determine the time-out value for the connection supervision.
//  The value contained in Field 1 of this PGN reflects the PGN's current Transmission Interval. Changes to this PGN's Transmission
//  Interval shall be reflected in Field 1: 0x1f011
//////////////////////////////////////////////////////////////////////////////
struct Heartbeat : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHeartbeat;

    /// Fields:
    HamJet::Types::NMEA2000Types::DataInterval UpdateRate = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DataInterval>();
    HamJet::Types::NMEA2000Types::GenericCounterShort HeartbeatSequenceCounter = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericCounterShort>();
    HamJet::Types::NMEA2000Types::CANState Class1CANControllerState = HamJet::Types::Default<HamJet::Types::NMEA2000Types::CANState>();
    HamJet::Types::NMEA2000Types::CANState Class2SecondCANControllerState = HamJet::Types::Default<HamJet::Types::NMEA2000Types::CANState>();
    HamJet::Types::NMEA2000Types::DeviceStatus EquipmentStatus = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DeviceStatus>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    Heartbeat() = default;

    /// Create a new parameter group filled with the given values
    Heartbeat(HamJet::Types::NMEA2000Types::DataInterval updaterate, HamJet::Types::NMEA2000Types::GenericCounterShort heartbeatsequencecounter, HamJet::Types::NMEA2000Types::CANState class1cancontrollerstate, HamJet::Types::NMEA2000Types::CANState class2secondcancontrollerstate, HamJet::Types::NMEA2000Types::DeviceStatus equipmentstatus);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)7; }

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

    bool operator==(const Heartbeat& other) const;

    bool operator!=(const Heartbeat& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  Provides product information onto the network that could be important for determining quality of data coming from this product. Each
//  field must be provided if the data is typically available from such a product. At minimum the NMEA Network Database Version,
//  NMEA Manufacturer's Product Code, and NMEA Certification Level must be provided.
//  All ISO Request (PGN 059904) requests for the Product Information parameter group shall be destination address specific (as
//  opposed to global). Once a node issues an ISO Request for Product Information, the node shall not issue a subsequent ISO
//  Request for Product Information until the full response has been received for the first request or the response has timed out in
//  accordance with ISO 11783-3, "Controller response time and time out defaults".
//  All NMEA Request group function (PGN 126208) requests for the Product Information parameter group without specifying request
//  parameters shall be destination address specific (as opposed to global). Once a node issues an NMEA Request for Product
//  Information, the node shall not issue a subsequent NMEA Request for Product Information until the full response has been received
//  for the first request or the response has timed out in accordance with ISO 11783-3, "Controller response time and time out defaults".
//  Note 1: NMEA encourages manufacturers to provide the capability to support multiple NMEA Network Message database versions
//  within their product. This provides a means for manufacturers products to retain backwards compatibility with previous versions of
//  the database and existing legacy products.
//  This parameter group contains static information and therefore should not be requested periodically, but may be requested as
//  needed.: 0x1f014
//////////////////////////////////////////////////////////////////////////////
struct ProductInformation : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNProductInformation;

    /// Fields:
    HamJet::Types::NMEA2000Types::GenericNumericIDMedium NMEANetworkMessageDatabaseVersion = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericNumericIDMedium>();
    HamJet::Types::NMEA2000Types::GenericNumericIDMedium NMEAManufacturersProductCode = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericNumericIDMedium>();
    HamJet::RTE::Collections::Blob ManufacturersModelID;
    HamJet::RTE::Collections::Blob ManufacturersSoftwareVersionCode;
    HamJet::RTE::Collections::Blob ManufacturersModelVersion;
    HamJet::RTE::Collections::Blob ManufacturersModelSerialCode;
    HamJet::Types::NMEA2000Types::NMEACertificationLevel NMEA2000CertificationLevel = HamJet::Types::Default<HamJet::Types::NMEA2000Types::NMEACertificationLevel>();
    HamJet::Types::NMEA2000Types::LoadEquivalencyNumber LoadEquivalency = HamJet::Types::Default<HamJet::Types::NMEA2000Types::LoadEquivalencyNumber>();

    static constexpr uint32_t ManufacturersModelIDCapacity = 32;
    static constexpr uint32_t ManufacturersSoftwareVersionCodeCapacity = 32;
    static constexpr uint32_t ManufacturersModelVersionCapacity = 32;
    static constexpr uint32_t ManufacturersModelSerialCodeCapacity = 32;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ProductInformation() = default;

    /// Create a new parameter group filled with the given values
    ProductInformation(HamJet::Types::NMEA2000Types::GenericNumericIDMedium nmeanetworkmessagedatabaseversion, HamJet::Types::NMEA2000Types::GenericNumericIDMedium nmeamanufacturersproductcode, HamJet::RTE::Collections::Blob* manufacturersmodelid, HamJet::RTE::Collections::Blob* manufacturerssoftwareversioncode, HamJet::RTE::Collections::Blob* manufacturersmodelversion, HamJet::RTE::Collections::Blob* manufacturersmodelserialcode, HamJet::Types::NMEA2000Types::NMEACertificationLevel nmea2000certificationlevel, HamJet::Types::NMEA2000Types::LoadEquivalencyNumber loadequivalency);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    // ProductInformation is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 134;
        size += ManufacturersModelID.Count();
        size += ManufacturersSoftwareVersionCode.Count();
        size += ManufacturersModelVersion.Count();
        size += ManufacturersModelSerialCode.Count();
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

    bool operator==(const ProductInformation& other) const;

    bool operator!=(const ProductInformation& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  Destination Addressable Single Frame Proprietary.
//  PENDING: Priority should be the priority of the PGN we are sending. Using
//  6 for now as we will probably only send messages with a priority of 6 anyway.: 0xef00
//////////////////////////////////////////////////////////////////////////////
struct DestinationAddressableSingleFrame : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNDestinationAddressableSingleFrame;

    /// Fields:
    uint8_t PGNLSByte = HamJet::Types::Default<uint8_t>();
    HamJet::RTE::Collections::Blob Data;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    DestinationAddressableSingleFrame() = default;

    /// Create a new parameter group filled with the given values
    DestinationAddressableSingleFrame(uint8_t pgnlsbyte, HamJet::RTE::Collections::Blob* data);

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

    // DestinationAddressableSingleFrame is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 1;
        size += Data.Count();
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

    bool operator==(const DestinationAddressableSingleFrame& other) const;

    bool operator!=(const DestinationAddressableSingleFrame& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  Destination Addressable Fast-Packet Proprietary.
//  PENDING: Priority should be the priority of the PGN we are sending. Using
//  6 for now as we will probably only send messages with a priority of 6 anyway.: 0x1ef00
//////////////////////////////////////////////////////////////////////////////
struct DestinationAddressableFastPacket : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNDestinationAddressableFastPacket;

    /// Fields:
    uint8_t PGNLSByte = HamJet::Types::Default<uint8_t>();
    HamJet::RTE::Collections::Blob Data;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    DestinationAddressableFastPacket() = default;

    /// Create a new parameter group filled with the given values
    DestinationAddressableFastPacket(uint8_t pgnlsbyte, HamJet::RTE::Collections::Blob* data);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    // DestinationAddressableFastPacket is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 1;
        size += Data.Count();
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

    bool operator==(const DestinationAddressableFastPacket& other) const;

    bool operator!=(const DestinationAddressableFastPacket& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  Heading sensor value with a flag for True or Magnetic.  If the sensor value is Magnetic, the deviation field can be used to produce a
//  Magnetic heading, and the variation field can be used to correct the Magnetic heading to produce a True heading.
//  To obtain Magnetic Heading from the Heading Sensor Reading: Add Deviation to Heading Sensor Reading.
//  To obtain True Heading: Add Variation to Magnetic Heading.
//  The Heading Sensor Reading may or may not be corrected for Deviation and the Deviation field set to 'DataNotAvailable'. (A
//  flux-gate compass may be compensated for Deviation without being able to produce the Deviation corresponding to every Heading)
//  If the Heading sensor does not provide Variation by itself, it shall set the value to 'Data Not Available'.
//  A source which provides Magnetic Variation only, should use PGN 127258 Magnetic Variation.
//  Variation provided in this PGN is the one currently in use by this device. If this device is also a source of variation, it should also
//  transmit Magnetic Variation PGN 127258.
//  A steering compass must send rapidly, a second backup compass may send at a slower rate, a Variation only source may send this
//  at a slow rate.
//  A deviation table may be programmed into the compass using the  Command Group Function (PGN 126208) message and sending
//  Heading Sensor Reading and Deviation for each entry of the table.: 0x1f112
//////////////////////////////////////////////////////////////////////////////
struct VesselHeading : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVesselHeading;

    /// Fields:
    HamJet::Types::NMEA2000Types::SequenceID SequenceID = HamJet::Types::Default<HamJet::Types::NMEA2000Types::SequenceID>();
    HamJet::Types::NMEA2000Types::HeadingSensorReading HeadingSensorReading = HamJet::Types::Default<HamJet::Types::NMEA2000Types::HeadingSensorReading>();
    HamJet::Types::NMEA2000Types::MagneticHeadingCorrection Deviation = HamJet::Types::Default<HamJet::Types::NMEA2000Types::MagneticHeadingCorrection>();
    HamJet::Types::NMEA2000Types::MagneticHeadingCorrection Variation = HamJet::Types::Default<HamJet::Types::NMEA2000Types::MagneticHeadingCorrection>();
    HamJet::Types::NMEA2000Types::DirectionReference HeadingSensorReference = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DirectionReference>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VesselHeading() = default;

    /// Create a new parameter group filled with the given values
    VesselHeading(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::HeadingSensorReading headingsensorreading, HamJet::Types::NMEA2000Types::MagneticHeadingCorrection deviation, HamJet::Types::NMEA2000Types::MagneticHeadingCorrection variation, HamJet::Types::NMEA2000Types::DirectionReference headingsensorreference);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)2; }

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

    bool operator==(const VesselHeading& other) const;

    bool operator!=(const VesselHeading& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  Rate of Turn is the rate of change of the Heading.
//  Heading is defined as the direction of the vertical projection of the fore-and-aft line of the ship onto the horizontal plane: 0x1f113
//////////////////////////////////////////////////////////////////////////////
struct RateOfTurn : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNRateOfTurn;

    /// Fields:
    HamJet::Types::NMEA2000Types::SequenceID SequenceID = HamJet::Types::Default<HamJet::Types::NMEA2000Types::SequenceID>();
    HamJet::Types::NMEA2000Types::RateofTurn RoT = HamJet::Types::Default<HamJet::Types::NMEA2000Types::RateofTurn>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    RateOfTurn() = default;

    /// Create a new parameter group filled with the given values
    RateOfTurn(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::RateofTurn rot);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)2; }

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

    bool operator==(const RateOfTurn& other) const;

    bool operator!=(const RateOfTurn& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  Provides data with a high update rate for a specific engine
//  in a single frame message. The first field provides information as to
//  which engine. This PGN if used with PGN 127489 will provide most Engine
//  data.: 0x1f200
//////////////////////////////////////////////////////////////////////////////
struct EngineParametersRapidUpdate : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEngineParametersRapidUpdate;

    /// Fields:
    uint8_t EngineInstance = HamJet::Types::Default<uint8_t>();
    HamJet::Types::NMEA2000Types::RateOfRotation EngineSpeed = HamJet::Types::Default<HamJet::Types::NMEA2000Types::RateOfRotation>();
    HamJet::Types::NMEA2000Types::GenericPressure EngineBoostPressure = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericPressure>();
    HamJet::Types::NMEA2000Types::GenericPercentOfRange EngineTiltTrim = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericPercentOfRange>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EngineParametersRapidUpdate() = default;

    /// Create a new parameter group filled with the given values
    EngineParametersRapidUpdate(uint8_t engineinstance, HamJet::Types::NMEA2000Types::RateOfRotation enginespeed, HamJet::Types::NMEA2000Types::GenericPressure engineboostpressure, HamJet::Types::NMEA2000Types::GenericPercentOfRange enginetilttrim);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)2; }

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

    bool operator==(const EngineParametersRapidUpdate& other) const;

    bool operator!=(const EngineParametersRapidUpdate& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  Used to provide real-time operational data and status relevant to a specific
//  engine, indicated by the engine instance field. This message would normally be
//  broadcast periodically to provide information for instrumentation or control
//  functions.
//  The Engine Discrete Status 1 and Engine Discrete Status 2 fields (11 and 12)
//  are required and may not be transmitted as unavailable. Reserved bits
//  in these two fields shall be set to 0.
//  For example, if a sensor is not provided to detect water in the fuel, a 0 shall
//  be placed in the corresponding bit position; If a sensor is provided to detect
//  water in the fuel and water in the fuel is not indicated a 0 shall be placed in
//  the bit position; The only time that a 1 is placed in the bit position is when
//  both a sensor is provided to detect water in the fuel, and water in the fuel is
//  indicated.: 0x1f201
//////////////////////////////////////////////////////////////////////////////
struct EngineParametersDynamic : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEngineParametersDynamic;

    /// Fields:
    uint8_t EngineInstance = HamJet::Types::Default<uint8_t>();
    HamJet::Types::NMEA2000Types::GenericPressure EngineOilPressure = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericPressure>();
    HamJet::Types::NMEA2000Types::TemperatureHigh EngineOilTemperature = HamJet::Types::Default<HamJet::Types::NMEA2000Types::TemperatureHigh>();
    HamJet::Types::NMEA2000Types::GenericTemperature EngineTemperature = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericTemperature>();
    HamJet::Types::NMEA2000Types::VoltageDC AlternatorPotential = HamJet::Types::Default<HamJet::Types::NMEA2000Types::VoltageDC>();
    HamJet::Types::NMEA2000Types::FlowRateLow FuelRate = HamJet::Types::Default<HamJet::Types::NMEA2000Types::FlowRateLow>();
    HamJet::Types::NMEA2000Types::RunTimeEngine TotalEngineHours = HamJet::Types::Default<HamJet::Types::NMEA2000Types::RunTimeEngine>();
    HamJet::Types::NMEA2000Types::GenericPressure EngineCoolantPressure = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericPressure>();
    HamJet::Types::NMEA2000Types::GenericPressureHigh FuelPressure = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericPressureHigh>();
    HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus1FlagID EngineDiscreteStatus1 = HamJet::Types::Default<HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus1FlagID>();
    HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus2FlagID EngineDiscreteStatus2 = HamJet::Types::Default<HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus2FlagID>();
    HamJet::Types::NMEA2000Types::GenericPercentOfRange PercentEngineLoad = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericPercentOfRange>();
    HamJet::Types::NMEA2000Types::GenericPercentOfRange PercentEngineTorque = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericPercentOfRange>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EngineParametersDynamic() = default;

    /// Create a new parameter group filled with the given values
    EngineParametersDynamic(uint8_t engineinstance, HamJet::Types::NMEA2000Types::GenericPressure engineoilpressure, HamJet::Types::NMEA2000Types::TemperatureHigh engineoiltemperature, HamJet::Types::NMEA2000Types::GenericTemperature enginetemperature, HamJet::Types::NMEA2000Types::VoltageDC alternatorpotential, HamJet::Types::NMEA2000Types::FlowRateLow fuelrate, HamJet::Types::NMEA2000Types::RunTimeEngine totalenginehours, HamJet::Types::NMEA2000Types::GenericPressure enginecoolantpressure, HamJet::Types::NMEA2000Types::GenericPressureHigh fuelpressure, HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus1FlagID enginediscretestatus1, HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus2FlagID enginediscretestatus2, HamJet::Types::NMEA2000Types::GenericPercentOfRange percentengineload, HamJet::Types::NMEA2000Types::GenericPercentOfRange percentenginetorque);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)2; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 26;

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

    bool operator==(const EngineParametersDynamic& other) const;

    bool operator!=(const EngineParametersDynamic& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  This PGN provides latitude and longitude referenced to WGS84.
//  Being defined as a single frame message, as opposed to other PGNs that include
//  latitude and longitude and are defined as fast or multi-packet, this PGN lends
//  itself to being transmitted more frequently without using up excessive bandwidth
//  on the bus for the benefit of receiving equipment that may require rapid position
//  updates.: 0x1f801
//////////////////////////////////////////////////////////////////////////////
struct PositionRapidUpdate : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNPositionRapidUpdate;

    /// Fields:
    HamJet::Types::NMEA2000Types::LatitudeWGS84 Latitude = HamJet::Types::Default<HamJet::Types::NMEA2000Types::LatitudeWGS84>();
    HamJet::Types::NMEA2000Types::LongitudeWGS84 Longitude = HamJet::Types::Default<HamJet::Types::NMEA2000Types::LongitudeWGS84>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    PositionRapidUpdate() = default;

    /// Create a new parameter group filled with the given values
    PositionRapidUpdate(HamJet::Types::NMEA2000Types::LatitudeWGS84 latitude, HamJet::Types::NMEA2000Types::LongitudeWGS84 longitude);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)2; }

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

    bool operator==(const PositionRapidUpdate& other) const;

    bool operator!=(const PositionRapidUpdate& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  This PGN is a single frame PGN that provides Course Over Ground (COG) and Speed Over Ground (SOG).
//  Being a single frame message, as opposed to other PGNs that include COG and SOG and are defined as multi-packet,
//  this PGN lends itself to being transmitted more frequently, without using up excessive bandwidth on the bus.
//  This may be of benefit to receiving equipment requiring rapid COG and SOG updates.: 0x1f802
//////////////////////////////////////////////////////////////////////////////
struct COGandSOGRapidUpdate : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCOGandSOGRapidUpdate;

    /// Fields:
    HamJet::Types::NMEA2000Types::SequenceID SequenceID = HamJet::Types::Default<HamJet::Types::NMEA2000Types::SequenceID>();
    HamJet::Types::NMEA2000Types::DirectionReference COGReference = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DirectionReference>();
    HamJet::Types::NMEA2000Types::CourseOverGround CourseOverGround = HamJet::Types::Default<HamJet::Types::NMEA2000Types::CourseOverGround>();
    HamJet::Types::NMEA2000Types::GenericSpeed SpeedOverGround = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericSpeed>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    COGandSOGRapidUpdate() = default;

    /// Create a new parameter group filled with the given values
    COGandSOGRapidUpdate(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::DirectionReference cogreference, HamJet::Types::NMEA2000Types::CourseOverGround courseoverground, HamJet::Types::NMEA2000Types::GenericSpeed speedoverground);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)2; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 6;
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

    bool operator==(const COGandSOGRapidUpdate& other) const;

    bool operator!=(const COGandSOGRapidUpdate& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  This PGN conveys a comprehensive set of Global Navigation Satellite System (GNSS) parameters,
//  including position information. Equipment transmitting this PGN would typically also transmit PGN 129025 (Position, Rapid Update).
//  The sequence ID may be used to synchronise the data with data from other PGNs originating from the same source.
//  For example, a GPS chart plotter with integrated depth finder might output both PGN 128009 and PGN 129545 (water depth)
//  for each position.: 0x1f805
//////////////////////////////////////////////////////////////////////////////
struct GNSSPositionData : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNGNSSPositionData;

    /// Fields:
    HamJet::Types::NMEA2000Types::SequenceID SequenceID = HamJet::Types::Default<HamJet::Types::NMEA2000Types::SequenceID>();
    HamJet::Types::NMEA2000Types::GenericDate Positiondate = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericDate>();
    HamJet::Types::NMEA2000Types::GenericTimeOfDay PositionTime = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericTimeOfDay>();
    HamJet::Types::NMEA2000Types::LatitudeExtendedResolution Latitude = HamJet::Types::Default<HamJet::Types::NMEA2000Types::LatitudeExtendedResolution>();
    HamJet::Types::NMEA2000Types::LongitudeExtendedResolution Longitude = HamJet::Types::Default<HamJet::Types::NMEA2000Types::LongitudeExtendedResolution>();
    HamJet::Types::NMEA2000Types::AltitudeExtendedResolution Altitude = HamJet::Types::Default<HamJet::Types::NMEA2000Types::AltitudeExtendedResolution>();
    HamJet::Types::NMEA2000Types::TypeOfSystem TypeOfSystem = HamJet::Types::Default<HamJet::Types::NMEA2000Types::TypeOfSystem>();
    HamJet::Types::NMEA2000Types::QualityGNSS MethodGNSS = HamJet::Types::Default<HamJet::Types::NMEA2000Types::QualityGNSS>();
    HamJet::Types::NMEA2000Types::GNSSIntegrity Integrity = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GNSSIntegrity>();
    HamJet::Types::NMEA2000Types::GenericCounterShort NumberOfSVs = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericCounterShort>();
    HamJet::Types::NMEA2000Types::DOP HDOP = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DOP>();
    HamJet::Types::NMEA2000Types::DOP PDOP = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DOP>();
    HamJet::Types::NMEA2000Types::GeoidalSeparation GeoidalSeparation = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GeoidalSeparation>();
    HamJet::Types::NMEA2000Types::GenericCounterShort NumberOfReferenceStations = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericCounterShort>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    GNSSPositionData() = default;

    /// Create a new parameter group filled with the given values
    GNSSPositionData(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::GenericDate positiondate, HamJet::Types::NMEA2000Types::GenericTimeOfDay positiontime, HamJet::Types::NMEA2000Types::LatitudeExtendedResolution latitude, HamJet::Types::NMEA2000Types::LongitudeExtendedResolution longitude, HamJet::Types::NMEA2000Types::AltitudeExtendedResolution altitude, HamJet::Types::NMEA2000Types::TypeOfSystem typeofsystem, HamJet::Types::NMEA2000Types::QualityGNSS methodgnss, HamJet::Types::NMEA2000Types::GNSSIntegrity integrity, HamJet::Types::NMEA2000Types::GenericCounterShort numberofsvs, HamJet::Types::NMEA2000Types::DOP hdop, HamJet::Types::NMEA2000Types::DOP pdop, HamJet::Types::NMEA2000Types::GeoidalSeparation geoidalseparation, HamJet::Types::NMEA2000Types::GenericCounterShort numberofreferencestations);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 43;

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

    bool operator==(const GNSSPositionData& other) const;

    bool operator!=(const GNSSPositionData& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  This PGN provides the magnitude of position error perpendicular to the desired course.
//  Definitions of Navigation Terminated Status Pair:
//  No: Normal
//  Yes: Last PGN when Navigation was terminated
//  Error: Navigation Error
//  Unavailable: Flag not supported: 0x1f903
//////////////////////////////////////////////////////////////////////////////
struct CrossTrackError : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCrossTrackError;

    /// Fields:
    HamJet::Types::NMEA2000Types::SequenceID SequenceID = HamJet::Types::Default<HamJet::Types::NMEA2000Types::SequenceID>();
    HamJet::Types::NMEA2000Types::ModeData XTEMode = HamJet::Types::Default<HamJet::Types::NMEA2000Types::ModeData>();
    HamJet::Types::NMEA2000Types::GenericStatusPair NavigationTerminated = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericStatusPair>();
    HamJet::Types::NMEA2000Types::XTE XTE = HamJet::Types::Default<HamJet::Types::NMEA2000Types::XTE>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CrossTrackError() = default;

    /// Create a new parameter group filled with the given values
    CrossTrackError(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::ModeData xtemode, HamJet::Types::NMEA2000Types::GenericStatusPair navigationterminated, HamJet::Types::NMEA2000Types::XTE xte);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 6;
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

    bool operator==(const CrossTrackError& other) const;

    bool operator!=(const CrossTrackError& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  This PGN provides essential navigation data for following a route. Transmissions
//  will originate from products that can create and manage routes using way-points. This information
//  is intended for navigational repeaters.
//  Transmission intervals should be aligned to latitude and longitude update rates.: 0x1f904
//////////////////////////////////////////////////////////////////////////////
struct NavigationData : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNNavigationData;

    /// Fields:
    HamJet::Types::NMEA2000Types::SequenceID SequenceID = HamJet::Types::Default<HamJet::Types::NMEA2000Types::SequenceID>();
    HamJet::Types::NMEA2000Types::DistanceUnsigned DistanceToDestinationWaypoint = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DistanceUnsigned>();
    HamJet::Types::NMEA2000Types::DirectionReference CourseBearingReference = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DirectionReference>();
    HamJet::Types::NMEA2000Types::GenericStatusPair PerpendicularCrossed = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericStatusPair>();
    HamJet::Types::NMEA2000Types::GenericStatusPair ArrivalCircleEntered = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericStatusPair>();
    HamJet::Types::NMEA2000Types::CalculationType CalculationType = HamJet::Types::Default<HamJet::Types::NMEA2000Types::CalculationType>();
    HamJet::Types::NMEA2000Types::GenericTimeOfDay ETATime = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericTimeOfDay>();
    HamJet::Types::NMEA2000Types::GenericDate ETADate = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericDate>();
    HamJet::Types::NMEA2000Types::Bearing BearingOriginToDestinationWaypoint = HamJet::Types::Default<HamJet::Types::NMEA2000Types::Bearing>();
    HamJet::Types::NMEA2000Types::Bearing BearingPositionToDestinationWaypoint = HamJet::Types::Default<HamJet::Types::NMEA2000Types::Bearing>();
    HamJet::Types::NMEA2000Types::GenericNumericIDLarge OriginWaypointNumber = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericNumericIDLarge>();
    HamJet::Types::NMEA2000Types::GenericNumericIDLarge DestinationWaypointNumber = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericNumericIDLarge>();
    HamJet::Types::NMEA2000Types::LatitudeWGS84 DestinationWaypointLatitude = HamJet::Types::Default<HamJet::Types::NMEA2000Types::LatitudeWGS84>();
    HamJet::Types::NMEA2000Types::LongitudeWGS84 DestinationWaypointLongitude = HamJet::Types::Default<HamJet::Types::NMEA2000Types::LongitudeWGS84>();
    HamJet::Types::NMEA2000Types::GenericSpeedSignedLarge WaypointClosingVelocity = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericSpeedSignedLarge>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    NavigationData() = default;

    /// Create a new parameter group filled with the given values
    NavigationData(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::DistanceUnsigned distancetodestinationwaypoint, HamJet::Types::NMEA2000Types::DirectionReference coursebearingreference, HamJet::Types::NMEA2000Types::GenericStatusPair perpendicularcrossed, HamJet::Types::NMEA2000Types::GenericStatusPair arrivalcircleentered, HamJet::Types::NMEA2000Types::CalculationType calculationtype, HamJet::Types::NMEA2000Types::GenericTimeOfDay etatime, HamJet::Types::NMEA2000Types::GenericDate etadate, HamJet::Types::NMEA2000Types::Bearing bearingorigintodestinationwaypoint, HamJet::Types::NMEA2000Types::Bearing bearingpositiontodestinationwaypoint, HamJet::Types::NMEA2000Types::GenericNumericIDLarge originwaypointnumber, HamJet::Types::NMEA2000Types::GenericNumericIDLarge destinationwaypointnumber, HamJet::Types::NMEA2000Types::LatitudeWGS84 destinationwaypointlatitude, HamJet::Types::NMEA2000Types::LongitudeWGS84 destinationwaypointlongitude, HamJet::Types::NMEA2000Types::GenericSpeedSignedLarge waypointclosingvelocity);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 34;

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

    bool operator==(const NavigationData& other) const;

    bool operator!=(const NavigationData& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  The Set and Drift effect on the Vessel is the direction and the speed of a current. The Course and Speed (through water) vector
//  added to the Set and Drift vector is the COG and SOG vector. The bearings may be True or Magnetic referenced.
//  When Set and Drift is calculated from data from a GPS, a compass and a speed log, the Set and Drift estimate will be influenced by
//  current, weather and anything that sets the ship off from the intended Course.
//  The Sequence ID may be used to tie the data to time, position, sample number: 0x1f90b
//////////////////////////////////////////////////////////////////////////////
struct SetandDriftRapidUpdate : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNSetandDriftRapidUpdate;

    /// Fields:
    HamJet::Types::NMEA2000Types::SequenceID SequenceID = HamJet::Types::Default<HamJet::Types::NMEA2000Types::SequenceID>();
    HamJet::Types::NMEA2000Types::DirectionReference SetReference = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DirectionReference>();
    HamJet::Types::NMEA2000Types::CurrentFlowDirection Set = HamJet::Types::Default<HamJet::Types::NMEA2000Types::CurrentFlowDirection>();
    HamJet::Types::NMEA2000Types::GenericSpeed Drift = HamJet::Types::Default<HamJet::Types::NMEA2000Types::GenericSpeed>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    SetandDriftRapidUpdate() = default;

    /// Create a new parameter group filled with the given values
    SetandDriftRapidUpdate(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::DirectionReference setreference, HamJet::Types::NMEA2000Types::CurrentFlowDirection set, HamJet::Types::NMEA2000Types::GenericSpeed drift);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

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

    bool operator==(const SetandDriftRapidUpdate& other) const;

    bool operator!=(const SetandDriftRapidUpdate& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  This PGN provides a single transmission containing GNSS status and dilution of precision components (DOP) that indicate the
//  contribution of satellite geometry to the overall positioning error. There are three DOP parameters reported, horizontal (HDOP),
//  Vertical (VDOP) and time (TDOP).: 0x1fa03
//////////////////////////////////////////////////////////////////////////////
struct GNSSDOPs : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNGNSSDOPs;

    /// Fields:
    HamJet::Types::NMEA2000Types::SequenceID SequenceID = HamJet::Types::Default<HamJet::Types::NMEA2000Types::SequenceID>();
    HamJet::Types::NMEA2000Types::ModeGNSS SetMode = HamJet::Types::Default<HamJet::Types::NMEA2000Types::ModeGNSS>();
    HamJet::Types::NMEA2000Types::ModeGNSS OpMode = HamJet::Types::Default<HamJet::Types::NMEA2000Types::ModeGNSS>();
    HamJet::Types::NMEA2000Types::DOP HDOP = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DOP>();
    HamJet::Types::NMEA2000Types::DOP VDOP = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DOP>();
    HamJet::Types::NMEA2000Types::DOP TDOP = HamJet::Types::Default<HamJet::Types::NMEA2000Types::DOP>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    GNSSDOPs() = default;

    /// Create a new parameter group filled with the given values
    GNSSDOPs(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::ModeGNSS setmode, HamJet::Types::NMEA2000Types::ModeGNSS opmode, HamJet::Types::NMEA2000Types::DOP hdop, HamJet::Types::NMEA2000Types::DOP vdop, HamJet::Types::NMEA2000Types::DOP tdop);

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

    bool operator==(const GNSSDOPs& other) const;

    bool operator!=(const GNSSDOPs& other) const { return !(*this == other); }

};



bool IsFastPacketPGN( PGNumber PGN );


}

namespace HamJet::Protocols
{
    inline bool IsValid( const NMEA2000Protocol::RequestGroupFunction& value )
    {
        if ( !HamJet::Types::IsValid( value.ComplexRequestGroupFunctionCode ) )
        {
            return false;
        }
        // RequestedPGN is a built-in type and therefore always valid
        // TransmissionInterval is a built-in type and therefore always valid
        // TransmissionIntervalOffset is a built-in type and therefore always valid
        // NumberOfPairsOfRequestParameters is a built-in type and therefore always valid
        // Parameters is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::AcknowledgeGroupFunction& value )
    {
        if ( !HamJet::Types::IsValid( value.AcknowledgmentGroupFunctionCode ) )
        {
            return false;
        }
        // CommandedPGN is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.PGNErrorCode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TransmissionInterval_PriorityErrorCode ) )
        {
            return false;
        }
        // NumberOfRequestedOrCommandedParameters is a built-in type and therefore always valid
        // Parameters is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::CommandGroupFunction& value )
    {
        if ( !HamJet::Types::IsValid( value.CommandGroupFunctionCode ) )
        {
            return false;
        }
        // CommandedPGN is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.PrioritySetting ) )
        {
            return false;
        }
        // NumberOfPairsOfCommandedParameters is a built-in type and therefore always valid
        // Parameters is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::PGNList& value )
    {
        if ( !HamJet::Types::IsValid( value.GroupFunction ) )
        {
            return false;
        }
        // ParameterGroupNumbers is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::SystemTime& value )
    {
        if ( !HamJet::Types::IsValid( value.SID ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Source ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Date ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Time ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::Heartbeat& value )
    {
        if ( !HamJet::Types::IsValid( value.UpdateRate ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HeartbeatSequenceCounter ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Class1CANControllerState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Class2SecondCANControllerState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EquipmentStatus ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::ProductInformation& value )
    {
        if ( !HamJet::Types::IsValid( value.NMEANetworkMessageDatabaseVersion ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.NMEAManufacturersProductCode ) )
        {
            return false;
        }
        // ManufacturersModelID is a built-in type and therefore always valid
        // ManufacturersSoftwareVersionCode is a built-in type and therefore always valid
        // ManufacturersModelVersion is a built-in type and therefore always valid
        // ManufacturersModelSerialCode is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.NMEA2000CertificationLevel ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LoadEquivalency ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::DestinationAddressableSingleFrame& value )
    {
        // PGNLSByte is a built-in type and therefore always valid
        // Data is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::DestinationAddressableFastPacket& value )
    {
        // PGNLSByte is a built-in type and therefore always valid
        // Data is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::VesselHeading& value )
    {
        if ( !HamJet::Types::IsValid( value.SequenceID ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HeadingSensorReading ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Deviation ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Variation ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HeadingSensorReference ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::RateOfTurn& value )
    {
        if ( !HamJet::Types::IsValid( value.SequenceID ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.RoT ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::EngineParametersRapidUpdate& value )
    {
        // EngineInstance is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.EngineSpeed ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EngineBoostPressure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EngineTiltTrim ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::EngineParametersDynamic& value )
    {
        // EngineInstance is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.EngineOilPressure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EngineOilTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EngineTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.AlternatorPotential ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FuelRate ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TotalEngineHours ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EngineCoolantPressure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FuelPressure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EngineDiscreteStatus1 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EngineDiscreteStatus2 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PercentEngineLoad ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PercentEngineTorque ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::PositionRapidUpdate& value )
    {
        if ( !HamJet::Types::IsValid( value.Latitude ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Longitude ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::COGandSOGRapidUpdate& value )
    {
        if ( !HamJet::Types::IsValid( value.SequenceID ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.COGReference ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CourseOverGround ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SpeedOverGround ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::GNSSPositionData& value )
    {
        if ( !HamJet::Types::IsValid( value.SequenceID ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Positiondate ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PositionTime ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Latitude ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Longitude ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Altitude ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TypeOfSystem ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MethodGNSS ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Integrity ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.NumberOfSVs ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HDOP ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PDOP ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GeoidalSeparation ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.NumberOfReferenceStations ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::CrossTrackError& value )
    {
        if ( !HamJet::Types::IsValid( value.SequenceID ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XTEMode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.NavigationTerminated ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XTE ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::NavigationData& value )
    {
        if ( !HamJet::Types::IsValid( value.SequenceID ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DistanceToDestinationWaypoint ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CourseBearingReference ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PerpendicularCrossed ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ArrivalCircleEntered ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CalculationType ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ETATime ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ETADate ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.BearingOriginToDestinationWaypoint ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.BearingPositionToDestinationWaypoint ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OriginWaypointNumber ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DestinationWaypointNumber ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DestinationWaypointLatitude ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DestinationWaypointLongitude ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.WaypointClosingVelocity ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::SetandDriftRapidUpdate& value )
    {
        if ( !HamJet::Types::IsValid( value.SequenceID ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SetReference ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Set ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Drift ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const NMEA2000Protocol::GNSSDOPs& value )
    {
        if ( !HamJet::Types::IsValid( value.SequenceID ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SetMode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OpMode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HDOP ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VDOP ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TDOP ) )
        {
            return false;
        }
        return true;
    }

}

