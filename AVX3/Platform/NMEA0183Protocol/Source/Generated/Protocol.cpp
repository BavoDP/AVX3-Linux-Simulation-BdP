/// Packing, unpacking and initialisation of structs for NMEA0183 Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ./Templates/Protocol.cpp.tmpl -o Source/Generated/Protocol.cpp -d ../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml Definitions/Protocol.xml
///


// Includes

#include <stdint.h>
#include <string.h>

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Math/Math.h"
#include "BaseProtocol/NMEA0183Codec.h"

#include "NMEA0183Protocol/ProtocolDefinitions.h"
#include "NMEA0183Protocol/Protocol.h"


// Defines & Macros

// Types

// Local functions

using namespace HamJet::Protocols;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::RTE::Math;
using HamJet::RTE::Utilities::StringHelper;

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::DatumReference::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::DatumReference::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}

NMEA0183Protocol::GPSPositionAndFixData::GPSPositionAndFixData(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::AngleDegreesLong latitude, HamJet::Types::NMEA0183Types::CardinalDirection latitudens, HamJet::Types::NMEA0183Types::AngleDegreesLong longitude, HamJet::Types::NMEA0183Types::CardinalDirection longitudeew, HamJet::Types::NMEA0183Types::GPSQuality gpsquality, uint8_t numberofsatellites, HamJet::Types::NMEA0183Types::PercentageUnipolar hdop, HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong orthometricheight, HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong geoidseperation, uint32_t ageofdiffgps, uint16_t referencestationid)
{
    UTCTime = utctime;
    Latitude = latitude;
    LatitudeNS = latitudens;
    Longitude = longitude;
    LongitudeEW = longitudeew;
    GPSQuality = gpsquality;
    NumberOfSatellites = numberofsatellites;
    HDOP = hdop;
    OrthometricHeight = orthometricheight;
    GeoidSeperation = geoidseperation;
    AgeOfDiffGPS = ageofdiffgps;
    ReferencestationID = referencestationid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::GPSPositionAndFixData::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::GPSPositionAndFixData].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*UTC Time', '*Latitude', '*Latitude NS', '*Longitude', '*Longitude EW', '*GPS Quality', '*Number Of Satellites', '*HDOP', '*Orthometric Height', 'M', '*Geoid Seperation', 'M', '*Age Of Diff GPS', '*Reference station ID']

        // UTC Time is data member
        if ( HamJet::Types::IsInRange( UTCTime ) )
        {
            dataLength = Convert::TimeInDayToHHMMSSDotSS( data, UTCTime );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Latitude is data member
        if ( HamJet::Types::IsInRange( Latitude ) )
        {
            dataLength = Convert::AngleDegreesLongToDDMMDotMMMMMMM( data, Latitude );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Latitude NS is data member
        if ( HamJet::Types::IsValid( LatitudeNS ) )
        {
            dataLength = Convert::CardinalDirectionToString( data, LatitudeNS );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Longitude is data member
        if ( HamJet::Types::IsInRange( Longitude ) )
        {
            dataLength = Convert::AngleDegreesLongToDDDMMDotMMMMMMM( data, Longitude );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Longitude EW is data member
        if ( HamJet::Types::IsValid( LongitudeEW ) )
        {
            dataLength = Convert::CardinalDirectionToString( data, LongitudeEW );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // GPS Quality is data member
        if ( HamJet::Types::IsValid( GPSQuality ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", GPSQuality );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Number Of Satellites is data member
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", NumberOfSatellites );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        // HDOP is data member
        if ( HamJet::Types::IsInRange( HDOP ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( HDOP ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Orthometric Height is data member
        if ( HamJet::Types::IsInRange( OrthometricHeight ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.2f", Convert::ToFloat( OrthometricHeight ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // M is hard-coded string
        frame.SetNextField( (uint8_t*) "M", 1 );
        // Geoid Seperation is data member
        if ( HamJet::Types::IsInRange( GeoidSeperation ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.2f", Convert::ToFloat( GeoidSeperation ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // M is hard-coded string
        frame.SetNextField( (uint8_t*) "M", 1 );
        // Age Of Diff GPS is data member
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", AgeOfDiffGPS );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        // Reference station ID is data member
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", ReferencestationID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::GPSPositionAndFixData::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::GPSPositionAndFixData) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*UTC Time', '*Latitude', '*Latitude NS', '*Longitude', '*Longitude EW', '*GPS Quality', '*Number Of Satellites', '*HDOP', '*Orthometric Height', 'M', '*Geoid Seperation', 'M', '*Age Of Diff GPS', '*Reference station ID']

    if ( success )
    {
        // UTC Time is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
            }
            else
            {

                success = success && Convert::HHMMSSDotSSToTimeInDay( ( const char* )(pdata + 0), UTCTime );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Latitude is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Latitude = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();
            }
            else
            {

                success = success && Convert::DDMMDotMMMMMMMToAngleDegreesLong( ( const char* )(pdata + 0), Latitude );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Latitude NS is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                LatitudeNS = HamJet::Types::Default<HamJet::Types::NMEA0183Types::CardinalDirection>();
            }
            else
            {

                success = success && Convert::StringToCardinalDirection( ( const char* )(pdata + 0), LatitudeNS );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Longitude is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Longitude = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();
            }
            else
            {

                success = success && Convert::DDDMMDotMMMMMMMToAngleDegreesLong( ( const char* )(pdata + 0), Longitude );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Longitude EW is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                LongitudeEW = HamJet::Types::Default<HamJet::Types::NMEA0183Types::CardinalDirection>();
            }
            else
            {

                success = success && Convert::StringToCardinalDirection( ( const char* )(pdata + 0), LongitudeEW );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // GPS Quality is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                GPSQuality = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GPSQuality>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                GPSQuality = success ? (HamJet::Types::NMEA0183Types::GPSQuality)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::GPSQuality>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Number Of Satellites is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                NumberOfSatellites = HamJet::Types::Default<uint8_t>();
            }
            else
            {

                // Native type but no converter..
                // Default to integer handling.
                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0), value );
                NumberOfSatellites = success ? (uint8_t)value : HamJet::Types::Default<uint8_t>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // HDOP is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                HDOP = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageUnipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageUnipolar>( ( const char* )(pdata + 0), HDOP );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Orthometric Height is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                OrthometricHeight = HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong::Values::NotFitted;
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong>( ( const char* )(pdata + 0), OrthometricHeight );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // M is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "M" ) == 0 );
        }
    }
    if ( success )
    {
        // Geoid Seperation is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                GeoidSeperation = HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong::Values::NotFitted;
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong>( ( const char* )(pdata + 0), GeoidSeperation );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // M is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "M" ) == 0 );
        }
    }
    if ( success )
    {
        // Age Of Diff GPS is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                AgeOfDiffGPS = 0;
            }
            else
            {

                // Native type but no converter..
                // Default to integer handling.
                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0), value );
                AgeOfDiffGPS = success ? (uint32_t)value : 0;
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Reference station ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                ReferencestationID = 0;
            }
            else
            {

                // Native type but no converter..
                // Default to integer handling.
                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0), value );
                ReferencestationID = success ? (uint16_t)value : 0;
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}
/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::GeographicPosition::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::GeographicPosition::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}
/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::GNSSPositionAndFixData::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::GNSSPositionAndFixData::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}
/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::GNSSRangeResidual::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::GNSSRangeResidual::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}
/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::GNSSDOPAndActiveSatellites::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::GNSSDOPAndActiveSatellites::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}
/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::GNSSPseudoRangeStatistics::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::GNSSPseudoRangeStatistics::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}
/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::GNSSSatellitesInView::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::GNSSSatellitesInView::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}
/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::MagneticDeviationAndVariation::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::MagneticDeviationAndVariation::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}
/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::MagneticHeading::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::MagneticHeading::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}

NMEA0183Protocol::TrueHeading::TrueHeading(HamJet::Types::NMEA0183Types::AngleDegreesLong headingdegrees)
{
    HeadingDegrees = headingdegrees;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::TrueHeading::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::TrueHeading].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Heading Degrees', 'T']

        // Heading Degrees is data member
        if ( HamJet::Types::IsInRange( HeadingDegrees ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.3f", Convert::ToFloat( HeadingDegrees ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // T is hard-coded string
        frame.SetNextField( (uint8_t*) "T", 1 );

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::TrueHeading::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::TrueHeading) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Heading Degrees', 'T']

    if ( success )
    {
        // Heading Degrees is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                HeadingDegrees = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::AngleDegreesLong>( ( const char* )(pdata + 0), HeadingDegrees );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // T is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "T" ) == 0 );
        }
    }

    return success;

}
/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::Heave::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::Heave::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}

NMEA0183Protocol::RecommendedMinimumSpecificGNSSData::RecommendedMinimumSpecificGNSSData(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::ValidState status, HamJet::Types::NMEA0183Types::AngleDegreesLong latitude, HamJet::Types::NMEA0183Types::CardinalDirection latitudens, HamJet::Types::NMEA0183Types::AngleDegreesLong longitude, HamJet::Types::NMEA0183Types::CardinalDirection longitudeew, HamJet::Types::NMEA0183Types::SpeedKnots speedoverground, HamJet::Types::NMEA0183Types::AngleDegreesLong courseoverground)
{
    UTCTime = utctime;
    Status = status;
    Latitude = latitude;
    LatitudeNS = latitudens;
    Longitude = longitude;
    LongitudeEW = longitudeew;
    SpeedOverGround = speedoverground;
    CourseOverGround = courseoverground;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::RecommendedMinimumSpecificGNSSData::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::RecommendedMinimumSpecificGNSSData].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*UTC Time', '*Status', '*Latitude', '*Latitude NS', '*Longitude', '*Longitude EW', '*Speed Over Ground', '*Course Over Ground', '', '']

        // UTC Time is data member
        if ( HamJet::Types::IsInRange( UTCTime ) )
        {
            dataLength = Convert::TimeInDayToHHMMSS( data, UTCTime );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Status is data member
        if ( HamJet::Types::IsValid( Status ) )
        {
            dataLength = Convert::ValidStateToString( data, Status );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Latitude is data member
        if ( HamJet::Types::IsInRange( Latitude ) )
        {
            dataLength = Convert::AngleDegreesLongToDDMMDotMMM( data, Latitude );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Latitude NS is data member
        if ( HamJet::Types::IsValid( LatitudeNS ) )
        {
            dataLength = Convert::CardinalDirectionToString( data, LatitudeNS );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Longitude is data member
        if ( HamJet::Types::IsInRange( Longitude ) )
        {
            dataLength = Convert::AngleDegreesLongToDDDMMDotMMM( data, Longitude );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Longitude EW is data member
        if ( HamJet::Types::IsValid( LongitudeEW ) )
        {
            dataLength = Convert::CardinalDirectionToString( data, LongitudeEW );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Speed Over Ground is data member
        if ( HamJet::Types::IsInRange( SpeedOverGround ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%03.1f", Convert::ToFloat( SpeedOverGround ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Course Over Ground is data member
        if ( HamJet::Types::IsInRange( CourseOverGround ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%03.1f", Convert::ToFloat( CourseOverGround ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Null field
        frame.SetNextField( (uint8_t*) "", 0 );
        // Null field
        frame.SetNextField( (uint8_t*) "", 0 );

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::RecommendedMinimumSpecificGNSSData::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::RecommendedMinimumSpecificGNSSData) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*UTC Time', '*Status', '*Latitude', '*Latitude NS', '*Longitude', '*Longitude EW', '*Speed Over Ground', '*Course Over Ground', '', '']

    if ( success )
    {
        // UTC Time is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
            }
            else
            {

                success = success && Convert::HHMMSSToTimeInDay( ( const char* )(pdata + 0), UTCTime );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Status is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Status = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), Status );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Latitude is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Latitude = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();
            }
            else
            {

                success = success && Convert::DDMMDotMMMToAngleDegreesLong( ( const char* )(pdata + 0), Latitude );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Latitude NS is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                LatitudeNS = HamJet::Types::Default<HamJet::Types::NMEA0183Types::CardinalDirection>();
            }
            else
            {

                success = success && Convert::StringToCardinalDirection( ( const char* )(pdata + 0), LatitudeNS );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Longitude is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Longitude = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();
            }
            else
            {

                success = success && Convert::DDDMMDotMMMToAngleDegreesLong( ( const char* )(pdata + 0), Longitude );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Longitude EW is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                LongitudeEW = HamJet::Types::Default<HamJet::Types::NMEA0183Types::CardinalDirection>();
            }
            else
            {

                success = success && Convert::StringToCardinalDirection( ( const char* )(pdata + 0), LongitudeEW );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Speed Over Ground is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SpeedOverGround = HamJet::Types::Default<HamJet::Types::NMEA0183Types::SpeedKnots>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::SpeedKnots>( ( const char* )(pdata + 0), SpeedOverGround );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Course Over Ground is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                CourseOverGround = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::AngleDegreesLong>( ( const char* )(pdata + 0), CourseOverGround );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        //  is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "" ) == 0 );
        }
    }
    if ( success )
    {
        //  is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "" ) == 0 );
        }
    }

    return success;

}

NMEA0183Protocol::RateOfTurn::RateOfTurn(HamJet::Types::NMEA0183Types::AngleDegreesBipolarSuperHighLongish rateofturndegreesperminute, HamJet::Types::NMEA0183Types::ValidState status)
{
    RateOfTurnDegreesPerMinute = rateofturndegreesperminute;
    Status = status;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::RateOfTurn::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::RateOfTurn].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Rate Of Turn Degrees Per Minute', '*Status']

        // Rate Of Turn Degrees Per Minute is data member
        if ( HamJet::Types::IsInRange( RateOfTurnDegreesPerMinute ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%03.1f", Convert::ToFloat( RateOfTurnDegreesPerMinute ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Status is data member
        if ( HamJet::Types::IsValid( Status ) )
        {
            dataLength = Convert::ValidStateToString( data, Status );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::RateOfTurn::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::RateOfTurn) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Rate Of Turn Degrees Per Minute', '*Status']

    if ( success )
    {
        // Rate Of Turn Degrees Per Minute is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                RateOfTurnDegreesPerMinute = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesBipolarSuperHighLongish>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::AngleDegreesBipolarSuperHighLongish>( ( const char* )(pdata + 0), RateOfTurnDegreesPerMinute );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Status is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Status = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), Status );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}
/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::RangeResidualAndPositionError::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::RangeResidualAndPositionError::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}

NMEA0183Protocol::COGAndGroundSpeed::COGAndGroundSpeed(HamJet::Types::NMEA0183Types::AngleDegreesLong trackmadegoodtrue, HamJet::Types::NMEA0183Types::AngleDegreesLong trackmadegoodmagnetic, HamJet::Types::NMEA0183Types::SpeedKnots speedknots, HamJet::Types::NMEA0183Types::SpeedKPH speedovergroundkmperhour)
{
    TrackMadeGoodTrue = trackmadegoodtrue;
    TrackMadeGoodMagnetic = trackmadegoodmagnetic;
    SpeedKnots = speedknots;
    SpeedOverGroundKmPerHour = speedovergroundkmperhour;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::COGAndGroundSpeed::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::COGAndGroundSpeed].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Track Made Good True', 'T', '*Track Made Good Magnetic', 'M', '*Speed Knots', 'N', '*Speed Over Ground Km Per Hour', 'K', 'A']

        // Track Made Good True is data member
        if ( HamJet::Types::IsInRange( TrackMadeGoodTrue ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%03.1f", Convert::ToFloat( TrackMadeGoodTrue ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // T is hard-coded string
        frame.SetNextField( (uint8_t*) "T", 1 );
        // Track Made Good Magnetic is data member
        if ( HamJet::Types::IsInRange( TrackMadeGoodMagnetic ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%03.1f", Convert::ToFloat( TrackMadeGoodMagnetic ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // M is hard-coded string
        frame.SetNextField( (uint8_t*) "M", 1 );
        // Speed Knots is data member
        if ( HamJet::Types::IsInRange( SpeedKnots ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%03.1f", Convert::ToFloat( SpeedKnots ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // N is hard-coded string
        frame.SetNextField( (uint8_t*) "N", 1 );
        // Speed Over Ground Km Per Hour is data member
        if ( HamJet::Types::IsInRange( SpeedOverGroundKmPerHour ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%03.1f", Convert::ToFloat( SpeedOverGroundKmPerHour ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // K is hard-coded string
        frame.SetNextField( (uint8_t*) "K", 1 );
        // A is hard-coded string
        frame.SetNextField( (uint8_t*) "A", 1 );

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::COGAndGroundSpeed::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::COGAndGroundSpeed) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Track Made Good True', 'T', '*Track Made Good Magnetic', 'M', '*Speed Knots', 'N', '*Speed Over Ground Km Per Hour', 'K', 'A']

    if ( success )
    {
        // Track Made Good True is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                TrackMadeGoodTrue = HamJet::Types::NMEA0183Types::AngleDegreesLong::Values::NotFitted;
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::AngleDegreesLong>( ( const char* )(pdata + 0), TrackMadeGoodTrue );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // T is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "T" ) == 0 );
        }
    }
    if ( success )
    {
        // Track Made Good Magnetic is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                TrackMadeGoodMagnetic = HamJet::Types::NMEA0183Types::AngleDegreesLong::Values::NotFitted;
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::AngleDegreesLong>( ( const char* )(pdata + 0), TrackMadeGoodMagnetic );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // M is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "M" ) == 0 );
        }
    }
    if ( success )
    {
        // Speed Knots is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SpeedKnots = HamJet::Types::NMEA0183Types::SpeedKnots::Values::Error;
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::SpeedKnots>( ( const char* )(pdata + 0), SpeedKnots );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // N is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "N" ) == 0 );
        }
    }
    if ( success )
    {
        // Speed Over Ground Km Per Hour is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SpeedOverGroundKmPerHour = HamJet::Types::NMEA0183Types::SpeedKPH::Values::NotFitted;
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::SpeedKPH>( ( const char* )(pdata + 0), SpeedOverGroundKmPerHour );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // K is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "K" ) == 0 );
        }
    }
    if ( success )
    {
        // A is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "A" ) == 0 );
        }
    }

    return success;

}
/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::TimeHeadingRollAndPitch::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    // Not implemented.
    _DEBUG_ASSERT_(false);
    return 0;
}

bool NMEA0183Protocol::TimeHeadingRollAndPitch::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{

    // Not implemented.
    _DEBUG_ASSERT_(false);
    return false;

}
/* ///////////////////////////////////////////////////////////////////////////
Hemisphere Proprietary sentence. Current implementation only supports HPR (Heading Pitch Roll).
            The first field specifies the data format in this sentence.
            GBS:
            HPR:
            INTLT:
            When we need to support other data other than HPR, we need to implement something that's
            similar to Request / Command / Acknowledge Function Group in NMEA2000 Protocol.
/////////////////////////////////////////////////////////////////////////// */

NMEA0183Protocol::HemisphereProprietary::HemisphereProprietary(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish heading, HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish pitch, HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish roll, HamJet::Types::NMEA0183Types::HeadingMode mode)
{
    UTCTime = utctime;
    Heading = heading;
    Pitch = pitch;
    Roll = roll;
    Mode = mode;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::HemisphereProprietary::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::HemisphereProprietary].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['HPR', '*UTC Time', '*Heading', '*Pitch', '*Roll', '*Mode']

        // HPR is hard-coded string
        frame.SetNextField( (uint8_t*) "HPR", 3 );
        // UTC Time is data member
        if ( HamJet::Types::IsInRange( UTCTime ) )
        {
            dataLength = Convert::TimeInDayToHHMMSSDotSS( data, UTCTime );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Heading is data member
        if ( HamJet::Types::IsInRange( Heading ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.2f", Convert::ToFloat( Heading ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Pitch is data member
        if ( HamJet::Types::IsInRange( Pitch ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.2f", Convert::ToFloat( Pitch ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Roll is data member
        if ( HamJet::Types::IsInRange( Roll ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.2f", Convert::ToFloat( Roll ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Mode is data member
        if ( HamJet::Types::IsValid( Mode ) )
        {
            dataLength = Convert::HeadingModeToString( data, Mode );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::HemisphereProprietary::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::HemisphereProprietary) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['HPR', '*UTC Time', '*Heading', '*Pitch', '*Roll', '*Mode']

    if ( success )
    {
        // HPR is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "HPR" ) == 0 );
        }
    }
    if ( success )
    {
        // UTC Time is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
            }
            else
            {

                success = success && Convert::HHMMSSDotSSToTimeInDay( ( const char* )(pdata + 0), UTCTime );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Heading is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Heading = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>( ( const char* )(pdata + 0), Heading );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Pitch is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Pitch = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>( ( const char* )(pdata + 0), Pitch );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Roll is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Roll = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>( ( const char* )(pdata + 0), Roll );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Mode is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Mode = HamJet::Types::Default<HamJet::Types::NMEA0183Types::HeadingMode>();
            }
            else
            {

                success = success && Convert::StringToHeadingMode( ( const char* )(pdata + 0), Mode );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::HemisphereReceiverInformation::HemisphereReceiverInformation(HamJet::Types::NMEA0183Types::GUID28 serialnumber, HamJet::Types::NMEA0183Types::ValidatedUInt8 fleetnumber, HamJet::Types::NMEA0183Types::ValidatedUInt8 hardwareversion, HamJet::Types::NMEA0183Types::Date productiondate, HamJet::Types::NMEA0183Types::Date subscriptionbegindate, HamJet::Types::NMEA0183Types::Date subscriptionenddate, const char* softwareversion, uint32_t numSoftwareVersion, HamJet::Types::NMEA0183Types::ValidatedUInt8 dspversion)
{
    uint32_t toCopy;
    SerialNumber = serialnumber;
    FleetNumber = fleetnumber;
    HardwareVersion = hardwareversion;
    ProductionDate = productiondate;
    SubscriptionBeginDate = subscriptionbegindate;
    SubscriptionEndDate = subscriptionenddate;
    toCopy = numSoftwareVersion;
    if (numSoftwareVersion > 11)
    {
        toCopy = 11;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        SoftwareVersion[i] = softwareversion[i];
    }
    DSPVersion = dspversion;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::HemisphereReceiverInformation::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::HemisphereReceiverInformation].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Serial Number', '*Fleet Number', '*Hardware Version', '*Production Date', '*Subscription Begin Date', '*Subscription End Date', '*Software Version', '*DSP Version']

        // Serial Number is data member
        if ( HamJet::Types::IsInRange( SerialNumber ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", SerialNumber );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Fleet Number is data member
        if ( HamJet::Types::IsInRange( FleetNumber ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", FleetNumber );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Hardware Version is data member
        if ( HamJet::Types::IsInRange( HardwareVersion ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", HardwareVersion );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Production Date is data member
        if ( HamJet::Types::IsInRange( ProductionDate ) )
        {
            dataLength = Convert::DateToDDMMYYYY( data, ProductionDate );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Subscription Begin Date is data member
        if ( HamJet::Types::IsInRange( SubscriptionBeginDate ) )
        {
            dataLength = Convert::DateToDDSlashMMSlashYYYY( data, SubscriptionBeginDate );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Subscription End Date is data member
        if ( HamJet::Types::IsInRange( SubscriptionEndDate ) )
        {
            dataLength = Convert::DateToDDSlashMMSlashYYYY( data, SubscriptionEndDate );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Software Version is data member
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%s", SoftwareVersion );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        // DSP Version is data member
        if ( HamJet::Types::IsInRange( DSPVersion ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", DSPVersion );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::HemisphereReceiverInformation::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::HemisphereReceiverInformation) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Serial Number', '*Fleet Number', '*Hardware Version', '*Production Date', '*Subscription Begin Date', '*Subscription End Date', '*Software Version', '*DSP Version']

    if ( success )
    {
        // Serial Number is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SerialNumber = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GUID28>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                SerialNumber = success ? (HamJet::Types::NMEA0183Types::GUID28)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::GUID28>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Fleet Number is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                FleetNumber = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                FleetNumber = success ? (HamJet::Types::NMEA0183Types::ValidatedUInt8)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Hardware Version is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                HardwareVersion = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                HardwareVersion = success ? (HamJet::Types::NMEA0183Types::ValidatedUInt8)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Production Date is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                ProductionDate = HamJet::Types::Default<HamJet::Types::NMEA0183Types::Date>();
            }
            else
            {

                success = success && Convert::DDMMYYYYToDate( ( const char* )(pdata + 0), ProductionDate );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Subscription Begin Date is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SubscriptionBeginDate = HamJet::Types::Default<HamJet::Types::NMEA0183Types::Date>();
            }
            else
            {

                success = success && Convert::DDSlashMMSlashYYYYToDate( ( const char* )(pdata + 0), SubscriptionBeginDate );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Subscription End Date is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SubscriptionEndDate = HamJet::Types::Default<HamJet::Types::NMEA0183Types::Date>();
            }
            else
            {

                success = success && Convert::DDSlashMMSlashYYYYToDate( ( const char* )(pdata + 0), SubscriptionEndDate );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Software Version is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                memset( &SoftwareVersion[0], '\0', MaxSoftwareVersionLength );
            }
            else
            {

                success = success && ( StringHelper::Copy( SoftwareVersion, MaxSoftwareVersionLength - 1, (char*)pdata ) > 0 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // DSP Version is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                DSPVersion = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                DSPVersion = success ? (HamJet::Types::NMEA0183Types::ValidatedUInt8)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::ProprietaryVShipMotion::ProprietaryVShipMotion(HamJet::Types::NMEA0183Types::VelocityBipolar xmotion, HamJet::Types::NMEA0183Types::VelocityBipolar ymotion, HamJet::Types::NMEA0183Types::VelocityBipolar zmotion)
{
    XMotion = xmotion;
    YMotion = ymotion;
    ZMotion = zmotion;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::ProprietaryVShipMotion::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::ProprietaryVShipMotion].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*XMotion', '*YMotion', '*ZMotion']

        // XMotion is data member
        if ( HamJet::Types::IsInRange( XMotion ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.2f", Convert::ToFloat( XMotion ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // YMotion is data member
        if ( HamJet::Types::IsInRange( YMotion ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.2f", Convert::ToFloat( YMotion ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // ZMotion is data member
        if ( HamJet::Types::IsInRange( ZMotion ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.2f", Convert::ToFloat( ZMotion ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::ProprietaryVShipMotion::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::ProprietaryVShipMotion) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*XMotion', '*YMotion', '*ZMotion']

    if ( success )
    {
        // XMotion is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                XMotion = 0;
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::VelocityBipolar>( ( const char* )(pdata + 0), XMotion );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // YMotion is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                YMotion = 0;
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::VelocityBipolar>( ( const char* )(pdata + 0), YMotion );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // ZMotion is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                ZMotion = 0;
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::VelocityBipolar>( ( const char* )(pdata + 0), ZMotion );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::ProprietaryVShipRollPitchYaw::ProprietaryVShipRollPitchYaw(HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish pitch, HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish roll, HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish heading)
{
    Pitch = pitch;
    Roll = roll;
    Heading = heading;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::ProprietaryVShipRollPitchYaw::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::ProprietaryVShipRollPitchYaw].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Pitch', '*Roll', '*Heading']

        // Pitch is data member
        if ( HamJet::Types::IsInRange( Pitch ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.2f", Convert::ToFloat( Pitch ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Roll is data member
        if ( HamJet::Types::IsInRange( Roll ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.2f", Convert::ToFloat( Roll ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Heading is data member
        if ( HamJet::Types::IsInRange( Heading ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.2f", Convert::ToFloat( Heading ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::ProprietaryVShipRollPitchYaw::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::ProprietaryVShipRollPitchYaw) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Pitch', '*Roll', '*Heading']

    if ( success )
    {
        // Pitch is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Pitch = 0;
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>( ( const char* )(pdata + 0), Pitch );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Roll is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Roll = 0;
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>( ( const char* )(pdata + 0), Roll );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Heading is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Heading = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>( ( const char* )(pdata + 0), Heading );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::Alarm::Alarm(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::NotificationID code, HamJet::Types::NMEA0183Types::ValidState active, HamJet::Types::NMEA0183Types::ValidState acknowledged, const char* description, uint32_t numDescription)
{
    uint32_t toCopy;
    UTCTime = utctime;
    Code = code;
    Active = active;
    Acknowledged = acknowledged;
    toCopy = numDescription;
    if (numDescription > 51)
    {
        toCopy = 51;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        Description[i] = description[i];
    }
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::Alarm::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::Alarm].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*UTC Time', '*Code', '*Active', '*Acknowledged', '*Description']

        // UTC Time is data member
        if ( HamJet::Types::IsInRange( UTCTime ) )
        {
            dataLength = Convert::TimeInDayToHHMMSSDotSS( data, UTCTime );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Code is data member
        if ( HamJet::Types::IsInRange( Code ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%03d", Code );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Active is data member
        if ( HamJet::Types::IsValid( Active ) )
        {
            dataLength = Convert::ValidStateToString( data, Active );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Acknowledged is data member
        if ( HamJet::Types::IsValid( Acknowledged ) )
        {
            dataLength = Convert::ValidStateToString( data, Acknowledged );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Description is data member
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%s", Description );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::Alarm::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::Alarm) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*UTC Time', '*Code', '*Active', '*Acknowledged', '*Description']

    if ( success )
    {
        // UTC Time is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
            }
            else
            {

                success = success && Convert::HHMMSSDotSSToTimeInDay( ( const char* )(pdata + 0), UTCTime );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Code is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Code = HamJet::Types::Default<HamJet::Types::NMEA0183Types::NotificationID>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                Code = success ? (HamJet::Types::NMEA0183Types::NotificationID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::NotificationID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Active is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Active = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), Active );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Acknowledged is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Acknowledged = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), Acknowledged );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Description is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                memset( &Description[0], '\0', MaxDescriptionLength );
            }
            else
            {

                success = success && ( StringHelper::Copy( Description, MaxDescriptionLength - 1, (char*)pdata ) > 0 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::PropulsionRemoteControl::PropulsionRemoteControl(HamJet::Types::NMEA0183Types::PercentageUnipolar throttledemand, HamJet::Types::NMEA0183Types::ValidState throttledemandisvalid, HamJet::Types::NMEA0183Types::RPMBipolar rpmfeedback, HamJet::Types::NMEA0183Types::RPMValidState rpmfeedbackisvalid, HamJet::Types::NMEA0183Types::PercentageBipolar reversedemand, HamJet::Types::NMEA0183Types::PercentageValidState reversedemandisvalid, HamJet::Types::NMEA0183Types::ControlStationID incontrolstation, HamJet::Types::NMEA0183Types::JetID jetid)
{
    ThrottleDemand = throttledemand;
    ThrottleDemandIsValid = throttledemandisvalid;
    RPMFeedback = rpmfeedback;
    RPMFeedbackIsValid = rpmfeedbackisvalid;
    ReverseDemand = reversedemand;
    ReverseDemandIsValid = reversedemandisvalid;
    InControlStation = incontrolstation;
    JetID = jetid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::PropulsionRemoteControl::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::PropulsionRemoteControl].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Throttle Demand', '*Throttle Demand Is Valid', '*RPM Feedback', '*RPM Feedback Is Valid', '*Reverse Demand', '*Reverse Demand Is Valid', '*In Control Station', '*Jet ID']

        // Throttle Demand is data member
        if ( HamJet::Types::IsInRange( ThrottleDemand ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( ThrottleDemand ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Throttle Demand Is Valid is data member
        if ( HamJet::Types::IsValid( ThrottleDemandIsValid ) )
        {
            dataLength = Convert::ValidStateToString( data, ThrottleDemandIsValid );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // RPM Feedback is data member
        if ( HamJet::Types::IsInRange( RPMFeedback ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.0f", Convert::ToFloat( RPMFeedback ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // RPM Feedback Is Valid is data member
        if ( HamJet::Types::IsValid( RPMFeedbackIsValid ) )
        {
            dataLength = Convert::RPMValidStateToString( data, RPMFeedbackIsValid );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Reverse Demand is data member
        if ( HamJet::Types::IsInRange( ReverseDemand ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( ReverseDemand ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Reverse Demand Is Valid is data member
        if ( HamJet::Types::IsValid( ReverseDemandIsValid ) )
        {
            dataLength = Convert::PercentageValidStateToString( data, ReverseDemandIsValid );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // In Control Station is data member
        if ( HamJet::Types::IsInRange( InControlStation ) )
        {
            dataLength = Convert::ControlStationIDToAbbreNMEA0183StationName( data, InControlStation );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::PropulsionRemoteControl::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::PropulsionRemoteControl) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Throttle Demand', '*Throttle Demand Is Valid', '*RPM Feedback', '*RPM Feedback Is Valid', '*Reverse Demand', '*Reverse Demand Is Valid', '*In Control Station', '*Jet ID']

    if ( success )
    {
        // Throttle Demand is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                ThrottleDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageUnipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageUnipolar>( ( const char* )(pdata + 0), ThrottleDemand );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Throttle Demand Is Valid is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                ThrottleDemandIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), ThrottleDemandIsValid );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // RPM Feedback is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                RPMFeedback = HamJet::Types::Default<HamJet::Types::NMEA0183Types::RPMBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::RPMBipolar>( ( const char* )(pdata + 0), RPMFeedback );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // RPM Feedback Is Valid is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                RPMFeedbackIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::RPMValidState>();
            }
            else
            {

                success = success && Convert::StringToRPMValidState( ( const char* )(pdata + 0), RPMFeedbackIsValid );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Reverse Demand is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                ReverseDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), ReverseDemand );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Reverse Demand Is Valid is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                ReverseDemandIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageValidState>();
            }
            else
            {

                success = success && Convert::StringToPercentageValidState( ( const char* )(pdata + 0), ReverseDemandIsValid );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // In Control Station is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                InControlStation = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
            }
            else
            {

                success = success && Convert::AbbreNMEA0183StationNameToControlStationID( ( const char* )(pdata + 0), InControlStation );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::RevolutionsPerMinute::RevolutionsPerMinute(HamJet::Types::NMEA0183Types::ShaftSpeedSource rpmsource, HamJet::Types::NMEA0183Types::JetID jetid, HamJet::Types::NMEA0183Types::RPMBipolar rpm, HamJet::Types::NMEA0183Types::PercentageBipolar reversefeedback, HamJet::Types::NMEA0183Types::ValidState dataisvalid)
{
    RPMSource = rpmsource;
    JetID = jetid;
    RPM = rpm;
    ReverseFeedback = reversefeedback;
    DataIsValid = dataisvalid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::RevolutionsPerMinute::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::RevolutionsPerMinute].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*RPM Source', '*Jet ID', '*RPM', '*Reverse Feedback', '*Data Is Valid']

        // RPM Source is data member
        if ( HamJet::Types::IsValid( RPMSource ) )
        {
            dataLength = Convert::ShaftSpeedSourceToString( data, RPMSource );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // RPM is data member
        if ( HamJet::Types::IsInRange( RPM ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.0f", Convert::ToFloat( RPM ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Reverse Feedback is data member
        if ( HamJet::Types::IsInRange( ReverseFeedback ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( ReverseFeedback ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Data Is Valid is data member
        if ( HamJet::Types::IsValid( DataIsValid ) )
        {
            dataLength = Convert::ValidStateToString( data, DataIsValid );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::RevolutionsPerMinute::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::RevolutionsPerMinute) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*RPM Source', '*Jet ID', '*RPM', '*Reverse Feedback', '*Data Is Valid']

    if ( success )
    {
        // RPM Source is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                RPMSource = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ShaftSpeedSource>();
            }
            else
            {

                success = success && Convert::StringToShaftSpeedSource( ( const char* )(pdata + 0), RPMSource );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // RPM is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                RPM = HamJet::Types::Default<HamJet::Types::NMEA0183Types::RPMBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::RPMBipolar>( ( const char* )(pdata + 0), RPM );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Reverse Feedback is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                ReverseFeedback = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), ReverseFeedback );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Data Is Valid is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                DataIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), DataIsValid );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::RudderOrderAngle::RudderOrderAngle(HamJet::Types::NMEA0183Types::PercentageBipolar starboardsteeringdemand, HamJet::Types::NMEA0183Types::ValidState starboardsteeringdemandisvalid, HamJet::Types::NMEA0183Types::PercentageBipolar portsteeringdemand, HamJet::Types::NMEA0183Types::ValidState portsteeringdemandisvalid, HamJet::Types::NMEA0183Types::ControlStationID incontrolstation)
{
    StarboardSteeringDemand = starboardsteeringdemand;
    StarboardSteeringDemandIsValid = starboardsteeringdemandisvalid;
    PortSteeringDemand = portsteeringdemand;
    PortSteeringDemandIsValid = portsteeringdemandisvalid;
    InControlStation = incontrolstation;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::RudderOrderAngle::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::RudderOrderAngle].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Starboard Steering Demand', '*Starboard Steering Demand Is Valid', '*Port Steering Demand', '*Port Steering Demand Is Valid', '*In Control Station']

        // Starboard Steering Demand is data member
        if ( HamJet::Types::IsInRange( StarboardSteeringDemand ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( StarboardSteeringDemand ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Starboard Steering Demand Is Valid is data member
        if ( HamJet::Types::IsValid( StarboardSteeringDemandIsValid ) )
        {
            dataLength = Convert::ValidStateToString( data, StarboardSteeringDemandIsValid );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Port Steering Demand is data member
        if ( HamJet::Types::IsInRange( PortSteeringDemand ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( PortSteeringDemand ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Port Steering Demand Is Valid is data member
        if ( HamJet::Types::IsValid( PortSteeringDemandIsValid ) )
        {
            dataLength = Convert::ValidStateToString( data, PortSteeringDemandIsValid );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // In Control Station is data member
        if ( HamJet::Types::IsInRange( InControlStation ) )
        {
            dataLength = Convert::ControlStationIDToAbbreNMEA0183StationName( data, InControlStation );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::RudderOrderAngle::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::RudderOrderAngle) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Starboard Steering Demand', '*Starboard Steering Demand Is Valid', '*Port Steering Demand', '*Port Steering Demand Is Valid', '*In Control Station']

    if ( success )
    {
        // Starboard Steering Demand is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                StarboardSteeringDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), StarboardSteeringDemand );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Starboard Steering Demand Is Valid is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                StarboardSteeringDemandIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), StarboardSteeringDemandIsValid );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Port Steering Demand is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                PortSteeringDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), PortSteeringDemand );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Port Steering Demand Is Valid is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                PortSteeringDemandIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), PortSteeringDemandIsValid );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // In Control Station is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                InControlStation = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
            }
            else
            {

                success = success && Convert::AbbreNMEA0183StationNameToControlStationID( ( const char* )(pdata + 0), InControlStation );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::RudderSensorAngle::RudderSensorAngle(HamJet::Types::NMEA0183Types::PercentageBipolar starboardsteeringfeedback, HamJet::Types::NMEA0183Types::ValidState starboardsteeringfeedbackisvalid, HamJet::Types::NMEA0183Types::PercentageBipolar portsteeringfeedback, HamJet::Types::NMEA0183Types::ValidState portsteeringfeedbackisvalid)
{
    StarboardSteeringFeedback = starboardsteeringfeedback;
    StarboardSteeringFeedbackIsValid = starboardsteeringfeedbackisvalid;
    PortSteeringFeedback = portsteeringfeedback;
    PortSteeringFeedbackIsValid = portsteeringfeedbackisvalid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::RudderSensorAngle::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::RudderSensorAngle].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Starboard Steering Feedback', '*Starboard Steering Feedback Is Valid', '*Port Steering Feedback', '*Port Steering Feedback Is Valid']

        // Starboard Steering Feedback is data member
        if ( HamJet::Types::IsInRange( StarboardSteeringFeedback ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( StarboardSteeringFeedback ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Starboard Steering Feedback Is Valid is data member
        if ( HamJet::Types::IsValid( StarboardSteeringFeedbackIsValid ) )
        {
            dataLength = Convert::ValidStateToString( data, StarboardSteeringFeedbackIsValid );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Port Steering Feedback is data member
        if ( HamJet::Types::IsInRange( PortSteeringFeedback ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( PortSteeringFeedback ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Port Steering Feedback Is Valid is data member
        if ( HamJet::Types::IsValid( PortSteeringFeedbackIsValid ) )
        {
            dataLength = Convert::ValidStateToString( data, PortSteeringFeedbackIsValid );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::RudderSensorAngle::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::RudderSensorAngle) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Starboard Steering Feedback', '*Starboard Steering Feedback Is Valid', '*Port Steering Feedback', '*Port Steering Feedback Is Valid']

    if ( success )
    {
        // Starboard Steering Feedback is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                StarboardSteeringFeedback = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), StarboardSteeringFeedback );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Starboard Steering Feedback Is Valid is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                StarboardSteeringFeedbackIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), StarboardSteeringFeedbackIsValid );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Port Steering Feedback is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                PortSteeringFeedback = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), PortSteeringFeedback );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Port Steering Feedback Is Valid is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                PortSteeringFeedbackIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), PortSteeringFeedbackIsValid );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::TransducerJetBearingOilSwitchTemp::TransducerJetBearingOilSwitchTemp(HamJet::Types::NMEA0183Types::TransducerSwitchState pressureok, HamJet::Types::NMEA0183Types::TransducerSwitchState temperatureok, HamJet::Types::NMEA0183Types::TransducerSwitchState levelok, HamJet::Types::NMEA0183Types::JetID jetid)
{
    PressureOK = pressureok;
    TemperatureOK = temperatureok;
    LevelOK = levelok;
    JetID = jetid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::TransducerJetBearingOilSwitchTemp::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::TransducerJetBearingOilSwitchTemp].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['S', '*PressureOK', 'B', 'Bearing P *Jet ID', 'S', '*TemperatureOK', 'B', 'Bearing T *Jet ID', 'S', '*LevelOK', 'B', 'Bearing low *Jet ID']

        // S is hard-coded string
        frame.SetNextField( (uint8_t*) "S", 1 );
        // PressureOK is data member
        if ( HamJet::Types::IsValid( PressureOK ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", PressureOK );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // B is hard-coded string
        frame.SetNextField( (uint8_t*) "B", 1 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "Bearing P %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // S is hard-coded string
        frame.SetNextField( (uint8_t*) "S", 1 );
        // TemperatureOK is data member
        if ( HamJet::Types::IsValid( TemperatureOK ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", TemperatureOK );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // B is hard-coded string
        frame.SetNextField( (uint8_t*) "B", 1 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "Bearing T %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // S is hard-coded string
        frame.SetNextField( (uint8_t*) "S", 1 );
        // LevelOK is data member
        if ( HamJet::Types::IsValid( LevelOK ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", LevelOK );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // B is hard-coded string
        frame.SetNextField( (uint8_t*) "B", 1 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "Bearing low %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::TransducerJetBearingOilSwitchTemp::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::TransducerJetBearingOilSwitchTemp) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['S', '*PressureOK', 'B', 'Bearing P *Jet ID', 'S', '*TemperatureOK', 'B', 'Bearing T *Jet ID', 'S', '*LevelOK', 'B', 'Bearing low *Jet ID']

    if ( success )
    {
        // S is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "S" ) == 0 );
        }
    }
    if ( success )
    {
        // PressureOK is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                PressureOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                PressureOK = success ? (HamJet::Types::NMEA0183Types::TransducerSwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // B is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "B" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "Bearing P ", 10 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 10 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 10 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // S is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "S" ) == 0 );
        }
    }
    if ( success )
    {
        // TemperatureOK is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                TemperatureOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                TemperatureOK = success ? (HamJet::Types::NMEA0183Types::TransducerSwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // B is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "B" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "Bearing T ", 10 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 10 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 10 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // S is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "S" ) == 0 );
        }
    }
    if ( success )
    {
        // LevelOK is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                LevelOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                LevelOK = success ? (HamJet::Types::NMEA0183Types::TransducerSwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // B is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "B" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "Bearing low ", 12 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 12 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 12 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::TransducerJetBearingOilPT100Temp::TransducerJetBearingOilPT100Temp(HamJet::Types::NMEA0183Types::TransducerSwitchState pressureok, HamJet::Types::NMEA0183Types::TemperatureBipolarShortish temperature, HamJet::Types::NMEA0183Types::TransducerSwitchState levelok, HamJet::Types::NMEA0183Types::JetID jetid)
{
    PressureOK = pressureok;
    Temperature = temperature;
    LevelOK = levelok;
    JetID = jetid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::TransducerJetBearingOilPT100Temp::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::TransducerJetBearingOilPT100Temp].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['S', '*PressureOK', 'B', 'Bearing P *Jet ID', 'C', '*Temperature', 'C', 'Bearing T *Jet ID', 'S', '*LevelOK', 'B', 'Bearing low *Jet ID']

        // S is hard-coded string
        frame.SetNextField( (uint8_t*) "S", 1 );
        // PressureOK is data member
        if ( HamJet::Types::IsValid( PressureOK ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", PressureOK );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // B is hard-coded string
        frame.SetNextField( (uint8_t*) "B", 1 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "Bearing P %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // C is hard-coded string
        frame.SetNextField( (uint8_t*) "C", 1 );
        // Temperature is data member
        if ( HamJet::Types::IsInRange( Temperature ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( Temperature ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // C is hard-coded string
        frame.SetNextField( (uint8_t*) "C", 1 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "Bearing T %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // S is hard-coded string
        frame.SetNextField( (uint8_t*) "S", 1 );
        // LevelOK is data member
        if ( HamJet::Types::IsValid( LevelOK ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", LevelOK );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // B is hard-coded string
        frame.SetNextField( (uint8_t*) "B", 1 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "Bearing low %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::TransducerJetBearingOilPT100Temp::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::TransducerJetBearingOilPT100Temp) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['S', '*PressureOK', 'B', 'Bearing P *Jet ID', 'C', '*Temperature', 'C', 'Bearing T *Jet ID', 'S', '*LevelOK', 'B', 'Bearing low *Jet ID']

    if ( success )
    {
        // S is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "S" ) == 0 );
        }
    }
    if ( success )
    {
        // PressureOK is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                PressureOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                PressureOK = success ? (HamJet::Types::NMEA0183Types::TransducerSwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // B is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "B" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "Bearing P ", 10 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 10 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 10 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // C is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "C" ) == 0 );
        }
    }
    if ( success )
    {
        // Temperature is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Temperature = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>( ( const char* )(pdata + 0), Temperature );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // C is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "C" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "Bearing T ", 10 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 10 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 10 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // S is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "S" ) == 0 );
        }
    }
    if ( success )
    {
        // LevelOK is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                LevelOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                LevelOK = success ? (HamJet::Types::NMEA0183Types::TransducerSwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // B is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "B" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "Bearing low ", 12 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 12 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 12 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::TransducerJetHydraulicOil::TransducerJetHydraulicOil(HamJet::Types::NMEA0183Types::PressureShort pressure, HamJet::Types::NMEA0183Types::TemperatureBipolarShortish temperature, HamJet::Types::NMEA0183Types::TransducerSwitchState levelok, HamJet::Types::NMEA0183Types::JetID jetid)
{
    Pressure = pressure;
    Temperature = temperature;
    LevelOK = levelok;
    JetID = jetid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::TransducerJetHydraulicOil::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::TransducerJetHydraulicOil].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['P', '*Pressure', 'B', 'Oil P *Jet ID', 'C', '*Temperature', 'C', 'Oil T *Jet ID', 'S', '*LevelOK', 'B', 'Oil low *Jet ID']

        // P is hard-coded string
        frame.SetNextField( (uint8_t*) "P", 1 );
        // Pressure is data member
        if ( HamJet::Types::IsInRange( Pressure ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::PressureShortToBar( Pressure ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // B is hard-coded string
        frame.SetNextField( (uint8_t*) "B", 1 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "Oil P %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // C is hard-coded string
        frame.SetNextField( (uint8_t*) "C", 1 );
        // Temperature is data member
        if ( HamJet::Types::IsInRange( Temperature ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( Temperature ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // C is hard-coded string
        frame.SetNextField( (uint8_t*) "C", 1 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "Oil T %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // S is hard-coded string
        frame.SetNextField( (uint8_t*) "S", 1 );
        // LevelOK is data member
        if ( HamJet::Types::IsValid( LevelOK ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", LevelOK );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // B is hard-coded string
        frame.SetNextField( (uint8_t*) "B", 1 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "Oil low %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::TransducerJetHydraulicOil::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::TransducerJetHydraulicOil) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['P', '*Pressure', 'B', 'Oil P *Jet ID', 'C', '*Temperature', 'C', 'Oil T *Jet ID', 'S', '*LevelOK', 'B', 'Oil low *Jet ID']

    if ( success )
    {
        // P is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "P" ) == 0 );
        }
    }
    if ( success )
    {
        // Pressure is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Pressure = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PressureShort>();
            }
            else
            {

                success = success && Convert::BarToPressureShort( ( const char* )(pdata + 0), Pressure );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // B is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "B" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "Oil P ", 6 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 6 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 6 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // C is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "C" ) == 0 );
        }
    }
    if ( success )
    {
        // Temperature is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Temperature = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>( ( const char* )(pdata + 0), Temperature );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // C is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "C" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "Oil T ", 6 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 6 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 6 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // S is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "S" ) == 0 );
        }
    }
    if ( success )
    {
        // LevelOK is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                LevelOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                LevelOK = success ? (HamJet::Types::NMEA0183Types::TransducerSwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // B is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "B" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "Oil low ", 8 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 8 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 8 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::TransducerFeedback::TransducerFeedback(HamJet::Types::NMEA0183Types::PercentageBipolar steering, HamJet::Types::NMEA0183Types::PercentageBipolar reverse, HamJet::Types::NMEA0183Types::GearboxState gearbox, HamJet::Types::NMEA0183Types::JetID jetid)
{
    Steering = steering;
    Reverse = reverse;
    Gearbox = gearbox;
    JetID = jetid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::TransducerFeedback::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::TransducerFeedback].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['G', '*Steering', '', 'fSt *Jet ID', 'G', '*Reverse', '', 'fRv *Jet ID', 'G', '*Gearbox', '', 'fGb *Jet ID']

        // G is hard-coded string
        frame.SetNextField( (uint8_t*) "G", 1 );
        // Steering is data member
        if ( HamJet::Types::IsInRange( Steering ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( Steering ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Null field
        frame.SetNextField( (uint8_t*) "", 0 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "fSt %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // G is hard-coded string
        frame.SetNextField( (uint8_t*) "G", 1 );
        // Reverse is data member
        if ( HamJet::Types::IsInRange( Reverse ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( Reverse ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Null field
        frame.SetNextField( (uint8_t*) "", 0 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "fRv %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // G is hard-coded string
        frame.SetNextField( (uint8_t*) "G", 1 );
        // Gearbox is data member
        if ( HamJet::Types::IsValid( Gearbox ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", Gearbox );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Null field
        frame.SetNextField( (uint8_t*) "", 0 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "fGb %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::TransducerFeedback::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::TransducerFeedback) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['G', '*Steering', '', 'fSt *Jet ID', 'G', '*Reverse', '', 'fRv *Jet ID', 'G', '*Gearbox', '', 'fGb *Jet ID']

    if ( success )
    {
        // G is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "G" ) == 0 );
        }
    }
    if ( success )
    {
        // Steering is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Steering = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), Steering );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        //  is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "fSt ", 4 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 4 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 4 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // G is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "G" ) == 0 );
        }
    }
    if ( success )
    {
        // Reverse is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Reverse = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), Reverse );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        //  is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "fRv ", 4 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 4 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 4 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // G is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "G" ) == 0 );
        }
    }
    if ( success )
    {
        // Gearbox is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Gearbox = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                Gearbox = success ? (HamJet::Types::NMEA0183Types::GearboxState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        //  is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "fGb ", 4 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 4 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 4 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::TransducerDemand::TransducerDemand(HamJet::Types::NMEA0183Types::PercentageBipolar steering, HamJet::Types::NMEA0183Types::PercentageBipolar reverse, HamJet::Types::NMEA0183Types::PercentageUnipolar throttle, HamJet::Types::NMEA0183Types::ControlStationID incontrolstation, HamJet::Types::NMEA0183Types::GearboxState gearbox, HamJet::Types::NMEA0183Types::JetID jetid)
{
    Steering = steering;
    Reverse = reverse;
    Throttle = throttle;
    InControlStation = incontrolstation;
    Gearbox = gearbox;
    JetID = jetid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::TransducerDemand::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::TransducerDemand].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['G', '*Steering', '', 'dSt *Jet ID', 'G', '*Reverse', '', 'dRv *Jet ID', 'G', '*Throttle', '', 'dTh *Jet ID', 'G', '*In Control Station', '', 'dCt *Jet ID', 'G', '*Gearbox', '', 'dGb *Jet ID']

        // G is hard-coded string
        frame.SetNextField( (uint8_t*) "G", 1 );
        // Steering is data member
        if ( HamJet::Types::IsInRange( Steering ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( Steering ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Null field
        frame.SetNextField( (uint8_t*) "", 0 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "dSt %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // G is hard-coded string
        frame.SetNextField( (uint8_t*) "G", 1 );
        // Reverse is data member
        if ( HamJet::Types::IsInRange( Reverse ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( Reverse ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Null field
        frame.SetNextField( (uint8_t*) "", 0 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "dRv %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // G is hard-coded string
        frame.SetNextField( (uint8_t*) "G", 1 );
        // Throttle is data member
        if ( HamJet::Types::IsInRange( Throttle ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( Throttle ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Null field
        frame.SetNextField( (uint8_t*) "", 0 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "dTh %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // G is hard-coded string
        frame.SetNextField( (uint8_t*) "G", 1 );
        // In Control Station is data member
        if ( HamJet::Types::IsInRange( InControlStation ) )
        {
            dataLength = Convert::ControlStationIDToAbbreNMEA0183StationName( data, InControlStation );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Null field
        frame.SetNextField( (uint8_t*) "", 0 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "dCt %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // G is hard-coded string
        frame.SetNextField( (uint8_t*) "G", 1 );
        // Gearbox is data member
        if ( HamJet::Types::IsValid( Gearbox ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", Gearbox );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Null field
        frame.SetNextField( (uint8_t*) "", 0 );
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "dGb %d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::TransducerDemand::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::TransducerDemand) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['G', '*Steering', '', 'dSt *Jet ID', 'G', '*Reverse', '', 'dRv *Jet ID', 'G', '*Throttle', '', 'dTh *Jet ID', 'G', '*In Control Station', '', 'dCt *Jet ID', 'G', '*Gearbox', '', 'dGb *Jet ID']

    if ( success )
    {
        // G is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "G" ) == 0 );
        }
    }
    if ( success )
    {
        // Steering is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Steering = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), Steering );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        //  is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "dSt ", 4 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 4 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 4 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // G is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "G" ) == 0 );
        }
    }
    if ( success )
    {
        // Reverse is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Reverse = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), Reverse );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        //  is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "dRv ", 4 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 4 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 4 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // G is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "G" ) == 0 );
        }
    }
    if ( success )
    {
        // Throttle is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Throttle = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageUnipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageUnipolar>( ( const char* )(pdata + 0), Throttle );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        //  is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "dTh ", 4 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 4 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 4 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // G is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "G" ) == 0 );
        }
    }
    if ( success )
    {
        // In Control Station is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                InControlStation = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
            }
            else
            {

                success = success && Convert::AbbreNMEA0183StationNameToControlStationID( ( const char* )(pdata + 0), InControlStation );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        //  is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "dCt ", 4 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 4 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 4 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // G is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "G" ) == 0 );
        }
    }
    if ( success )
    {
        // Gearbox is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Gearbox = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                Gearbox = success ? (HamJet::Types::NMEA0183Types::GearboxState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        //  is hard-coded string
        pdata = frame.GetNextField();
        success = success && ( pdata != nullptr );
        if ( success )
        {
            success = success && ( strcmp( (const char*) pdata, "" ) == 0 );
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {
                // Check prefix matches
                success = success &&
                          ( strncmp( (const char*) pdata, "dGb ", 4 ) == 0 ) &&
                          ( strlen( (const char*) pdata ) > 4 );

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 4 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::TimeAndDate::TimeAndDate(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::ValidatedUInt8 day, HamJet::Types::NMEA0183Types::ValidatedUInt8 month, HamJet::Types::NMEA0183Types::ValidatedUInt16 year, HamJet::Types::NMEA0183Types::ValidatedInt8 localhours, HamJet::Types::NMEA0183Types::ValidatedUInt8 localminutes)
{
    UTCTime = utctime;
    Day = day;
    Month = month;
    Year = year;
    LocalHours = localhours;
    LocalMinutes = localminutes;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::TimeAndDate::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::TimeAndDate].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*UTC Time', '*Day', '*Month', '*Year', '*Local Hours', '*Local Minutes']

        // UTC Time is data member
        if ( HamJet::Types::IsInRange( UTCTime ) )
        {
            dataLength = Convert::TimeInDayToHHMMSSDotSS( data, UTCTime );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Day is data member
        if ( HamJet::Types::IsInRange( Day ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%02d", Day );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Month is data member
        if ( HamJet::Types::IsInRange( Month ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%02d", Month );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Year is data member
        if ( HamJet::Types::IsInRange( Year ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%04d", Year );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Local Hours is data member
        if ( HamJet::Types::IsInRange( LocalHours ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%02d", LocalHours );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Local Minutes is data member
        if ( HamJet::Types::IsInRange( LocalMinutes ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%02d", LocalMinutes );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::TimeAndDate::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::TimeAndDate) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*UTC Time', '*Day', '*Month', '*Year', '*Local Hours', '*Local Minutes']

    if ( success )
    {
        // UTC Time is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
            }
            else
            {

                success = success && Convert::HHMMSSDotSSToTimeInDay( ( const char* )(pdata + 0), UTCTime );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Day is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Day = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                Day = success ? (HamJet::Types::NMEA0183Types::ValidatedUInt8)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Month is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Month = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                Month = success ? (HamJet::Types::NMEA0183Types::ValidatedUInt8)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Year is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Year = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt16>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                Year = success ? (HamJet::Types::NMEA0183Types::ValidatedUInt16)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt16>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Local Hours is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                LocalHours = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedInt8>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                LocalHours = success ? (HamJet::Types::NMEA0183Types::ValidatedInt8)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedInt8>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Local Minutes is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                LocalMinutes = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                LocalMinutes = success ? (HamJet::Types::NMEA0183Types::ValidatedUInt8)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::ActiveFault::ActiveFault(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::UnitType unittype, HamJet::Types::NMEA0183Types::GUID28 unitguid, HamJet::Types::NMEA0183Types::NodeNumber nodeid, HamJet::Types::NMEA0183Types::FaultFlagsLong fault)
{
    UTCTime = utctime;
    UnitType = unittype;
    UnitGUID = unitguid;
    NodeID = nodeid;
    Fault = fault;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::ActiveFault::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::ActiveFault].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*UTC Time', '*Unit Type', '*Unit GUID', '*Node ID', '*Fault']

        // UTC Time is data member
        if ( HamJet::Types::IsInRange( UTCTime ) )
        {
            dataLength = Convert::TimeInDayToHHMMSSDotSS( data, UTCTime );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Unit Type is data member
        if ( HamJet::Types::IsInRange( UnitType ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%X", UnitType );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Unit GUID is data member
        if ( HamJet::Types::IsInRange( UnitGUID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%X", UnitGUID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Node ID is data member
        if ( HamJet::Types::IsInRange( NodeID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%X", NodeID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Fault is data member
        if ( HamJet::Types::IsInRange( Fault ) )
        {
            dataLength = Convert::FaultFlagsLongToHex( data, Fault );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::ActiveFault::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::ActiveFault) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*UTC Time', '*Unit Type', '*Unit GUID', '*Node ID', '*Fault']

    if ( success )
    {
        // UTC Time is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
            }
            else
            {

                success = success && Convert::HHMMSSDotSSToTimeInDay( ( const char* )(pdata + 0), UTCTime );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Unit Type is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                UnitType = HamJet::Types::Default<HamJet::Types::NMEA0183Types::UnitType>();
            }
            else
            {

                uint32_t value;
                success = success && StringHelper::ConvertToIntegerFromHex( ( const char* )(pdata + 0), value );
                UnitType = success ? (HamJet::Types::NMEA0183Types::UnitType)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::UnitType>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Unit GUID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                UnitGUID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GUID28>();
            }
            else
            {

                uint32_t value;
                success = success && StringHelper::ConvertToIntegerFromHex( ( const char* )(pdata + 0), value );
                UnitGUID = success ? (HamJet::Types::NMEA0183Types::GUID28)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::GUID28>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Node ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                NodeID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::NodeNumber>();
            }
            else
            {

                uint32_t value;
                success = success && StringHelper::ConvertToIntegerFromHex( ( const char* )(pdata + 0), value );
                NodeID = success ? (HamJet::Types::NMEA0183Types::NodeNumber)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::NodeNumber>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Fault is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Fault = HamJet::Types::Default<HamJet::Types::NMEA0183Types::FaultFlagsLong>();
            }
            else
            {

                success = success && Convert::HexToFaultFlagsLong( ( const char* )(pdata + 0), Fault );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::JetSensorData::JetSensorData(HamJet::Types::NMEA0183Types::JetID jetid, HamJet::Types::NMEA0183Types::TransducerSwitchState bearingoilpressureok, HamJet::Types::NMEA0183Types::TransducerSwitchState bearingoiltemperatureok, HamJet::Types::NMEA0183Types::TemperatureBipolarShortish bearingoiltemperature, HamJet::Types::NMEA0183Types::TransducerSwitchState bearingoillevelok, HamJet::Types::NMEA0183Types::PressureShort hydraulicoilpressure, HamJet::Types::NMEA0183Types::TemperatureBipolarShortish hydraulicoiltemperature, HamJet::Types::NMEA0183Types::TransducerSwitchState hydraulicoillevelok)
{
    JetID = jetid;
    BearingOilPressureOK = bearingoilpressureok;
    BearingOilTemperatureOK = bearingoiltemperatureok;
    BearingOilTemperature = bearingoiltemperature;
    BearingOilLevelOK = bearingoillevelok;
    HydraulicOilPressure = hydraulicoilpressure;
    HydraulicOilTemperature = hydraulicoiltemperature;
    HydraulicOilLevelOK = hydraulicoillevelok;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::JetSensorData::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::JetSensorData].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Jet ID', '*BearingOilPressureOK', '*BearingOilTemperatureOK', '*BearingOilTemperature', '*BearingOilLevelOK', '*HydraulicOilPressure', '*HydraulicOilTemperature', '*HydraulicOilLevelOK']

        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // BearingOilPressureOK is data member
        if ( HamJet::Types::IsValid( BearingOilPressureOK ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", BearingOilPressureOK );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // BearingOilTemperatureOK is data member
        if ( HamJet::Types::IsValid( BearingOilTemperatureOK ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", BearingOilTemperatureOK );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // BearingOilTemperature is data member
        if ( HamJet::Types::IsInRange( BearingOilTemperature ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( BearingOilTemperature ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // BearingOilLevelOK is data member
        if ( HamJet::Types::IsValid( BearingOilLevelOK ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", BearingOilLevelOK );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // HydraulicOilPressure is data member
        if ( HamJet::Types::IsInRange( HydraulicOilPressure ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::PressureShortToBar( HydraulicOilPressure ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // HydraulicOilTemperature is data member
        if ( HamJet::Types::IsInRange( HydraulicOilTemperature ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( HydraulicOilTemperature ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // HydraulicOilLevelOK is data member
        if ( HamJet::Types::IsValid( HydraulicOilLevelOK ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", HydraulicOilLevelOK );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::JetSensorData::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::JetSensorData) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Jet ID', '*BearingOilPressureOK', '*BearingOilTemperatureOK', '*BearingOilTemperature', '*BearingOilLevelOK', '*HydraulicOilPressure', '*HydraulicOilTemperature', '*HydraulicOilLevelOK']

    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // BearingOilPressureOK is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                BearingOilPressureOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                BearingOilPressureOK = success ? (HamJet::Types::NMEA0183Types::TransducerSwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // BearingOilTemperatureOK is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                BearingOilTemperatureOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                BearingOilTemperatureOK = success ? (HamJet::Types::NMEA0183Types::TransducerSwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // BearingOilTemperature is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                BearingOilTemperature = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>( ( const char* )(pdata + 0), BearingOilTemperature );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // BearingOilLevelOK is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                BearingOilLevelOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                BearingOilLevelOK = success ? (HamJet::Types::NMEA0183Types::TransducerSwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // HydraulicOilPressure is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                HydraulicOilPressure = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PressureShort>();
            }
            else
            {

                success = success && Convert::BarToPressureShort( ( const char* )(pdata + 0), HydraulicOilPressure );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // HydraulicOilTemperature is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                HydraulicOilTemperature = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>( ( const char* )(pdata + 0), HydraulicOilTemperature );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // HydraulicOilLevelOK is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                HydraulicOilLevelOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                HydraulicOilLevelOK = success ? (HamJet::Types::NMEA0183Types::TransducerSwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::JetSteeringDemand::JetSteeringDemand(HamJet::Types::NMEA0183Types::PercentageBipolar steeringdemand, HamJet::Types::NMEA0183Types::PercentageValidState steeringdemandisvalid, HamJet::Types::NMEA0183Types::ControlStationID incontrolstation, HamJet::Types::NMEA0183Types::JetID jetid)
{
    SteeringDemand = steeringdemand;
    SteeringDemandIsValid = steeringdemandisvalid;
    InControlStation = incontrolstation;
    JetID = jetid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::JetSteeringDemand::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::JetSteeringDemand].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Steering Demand', '*Steering Demand Is Valid', '*In Control Station', '*Jet ID']

        // Steering Demand is data member
        if ( HamJet::Types::IsInRange( SteeringDemand ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( SteeringDemand ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Steering Demand Is Valid is data member
        if ( HamJet::Types::IsValid( SteeringDemandIsValid ) )
        {
            dataLength = Convert::PercentageValidStateToString( data, SteeringDemandIsValid );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // In Control Station is data member
        if ( HamJet::Types::IsInRange( InControlStation ) )
        {
            dataLength = Convert::ControlStationIDToAbbreNMEA0183StationName( data, InControlStation );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::JetSteeringDemand::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::JetSteeringDemand) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Steering Demand', '*Steering Demand Is Valid', '*In Control Station', '*Jet ID']

    if ( success )
    {
        // Steering Demand is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SteeringDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), SteeringDemand );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Steering Demand Is Valid is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SteeringDemandIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageValidState>();
            }
            else
            {

                success = success && Convert::StringToPercentageValidState( ( const char* )(pdata + 0), SteeringDemandIsValid );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // In Control Station is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                InControlStation = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
            }
            else
            {

                success = success && Convert::AbbreNMEA0183StationNameToControlStationID( ( const char* )(pdata + 0), InControlStation );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::JetSteeringFeedback::JetSteeringFeedback(HamJet::Types::NMEA0183Types::PercentageBipolar steeringfeedback, HamJet::Types::NMEA0183Types::ValidState steeringfeedbackisvalid, HamJet::Types::NMEA0183Types::JetID jetid)
{
    SteeringFeedback = steeringfeedback;
    SteeringFeedbackIsValid = steeringfeedbackisvalid;
    JetID = jetid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::JetSteeringFeedback::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::JetSteeringFeedback].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Jet ID', '*Steering Feedback', '*Steering Feedback Is Valid']

        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Steering Feedback is data member
        if ( HamJet::Types::IsInRange( SteeringFeedback ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( SteeringFeedback ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Steering Feedback Is Valid is data member
        if ( HamJet::Types::IsValid( SteeringFeedbackIsValid ) )
        {
            dataLength = Convert::ValidStateToString( data, SteeringFeedbackIsValid );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::JetSteeringFeedback::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::JetSteeringFeedback) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Jet ID', '*Steering Feedback', '*Steering Feedback Is Valid']

    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Steering Feedback is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SteeringFeedback = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageBipolar>( ( const char* )(pdata + 0), SteeringFeedback );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Steering Feedback Is Valid is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SteeringFeedbackIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), SteeringFeedbackIsValid );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::StationMapping::StationMapping(HamJet::Types::NMEA0183Types::ControlStationID identifier1, HamJet::Types::HJTypes::ControlStationName name1, HamJet::Types::NMEA0183Types::ControlStationID identifier2, HamJet::Types::HJTypes::ControlStationName name2, HamJet::Types::NMEA0183Types::ControlStationID identifier3, HamJet::Types::HJTypes::ControlStationName name3, HamJet::Types::NMEA0183Types::ControlStationID identifier4, HamJet::Types::HJTypes::ControlStationName name4, HamJet::Types::NMEA0183Types::ControlStationID identifier5, HamJet::Types::HJTypes::ControlStationName name5, HamJet::Types::NMEA0183Types::ControlStationID identifier6, HamJet::Types::HJTypes::ControlStationName name6)
{
    Identifier1 = identifier1;
    Name1 = name1;
    Identifier2 = identifier2;
    Name2 = name2;
    Identifier3 = identifier3;
    Name3 = name3;
    Identifier4 = identifier4;
    Name4 = name4;
    Identifier5 = identifier5;
    Name5 = name5;
    Identifier6 = identifier6;
    Name6 = name6;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::StationMapping::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::StationMapping].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Identifier 1', '*Name 1', '*Identifier 2', '*Name 2', '*Identifier 3', '*Name 3', '*Identifier 4', '*Name 4', '*Identifier 5', '*Name 5', '*Identifier 6', '*Name 6']

        // Identifier 1 is data member
        if ( HamJet::Types::IsInRange( Identifier1 ) )
        {
            dataLength = Convert::ControlStationIDToAbbreNMEA0183StationName( data, Identifier1 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Name 1 is data member
        if ( HamJet::Types::IsValid( Name1 ) )
        {
            dataLength = Convert::ControlStationNameToString( data, Name1 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Identifier 2 is data member
        if ( HamJet::Types::IsInRange( Identifier2 ) )
        {
            dataLength = Convert::ControlStationIDToAbbreNMEA0183StationName( data, Identifier2 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Name 2 is data member
        if ( HamJet::Types::IsValid( Name2 ) )
        {
            dataLength = Convert::ControlStationNameToString( data, Name2 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Identifier 3 is data member
        if ( HamJet::Types::IsInRange( Identifier3 ) )
        {
            dataLength = Convert::ControlStationIDToAbbreNMEA0183StationName( data, Identifier3 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Name 3 is data member
        if ( HamJet::Types::IsValid( Name3 ) )
        {
            dataLength = Convert::ControlStationNameToString( data, Name3 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Identifier 4 is data member
        if ( HamJet::Types::IsInRange( Identifier4 ) )
        {
            dataLength = Convert::ControlStationIDToAbbreNMEA0183StationName( data, Identifier4 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Name 4 is data member
        if ( HamJet::Types::IsValid( Name4 ) )
        {
            dataLength = Convert::ControlStationNameToString( data, Name4 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Identifier 5 is data member
        if ( HamJet::Types::IsInRange( Identifier5 ) )
        {
            dataLength = Convert::ControlStationIDToAbbreNMEA0183StationName( data, Identifier5 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Name 5 is data member
        if ( HamJet::Types::IsValid( Name5 ) )
        {
            dataLength = Convert::ControlStationNameToString( data, Name5 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Identifier 6 is data member
        if ( HamJet::Types::IsInRange( Identifier6 ) )
        {
            dataLength = Convert::ControlStationIDToAbbreNMEA0183StationName( data, Identifier6 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Name 6 is data member
        if ( HamJet::Types::IsValid( Name6 ) )
        {
            dataLength = Convert::ControlStationNameToString( data, Name6 );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::StationMapping::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::StationMapping) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Identifier 1', '*Name 1', '*Identifier 2', '*Name 2', '*Identifier 3', '*Name 3', '*Identifier 4', '*Name 4', '*Identifier 5', '*Name 5', '*Identifier 6', '*Name 6']

    if ( success )
    {
        // Identifier 1 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Identifier1 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
            }
            else
            {

                success = success && Convert::AbbreNMEA0183StationNameToControlStationID( ( const char* )(pdata + 0), Identifier1 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Name 1 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Name1 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
            }
            else
            {

                success = success && Convert::StringToControlStationName( ( const char* )(pdata + 0), Name1 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Identifier 2 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Identifier2 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
            }
            else
            {

                success = success && Convert::AbbreNMEA0183StationNameToControlStationID( ( const char* )(pdata + 0), Identifier2 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Name 2 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Name2 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
            }
            else
            {

                success = success && Convert::StringToControlStationName( ( const char* )(pdata + 0), Name2 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Identifier 3 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Identifier3 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
            }
            else
            {

                success = success && Convert::AbbreNMEA0183StationNameToControlStationID( ( const char* )(pdata + 0), Identifier3 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Name 3 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Name3 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
            }
            else
            {

                success = success && Convert::StringToControlStationName( ( const char* )(pdata + 0), Name3 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Identifier 4 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Identifier4 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
            }
            else
            {

                success = success && Convert::AbbreNMEA0183StationNameToControlStationID( ( const char* )(pdata + 0), Identifier4 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Name 4 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Name4 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
            }
            else
            {

                success = success && Convert::StringToControlStationName( ( const char* )(pdata + 0), Name4 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Identifier 5 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Identifier5 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
            }
            else
            {

                success = success && Convert::AbbreNMEA0183StationNameToControlStationID( ( const char* )(pdata + 0), Identifier5 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Name 5 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Name5 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
            }
            else
            {

                success = success && Convert::StringToControlStationName( ( const char* )(pdata + 0), Name5 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Identifier 6 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Identifier6 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
            }
            else
            {

                success = success && Convert::AbbreNMEA0183StationNameToControlStationID( ( const char* )(pdata + 0), Identifier6 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Name 6 is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Name6 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
            }
            else
            {

                success = success && Convert::StringToControlStationName( ( const char* )(pdata + 0), Name6 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::SystemVersion::SystemVersion(HamJet::Types::NMEA0183Types::SystemType systemtype, uint8_t version, const char* softwarepackageversion, uint32_t numSoftwarePackageVersion, HamJet::Types::NMEA0183Types::Key32 systemkey, uint8_t numberofjets, uint8_t numberofstations)
{
    uint32_t toCopy;
    SystemType = systemtype;
    Version = version;
    toCopy = numSoftwarePackageVersion;
    if (numSoftwarePackageVersion > 25)
    {
        toCopy = 25;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        SoftwarePackageVersion[i] = softwarepackageversion[i];
    }
    SystemKey = systemkey;
    NumberOfJets = numberofjets;
    NumberOfStations = numberofstations;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::SystemVersion::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::SystemVersion].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*System Type', '*Version', '*Software Package Version', '*System Key', '*Number Of Jets', '*Number Of Stations']

        // System Type is data member
        if ( HamJet::Types::IsValid( SystemType ) )
        {
            dataLength = Convert::SystemTypeToString( data, SystemType );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Version is data member
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", Version );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        // Software Package Version is data member
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%s", SoftwarePackageVersion );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        // System Key is data member
        if ( HamJet::Types::IsInRange( SystemKey ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%X", SystemKey );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Number Of Jets is data member
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", NumberOfJets );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        // Number Of Stations is data member
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", NumberOfStations );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::SystemVersion::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::SystemVersion) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*System Type', '*Version', '*Software Package Version', '*System Key', '*Number Of Jets', '*Number Of Stations']

    if ( success )
    {
        // System Type is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SystemType = HamJet::Types::Default<HamJet::Types::NMEA0183Types::SystemType>();
            }
            else
            {

                success = success && Convert::StringToSystemType( ( const char* )(pdata + 0), SystemType );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Version is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Version = HamJet::Types::Default<uint8_t>();
            }
            else
            {

                // Native type but no converter..
                // Default to integer handling.
                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0), value );
                Version = success ? (uint8_t)value : HamJet::Types::Default<uint8_t>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Software Package Version is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                memset( &SoftwarePackageVersion[0], '\0', MaxSoftwarePackageVersionLength );
            }
            else
            {

                success = success && ( StringHelper::Copy( SoftwarePackageVersion, MaxSoftwarePackageVersionLength - 1, (char*)pdata ) > 0 );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // System Key is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                SystemKey = HamJet::Types::Default<HamJet::Types::NMEA0183Types::Key32>();
            }
            else
            {

                uint32_t value;
                success = success && StringHelper::ConvertToIntegerFromHex( ( const char* )(pdata + 0), value );
                SystemKey = success ? (HamJet::Types::NMEA0183Types::Key32)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::Key32>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Number Of Jets is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                NumberOfJets = HamJet::Types::Default<uint8_t>();
            }
            else
            {

                // Native type but no converter..
                // Default to integer handling.
                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0), value );
                NumberOfJets = success ? (uint8_t)value : HamJet::Types::Default<uint8_t>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Number Of Stations is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                NumberOfStations = HamJet::Types::Default<uint8_t>();
            }
            else
            {

                // Native type but no converter..
                // Default to integer handling.
                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0), value );
                NumberOfStations = success ? (uint8_t)value : HamJet::Types::Default<uint8_t>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}

NMEA0183Protocol::FireFighting::FireFighting(HamJet::Types::NMEA0183Types::JetID jetid, HamJet::Types::NMEA0183Types::JETfighterState fifistate, HamJet::Types::NMEA0183Types::SwitchState fififault, HamJet::Types::NMEA0183Types::GearboxState gearbox, HamJet::Types::NMEA0183Types::GearboxRatio fifiratio, HamJet::Types::NMEA0183Types::PercentageShorter fifithrottledemand, HamJet::Types::NMEA0183Types::Signal pumpstationthrottledemand, HamJet::Types::NMEA0183Types::SwitchState fificlutch, HamJet::Types::NMEA0183Types::ValidState dataisvalid)
{
    JetID = jetid;
    FiFiState = fifistate;
    FiFiFault = fififault;
    Gearbox = gearbox;
    FiFiRatio = fifiratio;
    FiFiThrottleDemand = fifithrottledemand;
    PumpStationThrottleDemand = pumpstationthrottledemand;
    FiFiClutch = fificlutch;
    DataIsValid = dataisvalid;
}

/// Encode the packable struct into a buffer.
///
/// @param pbuffer  The buffer to encode the packable struct into.
/// @param bufferCapacity  The maximum number of encoded bytes that can be written.
///
/// @return  The number of bytes encoded into the buffer.
///
int32_t NMEA0183Protocol::FireFighting::PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= MaxEncodedSize )
    {
        BaseProtocol::NMEA0183Frame frame;
        const char* ptaklerID = HamJet::Types::NMEA0183Types::ToString( talkerID, true);
        const uint8_t* psentenceID = ( const uint8_t* )NMEA0183ProtocolSentences[( uint32_t )SentenceID::FireFighting].Key.Name;
        frame.SetTalker( ( const uint8_t* )ptaklerID, StringHelper::Length( ptaklerID ) );
        frame.SetID( psentenceID, StringHelper::Length( ( const char* )psentenceID ) );

        char data[BaseProtocol::NMEA0183Frame::MaximumDataLength];
        int32_t dataLength = 0;

        // FieldFormat: ['*Jet ID', '*FiFi State', '*FiFi Fault', '*Gearbox', '*FiFi Ratio', '*FiFi Throttle Demand', '*Pump Station Throttle Demand', '*FiFi Clutch', '*Data Is Valid']

        // Jet ID is data member
        if ( HamJet::Types::IsInRange( JetID ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", JetID );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // FiFi State is data member
        if ( HamJet::Types::IsValid( FiFiState ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", FiFiState );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // FiFi Fault is data member
        if ( HamJet::Types::IsValid( FiFiFault ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", FiFiFault );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Gearbox is data member
        if ( HamJet::Types::IsValid( Gearbox ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", Gearbox );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // FiFi Ratio is data member
        if ( HamJet::Types::IsValid( FiFiRatio ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", FiFiRatio );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // FiFi Throttle Demand is data member
        if ( HamJet::Types::IsInRange( FiFiThrottleDemand ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( FiFiThrottleDemand ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Pump Station Throttle Demand is data member
        if ( HamJet::Types::IsInRange( PumpStationThrottleDemand ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%.1f", Convert::ToFloat( PumpStationThrottleDemand ) );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // FiFi Clutch is data member
        if ( HamJet::Types::IsValid( FiFiClutch ) )
        {
            dataLength = StringHelper::Format( data, BaseProtocol::NMEA0183Frame::MaximumDataLength, "%d", FiFiClutch );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }
        // Data Is Valid is data member
        if ( HamJet::Types::IsValid( DataIsValid ) )
        {
            dataLength = Convert::ValidStateToString( data, DataIsValid );

            frame.SetNextField( (uint8_t*) data, dataLength );
        }
        else
        {
            // Null field.
            frame.SetNextField( nullptr, 0 );
        }

        uint32_t size = 0;
        BaseProtocol::NMEA0183Codec::EncodeFrame( frame, pbuffer, size );
        return size;
    }
    else
    {
        return 0;
    }
}

bool NMEA0183Protocol::FireFighting::Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    // Check sentence ID first.
    if ( !Sentence::IDMatch(frame, SentenceID::FireFighting) )
    {
        return false;
    }
    // Rewind to the start of the data field(s)
    frame.Rewind();
    bool success = true;
    const uint8_t* pdata = nullptr;

    // FieldFormat: ['*Jet ID', '*FiFi State', '*FiFi Fault', '*Gearbox', '*FiFi Ratio', '*FiFi Throttle Demand', '*Pump Station Throttle Demand', '*FiFi Clutch', '*Data Is Valid']

    if ( success )
    {
        // Jet ID is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                JetID = success ? (HamJet::Types::NMEA0183Types::JetID)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // FiFi State is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                FiFiState = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JETfighterState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                FiFiState = success ? (HamJet::Types::NMEA0183Types::JETfighterState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::JETfighterState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // FiFi Fault is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                FiFiFault = HamJet::Types::Default<HamJet::Types::NMEA0183Types::SwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                FiFiFault = success ? (HamJet::Types::NMEA0183Types::SwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::SwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Gearbox is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                Gearbox = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                Gearbox = success ? (HamJet::Types::NMEA0183Types::GearboxState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // FiFi Ratio is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                FiFiRatio = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxRatio>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                FiFiRatio = success ? (HamJet::Types::NMEA0183Types::GearboxRatio)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxRatio>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // FiFi Throttle Demand is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                FiFiThrottleDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageShorter>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::PercentageShorter>( ( const char* )(pdata + 0), FiFiThrottleDemand );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Pump Station Throttle Demand is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                PumpStationThrottleDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::Signal>();
            }
            else
            {

                success = success && Convert::FloatTo<HamJet::Types::NMEA0183Types::Signal>( ( const char* )(pdata + 0), PumpStationThrottleDemand );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // FiFi Clutch is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                FiFiClutch = HamJet::Types::Default<HamJet::Types::NMEA0183Types::SwitchState>();
            }
            else
            {

                int32_t value;
                success = success && StringHelper::ConvertToInteger( ( const char* )(pdata + 0 ), value );
                FiFiClutch = success ? (HamJet::Types::NMEA0183Types::SwitchState)value : HamJet::Types::Default<HamJet::Types::NMEA0183Types::SwitchState>();
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }
    if ( success )
    {
        // Data Is Valid is data member
        if ( pdata = frame.GetNextField();
             pdata != nullptr )
        {
            // Null field
            if ( *pdata == '\0' )
            {
                DataIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
            }
            else
            {

                success = success && Convert::StringToValidState( ( const char* )(pdata + 0), DataIsValid );
            }
        }
        else
        {
            // Field is missing - null or not
            success = false;
        }
    }

    return success;

}


