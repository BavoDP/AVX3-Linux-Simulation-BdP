/// Packing, unpacking and initialisation of structs for Transfluid Protocol.
/// Protocol Version = 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cpp.tmpl -o ./Source/Generated/Protocol.cpp -d ../../Platform/TransfluidTypes/Definitions/Types.xml Definitions/Protocol.xml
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

#include "TransfluidProtocol/ProtocolDefinitions.h"
#include "TransfluidProtocol/Protocol.h"


// Defines & Macros

// Types

// Local functions

using namespace HamJet::Protocols;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Data::Utilities;

bool HamJet::Protocols::TransfluidProtocol::IsFastPacketPGN( PGNumber PGN )
{
    // We could use a switch here but we need multiple PGNs in the PGNumber enum with the same value:
    if (PGN == PGNDrivetrainControlRequestTF)
    {
        return false;
    }
    if (PGN == PGNDrivetrainControlRequestHJ)
    {
        return false;
    }
    if (PGN == PGNDrivetrainControl)
    {
        return false;
    }
    if (PGN == PGNHeartbeat)
    {
        return false;
    }
    if (PGN == PGNControlFeedbackPort)
    {
        return false;
    }
    if (PGN == PGNControlFeedbackStarboard)
    {
        return false;
    }
    if (PGN == PGNThrottleAttenuationPort)
    {
        return false;
    }
    if (PGN == PGNThrottleAttenuationStarboard)
    {
        return false;
    }
    // default:
    return false;
}

//////////////////////////////////////////////////////////////////////////////
//  : 0x181
//////////////////////////////////////////////////////////////////////////////

TransfluidProtocol::DrivetrainControlRequestTF::DrivetrainControlRequestTF(bool stationcommand, bool stationwarm, bool stationcommandrequest, bool synchronised, bool stationactive, HamJet::Types::TransfluidTypes::GearState portgear, HamJet::Types::TransfluidTypes::Percent portthrottle, HamJet::Types::TransfluidTypes::GearState starboardgear, HamJet::Types::TransfluidTypes::Percent starboardthrottle)
{
    StationCommand = stationcommand;
    StationWarm = stationwarm;
    StationCommandRequest = stationcommandrequest;
    Synchronised = synchronised;
    StationActive = stationactive;
    PortGear = portgear;
    PortThrottle = portthrottle;
    StarboardGear = starboardgear;
    StarboardThrottle = starboardthrottle;
}

/// Encode the packable struct into a buffer.
///
int32_t TransfluidProtocol::DrivetrainControlRequestTF::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<bool, 1>( StationCommand, packer );
        HamJet::Types::PackInto<bool, 1>( StationWarm, packer );
        HamJet::Types::PackInto<bool, 1>( StationCommandRequest, packer );
        HamJet::Types::PackInto<bool, 1>( Synchronised, packer );
        // 2 bit fill
        packer.Add( 0, 2 );
        HamJet::Types::PackInto<bool, 1>( StationActive, packer );
        // 1 bit fill
        packer.Add( 0, 1 );
        HamJet::Types::PackInto( PortGear, packer );
        HamJet::Types::PackInto( PortThrottle, packer );
        // 8 bit fill
        packer.Add( 0, 8 );
        HamJet::Types::PackInto( StarboardGear, packer );
        HamJet::Types::PackInto( StarboardThrottle, packer );
        // 8 bit fill
        packer.Add( 0, 8 );
        static_assert( ( 56 % 8 ) == 0, "DrivetrainControlRequestTF: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool TransfluidProtocol::DrivetrainControlRequestTF::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 7 )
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

    StationCommand = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    StationWarm = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    StationCommandRequest = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    Synchronised = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    StationActive = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 1 bit fill
    unpacker.Skip(1);
    PortGear = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::GearState>( unpacker );
    PortThrottle = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::Percent>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    StarboardGear = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::GearState>( unpacker );
    StarboardThrottle = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::Percent>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    return true;
}
bool TransfluidProtocol::DrivetrainControlRequestTF::operator==( const TransfluidProtocol::DrivetrainControlRequestTF& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->StationCommand == other.StationCommand);
    isEqual = isEqual && (this->StationWarm == other.StationWarm);
    isEqual = isEqual && (this->StationCommandRequest == other.StationCommandRequest);
    isEqual = isEqual && (this->Synchronised == other.Synchronised);
    isEqual = isEqual && (this->StationActive == other.StationActive);
    isEqual = isEqual && (this->PortGear == other.PortGear);
    isEqual = isEqual && (this->PortThrottle == other.PortThrottle);
    isEqual = isEqual && (this->StarboardGear == other.StarboardGear);
    isEqual = isEqual && (this->StarboardThrottle == other.StarboardThrottle);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0x282
//////////////////////////////////////////////////////////////////////////////

TransfluidProtocol::DrivetrainControlRequestHJ::DrivetrainControlRequestHJ(bool stationcommand, bool stationwarm, bool stationcommandrequest, bool synchronised, bool stationactive, HamJet::Types::TransfluidTypes::GearState portgear, HamJet::Types::TransfluidTypes::Percent portthrottle, HamJet::Types::TransfluidTypes::GearState starboardgear, HamJet::Types::TransfluidTypes::Percent starboardthrottle)
{
    StationCommand = stationcommand;
    StationWarm = stationwarm;
    StationCommandRequest = stationcommandrequest;
    Synchronised = synchronised;
    StationActive = stationactive;
    PortGear = portgear;
    PortThrottle = portthrottle;
    StarboardGear = starboardgear;
    StarboardThrottle = starboardthrottle;
}

/// Encode the packable struct into a buffer.
///
int32_t TransfluidProtocol::DrivetrainControlRequestHJ::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<bool, 1>( StationCommand, packer );
        HamJet::Types::PackInto<bool, 1>( StationWarm, packer );
        HamJet::Types::PackInto<bool, 1>( StationCommandRequest, packer );
        HamJet::Types::PackInto<bool, 1>( Synchronised, packer );
        // 2 bit fill
        packer.Add( 0, 2 );
        HamJet::Types::PackInto<bool, 1>( StationActive, packer );
        // 1 bit fill
        packer.Add( 0, 1 );
        HamJet::Types::PackInto( PortGear, packer );
        HamJet::Types::PackInto( PortThrottle, packer );
        // 8 bit fill
        packer.Add( 0, 8 );
        HamJet::Types::PackInto( StarboardGear, packer );
        HamJet::Types::PackInto( StarboardThrottle, packer );
        // 8 bit fill
        packer.Add( 0, 8 );
        static_assert( ( 56 % 8 ) == 0, "DrivetrainControlRequestHJ: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool TransfluidProtocol::DrivetrainControlRequestHJ::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 7 )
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

    StationCommand = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    StationWarm = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    StationCommandRequest = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    Synchronised = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    StationActive = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 1 bit fill
    unpacker.Skip(1);
    PortGear = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::GearState>( unpacker );
    PortThrottle = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::Percent>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    StarboardGear = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::GearState>( unpacker );
    StarboardThrottle = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::Percent>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    return true;
}
bool TransfluidProtocol::DrivetrainControlRequestHJ::operator==( const TransfluidProtocol::DrivetrainControlRequestHJ& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->StationCommand == other.StationCommand);
    isEqual = isEqual && (this->StationWarm == other.StationWarm);
    isEqual = isEqual && (this->StationCommandRequest == other.StationCommandRequest);
    isEqual = isEqual && (this->Synchronised == other.Synchronised);
    isEqual = isEqual && (this->StationActive == other.StationActive);
    isEqual = isEqual && (this->PortGear == other.PortGear);
    isEqual = isEqual && (this->PortThrottle == other.PortThrottle);
    isEqual = isEqual && (this->StarboardGear == other.StarboardGear);
    isEqual = isEqual && (this->StarboardThrottle == other.StarboardThrottle);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0x182
//////////////////////////////////////////////////////////////////////////////

TransfluidProtocol::DrivetrainControl::DrivetrainControl(bool stationcommand, bool stationwarm, bool synchronised, bool stationactive, HamJet::Types::TransfluidTypes::GearState portgear, HamJet::Types::TransfluidTypes::Percent portthrottle, bool generationmode, bool boostmode, HamJet::Types::TransfluidTypes::GearState starboardgear, HamJet::Types::TransfluidTypes::Percent starboardthrottle, bool electricmode, bool dieselmode)
{
    StationCommand = stationcommand;
    StationWarm = stationwarm;
    Synchronised = synchronised;
    StationActive = stationactive;
    PortGear = portgear;
    PortThrottle = portthrottle;
    GenerationMode = generationmode;
    BoostMode = boostmode;
    StarboardGear = starboardgear;
    StarboardThrottle = starboardthrottle;
    ElectricMode = electricmode;
    DieselMode = dieselmode;
}

/// Encode the packable struct into a buffer.
///
int32_t TransfluidProtocol::DrivetrainControl::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<bool, 1>( StationCommand, packer );
        HamJet::Types::PackInto<bool, 1>( StationWarm, packer );
        // 1 bit fill
        packer.Add( 0, 1 );
        HamJet::Types::PackInto<bool, 1>( Synchronised, packer );
        // 2 bit fill
        packer.Add( 0, 2 );
        HamJet::Types::PackInto<bool, 1>( StationActive, packer );
        // 1 bit fill
        packer.Add( 0, 1 );
        HamJet::Types::PackInto( PortGear, packer );
        HamJet::Types::PackInto( PortThrottle, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto<bool, 1>( GenerationMode, packer );
        HamJet::Types::PackInto<bool, 1>( BoostMode, packer );
        // 2 bit fill
        packer.Add( 0, 2 );
        HamJet::Types::PackInto( StarboardGear, packer );
        HamJet::Types::PackInto( StarboardThrottle, packer );
        // 8 bit fill
        packer.Add( 0, 8 );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto<bool, 1>( ElectricMode, packer );
        HamJet::Types::PackInto<bool, 1>( DieselMode, packer );
        // 2 bit fill
        packer.Add( 0, 2 );
        static_assert( ( 64 % 8 ) == 0, "DrivetrainControl: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool TransfluidProtocol::DrivetrainControl::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    StationCommand = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    StationWarm = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 1 bit fill
    unpacker.Skip(1);
    Synchronised = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    StationActive = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 1 bit fill
    unpacker.Skip(1);
    PortGear = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::GearState>( unpacker );
    PortThrottle = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::Percent>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    GenerationMode = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    BoostMode = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    StarboardGear = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::GearState>( unpacker );
    StarboardThrottle = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::Percent>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    // 4 bit fill
    unpacker.Skip(4);
    ElectricMode = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    DieselMode = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    return true;
}
bool TransfluidProtocol::DrivetrainControl::operator==( const TransfluidProtocol::DrivetrainControl& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->StationCommand == other.StationCommand);
    isEqual = isEqual && (this->StationWarm == other.StationWarm);
    isEqual = isEqual && (this->Synchronised == other.Synchronised);
    isEqual = isEqual && (this->StationActive == other.StationActive);
    isEqual = isEqual && (this->PortGear == other.PortGear);
    isEqual = isEqual && (this->PortThrottle == other.PortThrottle);
    isEqual = isEqual && (this->GenerationMode == other.GenerationMode);
    isEqual = isEqual && (this->BoostMode == other.BoostMode);
    isEqual = isEqual && (this->StarboardGear == other.StarboardGear);
    isEqual = isEqual && (this->StarboardThrottle == other.StarboardThrottle);
    isEqual = isEqual && (this->ElectricMode == other.ElectricMode);
    isEqual = isEqual && (this->DieselMode == other.DieselMode);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0x702
//////////////////////////////////////////////////////////////////////////////

TransfluidProtocol::Heartbeat::Heartbeat(HamJet::Types::TransfluidTypes::HeartbeatStatus status)
{
    Status = status;
}

/// Encode the packable struct into a buffer.
///
int32_t TransfluidProtocol::Heartbeat::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Status, packer );
        static_assert( ( 8 % 8 ) == 0, "Heartbeat: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool TransfluidProtocol::Heartbeat::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Status = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::HeartbeatStatus>( unpacker );
    return true;
}
bool TransfluidProtocol::Heartbeat::operator==( const TransfluidProtocol::Heartbeat& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Status == other.Status);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0x387
//////////////////////////////////////////////////////////////////////////////

TransfluidProtocol::ControlFeedbackPort::ControlFeedbackPort(HamJet::Types::TransfluidTypes::DriveMode drivemode, bool dieselmodeavailable, bool electricmodeavailable, bool boostmodeavailable, bool generationmodeavailable, HamJet::Types::TransfluidTypes::RPM rpmoutput)
{
    DriveMode = drivemode;
    DieselModeAvailable = dieselmodeavailable;
    ElectricModeAvailable = electricmodeavailable;
    BoostModeAvailable = boostmodeavailable;
    GenerationModeAvailable = generationmodeavailable;
    RPMOutput = rpmoutput;
}

/// Encode the packable struct into a buffer.
///
int32_t TransfluidProtocol::ControlFeedbackPort::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( DriveMode, packer );
        HamJet::Types::PackInto<bool, 1>( DieselModeAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( ElectricModeAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( BoostModeAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( GenerationModeAvailable, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto( RPMOutput, packer );
        // 32 bit fill
        packer.Add( 0, 32 );
        static_assert( ( 64 % 8 ) == 0, "ControlFeedbackPort: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool TransfluidProtocol::ControlFeedbackPort::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    DriveMode = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::DriveMode>( unpacker );
    DieselModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    ElectricModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    BoostModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    GenerationModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    RPMOutput = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::RPM>( unpacker );
    // 32 bit fill
    unpacker.Skip(32);
    return true;
}
bool TransfluidProtocol::ControlFeedbackPort::operator==( const TransfluidProtocol::ControlFeedbackPort& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->DriveMode == other.DriveMode);
    isEqual = isEqual && (this->DieselModeAvailable == other.DieselModeAvailable);
    isEqual = isEqual && (this->ElectricModeAvailable == other.ElectricModeAvailable);
    isEqual = isEqual && (this->BoostModeAvailable == other.BoostModeAvailable);
    isEqual = isEqual && (this->GenerationModeAvailable == other.GenerationModeAvailable);
    isEqual = isEqual && (this->RPMOutput == other.RPMOutput);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0x388
//////////////////////////////////////////////////////////////////////////////

TransfluidProtocol::ControlFeedbackStarboard::ControlFeedbackStarboard(HamJet::Types::TransfluidTypes::DriveMode drivemode, bool dieselmodeavailable, bool electricmodeavailable, bool boostmodeavailable, bool generationmodeavailable, HamJet::Types::TransfluidTypes::RPM rpmoutput)
{
    DriveMode = drivemode;
    DieselModeAvailable = dieselmodeavailable;
    ElectricModeAvailable = electricmodeavailable;
    BoostModeAvailable = boostmodeavailable;
    GenerationModeAvailable = generationmodeavailable;
    RPMOutput = rpmoutput;
}

/// Encode the packable struct into a buffer.
///
int32_t TransfluidProtocol::ControlFeedbackStarboard::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( DriveMode, packer );
        HamJet::Types::PackInto<bool, 1>( DieselModeAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( ElectricModeAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( BoostModeAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( GenerationModeAvailable, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto( RPMOutput, packer );
        // 32 bit fill
        packer.Add( 0, 32 );
        static_assert( ( 64 % 8 ) == 0, "ControlFeedbackStarboard: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool TransfluidProtocol::ControlFeedbackStarboard::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    DriveMode = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::DriveMode>( unpacker );
    DieselModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    ElectricModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    BoostModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    GenerationModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    RPMOutput = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::RPM>( unpacker );
    // 32 bit fill
    unpacker.Skip(32);
    return true;
}
bool TransfluidProtocol::ControlFeedbackStarboard::operator==( const TransfluidProtocol::ControlFeedbackStarboard& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->DriveMode == other.DriveMode);
    isEqual = isEqual && (this->DieselModeAvailable == other.DieselModeAvailable);
    isEqual = isEqual && (this->ElectricModeAvailable == other.ElectricModeAvailable);
    isEqual = isEqual && (this->BoostModeAvailable == other.BoostModeAvailable);
    isEqual = isEqual && (this->GenerationModeAvailable == other.GenerationModeAvailable);
    isEqual = isEqual && (this->RPMOutput == other.RPMOutput);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0x183
//////////////////////////////////////////////////////////////////////////////

TransfluidProtocol::ThrottleAttenuationPort::ThrottleAttenuationPort(HamJet::Types::TransfluidTypes::Percent attenuation)
{
    Attenuation = attenuation;
}

/// Encode the packable struct into a buffer.
///
int32_t TransfluidProtocol::ThrottleAttenuationPort::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Attenuation, packer );
        static_assert( ( 8 % 8 ) == 0, "ThrottleAttenuationPort: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool TransfluidProtocol::ThrottleAttenuationPort::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Attenuation = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::Percent>( unpacker );
    return true;
}
bool TransfluidProtocol::ThrottleAttenuationPort::operator==( const TransfluidProtocol::ThrottleAttenuationPort& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Attenuation == other.Attenuation);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0x184
//////////////////////////////////////////////////////////////////////////////

TransfluidProtocol::ThrottleAttenuationStarboard::ThrottleAttenuationStarboard(HamJet::Types::TransfluidTypes::Percent attenuation)
{
    Attenuation = attenuation;
}

/// Encode the packable struct into a buffer.
///
int32_t TransfluidProtocol::ThrottleAttenuationStarboard::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Attenuation, packer );
        static_assert( ( 8 % 8 ) == 0, "ThrottleAttenuationStarboard: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool TransfluidProtocol::ThrottleAttenuationStarboard::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Attenuation = HamJet::Types::UnpackFrom<HamJet::Types::TransfluidTypes::Percent>( unpacker );
    return true;
}
bool TransfluidProtocol::ThrottleAttenuationStarboard::operator==( const TransfluidProtocol::ThrottleAttenuationStarboard& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Attenuation == other.Attenuation);
    return isEqual;
}



