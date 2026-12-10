/// A mock implementation of a GPSDriver for use in ACUControl Unit Tests.
///

#include "MockGPSDriver.h"
#include "HJHAL/GPSDriver.h"

#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

using namespace MockGPSDriver;
using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;


bool GPSDriver::Latitude( double& degrees )
{
    if ( !Math::IsFinite( MockGPSDriver::Latitude ) )
    {
        return false;
    }
    degrees = MockGPSDriver::Latitude;
    return true;
}

bool GPSDriver::Longitude( double& degrees )
{
    if ( !Math::IsFinite( MockGPSDriver::Longitude ) )
    {
        return false;
    }
    degrees = MockGPSDriver::Longitude;
    return true;
}

bool GPSDriver::VelocityNorth( float& metersPerSecond )
{
    if ( isnan( MockGPSDriver::VelocityNorth ) )
    {
        return false;
    }
    metersPerSecond = MockGPSDriver::VelocityNorth;
    return true;
}

bool GPSDriver::VelocityEast( float& metersPerSecond )
{
    if ( isnan( MockGPSDriver::VelocityEast ) )
    {
        return false;
    }
    metersPerSecond = MockGPSDriver::VelocityEast;
    return true;
}

bool GPSDriver::HDOP( PercentageLowShort& hdop )
{
    if ( !IsInRange( MockGPSDriver::HDOP ) )
    {
        return false;
    }
    hdop = MockGPSDriver::HDOP;
    return true;
}

bool GPSDriver::SatelliteCount( CountShorter& count )
{
    if ( MockGPSDriver::SatelliteCount == UINT8_MAX )
    {
        return false;
    }
    if ( MockGPSDriver::SatelliteCount > CountShorter::Maximum)
    {
        count = CountShorter::Maximum;
    }
    else
    {
        count = MockGPSDriver::SatelliteCount;
    }
    return true;
}

bool GPSDriver::FixStatus( PositionFixStatus& fixStatus )
{
    fixStatus = MockGPSDriver::FixStatus;
    return true;
}

bool GPSDriver::FixStatusTime( TimeIntervalUltraHigh& fixStatusTime )
{
    fixStatusTime = MockGPSDriver::FixStatusTime;
    return true;
}

bool GPSDriver::Heading( float& radians )
{
    if ( isnan( MockGPSDriver::Heading ) )
    {
        return false;
    }
    radians = MockGPSDriver::Heading;
    return true;
}

bool GPSDriver::HeadingMode( HJTypes::HeadingMode& headingMode )
{
    headingMode = MockGPSDriver::HeadingMode;
    return true;
}

bool GPSDriver::HeadingModeTime( TimeIntervalUltraHigh& headingModeTime )
{
    headingModeTime = MockGPSDriver::HeadingModeTime;
    return true;
}

bool GPSDriver::RateOfTurn( float& radiansPerSecond )
{
    if ( isnan( MockGPSDriver::RateOfTurn ) )
    {
        return false;
    }
    radiansPerSecond = MockGPSDriver::RateOfTurn;
    return true;
}

bool GPSDriver::SoftwareVersion( const char** ppsoftwareVersion )
{
    *ppsoftwareVersion = MockGPSDriver::pSoftwareVersion;
    return true;
}

ErrorNo GPSDriver::Status() const
{
    return MockGPSDriver::Status;
}


void Update()
{

}

// Diagnostic Interface (GPSDriverDiagnostics class) Implementation
const char* GPSDriver::SoftwareVersion() const
{
    return _softwareVersion;
}

AngleDegreesBipolarLong GPSDriver::Latitude() const
{
    return Convert::DoubleTo<AngleDegreesBipolarLong>( MockGPSDriver::Latitude, true );
}

AngleDegreesBipolarLong GPSDriver::Longitude() const
{
    return Convert::DoubleTo<AngleDegreesBipolarLong>( MockGPSDriver::Longitude, true );
}

AngleDegrees GPSDriver::Heading() const
{
    return Convert::FloatTo<AngleDegrees>( Math::RadiansToDegrees( MockGPSDriver::Heading ), true );
}

PositionFixStatus GPSDriver::FixStatus() const
{
    return MockGPSDriver::FixStatus;
}

TimeIntervalUltraHigh GPSDriver::FixStatusTime()
{
    return MockGPSDriver::FixStatusTime;
}

PercentageLowShort GPSDriver::HDOP() const
{
    return MockGPSDriver::HDOP;
}

CountShorter GPSDriver::SatelliteCount() const
{
    // Just in case this goes beyond CountShorter::Maximum...
    if ( MockGPSDriver::SatelliteCount > CountShorter::Maximum )
    {
        return CountShorter( CountShorter::Maximum );
    }
    return CountShorter( MockGPSDriver::SatelliteCount );
}

HJTypes::HeadingMode GPSDriver::HeadingMode() const
{
    return MockGPSDriver::HeadingMode;
}
