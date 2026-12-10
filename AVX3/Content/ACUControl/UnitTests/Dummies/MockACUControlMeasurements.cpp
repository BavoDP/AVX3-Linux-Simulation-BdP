/// Mocks the ACU Measurements for Unit Tests.
///

#include "ACUControlMeasurements.h"
#include "ACUControlParameters.h"
#include "HJDataUtilities/Convert.h"


using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;


// Delay Line Measurements
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_latitudeDelay( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_longitudeDelay( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_rollDelay( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_pitchDelay( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_yawDelay( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_rollVelocityDelay( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_pitchVelocityDelay( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_yawVelocityDelay( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_northVelocityDelay( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_eastVelocityDelay( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );

// Filter Time Constants
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_rollFilterTimeConstant( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_pitchFilterTimeConstant( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_rollVelocityFilterTimeConstant( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_pitchVelocityFilterTimeConstant( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_northVelocityFilterTimeConstant( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );
DataItem <HJTypes::TimeInterval> ACUControlMeasurements::_eastVelocityFilterTimeConstant( Convert::ConstantTo<HJTypes::TimeInterval>( 0 ) );

// 20 m/s = 38.9 Knots
constexpr HJTypes::Velocity maxAheadVelocity = HJTypes::Velocity::FromConstant( 20.0f );
// 5 m/s = 9.7 Knots
constexpr HJTypes::Velocity maxAsternVelocity = HJTypes::Velocity::FromConstant( 5.0f );


HJTypes::LengthBipolar ACUControlMeasurements::GPSAntennaOffsetX()
{
    return ACUControlParameters::GPSAntennaOffsetX();
}

HJTypes::LengthBipolar ACUControlMeasurements::GPSAntennaOffsetY()
{
    return ACUControlParameters::GPSAntennaOffsetY();
}

HJTypes::LengthBipolar ACUControlMeasurements::GPSAntennaOffsetZ()
{
    return ACUControlParameters::GPSAntennaOffsetZ();
}

// Delay Line Parameters
HJTypes::TimeInterval ACUControlMeasurements::LatitudeDelay()
{
    return _latitudeDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::LongitudeDelay()
{
    return _longitudeDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::RollDelay()
{
    return _rollDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::PitchDelay()
{
    return _pitchDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::YawDelay()
{
    return _yawDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::RollVelocityDelay()
{
    return _rollVelocityDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::PitchVelocityDelay()
{
    return _pitchVelocityDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::YawVelocityDelay()
{
    return _yawVelocityDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::NorthVelocityDelay()
{
    return _northVelocityDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::EastVelocityDelay()
{
    return _eastVelocityDelay.Value();
}

// Filter Time Constants
HJTypes::TimeInterval ACUControlMeasurements::RollFilterTimeConstant()
{
    return _rollFilterTimeConstant.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::PitchFilterTimeConstant()
{
    return _pitchFilterTimeConstant.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::RollVelocityFilterTimeConstant()
{
    return _rollVelocityFilterTimeConstant.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::PitchVelocityFilterTimeConstant()
{
    return _pitchVelocityFilterTimeConstant.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::NorthVelocityFilterTimeConstant()
{
    return _northVelocityFilterTimeConstant.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::EastVelocityFilterTimeConstant()
{
    return _eastVelocityFilterTimeConstant.Value();
}


HJTypes::Velocity ACUControlMeasurements::MaximumSurgeAheadVelocity()
{
    return maxAheadVelocity;
}

HJTypes::Velocity ACUControlMeasurements::MaximumSurgeAsternVelocity()
{
    return maxAsternVelocity;
}
