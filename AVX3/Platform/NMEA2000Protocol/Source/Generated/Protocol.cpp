/// Packing, unpacking and initialisation of structs for NMEA2000 Protocol.
/// Protocol Version = 2.101
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cpp.tmpl -o ./Source/Generated/Protocol.cpp -d ../../Platform/NMEA2000Types/Definitions/Types.xml Definitions/Protocol.xml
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

#include "NMEA2000Protocol/ProtocolDefinitions.h"
#include "NMEA2000Protocol/Protocol.h"


// Defines & Macros

// Types

// Local functions

using namespace HamJet::Protocols;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Data::Utilities;

bool HamJet::Protocols::NMEA2000Protocol::IsFastPacketPGN( PGNumber PGN )
{
    // We could use a switch here but we need multiple PGNs in the PGNumber enum with the same value:
    if (PGN == PGNRequestGroupFunction)
    {
        return true;
    }
    if (PGN == PGNAcknowledgeGroupFunction)
    {
        return true;
    }
    if (PGN == PGNCommandGroupFunction)
    {
        return true;
    }
    if (PGN == PGNPGNList)
    {
        return true;
    }
    if (PGN == PGNSystemTime)
    {
        return false;
    }
    if (PGN == PGNHeartbeat)
    {
        return false;
    }
    if (PGN == PGNProductInformation)
    {
        return true;
    }
    if (PGN == PGNDestinationAddressableSingleFrame)
    {
        return false;
    }
    if (PGN == PGNDestinationAddressableFastPacket)
    {
        return true;
    }
    if (PGN == PGNVesselHeading)
    {
        return false;
    }
    if (PGN == PGNRateOfTurn)
    {
        return false;
    }
    if (PGN == PGNEngineParametersRapidUpdate)
    {
        return false;
    }
    if (PGN == PGNEngineParametersDynamic)
    {
        return true;
    }
    if (PGN == PGNPositionRapidUpdate)
    {
        return false;
    }
    if (PGN == PGNCOGandSOGRapidUpdate)
    {
        return false;
    }
    if (PGN == PGNGNSSPositionData)
    {
        return true;
    }
    if (PGN == PGNCrossTrackError)
    {
        return false;
    }
    if (PGN == PGNNavigationData)
    {
        return true;
    }
    if (PGN == PGNSetandDriftRapidUpdate)
    {
        return false;
    }
    if (PGN == PGNGNSSDOPs)
    {
        return false;
    }
    // default:
    return false;
}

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

NMEA2000Protocol::RequestGroupFunction::RequestGroupFunction(uint32_t requestedpgn, uint32_t transmissioninterval, uint16_t transmissionintervaloffset, uint8_t numberofpairsofrequestparameters, HamJet::RTE::Collections::Blob* parameters)
{
    RequestedPGN = requestedpgn;
    TransmissionInterval = transmissioninterval;
    TransmissionIntervalOffset = transmissionintervaloffset;
    NumberOfPairsOfRequestParameters = numberofpairsofrequestparameters;
    if ( parameters != nullptr )
    {
        Parameters.Set( parameters->WritableData(), parameters->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::RequestGroupFunction::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( ComplexRequestGroupFunctionCode, packer );
        HamJet::Types::PackInto<uint32_t, 24>( RequestedPGN, packer );
        HamJet::Types::PackInto<uint32_t, 32>( TransmissionInterval, packer );
        HamJet::Types::PackInto<uint16_t, 16>( TransmissionIntervalOffset, packer );
        HamJet::Types::PackInto<uint8_t, 8>( NumberOfPairsOfRequestParameters, packer );
        if ( !Parameters.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Parameters.Count(); i++ )
            {
                packer.Add( Parameters.Byte(i), 8 );
            }
        }
        static_assert( ( 88 % 8 ) == 0, "RequestGroupFunction: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::RequestGroupFunction::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    ComplexRequestGroupFunctionCode = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GroupFunction>( unpacker );
    RequestedPGN = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    TransmissionInterval = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    TransmissionIntervalOffset = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    NumberOfPairsOfRequestParameters = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    if ( !Parameters.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Parameters.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Parameters.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Parameters.Truncate( count );
    }
    else
    {
        Parameters.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool NMEA2000Protocol::RequestGroupFunction::operator==( const NMEA2000Protocol::RequestGroupFunction& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->ComplexRequestGroupFunctionCode == other.ComplexRequestGroupFunctionCode);
    isEqual = isEqual && (this->RequestedPGN == other.RequestedPGN);
    isEqual = isEqual && (this->TransmissionInterval == other.TransmissionInterval);
    isEqual = isEqual && (this->TransmissionIntervalOffset == other.TransmissionIntervalOffset);
    isEqual = isEqual && (this->NumberOfPairsOfRequestParameters == other.NumberOfPairsOfRequestParameters);
    isEqual = isEqual && this->Parameters.Count() == other.Parameters.Count();
    isEqual = isEqual && ( memcmp( this->Parameters.Data(), other.Parameters.Data(), this->Parameters.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  See Request Group Function for description.: 0x1ed00
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::AcknowledgeGroupFunction::AcknowledgeGroupFunction(uint32_t commandedpgn, HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement pgnerrorcode, HamJet::Types::NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement transmissioninterval_priorityerrorcode, uint8_t numberofrequestedorcommandedparameters, HamJet::RTE::Collections::Blob* parameters)
{
    CommandedPGN = commandedpgn;
    PGNErrorCode = pgnerrorcode;
    TransmissionInterval_PriorityErrorCode = transmissioninterval_priorityerrorcode;
    NumberOfRequestedOrCommandedParameters = numberofrequestedorcommandedparameters;
    if ( parameters != nullptr )
    {
        Parameters.Set( parameters->WritableData(), parameters->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::AcknowledgeGroupFunction::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( AcknowledgmentGroupFunctionCode, packer );
        HamJet::Types::PackInto<uint32_t, 24>( CommandedPGN, packer );
        HamJet::Types::PackInto( PGNErrorCode, packer );
        HamJet::Types::PackInto( TransmissionInterval_PriorityErrorCode, packer );
        HamJet::Types::PackInto<uint8_t, 8>( NumberOfRequestedOrCommandedParameters, packer );
        if ( !Parameters.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Parameters.Count(); i++ )
            {
                packer.Add( Parameters.Byte(i), 8 );
            }
        }
        static_assert( ( 48 % 8 ) == 0, "AcknowledgeGroupFunction: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::AcknowledgeGroupFunction::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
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

    AcknowledgmentGroupFunctionCode = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GroupFunction>( unpacker );
    CommandedPGN = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    PGNErrorCode = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement>( unpacker );
    TransmissionInterval_PriorityErrorCode = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement>( unpacker );
    NumberOfRequestedOrCommandedParameters = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    if ( !Parameters.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Parameters.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Parameters.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Parameters.Truncate( count );
    }
    else
    {
        Parameters.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool NMEA2000Protocol::AcknowledgeGroupFunction::operator==( const NMEA2000Protocol::AcknowledgeGroupFunction& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->AcknowledgmentGroupFunctionCode == other.AcknowledgmentGroupFunctionCode);
    isEqual = isEqual && (this->CommandedPGN == other.CommandedPGN);
    isEqual = isEqual && (this->PGNErrorCode == other.PGNErrorCode);
    isEqual = isEqual && (this->TransmissionInterval_PriorityErrorCode == other.TransmissionInterval_PriorityErrorCode);
    isEqual = isEqual && (this->NumberOfRequestedOrCommandedParameters == other.NumberOfRequestedOrCommandedParameters);
    isEqual = isEqual && this->Parameters.Count() == other.Parameters.Count();
    isEqual = isEqual && ( memcmp( this->Parameters.Data(), other.Parameters.Data(), this->Parameters.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  See Request Group Function for description.: 0x1ed00
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::CommandGroupFunction::CommandGroupFunction(uint32_t commandedpgn, HamJet::Types::NMEA2000Types::PrioritySet prioritysetting, uint8_t numberofpairsofcommandedparameters, HamJet::RTE::Collections::Blob* parameters)
{
    CommandedPGN = commandedpgn;
    PrioritySetting = prioritysetting;
    NumberOfPairsOfCommandedParameters = numberofpairsofcommandedparameters;
    if ( parameters != nullptr )
    {
        Parameters.Set( parameters->WritableData(), parameters->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::CommandGroupFunction::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( CommandGroupFunctionCode, packer );
        HamJet::Types::PackInto<uint32_t, 24>( CommandedPGN, packer );
        HamJet::Types::PackInto( PrioritySetting, packer );
        // 4 bit fill
        packer.Add( 0xFFFFFFFFuL, 4 );
        HamJet::Types::PackInto<uint8_t, 8>( NumberOfPairsOfCommandedParameters, packer );
        if ( !Parameters.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Parameters.Count(); i++ )
            {
                packer.Add( Parameters.Byte(i), 8 );
            }
        }
        static_assert( ( 48 % 8 ) == 0, "CommandGroupFunction: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::CommandGroupFunction::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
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

    CommandGroupFunctionCode = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GroupFunction>( unpacker );
    CommandedPGN = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    PrioritySetting = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::PrioritySet>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    NumberOfPairsOfCommandedParameters = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    if ( !Parameters.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Parameters.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Parameters.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Parameters.Truncate( count );
    }
    else
    {
        Parameters.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool NMEA2000Protocol::CommandGroupFunction::operator==( const NMEA2000Protocol::CommandGroupFunction& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->CommandGroupFunctionCode == other.CommandGroupFunctionCode);
    isEqual = isEqual && (this->CommandedPGN == other.CommandedPGN);
    isEqual = isEqual && (this->PrioritySetting == other.PrioritySetting);
    isEqual = isEqual && (this->NumberOfPairsOfCommandedParameters == other.NumberOfPairsOfCommandedParameters);
    isEqual = isEqual && this->Parameters.Count() == other.Parameters.Count();
    isEqual = isEqual && ( memcmp( this->Parameters.Data(), other.Parameters.Data(), this->Parameters.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  The list of PGNs transmitted or received by this module.
//  On J1939 networks, requesting this PGN will cause a receive list PGN and a separate
//  transmit list PGN to be transmitted. See the function code field for the type.: 0x1ee00
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::PGNList::PGNList(HamJet::Types::NMEA2000Types::TransmittedPGNGroupFunctionCode groupfunction, HamJet::RTE::Collections::Blob* parametergroupnumbers)
{
    GroupFunction = groupfunction;
    if ( parametergroupnumbers != nullptr )
    {
        ParameterGroupNumbers.Set( parametergroupnumbers->WritableData(), parametergroupnumbers->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::PGNList::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( GroupFunction, packer );
        if ( !ParameterGroupNumbers.IsEmpty() )
        {
            for ( uint32_t i = 0; i < ParameterGroupNumbers.Count(); i++ )
            {
                packer.Add( ParameterGroupNumbers.Byte(i), 8 );
            }
        }
        static_assert( ( 8 % 8 ) == 0, "PGNList: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::PGNList::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    GroupFunction = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::TransmittedPGNGroupFunctionCode>( unpacker );
    if ( !ParameterGroupNumbers.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < ParameterGroupNumbers.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            ParameterGroupNumbers.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        ParameterGroupNumbers.Truncate( count );
    }
    else
    {
        ParameterGroupNumbers.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool NMEA2000Protocol::PGNList::operator==( const NMEA2000Protocol::PGNList& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->GroupFunction == other.GroupFunction);
    isEqual = isEqual && this->ParameterGroupNumbers.Count() == other.ParameterGroupNumbers.Count();
    isEqual = isEqual && ( memcmp( this->ParameterGroupNumbers.Data(), other.ParameterGroupNumbers.Data(), this->ParameterGroupNumbers.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This PGN provides a regular transmission of UTC time and
//  date, as well as a synchronising mechanism for measurement data.: 0x1f010
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::SystemTime::SystemTime(HamJet::Types::NMEA2000Types::SequenceID sid, HamJet::Types::NMEA2000Types::TimeSource source, HamJet::Types::NMEA2000Types::GenericDate date, HamJet::Types::NMEA2000Types::GenericTimeOfDay time)
{
    SID = sid;
    Source = source;
    Date = date;
    Time = time;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::SystemTime::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( SID, packer );
        HamJet::Types::PackInto( Source, packer );
        // 4 bit fill
        packer.Add( 0xFFFFFFFFuL, 4 );
        HamJet::Types::PackInto( Date, packer );
        HamJet::Types::PackInto( Time, packer );
        static_assert( ( 64 % 8 ) == 0, "SystemTime: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::SystemTime::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    SID = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::SequenceID>( unpacker );
    Source = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::TimeSource>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    Date = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericDate>( unpacker );
    Time = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericTimeOfDay>( unpacker );
    return true;
}
bool NMEA2000Protocol::SystemTime::operator==( const NMEA2000Protocol::SystemTime& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->SID == other.SID);
    isEqual = isEqual && (this->Source == other.Source);
    isEqual = isEqual && (this->Date == other.Date);
    isEqual = isEqual && (this->Time == other.Time);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This PGN shall be transmitted by all NMEA devices.
//  Reception of this PGN confirms that a device is still present on the network.
//  Reception of this PGN may also be used to maintain an address to NAME association table within the receiving device.
//  The transmission interval may be used by the receiving unit to determine the time-out value for the connection supervision.
//  The value contained in Field 1 of this PGN reflects the PGN's current Transmission Interval. Changes to this PGN's Transmission
//  Interval shall be reflected in Field 1: 0x1f011
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::Heartbeat::Heartbeat(HamJet::Types::NMEA2000Types::DataInterval updaterate, HamJet::Types::NMEA2000Types::GenericCounterShort heartbeatsequencecounter, HamJet::Types::NMEA2000Types::CANState class1cancontrollerstate, HamJet::Types::NMEA2000Types::CANState class2secondcancontrollerstate, HamJet::Types::NMEA2000Types::DeviceStatus equipmentstatus)
{
    UpdateRate = updaterate;
    HeartbeatSequenceCounter = heartbeatsequencecounter;
    Class1CANControllerState = class1cancontrollerstate;
    Class2SecondCANControllerState = class2secondcancontrollerstate;
    EquipmentStatus = equipmentstatus;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::Heartbeat::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( UpdateRate, packer );
        HamJet::Types::PackInto( HeartbeatSequenceCounter, packer );
        HamJet::Types::PackInto( Class1CANControllerState, packer );
        HamJet::Types::PackInto( Class2SecondCANControllerState, packer );
        HamJet::Types::PackInto( EquipmentStatus, packer );
        // 2 bit fill
        packer.Add( 0xFFFFFFFFuL, 2 );
        // 32 bit fill
        packer.Add( 0xFFFFFFFFuL, 32 );
        static_assert( ( 64 % 8 ) == 0, "Heartbeat: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::Heartbeat::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    UpdateRate = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DataInterval>( unpacker );
    HeartbeatSequenceCounter = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericCounterShort>( unpacker );
    Class1CANControllerState = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::CANState>( unpacker );
    Class2SecondCANControllerState = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::CANState>( unpacker );
    EquipmentStatus = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DeviceStatus>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    // 32 bit fill
    unpacker.Skip(32);
    return true;
}
bool NMEA2000Protocol::Heartbeat::operator==( const NMEA2000Protocol::Heartbeat& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->UpdateRate == other.UpdateRate);
    isEqual = isEqual && (this->HeartbeatSequenceCounter == other.HeartbeatSequenceCounter);
    isEqual = isEqual && (this->Class1CANControllerState == other.Class1CANControllerState);
    isEqual = isEqual && (this->Class2SecondCANControllerState == other.Class2SecondCANControllerState);
    isEqual = isEqual && (this->EquipmentStatus == other.EquipmentStatus);
    return isEqual;
}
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

NMEA2000Protocol::ProductInformation::ProductInformation(HamJet::Types::NMEA2000Types::GenericNumericIDMedium nmeanetworkmessagedatabaseversion, HamJet::Types::NMEA2000Types::GenericNumericIDMedium nmeamanufacturersproductcode, HamJet::RTE::Collections::Blob* manufacturersmodelid, HamJet::RTE::Collections::Blob* manufacturerssoftwareversioncode, HamJet::RTE::Collections::Blob* manufacturersmodelversion, HamJet::RTE::Collections::Blob* manufacturersmodelserialcode, HamJet::Types::NMEA2000Types::NMEACertificationLevel nmea2000certificationlevel, HamJet::Types::NMEA2000Types::LoadEquivalencyNumber loadequivalency)
{
    NMEANetworkMessageDatabaseVersion = nmeanetworkmessagedatabaseversion;
    NMEAManufacturersProductCode = nmeamanufacturersproductcode;
    if ( manufacturersmodelid != nullptr )
    {
        ManufacturersModelID.Set( manufacturersmodelid->WritableData(), manufacturersmodelid->Count() );
    }
    if ( manufacturerssoftwareversioncode != nullptr )
    {
        ManufacturersSoftwareVersionCode.Set( manufacturerssoftwareversioncode->WritableData(), manufacturerssoftwareversioncode->Count() );
    }
    if ( manufacturersmodelversion != nullptr )
    {
        ManufacturersModelVersion.Set( manufacturersmodelversion->WritableData(), manufacturersmodelversion->Count() );
    }
    if ( manufacturersmodelserialcode != nullptr )
    {
        ManufacturersModelSerialCode.Set( manufacturersmodelserialcode->WritableData(), manufacturersmodelserialcode->Count() );
    }
    NMEA2000CertificationLevel = nmea2000certificationlevel;
    LoadEquivalency = loadequivalency;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::ProductInformation::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( NMEANetworkMessageDatabaseVersion, packer );
        HamJet::Types::PackInto( NMEAManufacturersProductCode, packer );
        if ( !ManufacturersModelID.IsEmpty() )
        {
            for ( uint32_t i = 0; i < ManufacturersModelID.Count(); i++ )
            {
                packer.Add( ManufacturersModelID.Byte(i), 8 );
            }
        }
        if ( !ManufacturersSoftwareVersionCode.IsEmpty() )
        {
            for ( uint32_t i = 0; i < ManufacturersSoftwareVersionCode.Count(); i++ )
            {
                packer.Add( ManufacturersSoftwareVersionCode.Byte(i), 8 );
            }
        }
        if ( !ManufacturersModelVersion.IsEmpty() )
        {
            for ( uint32_t i = 0; i < ManufacturersModelVersion.Count(); i++ )
            {
                packer.Add( ManufacturersModelVersion.Byte(i), 8 );
            }
        }
        if ( !ManufacturersModelSerialCode.IsEmpty() )
        {
            for ( uint32_t i = 0; i < ManufacturersModelSerialCode.Count(); i++ )
            {
                packer.Add( ManufacturersModelSerialCode.Byte(i), 8 );
            }
        }
        HamJet::Types::PackInto( NMEA2000CertificationLevel, packer );
        HamJet::Types::PackInto( LoadEquivalency, packer );
        static_assert( ( 48 % 8 ) == 0, "ProductInformation: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::ProductInformation::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 134 )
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

    NMEANetworkMessageDatabaseVersion = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericNumericIDMedium>( unpacker );
    NMEAManufacturersProductCode = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericNumericIDMedium>( unpacker );
    if ( !ManufacturersModelID.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < ManufacturersModelID.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            ManufacturersModelID.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        ManufacturersModelID.Truncate( count );
    }
    else
    {
        ManufacturersModelID.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    if ( !ManufacturersSoftwareVersionCode.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < ManufacturersSoftwareVersionCode.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            ManufacturersSoftwareVersionCode.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        ManufacturersSoftwareVersionCode.Truncate( count );
    }
    else
    {
        ManufacturersSoftwareVersionCode.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    if ( !ManufacturersModelVersion.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < ManufacturersModelVersion.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            ManufacturersModelVersion.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        ManufacturersModelVersion.Truncate( count );
    }
    else
    {
        ManufacturersModelVersion.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    if ( !ManufacturersModelSerialCode.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < ManufacturersModelSerialCode.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            ManufacturersModelSerialCode.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        ManufacturersModelSerialCode.Truncate( count );
    }
    else
    {
        ManufacturersModelSerialCode.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    NMEA2000CertificationLevel = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::NMEACertificationLevel>( unpacker );
    LoadEquivalency = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::LoadEquivalencyNumber>( unpacker );
    return true;
}
bool NMEA2000Protocol::ProductInformation::operator==( const NMEA2000Protocol::ProductInformation& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->NMEANetworkMessageDatabaseVersion == other.NMEANetworkMessageDatabaseVersion);
    isEqual = isEqual && (this->NMEAManufacturersProductCode == other.NMEAManufacturersProductCode);
    isEqual = isEqual && this->ManufacturersModelID.Count() == other.ManufacturersModelID.Count();
    isEqual = isEqual && ( memcmp( this->ManufacturersModelID.Data(), other.ManufacturersModelID.Data(), this->ManufacturersModelID.Count() ) == 0 );
    isEqual = isEqual && this->ManufacturersSoftwareVersionCode.Count() == other.ManufacturersSoftwareVersionCode.Count();
    isEqual = isEqual && ( memcmp( this->ManufacturersSoftwareVersionCode.Data(), other.ManufacturersSoftwareVersionCode.Data(), this->ManufacturersSoftwareVersionCode.Count() ) == 0 );
    isEqual = isEqual && this->ManufacturersModelVersion.Count() == other.ManufacturersModelVersion.Count();
    isEqual = isEqual && ( memcmp( this->ManufacturersModelVersion.Data(), other.ManufacturersModelVersion.Data(), this->ManufacturersModelVersion.Count() ) == 0 );
    isEqual = isEqual && this->ManufacturersModelSerialCode.Count() == other.ManufacturersModelSerialCode.Count();
    isEqual = isEqual && ( memcmp( this->ManufacturersModelSerialCode.Data(), other.ManufacturersModelSerialCode.Data(), this->ManufacturersModelSerialCode.Count() ) == 0 );
    isEqual = isEqual && (this->NMEA2000CertificationLevel == other.NMEA2000CertificationLevel);
    isEqual = isEqual && (this->LoadEquivalency == other.LoadEquivalency);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Destination Addressable Single Frame Proprietary.
//  PENDING: Priority should be the priority of the PGN we are sending. Using
//  6 for now as we will probably only send messages with a priority of 6 anyway.: 0xef00
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::DestinationAddressableSingleFrame::DestinationAddressableSingleFrame(uint8_t pgnlsbyte, HamJet::RTE::Collections::Blob* data)
{
    PGNLSByte = pgnlsbyte;
    if ( data != nullptr )
    {
        Data.Set( data->WritableData(), data->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::DestinationAddressableSingleFrame::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 8>( PGNLSByte, packer );
        if ( !Data.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Data.Count(); i++ )
            {
                packer.Add( Data.Byte(i), 8 );
            }
        }
        static_assert( ( 8 % 8 ) == 0, "DestinationAddressableSingleFrame: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::DestinationAddressableSingleFrame::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    PGNLSByte = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    if ( !Data.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Data.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Data.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Data.Truncate( count );
    }
    else
    {
        Data.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool NMEA2000Protocol::DestinationAddressableSingleFrame::operator==( const NMEA2000Protocol::DestinationAddressableSingleFrame& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->PGNLSByte == other.PGNLSByte);
    isEqual = isEqual && this->Data.Count() == other.Data.Count();
    isEqual = isEqual && ( memcmp( this->Data.Data(), other.Data.Data(), this->Data.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Destination Addressable Fast-Packet Proprietary.
//  PENDING: Priority should be the priority of the PGN we are sending. Using
//  6 for now as we will probably only send messages with a priority of 6 anyway.: 0x1ef00
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::DestinationAddressableFastPacket::DestinationAddressableFastPacket(uint8_t pgnlsbyte, HamJet::RTE::Collections::Blob* data)
{
    PGNLSByte = pgnlsbyte;
    if ( data != nullptr )
    {
        Data.Set( data->WritableData(), data->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::DestinationAddressableFastPacket::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 8>( PGNLSByte, packer );
        if ( !Data.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Data.Count(); i++ )
            {
                packer.Add( Data.Byte(i), 8 );
            }
        }
        static_assert( ( 8 % 8 ) == 0, "DestinationAddressableFastPacket: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::DestinationAddressableFastPacket::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    PGNLSByte = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    if ( !Data.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Data.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Data.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Data.Truncate( count );
    }
    else
    {
        Data.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool NMEA2000Protocol::DestinationAddressableFastPacket::operator==( const NMEA2000Protocol::DestinationAddressableFastPacket& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->PGNLSByte == other.PGNLSByte);
    isEqual = isEqual && this->Data.Count() == other.Data.Count();
    isEqual = isEqual && ( memcmp( this->Data.Data(), other.Data.Data(), this->Data.Count() ) == 0 );
    return isEqual;
}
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

NMEA2000Protocol::VesselHeading::VesselHeading(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::HeadingSensorReading headingsensorreading, HamJet::Types::NMEA2000Types::MagneticHeadingCorrection deviation, HamJet::Types::NMEA2000Types::MagneticHeadingCorrection variation, HamJet::Types::NMEA2000Types::DirectionReference headingsensorreference)
{
    SequenceID = sequenceid;
    HeadingSensorReading = headingsensorreading;
    Deviation = deviation;
    Variation = variation;
    HeadingSensorReference = headingsensorreference;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::VesselHeading::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( SequenceID, packer );
        HamJet::Types::PackInto( HeadingSensorReading, packer );
        HamJet::Types::PackInto( Deviation, packer );
        HamJet::Types::PackInto( Variation, packer );
        HamJet::Types::PackInto( HeadingSensorReference, packer );
        // 6 bit fill
        packer.Add( 0xFFFFFFFFuL, 6 );
        static_assert( ( 64 % 8 ) == 0, "VesselHeading: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::VesselHeading::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    SequenceID = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::SequenceID>( unpacker );
    HeadingSensorReading = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::HeadingSensorReading>( unpacker );
    Deviation = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::MagneticHeadingCorrection>( unpacker );
    Variation = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::MagneticHeadingCorrection>( unpacker );
    HeadingSensorReference = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DirectionReference>( unpacker );
    // 6 bit fill
    unpacker.Skip(6);
    return true;
}
bool NMEA2000Protocol::VesselHeading::operator==( const NMEA2000Protocol::VesselHeading& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->SequenceID == other.SequenceID);
    isEqual = isEqual && (this->HeadingSensorReading == other.HeadingSensorReading);
    isEqual = isEqual && (this->Deviation == other.Deviation);
    isEqual = isEqual && (this->Variation == other.Variation);
    isEqual = isEqual && (this->HeadingSensorReference == other.HeadingSensorReference);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Rate of Turn is the rate of change of the Heading.
//  Heading is defined as the direction of the vertical projection of the fore-and-aft line of the ship onto the horizontal plane: 0x1f113
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::RateOfTurn::RateOfTurn(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::RateofTurn rot)
{
    SequenceID = sequenceid;
    RoT = rot;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::RateOfTurn::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( SequenceID, packer );
        HamJet::Types::PackInto( RoT, packer );
        // 24 bit fill
        packer.Add( 0xFFFFFFFFuL, 24 );
        static_assert( ( 64 % 8 ) == 0, "RateOfTurn: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::RateOfTurn::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    SequenceID = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::SequenceID>( unpacker );
    RoT = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::RateofTurn>( unpacker );
    // 24 bit fill
    unpacker.Skip(24);
    return true;
}
bool NMEA2000Protocol::RateOfTurn::operator==( const NMEA2000Protocol::RateOfTurn& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->SequenceID == other.SequenceID);
    isEqual = isEqual && (this->RoT == other.RoT);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Provides data with a high update rate for a specific engine
//  in a single frame message. The first field provides information as to
//  which engine. This PGN if used with PGN 127489 will provide most Engine
//  data.: 0x1f200
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::EngineParametersRapidUpdate::EngineParametersRapidUpdate(uint8_t engineinstance, HamJet::Types::NMEA2000Types::RateOfRotation enginespeed, HamJet::Types::NMEA2000Types::GenericPressure engineboostpressure, HamJet::Types::NMEA2000Types::GenericPercentOfRange enginetilttrim)
{
    EngineInstance = engineinstance;
    EngineSpeed = enginespeed;
    EngineBoostPressure = engineboostpressure;
    EngineTiltTrim = enginetilttrim;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::EngineParametersRapidUpdate::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 8>( EngineInstance, packer );
        HamJet::Types::PackInto( EngineSpeed, packer );
        HamJet::Types::PackInto( EngineBoostPressure, packer );
        HamJet::Types::PackInto( EngineTiltTrim, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "EngineParametersRapidUpdate: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::EngineParametersRapidUpdate::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    EngineInstance = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    EngineSpeed = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::RateOfRotation>( unpacker );
    EngineBoostPressure = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericPressure>( unpacker );
    EngineTiltTrim = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericPercentOfRange>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool NMEA2000Protocol::EngineParametersRapidUpdate::operator==( const NMEA2000Protocol::EngineParametersRapidUpdate& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EngineInstance == other.EngineInstance);
    isEqual = isEqual && (this->EngineSpeed == other.EngineSpeed);
    isEqual = isEqual && (this->EngineBoostPressure == other.EngineBoostPressure);
    isEqual = isEqual && (this->EngineTiltTrim == other.EngineTiltTrim);
    return isEqual;
}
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

NMEA2000Protocol::EngineParametersDynamic::EngineParametersDynamic(uint8_t engineinstance, HamJet::Types::NMEA2000Types::GenericPressure engineoilpressure, HamJet::Types::NMEA2000Types::TemperatureHigh engineoiltemperature, HamJet::Types::NMEA2000Types::GenericTemperature enginetemperature, HamJet::Types::NMEA2000Types::VoltageDC alternatorpotential, HamJet::Types::NMEA2000Types::FlowRateLow fuelrate, HamJet::Types::NMEA2000Types::RunTimeEngine totalenginehours, HamJet::Types::NMEA2000Types::GenericPressure enginecoolantpressure, HamJet::Types::NMEA2000Types::GenericPressureHigh fuelpressure, HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus1FlagID enginediscretestatus1, HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus2FlagID enginediscretestatus2, HamJet::Types::NMEA2000Types::GenericPercentOfRange percentengineload, HamJet::Types::NMEA2000Types::GenericPercentOfRange percentenginetorque)
{
    EngineInstance = engineinstance;
    EngineOilPressure = engineoilpressure;
    EngineOilTemperature = engineoiltemperature;
    EngineTemperature = enginetemperature;
    AlternatorPotential = alternatorpotential;
    FuelRate = fuelrate;
    TotalEngineHours = totalenginehours;
    EngineCoolantPressure = enginecoolantpressure;
    FuelPressure = fuelpressure;
    EngineDiscreteStatus1 = enginediscretestatus1;
    EngineDiscreteStatus2 = enginediscretestatus2;
    PercentEngineLoad = percentengineload;
    PercentEngineTorque = percentenginetorque;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::EngineParametersDynamic::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 8>( EngineInstance, packer );
        HamJet::Types::PackInto( EngineOilPressure, packer );
        HamJet::Types::PackInto( EngineOilTemperature, packer );
        HamJet::Types::PackInto( EngineTemperature, packer );
        HamJet::Types::PackInto( AlternatorPotential, packer );
        HamJet::Types::PackInto( FuelRate, packer );
        HamJet::Types::PackInto( TotalEngineHours, packer );
        HamJet::Types::PackInto( EngineCoolantPressure, packer );
        HamJet::Types::PackInto( FuelPressure, packer );
        // 8 bit fill
        packer.Add( 0xFFFFFFFFuL, 8 );
        HamJet::Types::PackInto( EngineDiscreteStatus1, packer );
        HamJet::Types::PackInto( EngineDiscreteStatus2, packer );
        HamJet::Types::PackInto( PercentEngineLoad, packer );
        HamJet::Types::PackInto( PercentEngineTorque, packer );
        static_assert( ( 208 % 8 ) == 0, "EngineParametersDynamic: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::EngineParametersDynamic::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 26 )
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

    EngineInstance = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    EngineOilPressure = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericPressure>( unpacker );
    EngineOilTemperature = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::TemperatureHigh>( unpacker );
    EngineTemperature = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericTemperature>( unpacker );
    AlternatorPotential = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::VoltageDC>( unpacker );
    FuelRate = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::FlowRateLow>( unpacker );
    TotalEngineHours = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::RunTimeEngine>( unpacker );
    EngineCoolantPressure = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericPressure>( unpacker );
    FuelPressure = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericPressureHigh>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    EngineDiscreteStatus1 = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus1FlagID>( unpacker );
    EngineDiscreteStatus2 = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus2FlagID>( unpacker );
    PercentEngineLoad = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericPercentOfRange>( unpacker );
    PercentEngineTorque = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericPercentOfRange>( unpacker );
    return true;
}
bool NMEA2000Protocol::EngineParametersDynamic::operator==( const NMEA2000Protocol::EngineParametersDynamic& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EngineInstance == other.EngineInstance);
    isEqual = isEqual && (this->EngineOilPressure == other.EngineOilPressure);
    isEqual = isEqual && (this->EngineOilTemperature == other.EngineOilTemperature);
    isEqual = isEqual && (this->EngineTemperature == other.EngineTemperature);
    isEqual = isEqual && (this->AlternatorPotential == other.AlternatorPotential);
    isEqual = isEqual && (this->FuelRate == other.FuelRate);
    isEqual = isEqual && (this->TotalEngineHours == other.TotalEngineHours);
    isEqual = isEqual && (this->EngineCoolantPressure == other.EngineCoolantPressure);
    isEqual = isEqual && (this->FuelPressure == other.FuelPressure);
    isEqual = isEqual && (this->EngineDiscreteStatus1 == other.EngineDiscreteStatus1);
    isEqual = isEqual && (this->EngineDiscreteStatus2 == other.EngineDiscreteStatus2);
    isEqual = isEqual && (this->PercentEngineLoad == other.PercentEngineLoad);
    isEqual = isEqual && (this->PercentEngineTorque == other.PercentEngineTorque);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This PGN provides latitude and longitude referenced to WGS84.
//  Being defined as a single frame message, as opposed to other PGNs that include
//  latitude and longitude and are defined as fast or multi-packet, this PGN lends
//  itself to being transmitted more frequently without using up excessive bandwidth
//  on the bus for the benefit of receiving equipment that may require rapid position
//  updates.: 0x1f801
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::PositionRapidUpdate::PositionRapidUpdate(HamJet::Types::NMEA2000Types::LatitudeWGS84 latitude, HamJet::Types::NMEA2000Types::LongitudeWGS84 longitude)
{
    Latitude = latitude;
    Longitude = longitude;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::PositionRapidUpdate::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Latitude, packer );
        HamJet::Types::PackInto( Longitude, packer );
        static_assert( ( 64 % 8 ) == 0, "PositionRapidUpdate: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::PositionRapidUpdate::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Latitude = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::LatitudeWGS84>( unpacker );
    Longitude = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::LongitudeWGS84>( unpacker );
    return true;
}
bool NMEA2000Protocol::PositionRapidUpdate::operator==( const NMEA2000Protocol::PositionRapidUpdate& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Latitude == other.Latitude);
    isEqual = isEqual && (this->Longitude == other.Longitude);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This PGN is a single frame PGN that provides Course Over Ground (COG) and Speed Over Ground (SOG).
//  Being a single frame message, as opposed to other PGNs that include COG and SOG and are defined as multi-packet,
//  this PGN lends itself to being transmitted more frequently, without using up excessive bandwidth on the bus.
//  This may be of benefit to receiving equipment requiring rapid COG and SOG updates.: 0x1f802
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::COGandSOGRapidUpdate::COGandSOGRapidUpdate(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::DirectionReference cogreference, HamJet::Types::NMEA2000Types::CourseOverGround courseoverground, HamJet::Types::NMEA2000Types::GenericSpeed speedoverground)
{
    SequenceID = sequenceid;
    COGReference = cogreference;
    CourseOverGround = courseoverground;
    SpeedOverGround = speedoverground;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::COGandSOGRapidUpdate::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( SequenceID, packer );
        HamJet::Types::PackInto( COGReference, packer );
        // 6 bit fill
        packer.Add( 0xFFFFFFFFuL, 6 );
        HamJet::Types::PackInto( CourseOverGround, packer );
        HamJet::Types::PackInto( SpeedOverGround, packer );
        static_assert( ( 48 % 8 ) == 0, "COGandSOGRapidUpdate: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::COGandSOGRapidUpdate::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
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

    SequenceID = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::SequenceID>( unpacker );
    COGReference = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DirectionReference>( unpacker );
    // 6 bit fill
    unpacker.Skip(6);
    CourseOverGround = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::CourseOverGround>( unpacker );
    SpeedOverGround = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericSpeed>( unpacker );
    return true;
}
bool NMEA2000Protocol::COGandSOGRapidUpdate::operator==( const NMEA2000Protocol::COGandSOGRapidUpdate& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->SequenceID == other.SequenceID);
    isEqual = isEqual && (this->COGReference == other.COGReference);
    isEqual = isEqual && (this->CourseOverGround == other.CourseOverGround);
    isEqual = isEqual && (this->SpeedOverGround == other.SpeedOverGround);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This PGN conveys a comprehensive set of Global Navigation Satellite System (GNSS) parameters,
//  including position information. Equipment transmitting this PGN would typically also transmit PGN 129025 (Position, Rapid Update).
//  The sequence ID may be used to synchronise the data with data from other PGNs originating from the same source.
//  For example, a GPS chart plotter with integrated depth finder might output both PGN 128009 and PGN 129545 (water depth)
//  for each position.: 0x1f805
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::GNSSPositionData::GNSSPositionData(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::GenericDate positiondate, HamJet::Types::NMEA2000Types::GenericTimeOfDay positiontime, HamJet::Types::NMEA2000Types::LatitudeExtendedResolution latitude, HamJet::Types::NMEA2000Types::LongitudeExtendedResolution longitude, HamJet::Types::NMEA2000Types::AltitudeExtendedResolution altitude, HamJet::Types::NMEA2000Types::TypeOfSystem typeofsystem, HamJet::Types::NMEA2000Types::QualityGNSS methodgnss, HamJet::Types::NMEA2000Types::GNSSIntegrity integrity, HamJet::Types::NMEA2000Types::GenericCounterShort numberofsvs, HamJet::Types::NMEA2000Types::DOP hdop, HamJet::Types::NMEA2000Types::DOP pdop, HamJet::Types::NMEA2000Types::GeoidalSeparation geoidalseparation, HamJet::Types::NMEA2000Types::GenericCounterShort numberofreferencestations)
{
    SequenceID = sequenceid;
    Positiondate = positiondate;
    PositionTime = positiontime;
    Latitude = latitude;
    Longitude = longitude;
    Altitude = altitude;
    TypeOfSystem = typeofsystem;
    MethodGNSS = methodgnss;
    Integrity = integrity;
    NumberOfSVs = numberofsvs;
    HDOP = hdop;
    PDOP = pdop;
    GeoidalSeparation = geoidalseparation;
    NumberOfReferenceStations = numberofreferencestations;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::GNSSPositionData::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( SequenceID, packer );
        HamJet::Types::PackInto( Positiondate, packer );
        HamJet::Types::PackInto( PositionTime, packer );
        HamJet::Types::PackInto( Latitude, packer );
        HamJet::Types::PackInto( Longitude, packer );
        HamJet::Types::PackInto( Altitude, packer );
        HamJet::Types::PackInto( TypeOfSystem, packer );
        HamJet::Types::PackInto( MethodGNSS, packer );
        HamJet::Types::PackInto( Integrity, packer );
        // 6 bit fill
        packer.Add( 0xFFFFFFFFuL, 6 );
        HamJet::Types::PackInto( NumberOfSVs, packer );
        HamJet::Types::PackInto( HDOP, packer );
        HamJet::Types::PackInto( PDOP, packer );
        HamJet::Types::PackInto( GeoidalSeparation, packer );
        HamJet::Types::PackInto( NumberOfReferenceStations, packer );
        static_assert( ( 344 % 8 ) == 0, "GNSSPositionData: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::GNSSPositionData::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 43 )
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

    SequenceID = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::SequenceID>( unpacker );
    Positiondate = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericDate>( unpacker );
    PositionTime = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericTimeOfDay>( unpacker );
    Latitude = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::LatitudeExtendedResolution>( unpacker );
    Longitude = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::LongitudeExtendedResolution>( unpacker );
    Altitude = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::AltitudeExtendedResolution>( unpacker );
    TypeOfSystem = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::TypeOfSystem>( unpacker );
    MethodGNSS = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::QualityGNSS>( unpacker );
    Integrity = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GNSSIntegrity>( unpacker );
    // 6 bit fill
    unpacker.Skip(6);
    NumberOfSVs = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericCounterShort>( unpacker );
    HDOP = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DOP>( unpacker );
    PDOP = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DOP>( unpacker );
    GeoidalSeparation = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GeoidalSeparation>( unpacker );
    NumberOfReferenceStations = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericCounterShort>( unpacker );
    return true;
}
bool NMEA2000Protocol::GNSSPositionData::operator==( const NMEA2000Protocol::GNSSPositionData& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->SequenceID == other.SequenceID);
    isEqual = isEqual && (this->Positiondate == other.Positiondate);
    isEqual = isEqual && (this->PositionTime == other.PositionTime);
    isEqual = isEqual && (this->Latitude == other.Latitude);
    isEqual = isEqual && (this->Longitude == other.Longitude);
    isEqual = isEqual && (this->Altitude == other.Altitude);
    isEqual = isEqual && (this->TypeOfSystem == other.TypeOfSystem);
    isEqual = isEqual && (this->MethodGNSS == other.MethodGNSS);
    isEqual = isEqual && (this->Integrity == other.Integrity);
    isEqual = isEqual && (this->NumberOfSVs == other.NumberOfSVs);
    isEqual = isEqual && (this->HDOP == other.HDOP);
    isEqual = isEqual && (this->PDOP == other.PDOP);
    isEqual = isEqual && (this->GeoidalSeparation == other.GeoidalSeparation);
    isEqual = isEqual && (this->NumberOfReferenceStations == other.NumberOfReferenceStations);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This PGN provides the magnitude of position error perpendicular to the desired course.
//  Definitions of Navigation Terminated Status Pair:
//  No: Normal
//  Yes: Last PGN when Navigation was terminated
//  Error: Navigation Error
//  Unavailable: Flag not supported: 0x1f903
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::CrossTrackError::CrossTrackError(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::ModeData xtemode, HamJet::Types::NMEA2000Types::GenericStatusPair navigationterminated, HamJet::Types::NMEA2000Types::XTE xte)
{
    SequenceID = sequenceid;
    XTEMode = xtemode;
    NavigationTerminated = navigationterminated;
    XTE = xte;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::CrossTrackError::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( SequenceID, packer );
        HamJet::Types::PackInto( XTEMode, packer );
        // 2 bit fill
        packer.Add( 0xFFFFFFFFuL, 2 );
        HamJet::Types::PackInto( NavigationTerminated, packer );
        HamJet::Types::PackInto( XTE, packer );
        static_assert( ( 48 % 8 ) == 0, "CrossTrackError: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::CrossTrackError::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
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

    SequenceID = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::SequenceID>( unpacker );
    XTEMode = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::ModeData>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    NavigationTerminated = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericStatusPair>( unpacker );
    XTE = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::XTE>( unpacker );
    return true;
}
bool NMEA2000Protocol::CrossTrackError::operator==( const NMEA2000Protocol::CrossTrackError& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->SequenceID == other.SequenceID);
    isEqual = isEqual && (this->XTEMode == other.XTEMode);
    isEqual = isEqual && (this->NavigationTerminated == other.NavigationTerminated);
    isEqual = isEqual && (this->XTE == other.XTE);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This PGN provides essential navigation data for following a route. Transmissions
//  will originate from products that can create and manage routes using way-points. This information
//  is intended for navigational repeaters.
//  Transmission intervals should be aligned to latitude and longitude update rates.: 0x1f904
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::NavigationData::NavigationData(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::DistanceUnsigned distancetodestinationwaypoint, HamJet::Types::NMEA2000Types::DirectionReference coursebearingreference, HamJet::Types::NMEA2000Types::GenericStatusPair perpendicularcrossed, HamJet::Types::NMEA2000Types::GenericStatusPair arrivalcircleentered, HamJet::Types::NMEA2000Types::CalculationType calculationtype, HamJet::Types::NMEA2000Types::GenericTimeOfDay etatime, HamJet::Types::NMEA2000Types::GenericDate etadate, HamJet::Types::NMEA2000Types::Bearing bearingorigintodestinationwaypoint, HamJet::Types::NMEA2000Types::Bearing bearingpositiontodestinationwaypoint, HamJet::Types::NMEA2000Types::GenericNumericIDLarge originwaypointnumber, HamJet::Types::NMEA2000Types::GenericNumericIDLarge destinationwaypointnumber, HamJet::Types::NMEA2000Types::LatitudeWGS84 destinationwaypointlatitude, HamJet::Types::NMEA2000Types::LongitudeWGS84 destinationwaypointlongitude, HamJet::Types::NMEA2000Types::GenericSpeedSignedLarge waypointclosingvelocity)
{
    SequenceID = sequenceid;
    DistanceToDestinationWaypoint = distancetodestinationwaypoint;
    CourseBearingReference = coursebearingreference;
    PerpendicularCrossed = perpendicularcrossed;
    ArrivalCircleEntered = arrivalcircleentered;
    CalculationType = calculationtype;
    ETATime = etatime;
    ETADate = etadate;
    BearingOriginToDestinationWaypoint = bearingorigintodestinationwaypoint;
    BearingPositionToDestinationWaypoint = bearingpositiontodestinationwaypoint;
    OriginWaypointNumber = originwaypointnumber;
    DestinationWaypointNumber = destinationwaypointnumber;
    DestinationWaypointLatitude = destinationwaypointlatitude;
    DestinationWaypointLongitude = destinationwaypointlongitude;
    WaypointClosingVelocity = waypointclosingvelocity;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::NavigationData::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( SequenceID, packer );
        HamJet::Types::PackInto( DistanceToDestinationWaypoint, packer );
        HamJet::Types::PackInto( CourseBearingReference, packer );
        HamJet::Types::PackInto( PerpendicularCrossed, packer );
        HamJet::Types::PackInto( ArrivalCircleEntered, packer );
        HamJet::Types::PackInto( CalculationType, packer );
        HamJet::Types::PackInto( ETATime, packer );
        HamJet::Types::PackInto( ETADate, packer );
        HamJet::Types::PackInto( BearingOriginToDestinationWaypoint, packer );
        HamJet::Types::PackInto( BearingPositionToDestinationWaypoint, packer );
        HamJet::Types::PackInto( OriginWaypointNumber, packer );
        HamJet::Types::PackInto( DestinationWaypointNumber, packer );
        HamJet::Types::PackInto( DestinationWaypointLatitude, packer );
        HamJet::Types::PackInto( DestinationWaypointLongitude, packer );
        HamJet::Types::PackInto( WaypointClosingVelocity, packer );
        static_assert( ( 272 % 8 ) == 0, "NavigationData: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::NavigationData::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 34 )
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

    SequenceID = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::SequenceID>( unpacker );
    DistanceToDestinationWaypoint = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DistanceUnsigned>( unpacker );
    CourseBearingReference = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DirectionReference>( unpacker );
    PerpendicularCrossed = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericStatusPair>( unpacker );
    ArrivalCircleEntered = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericStatusPair>( unpacker );
    CalculationType = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::CalculationType>( unpacker );
    ETATime = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericTimeOfDay>( unpacker );
    ETADate = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericDate>( unpacker );
    BearingOriginToDestinationWaypoint = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::Bearing>( unpacker );
    BearingPositionToDestinationWaypoint = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::Bearing>( unpacker );
    OriginWaypointNumber = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericNumericIDLarge>( unpacker );
    DestinationWaypointNumber = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericNumericIDLarge>( unpacker );
    DestinationWaypointLatitude = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::LatitudeWGS84>( unpacker );
    DestinationWaypointLongitude = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::LongitudeWGS84>( unpacker );
    WaypointClosingVelocity = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericSpeedSignedLarge>( unpacker );
    return true;
}
bool NMEA2000Protocol::NavigationData::operator==( const NMEA2000Protocol::NavigationData& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->SequenceID == other.SequenceID);
    isEqual = isEqual && (this->DistanceToDestinationWaypoint == other.DistanceToDestinationWaypoint);
    isEqual = isEqual && (this->CourseBearingReference == other.CourseBearingReference);
    isEqual = isEqual && (this->PerpendicularCrossed == other.PerpendicularCrossed);
    isEqual = isEqual && (this->ArrivalCircleEntered == other.ArrivalCircleEntered);
    isEqual = isEqual && (this->CalculationType == other.CalculationType);
    isEqual = isEqual && (this->ETATime == other.ETATime);
    isEqual = isEqual && (this->ETADate == other.ETADate);
    isEqual = isEqual && (this->BearingOriginToDestinationWaypoint == other.BearingOriginToDestinationWaypoint);
    isEqual = isEqual && (this->BearingPositionToDestinationWaypoint == other.BearingPositionToDestinationWaypoint);
    isEqual = isEqual && (this->OriginWaypointNumber == other.OriginWaypointNumber);
    isEqual = isEqual && (this->DestinationWaypointNumber == other.DestinationWaypointNumber);
    isEqual = isEqual && (this->DestinationWaypointLatitude == other.DestinationWaypointLatitude);
    isEqual = isEqual && (this->DestinationWaypointLongitude == other.DestinationWaypointLongitude);
    isEqual = isEqual && (this->WaypointClosingVelocity == other.WaypointClosingVelocity);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  The Set and Drift effect on the Vessel is the direction and the speed of a current. The Course and Speed (through water) vector
//  added to the Set and Drift vector is the COG and SOG vector. The bearings may be True or Magnetic referenced.
//  When Set and Drift is calculated from data from a GPS, a compass and a speed log, the Set and Drift estimate will be influenced by
//  current, weather and anything that sets the ship off from the intended Course.
//  The Sequence ID may be used to tie the data to time, position, sample number: 0x1f90b
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::SetandDriftRapidUpdate::SetandDriftRapidUpdate(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::DirectionReference setreference, HamJet::Types::NMEA2000Types::CurrentFlowDirection set, HamJet::Types::NMEA2000Types::GenericSpeed drift)
{
    SequenceID = sequenceid;
    SetReference = setreference;
    Set = set;
    Drift = drift;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::SetandDriftRapidUpdate::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( SequenceID, packer );
        HamJet::Types::PackInto( SetReference, packer );
        // 6 bit fill
        packer.Add( 0xFFFFFFFFuL, 6 );
        HamJet::Types::PackInto( Set, packer );
        HamJet::Types::PackInto( Drift, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "SetandDriftRapidUpdate: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::SetandDriftRapidUpdate::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    SequenceID = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::SequenceID>( unpacker );
    SetReference = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DirectionReference>( unpacker );
    // 6 bit fill
    unpacker.Skip(6);
    Set = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::CurrentFlowDirection>( unpacker );
    Drift = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::GenericSpeed>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool NMEA2000Protocol::SetandDriftRapidUpdate::operator==( const NMEA2000Protocol::SetandDriftRapidUpdate& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->SequenceID == other.SequenceID);
    isEqual = isEqual && (this->SetReference == other.SetReference);
    isEqual = isEqual && (this->Set == other.Set);
    isEqual = isEqual && (this->Drift == other.Drift);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This PGN provides a single transmission containing GNSS status and dilution of precision components (DOP) that indicate the
//  contribution of satellite geometry to the overall positioning error. There are three DOP parameters reported, horizontal (HDOP),
//  Vertical (VDOP) and time (TDOP).: 0x1fa03
//////////////////////////////////////////////////////////////////////////////

NMEA2000Protocol::GNSSDOPs::GNSSDOPs(HamJet::Types::NMEA2000Types::SequenceID sequenceid, HamJet::Types::NMEA2000Types::ModeGNSS setmode, HamJet::Types::NMEA2000Types::ModeGNSS opmode, HamJet::Types::NMEA2000Types::DOP hdop, HamJet::Types::NMEA2000Types::DOP vdop, HamJet::Types::NMEA2000Types::DOP tdop)
{
    SequenceID = sequenceid;
    SetMode = setmode;
    OpMode = opmode;
    HDOP = hdop;
    VDOP = vdop;
    TDOP = tdop;
}

/// Encode the packable struct into a buffer.
///
int32_t NMEA2000Protocol::GNSSDOPs::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( SequenceID, packer );
        HamJet::Types::PackInto( SetMode, packer );
        HamJet::Types::PackInto( OpMode, packer );
        // 2 bit fill
        packer.Add( 0xFFFFFFFFuL, 2 );
        HamJet::Types::PackInto( HDOP, packer );
        HamJet::Types::PackInto( VDOP, packer );
        HamJet::Types::PackInto( TDOP, packer );
        static_assert( ( 64 % 8 ) == 0, "GNSSDOPs: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool NMEA2000Protocol::GNSSDOPs::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    SequenceID = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::SequenceID>( unpacker );
    SetMode = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::ModeGNSS>( unpacker );
    OpMode = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::ModeGNSS>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    HDOP = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DOP>( unpacker );
    VDOP = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DOP>( unpacker );
    TDOP = HamJet::Types::UnpackFrom<HamJet::Types::NMEA2000Types::DOP>( unpacker );
    return true;
}
bool NMEA2000Protocol::GNSSDOPs::operator==( const NMEA2000Protocol::GNSSDOPs& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->SequenceID == other.SequenceID);
    isEqual = isEqual && (this->SetMode == other.SetMode);
    isEqual = isEqual && (this->OpMode == other.OpMode);
    isEqual = isEqual && (this->HDOP == other.HDOP);
    isEqual = isEqual && (this->VDOP == other.VDOP);
    isEqual = isEqual && (this->TDOP == other.TDOP);
    return isEqual;
}



