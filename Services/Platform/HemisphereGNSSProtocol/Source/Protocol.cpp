/// HemisphereGNSS message structures.
///
/// @file   Protocol.cpp
/// @date   11/10/2017
///

// Includes
#include "HemisphereGNSSProtocol/Protocol.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Unpacker.h"

using namespace HamJet::Protocols;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

bool HemisphereGNSSProtocol::GNSSPosition::Decode( const BaseProtocol::HemisphereGNSSFrame& frame )
{
    if ( ID( frame ) != MessageID::GNSSPosition )
    {
        return false;
    }
    else
    {
        // Start the Unpacker at the start of the data, and don't let it run into the Checksum
        const uint8_t* pdata = frame.Data();
        uint32_t dataLength = frame.DataLength();
        HamJet::Data::Utilities::Unpacker unpacker( pdata, dataLength );
        AgeOfDiff = unpacker.GetUInt8();
        NumOfSats = unpacker.GetUInt8();
        unpacker.Skip( GPSWeekBitCount );
        unpacker.Skip( GPSTimeOfWeekBitCount );
        static_assert( LatitudeBitCount == sizeof( double ) * 8, "LatitudeBitCount MUST be sizeof( double ) * 8!" );
        Latitude = unpacker.GetDouble();
        static_assert( LongitudeBitCount == sizeof( double ) * 8, "LongitudeBitCount MUST be sizeof( double ) * 8!" );
        Longitude = unpacker.GetDouble();
        unpacker.Skip( HeightBitCount );
        static_assert( VNorthBitCount == sizeof( float ) * 8, "VNorthBitCount MUST be sizeof( float ) * 8!" );
        VNorth = unpacker.GetFloat();
        static_assert( VEastBitCount == sizeof( float ) * 8, "VEastBitCount MUST be sizeof( float ) * 8!" );
        VEast = unpacker.GetFloat();
        unpacker.Skip( VUpBitCount );
        unpacker.Skip( StdDevResidualBitCount );
        NavMode = static_cast<NavigationMode>( unpacker.Get( NavModeBitCount ) );
        ExtendedAgeOfDiff = unpacker.Get( ExtendedAgeOfDiffBitCount );

        return ( Latitude >= -90.0 ) && ( Latitude <= 90.0 ) &&
            ( Longitude >= -180.0 ) && ( Longitude <= 180.0 ) &&
            ( NumOfSats <= MaxNumberOfSatellites );
    }
}

bool HemisphereGNSSProtocol::GPSDOPs::Decode( const BaseProtocol::HemisphereGNSSFrame& frame )
{
    if ( ID( frame ) != MessageID::GPSDOPs )
    {
        return false;
    }
    else
    {
        const uint8_t* pdata = frame.Data();
        uint32_t dataLength = frame.DataLength();
        HamJet::Data::Utilities::Unpacker unpacker( pdata, dataLength );
        unpacker.Skip( MaskSatsTrackedBitCount );
        unpacker.Skip( MaskSatsUsedBitCount );
        unpacker.Skip( GPSUTCDiffBitCount );
        HDOPTimesTen = unpacker.Get( HDOPTimesTenBitCount );
        unpacker.Skip( VDOPTimesTenBitCount );
        unpacker.Skip( WAASPRNBitmaskBitCount );
        return true;
    }
}
