/// GPS Drivers
///
/// This driver supports the Hemisphere GNSS Vector Vx0x, vShip simulator
/// and generic NMEA0183 message protocols but gives preference to the
/// proprietary Hemisphere messages
///

// Includes
#include "HJHAL/GPSDriver.h"
#include "HJHAL/HAL.h"
#include "NMEA0183Protocol/Protocol.h"
#include "HemisphereGNSSProtocol/Protocol.h"
#include "HJDataUtilities/Convert.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Macros.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Timing/TimeConverters.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::NMEA0183Types;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;


// Local Functions

HJTypes::HeadingMode ConvertToHJTypesHeadingMode( NMEA0183Types::HeadingMode headingMode )
{
    switch ( headingMode )
    {
    case NMEA0183Types::HeadingMode::GPS:
        return HJTypes::HeadingMode::GPS;

    case NMEA0183Types::HeadingMode::Gyro:
        return HJTypes::HeadingMode::Gyro;

    case NMEA0183Types::HeadingMode::Unknown:
        return HJTypes::HeadingMode::Unknown;

    default:
        // Should never get here
        _DEBUG_ASSERT_( false );
        return HJTypes::HeadingMode::Error;
    }
}

PositionFixStatus ConvertToHJTypesPositionFixStatus( HemisphereGNSSProtocol::NavigationMode value )
{
    switch ( value )
    {
    case HemisphereGNSSProtocol::NavigationMode::NoFix:
        return PositionFixStatus::NoFix;

    case HemisphereGNSSProtocol::NavigationMode::Fix2DNoDiff:
        return PositionFixStatus::Fix2D;

    case HemisphereGNSSProtocol::NavigationMode::Fix3DNoDiff:
        return PositionFixStatus::Fix3D;

    case HemisphereGNSSProtocol::NavigationMode::Fix2DWithDiff:
        return PositionFixStatus::Fix2DDifferential;

    case HemisphereGNSSProtocol::NavigationMode::Fix3DWithDiff:
    case HemisphereGNSSProtocol::NavigationMode::RTKFloat:
    case HemisphereGNSSProtocol::NavigationMode::RTKFixedInteger:
        return PositionFixStatus::Fix3DDifferential;

    default:
        // Should never get here
        _DEBUG_ASSERT_( false );
        return PositionFixStatus::Error;
    }
}

PositionFixStatus ConvertToHJTypesPositionFixStatus( GPSQuality value )
{
    switch ( value )
    {
    case GPSQuality::NoGPS:
        return PositionFixStatus::NoFix;

    case GPSQuality::GPSFix:
        return PositionFixStatus::Fix3D;

    case GPSQuality::DGPSFix:
        return PositionFixStatus::Fix3DDifferential;

    case GPSQuality::PreciseGPS:
    case GPSQuality::RTKFloat:
    case GPSQuality::RTKFixedInteger:
        return PositionFixStatus::Fix3DDifferential;

    default:
        // Should never get here
        _DEBUG_ASSERT_( false );
        return PositionFixStatus::Error;
    }
}

bool FixStatusIsUseful( PositionFixStatus fixStatus )
{
    return ( IsValid( fixStatus ) &&
             ( fixStatus != PositionFixStatus::NoFix ) &&
             ( fixStatus != PositionFixStatus::NotFitted ) &&
             ( fixStatus != PositionFixStatus::Unknown ) );
}


// Class Implementation

GPSDriver::GPSDriver( USARTDriver* pusart ) :
    _pusart( pusart ),
    _gpsType ( GPSType::Invalid ),
    // We only default enable this on the VectorVx0x and Generic GPS's
    _syncToRTC( false )
{
    static_assert(GPSDriver::_SoftwareVersionLength == HamJet::Protocols::NMEA0183Protocol::HemisphereReceiverInformation::MaxSoftwareVersionLength,
        "Software Version Length Not Equal");

    // Expire the message timers straight away (but not the Rate Of Turn Trust timer)
    _genericVelocityMessageTimer.Start( 0 );
    _genericPositionMessageTimer.Start( 0 );
    _genericHeadingMessageTimer.Start( 0 );
    _genericDOPsMessageTimer.Start( 0 );
    _proprietaryVelocityMessageTimer.Start( 0 );
    _proprietaryPositionMessageTimer.Start( 0 );
    _proprietaryHeadingMessageTimer.Start( 0 );
    _proprietaryDOPsMessageTimer.Start( 0 );
    _rateOfTurnMessageTimer.Start( 0 );
}

void GPSDriver::SetGPSType( GPSType gpsType )
{
    _gpsType = gpsType;
    // Enable for all GPSTypes except vShip
    _syncToRTC = ( _gpsType == GPSType::VectorV104 ) ||
                 ( _gpsType == GPSType::VectorV123 ) ||
                 ( _gpsType == GPSType::VectorV200 ) ||
                 ( _gpsType == GPSType::Generic );
}

bool GPSDriver::GPSTypeIsHemisphereVectorVxxx()
{
    return ( ( _gpsType == GPSType::VectorV200 ) ||
             ( _gpsType == GPSType::VectorV104 ) ||
             ( _gpsType == GPSType::VectorV123 ) );
}

bool GPSDriver::Latitude( double& degrees )
{
    Update();
    if ( !( _proprietaryPositionMessageTimer.IsExpired() && _genericPositionMessageTimer.IsExpired() ) &&
         FixStatusIsUseful( _fixStatus ) &&
         IsFinite( _latitude ) )
    {
        degrees = _latitude;
        return true;
    }
    return false;
}

bool GPSDriver::Longitude( double& degrees )
{
    Update();
    if ( !( _proprietaryPositionMessageTimer.IsExpired() && _genericPositionMessageTimer.IsExpired() ) &&
         FixStatusIsUseful( _fixStatus ) &&
         IsFinite( _longitude ) )
    {
        degrees = _longitude;
        return true;
    }
    return false;
}

bool GPSDriver::VelocityNorth( float& metersPerSecond )
{
    Update();
    if ( !_proprietaryVelocityMessageTimer.IsExpired() &&
         FixStatusIsUseful( _fixStatus ) &&
         IsFinite( _velocityNorth ) )
    {
        metersPerSecond = _velocityNorth;
        return true;
    }
    else if ( !_genericVelocityMessageTimer.IsExpired() &&
              IsFinite( _velocityNorth ) )
    {
        metersPerSecond = _velocityNorth;
        return true;
    }
    else
    {
        // Do nothing, we haven't been receiving messages
    }
    return false;
}

bool GPSDriver::VelocityEast( float& metersPerSecond )
{
    Update();
    if ( !_proprietaryVelocityMessageTimer.IsExpired() &&
         FixStatusIsUseful( _fixStatus ) &&
         IsFinite( _velocityEast ) )
    {
        metersPerSecond = _velocityEast;
        return true;
    }
    else if ( !_genericVelocityMessageTimer.IsExpired() &&
              IsFinite( _velocityEast ) )
    {
        metersPerSecond = _velocityEast;
        return true;
    }
    else
    {
        // Do nothing, we haven't been receiving messages
    }
    return false;
}

bool GPSDriver::HDOP( PercentageLowShort& hdop )
{
    Update();
    if ( !( _proprietaryDOPsMessageTimer.IsExpired() && _genericDOPsMessageTimer.IsExpired() ) )
    {
        hdop = _hdop;
        return true;
    }
    return false;
}

bool GPSDriver::SatelliteCount( CountShorter& satelliteCount )
{
    Update();
    if ( !( _proprietaryPositionMessageTimer.IsExpired() && _genericPositionMessageTimer.IsExpired() ) )
    {
        satelliteCount = _satelliteCount;
        return true;
    }
    return false;
}

bool GPSDriver::FixStatus( PositionFixStatus& fixStatus )
{
    Update();
    if ( !( _proprietaryPositionMessageTimer.IsExpired() && _genericPositionMessageTimer.IsExpired() ) )
    {
        fixStatus = _fixStatus;
        return true;
    }
    return false;
}

bool GPSDriver::FixStatusTime( TimeIntervalUltraHigh& fixStatusTime )
{
    if ( _fixStatusTime.IsRunning() )
    {
        uint32_t fixStatusTimeSeconds = _fixStatusTime.ElapsedMilliseconds() / 1000;
        fixStatusTime = Convert::IntegerTo<TimeIntervalUltraHigh>( fixStatusTimeSeconds, true );
        return true;
    }
    return false;
}

bool GPSDriver::Heading( float& radians )
{
    Update();
    // If the Mode is Unknown then whatever heading we've got stored is invalid!
    if ( !( _proprietaryHeadingMessageTimer.IsExpired() && _genericHeadingMessageTimer.IsExpired() ) &&
         IsValid( _headingMode ) &&
         ( _headingMode != HJTypes::HeadingMode::NotFitted ) &&
         IsFinite( _headingDegrees ) )
    {
        radians = DegreesToRadians( _headingDegrees );
        return true;
    }
    return false;
}

bool GPSDriver::HeadingMode( HJTypes::HeadingMode& headingMode )
{
    Update();
    if ( !( _proprietaryHeadingMessageTimer.IsExpired() && _genericHeadingMessageTimer.IsExpired() ) )
    {
        headingMode = _headingMode;
        return true;
    }
    return false;
}

bool GPSDriver::HeadingModeTime( TimeIntervalUltraHigh& headingModeTime )
{
    if ( _headingModeTime.IsRunning() )
    {
        uint32_t headingModeTimeSeconds = _headingModeTime.ElapsedMilliseconds() / 1000;
        headingModeTime = Convert::IntegerTo<TimeIntervalUltraHigh>( headingModeTimeSeconds, true );
        return true;
    }
    return false;
}

bool GPSDriver::RateOfTurn( float& radiansPerSecond )
{
    Update();
    if ( _rateOfTurnMessageTimer.IsExpired() )
    {
        // Stop trusting once we've lost this message (and report failure).
        _rateOfTurnUntrustedTimer.Stop();
    }
    else if ( _rateOfTurnUntrustedTimer.IsExpired() &&
        IsFinite( _rateOfTurnDegreesPerMinute ) )
    {
        radiansPerSecond = ( DegreesToRadians( _rateOfTurnDegreesPerMinute ) / 60.0f );
        return true;
    }
    else
    {
        // We have received a message but we don't trust it yet, or we trust it but it's bad
        // so we don't want to let it escape out of this driver.
    }
    return false;
}


bool GPSDriver::SoftwareVersion( const char** ppsoftwareVersion )
{
    Update();
    if ( _gpsType == GPSType::Generic || _gpsType == GPSType::VShip )
    {
        *ppsoftwareVersion = _pAllowedSoftwareVersion;
        return true;
    }

    if ( _softwareVersionIsKnown &&
        ( ppsoftwareVersion != nullptr ) )
    {
        *ppsoftwareVersion = _softwareVersion;
        return true;
    }
    else
    {
        // Send the request for the version if we don't have it already.
        // PENDING: This should be encoded by the codec. As the codec currently only supports
        // decoding, this has been left hard coded for now.
        static const uint8_t versionRequest[] = { '$', 'J', 'I', '\r', '\n' };
        static const uint32_t versionRequestCount = NUM_ELEMS( versionRequest );

        if ( _pusart != nullptr )
        {
            // Hopefully we catch it next time
            _pusart->Write( versionRequest, versionRequestCount );
        }
        else
        {
            // We don't have the version but we have no way to request it.
        }
    }
    return false;
}

void GPSDriver::Update()
{
    if ( _pusart == nullptr )
    {
        // No USART means no bytes in, no point updating.
        return;
    }

    // If Update is called 10 times per second, we need to be able to read at least 480 bytes to handle 38400baud at full load.
    // Note that the cost here is worst-case execution time, not RAM. We only ever need to store exactly one message in each codec.
    const uint32_t MaximumReadCount = 512;
    uint32_t read = 0;
    uint32_t totalRead = 0;
    // Read a byte at a time from the USART buffer, up to the maximum number of bytes or until there are no more bytes in the USART
    do
    {
        uint8_t byte = 0xFF;
        read = _pusart->Read( &byte, 1 );
        if ( read == 0 )
        {
            // No more data, the loop will stop
        }
        else
        {
            totalRead += read;
            if (_gpsType == GPSType::VShip && '*' == byte )
            {
                // vShip places *24 on the end of all RMC sentences ... rather ironic given that
                // checksums are optional according to NMEA0183 spec
                // this is a kludge to replace the checksum with <CR><LF>, so that the
                // _nmea0183Codec will receive the frame ... the remaining characters are just
                // swallowed by the codec until a new sync is received.
                _nmea0183Codec.DecodeByte( '\r' );
                byte = '\n';
            }
            // Throw the byte to both decoders and see what they can make of it
            if ( _nmea0183Codec.DecodeByte( byte ) )
            {
                BaseProtocol::NMEA0183Frame frame;
                if ( _nmea0183Codec.FetchFrame( frame ) )
                {
                    DecodeNMEA0183Frame( frame );
                }
            }
            if ( _hemisphereCodec.DecodeByte( byte ) )
            {
                BaseProtocol::HemisphereGNSSFrame frame;
                if ( _hemisphereCodec.FetchFrame( frame ) )
                {
                    DecodeHemisphereGNSSFrame( frame );
                }
            }
        }
    } while ( ( read != 0 ) && ( totalRead < MaximumReadCount ) );
}

void GPSDriver::DecodeNMEA0183Frame( BaseProtocol::NMEA0183Frame& frame )
{
    TalkerID talker = NMEA0183Protocol::Sentence::Talker( frame );
    NMEA0183Protocol::SentenceID id = NMEA0183Protocol::Sentence::ID( frame );
    if ( id == NMEA0183Protocol::SentenceID::HemisphereProprietary )
    {
        if ( !GPSTypeIsHemisphereVectorVxxx() )
        {
            Trace::WriteLine( "%s: Unexpected HemisphereProprietary sentence", __FUNCTION__ );
        }
        else if ( talker == TalkerID::Proprietary )
        {
            NMEA0183Protocol::HemisphereProprietary sentence;
            // Only support HPR. See NMEA0183 Protocol definition.
            if ( sentence.Decode( frame ) )
            {
                static uint32_t unknownModeGraceCount = 0;
                HJTypes::HeadingMode previousHeadingMode = _headingMode;

                if ( sentence.Mode == NMEA0183Types::HeadingMode::Unknown )
                {
                    if ( ++unknownModeGraceCount > _UnknownModeGraceThreshold )
                    {
                        // Accept the Unknown Mode
                        unknownModeGraceCount = 0;
                        _headingMode = ConvertToHJTypesHeadingMode( sentence.Mode );
                    }
                }
                else
                {
                    unknownModeGraceCount = 0;
                    _headingMode = ConvertToHJTypesHeadingMode( sentence.Mode );
                    _headingDegrees = Convert::ToFloat( sentence.Heading );
                }

                _headingModeTime.RestartIf( previousHeadingMode != _headingMode );
                _proprietaryHeadingMessageTimer.Start( _FastRateMessageTimeout );
            }
        }
        else
        {
            // Talker ID not supported
            Trace::WriteLine( "%s: Unsupported TalkerID", __FUNCTION__ );
            return;
        }
    }
    else if ( id == NMEA0183Protocol::SentenceID::RateOfTurn )
    {
        switch ( talker )
        {
        case TalkerID::GPS:
        case TalkerID::GNSS:
        case TalkerID::Gyro:
        case TalkerID::TurnIndicator:
        {
            NMEA0183Protocol::RateOfTurn sentence;
            if ( sentence.Decode( frame ) )
            {
                // Start the Trust Timer if it's the first time we've seen the RateOfTurn message,
                // or seen it return after being absent. To keep the behaviour in Status sane,
                // the actual ignoring of untrusted values happens in the RateOfTurn accessor method.
                if ( ( _rateOfTurnMessageTimer.IsExpired() ) &&
                    ( !_rateOfTurnUntrustedTimer.IsRunning() ) )
                {
                    _rateOfTurnUntrustedTimer.Start( _RateOfTurnUntrustedTimeout );
                }

                _rateOfTurnDegreesPerMinute = Convert::ToFloat( sentence.RateOfTurnDegreesPerMinute );

                _rateOfTurnMessageTimer.Start( _FastRateMessageTimeout );
            }
            break;
        }

        default:
        {
            // Talker ID not supported
            Trace::WriteLine( "%s: Unsupported TalkerID", __FUNCTION__ );
            break;
        }
        }
    }
    else if ( id == NMEA0183Protocol::SentenceID::TimeAndDate )
    {
        switch ( talker )
        {
        case TalkerID::GPS:
        case TalkerID::GNSS:
        {
            NMEA0183Protocol::TimeAndDate sentence;
            if ( _syncToRTC && sentence.Decode( frame ) )
            {
                DateTime utc = { sentence.Year, sentence.Month, sentence.Day,
                                 sentence.UTCTime.Hour, sentence.UTCTime.Minute, (uint8_t)sentence.UTCTime.Second
                };
                uint32_t time;
                TimeConverters::UTCToUnixTime( utc, time );

                UnixTime unixTime = time;
                HJTypes::CentiSeconds secondsFraction = Convert::TypeTo<HJTypes::CentiSeconds>( sentence.UTCTime.CentiSeconds );

                HAL::SetTime( unixTime, secondsFraction );
            }
            break;
        }

        default:
        {
            // Talker ID not supported
            Trace::WriteLine( "%s: Unsupported TalkerID", __FUNCTION__ );
            break;
        }
        }
    }
    else if ( id == NMEA0183Protocol::SentenceID::TrueHeading )
    {
        if ( _gpsType != GPSType::Generic )
        {
            Trace::WriteLine( "%s: Unexpected TrueHeading sentence", __FUNCTION__ );
        }
        else
        {
            // TrueHeading data has priority over the HemisphereHPR data,
            // as a ships Gyro will have greater heading accuracy.
            switch ( talker )
            {
            case TalkerID::GPS:
            case TalkerID::GNSS:
            case TalkerID::Gyro:
            {
                NMEA0183Protocol::TrueHeading sentence;
                if ( sentence.Decode( frame ) && IsValid( sentence.HeadingDegrees ) )
                {
                    _headingDegrees = Convert::ToFloat( sentence.HeadingDegrees );

                    HJTypes::HeadingMode previousHeadingMode = _headingMode;
                    // Based on the talker ID we can determine the heading mode
                    if ( talker == TalkerID::GPS || talker == TalkerID::GNSS )
                    {
                        _headingMode = HJTypes::HeadingMode::GPS;
                    }
                    else if ( talker == TalkerID::Gyro )
                    {
                        _headingMode = HJTypes::HeadingMode::Gyro;
                    }
                    else
                    {
                        // Unrecognised heading mode
                    }

                    _headingModeTime.RestartIf( previousHeadingMode != _headingMode );
                    _genericHeadingMessageTimer.Start( _FastRateMessageTimeout );
                }
                break;
            }
            default:
            {
                // Talker ID not supported
                Trace::WriteLine( "%s: Unsupported TalkerID", __FUNCTION__ );
                break;
            }
            }
        }
    }
    else if ( id == NMEA0183Protocol::SentenceID::COGAndGroundSpeed )
    {
        if ( _gpsType != GPSType::Generic )
        {
            Trace::WriteLine( "%s: Unexpected COGAndGroundSpeed sentence", __FUNCTION__ );
        }
        else
        {
            switch ( talker )
            {
            case TalkerID::GPS:
            case TalkerID::GNSS:
            {
                NMEA0183Protocol::COGAndGroundSpeed sentence;
                if ( sentence.Decode( frame ) && IsInRange( sentence.SpeedKnots ) && IsInRange( sentence.TrackMadeGoodTrue ) )
                {
                    float trackTrue = Convert::ToFloat( sentence.TrackMadeGoodTrue );
                    float speedMps = Convert::ToFloat( sentence.SpeedKnots ) * SpeedKnotsToMeterPerSecond;

                    _velocityNorth = HamJet::RTE::Math::Cos( DegreesToRadians( trackTrue ) ) * speedMps;
                    _velocityEast = HamJet::RTE::Math::Sin( DegreesToRadians( trackTrue ) ) * speedMps;
                    _genericVelocityMessageTimer.Start( _FastRateMessageTimeout );
                }
                break;
            }

            default:
            {
                // Talker ID not supported
                Trace::WriteLine( "%s: Unsupported TalkerID", __FUNCTION__ );
                break;
            }
            }
        }
    }
    else if ( id == NMEA0183Protocol::SentenceID::GPSPositionAndFixData )
    {
        if ( _gpsType != GPSType::Generic )
        {
            Trace::WriteLine( "%s: Unexpected GPSPositionAndFixData sentence", __FUNCTION__ );
        }
        else
        {
            switch ( talker )
            {
            case TalkerID::GPS:
            case TalkerID::GNSS:
            {
                NMEA0183Protocol::GPSPositionAndFixData sentence;
                if ( sentence.Decode( frame ) &&
                     IsValid( sentence.Latitude ) &&
                     IsValid( sentence.Longitude ) &&
                     (sentence.LatitudeNS != CardinalDirection::Unknown) &&
                     (sentence.LongitudeEW != CardinalDirection::Unknown) &&
                     (HamJet::RTE::Math::Abs( Convert::ToDouble( sentence.Latitude ) ) <= 90.0) &&
                     (HamJet::RTE::Math::Abs( Convert::ToDouble( sentence.Longitude ) ) <= 180.0)
                     )
                {
                    PositionFixStatus previousFixStatus = _fixStatus;

                    _latitude = sentence.LatitudeNS == CardinalDirection::South ? -1.0 * Convert::ToDouble( sentence.Latitude ) : Convert::ToDouble( sentence.Latitude );
                    _longitude = sentence.LongitudeEW == CardinalDirection::West ? -1.0 * Convert::ToDouble( sentence.Longitude ) : Convert::ToDouble( sentence.Longitude );
                    _satelliteCount = (sentence.NumberOfSatellites > CountShorter::Maximum) ? CountShorter::OutOfRangeHigh : sentence.NumberOfSatellites;
                    _fixStatus = ConvertToHJTypesPositionFixStatus( (GPSQuality)sentence.GPSQuality );

                    _differentialAge = (sentence.AgeOfDiffGPS >= TimeInterval::Maximum) ? TimeInterval::Maximum : sentence.AgeOfDiffGPS;

                    _fixStatusTime.RestartIf( previousFixStatus != _fixStatus );
                    _genericPositionMessageTimer.Start( _FastRateMessageTimeout );

                    if ( _proprietaryDOPsMessageTimer.IsExpired() && IsValid( sentence.HDOP ) )
                    {
                        _hdop = Convert::TypeTo<PercentageLowShort>( sentence.HDOP, true );
                        _genericDOPsMessageTimer.Start( _SlowRateMessageTimeout );
                    }
                }
                break;
            }
            default:
            {
                // Talker ID not supported
                Trace::WriteLine( "%s: Unsupported TalkerID", __FUNCTION__ );
                break;
            }
            }
        }
    }
    else if ( id == NMEA0183Protocol::SentenceID::HemisphereReceiverInformation )
    {
        // Responses don't have message timers as they are not periodic!

        if ( talker == TalkerID::ReceiverResponse )
        {
            NMEA0183Protocol::HemisphereReceiverInformation sentence;
            if ( sentence.Decode( frame ) )
            {
                StringHelper::Copy( _softwareVersion, _SoftwareVersionLength, sentence.SoftwareVersion );
                _softwareVersionIsKnown = true;
                Trace::WriteLine( "%s: S/W Version = %s", __FUNCTION__, _softwareVersion );
            }
        }
        else
        {
            // Talker ID not supported
            Trace::WriteLine( "%s: Unsupported TalkerID", __FUNCTION__ );
        }
    }
    else if ( id == NMEA0183Protocol::SentenceID::ProprietaryVShipMotion )
    {
        if ( _gpsType != GPSType::VShip )
        {
            Trace::WriteLine( "%s: Unexpected ProprietaryVShipMotion sentence", __FUNCTION__ );
        }
        else if ( talker == TalkerID::ProprietaryVShip )
        {
            NMEA0183Protocol::ProprietaryVShipMotion sentence;
            if ( sentence.Decode( frame ) && IsValid( sentence.XMotion ) && IsValid( sentence.ZMotion ) )
            {
                _velocityNorth = Convert::ToFloat( sentence.ZMotion );
                _velocityEast = Convert::ToFloat( sentence.XMotion );
                _proprietaryVelocityMessageTimer.Start( _SlowRateMessageTimeout );
            }
        }
        else
        {
            // Talker ID not supported
            Trace::WriteLine( "%s: Unsupported TalkerID", __FUNCTION__ );
        }
    }
    else if ( id == NMEA0183Protocol::SentenceID::ProprietaryVShipRollPitchYaw )
    {
        if ( _gpsType != GPSType::VShip )
        {
            Trace::WriteLine( "%s: Unexpected ProprietaryVShipRollPitchYaw sentence", __FUNCTION__ );
        }
        else if ( talker == TalkerID::ProprietaryVShip )
        {
            NMEA0183Protocol::ProprietaryVShipRollPitchYaw sentence;
            if ( sentence.Decode( frame ) )
            {
                // Calculate Rate of turn in Degrees per minute
                // Assume messages arrive at 5 Hz
                // This is a rough approximation, but OK for simulation
                if ( _proprietaryHeadingMessageTimer.IsActive() )
                {
                    // Start the Trust Timer if it's the first time we've seen the RateOfTurn message,
                    // or seen it return after being absent. To keep the behaviour in Status sane,
                    // the actual ignoring of untrusted values happens in the RateOfTurn accessor method.
                    if ( ( _rateOfTurnMessageTimer.IsExpired() ) &&
                         ( !_rateOfTurnUntrustedTimer.IsRunning() ) )
                    {
                        _rateOfTurnUntrustedTimer.Start( _RateOfTurnUntrustedTimeout );
                    }

                    // We know our last heading, so we can calculate a rate of turn
                    float headingChange = Convert::ToFloat( sentence.Heading ) - _headingDegrees;

                    // Handle the wrap translations that happen around 0deg heading
                    if ( headingChange > 180.0f )
                    {
                        headingChange -= 360.0f;
                    }
                    else if ( headingChange < -180.0f )
                    {
                        headingChange += 360.0f;
                    }
                    else
                    {
                        // Leave 'headingChange' as-is
                    }
                    // 5Hz to 'per second' conversion to 'per minute'
                    _rateOfTurnDegreesPerMinute = ( headingChange / 0.2f ) * 60.0f;
                    _rateOfTurnMessageTimer.Start( _SlowRateMessageTimeout );
                }
                HJTypes::HeadingMode previousHeadingMode = _headingMode;
                _headingDegrees = Convert::ToFloat( sentence.Heading );
                // Also Can't get Heading Mode from vShip, so we just lie
                _headingMode = HJTypes::HeadingMode::GPS;
                _proprietaryHeadingMessageTimer.Start( _SlowRateMessageTimeout );
                _headingModeTime.RestartIf( previousHeadingMode != _headingMode );
            }
        }
        else
        {
            // Talker ID not supported
            Trace::WriteLine( "%s: Unsupported TalkerID", __FUNCTION__ );
        }
    }
    else if ( id == NMEA0183Protocol::SentenceID::RecommendedMinimumSpecificGNSSData )
    {
        if ( _gpsType != GPSType::VShip )
        {
            Trace::WriteLine( "%s: Unexpected RecommendedMinimumSpecificGNSSData sentence", __FUNCTION__ );
        }
        else if ( talker == TalkerID::GPS )
        {
            NMEA0183Protocol::RecommendedMinimumSpecificGNSSData sentence;
            if ( sentence.Decode( frame ) && IsValid( sentence.Latitude ) && IsValid( sentence.Longitude ) )
            {
                PositionFixStatus previousFixStatus = _fixStatus;
                _latitude = Convert::ToDouble( sentence.Latitude );
                _longitude = Convert::ToDouble( sentence.Longitude );

                // vShip always returns 'Valid' Fix. Also Can't get HDOP or Satellite count from vShip, so we just lie
                _hdop = Convert::FloatTo<PercentageLowShort>( 0.5f );
                _satelliteCount = 10;
                _fixStatus = PositionFixStatus::Fix3D;
                // as the fix status will never change we do not restart the _fixStatusTime
                _headingMode = HJTypes::HeadingMode::GPS;
                _proprietaryPositionMessageTimer.Start( _SlowRateMessageTimeout );
                _proprietaryDOPsMessageTimer.Start( _SlowRateMessageTimeout );
                _fixStatusTime.RestartIf( previousFixStatus != _fixStatus );
            }
        }
        else
        {
            // Talker ID not supported
            Trace::WriteLine( "%s: Unsupported TalkerID", __FUNCTION__ );
        }
    }
    else
    {
        // Unsupported Sentence
    }
}

void GPSDriver::DecodeHemisphereGNSSFrame( BaseProtocol::HemisphereGNSSFrame& frame )
{
    HemisphereGNSSProtocol::MessageID id = HemisphereGNSSProtocol::Message::ID( frame );
    if ( id == HemisphereGNSSProtocol::MessageID::GNSSPosition )
    {
        if ( !GPSTypeIsHemisphereVectorVxxx() )
        {
            Trace::WriteLine( "%s: Unexpected HemisphereGNSS sentence", __FUNCTION__ );
        }
        else
        {
            HemisphereGNSSProtocol::GNSSPosition message;
            if ( message.Decode( frame ) )
            {
                PositionFixStatus previousFixStatus = _fixStatus;

                _latitude = message.Latitude;
                _longitude = message.Longitude;
                _velocityNorth = message.VNorth;
                _velocityEast = message.VEast;
                _satelliteCount = (message.NumOfSats > CountShorter::Maximum) ? CountShorter::OutOfRangeHigh : message.NumOfSats;
                _fixStatus = ConvertToHJTypesPositionFixStatus( message.NavMode );
                uint16_t differentialAge = (message.ExtendedAgeOfDiff != 0) ? message.ExtendedAgeOfDiff : message.AgeOfDiff;
                _differentialAge = (differentialAge >= TimeInterval::Maximum) ? TimeInterval::Maximum : differentialAge;

                _fixStatusTime.RestartIf( previousFixStatus != _fixStatus );
                _proprietaryPositionMessageTimer.Start( _FastRateMessageTimeout );
                _proprietaryVelocityMessageTimer.Start( _FastRateMessageTimeout );
            }
        }
    }
    else if ( id == HemisphereGNSSProtocol::MessageID::GPSDOPs )
    {
        if ( !GPSTypeIsHemisphereVectorVxxx() )
        {
            Trace::WriteLine( "%s: Unexpected GPSDOPs sentence", __FUNCTION__ );
        }
        else
        {
            HemisphereGNSSProtocol::GPSDOPs message;
            if ( message.Decode( frame ) )
            {
                if ( message.HDOPTimesTen > PercentageShort::Maximum )
                {
                    _hdop = PercentageShort::Maximum;
                }
                else
                {
                    static_assert(decltype(_hdop)::Scale == 10, "Below assignment assumes Scale of 10");
                    _hdop = static_cast<PercentageLowShort::BaseT>(message.HDOPTimesTen);
                }

                _proprietaryDOPsMessageTimer.Start( _SlowRateMessageTimeout );
            }
        }
    }
    else
    {
        // Unsupported Message
    }
}


ErrorNo GPSDriver::Status() const
{
    if ( _genericVelocityMessageTimer.IsExpired() &&
         _genericPositionMessageTimer.IsExpired() &&
         _genericHeadingMessageTimer.IsExpired() &&
         _genericDOPsMessageTimer.IsExpired() &&
         _proprietaryVelocityMessageTimer.IsExpired() &&
         _proprietaryPositionMessageTimer.IsExpired() &&
         _proprietaryHeadingMessageTimer.IsExpired() &&
         _proprietaryDOPsMessageTimer.IsExpired() &&
         _rateOfTurnMessageTimer.IsExpired() )
    {
        return ErrorNo::ErrorInvalid;
    }
    else if ( ( _proprietaryVelocityMessageTimer.IsExpired() && _genericVelocityMessageTimer.IsExpired() ) ||
              ( _proprietaryPositionMessageTimer.IsExpired() && _genericPositionMessageTimer.IsExpired() ) ||
              ( _proprietaryHeadingMessageTimer.IsExpired() && _genericHeadingMessageTimer.IsExpired() ) ||
              _rateOfTurnMessageTimer.IsExpired() ||
              ( _proprietaryDOPsMessageTimer.IsExpired() && _genericDOPsMessageTimer.IsExpired() ) ||
              !IsValid( _fixStatus ) ||
              ( _fixStatus == PositionFixStatus::NoFix ) ||
              ( _fixStatus == PositionFixStatus::NotFitted ) ||
              ( _fixStatus == PositionFixStatus::Unknown ) ||
              !IsValid( _headingMode ) ||
              ( _headingMode == HJTypes::HeadingMode::NotFitted ) )
    {
        return ErrorNo::ErrorInvalidDevice;
    }
    else
    {
        return ErrorNo::ErrorOK;
    }
}

// Diagnostic Interface (GPSDriverDiagnostics class) Implementation
const char* GPSDriver::SoftwareVersion() const
{
    if ( _gpsType == GPSType::Generic || _gpsType == GPSType::VShip )
    {
        return _pAllowedSoftwareVersion;

    }
    else
    {
        return _softwareVersion;
    }
}

HJTypes::AngleDegreesBipolarLong GPSDriver::Latitude() const
{
    if ( !( _proprietaryPositionMessageTimer.IsExpired() && _genericPositionMessageTimer.IsExpired() ) &&
         IsFinite( _latitude ) )
    {
        return Convert::DoubleTo<HJTypes::AngleDegreesBipolarLong>( _latitude );
    }
    return HJTypes::AngleDegreesBipolarLong::Error;
}

HJTypes::AngleDegreesBipolarLong GPSDriver::Longitude() const
{
    if ( !( _proprietaryPositionMessageTimer.IsExpired() && _genericPositionMessageTimer.IsExpired() ) &&
         IsFinite( _longitude ) )
    {
        return Convert::DoubleTo<HJTypes::AngleDegreesBipolarLong>( _longitude );
    }
    return HJTypes::AngleDegreesBipolarLong::Error;
}

AngleDegrees GPSDriver::Heading() const
{
    if ( !( _proprietaryHeadingMessageTimer.IsExpired() && _genericHeadingMessageTimer.IsExpired() ) &&
         IsFinite( _headingDegrees ) )
    {
        return Convert::DoubleTo<AngleDegrees>( _headingDegrees );
    }
    return AngleDegrees::Error;
}

PositionFixStatus GPSDriver::FixStatus() const
{
    if ( !( _proprietaryPositionMessageTimer.IsExpired() && _genericPositionMessageTimer.IsExpired() ) )
    {
        return _fixStatus;
    }
    return PositionFixStatus::Error;
}

TimeIntervalUltraHigh GPSDriver::FixStatusTime()
{
    TimeIntervalUltraHigh fixStatusTime = TimeIntervalUltraHigh::Maximum;
    FixStatusTime( fixStatusTime );
    return fixStatusTime;
}

PercentageLowShort GPSDriver::HDOP() const
{
    if ( !( _proprietaryDOPsMessageTimer.IsExpired() && _genericDOPsMessageTimer.IsExpired() ) )
    {
        return _hdop;
    }
    return PercentageLowShort::Error;
}

CountShorter GPSDriver::SatelliteCount() const
{
    if ( !( _proprietaryPositionMessageTimer.IsExpired() && _genericPositionMessageTimer.IsExpired() ) )
    {
        return _satelliteCount;
    }
    return CountShorter::Error;
}

HJTypes::HeadingMode GPSDriver::HeadingMode() const
{
    if ( !( _proprietaryHeadingMessageTimer.IsExpired() && _genericHeadingMessageTimer.IsExpired() ) )
    {
        return _headingMode;
    }
    return HJTypes::HeadingMode::Error;
}
