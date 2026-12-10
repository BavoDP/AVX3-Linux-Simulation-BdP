/// Vessel Kinematics Monitor
///

// Includes

#include "VesselKinematicsMonitor.h"

#include "ACUControlParameters.h"
#include "ACUControlMeasurements.h"

#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"
#include "HJThrustModels/Matrices.h"

#include "Generated/HWMap.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Models::Control;
using namespace HamJet::Types;

// Defines & Macros

// Types

// Local Data

ErrorNo VesselKinematicsMonitor::Status = ErrorNotInitialised;

GPSDriver* VesselKinematicsMonitor::_pgps = nullptr;
VRUDriver* VesselKinematicsMonitor::_pvru = nullptr;

double VesselKinematicsMonitor::EastingNorthingsPlane::LatitudeMetresPerDegree = _LatitudeMetresPerDegreeDefault;
double VesselKinematicsMonitor::EastingNorthingsPlane::LongitudeMetresPerDegree = _LongitudeMetresPerDegreeDefault;

// Position
DelayLineDouble VesselKinematicsMonitor::_latitudeDelay;
DelayLineDouble VesselKinematicsMonitor::_longitudeDelay;
// Latitude 'wraps' at 180 degrees
WrapFilter VesselKinematicsMonitor::_latitude( 180 / 2 );
// Longitude 'wraps' at 360 degrees
WrapFilter VesselKinematicsMonitor::_longitude( 360 / 2 );

JumpFilter<double> VesselKinematicsMonitor::_northingsJumpFilter;
JumpFilter<double> VesselKinematicsMonitor::_eastingsJumpFilter;

// Orientation
DelayLine VesselKinematicsMonitor::_rollDelay;
DelayLine VesselKinematicsMonitor::_pitchDelay;
FirstOrderFilter VesselKinematicsMonitor::_rollFilter;
FirstOrderFilter VesselKinematicsMonitor::_pitchFilter;

DelayLine VesselKinematicsMonitor::_yawDelay;
WrapFilter VesselKinematicsMonitor::_yawWrapFilter( MATH_PI );
JumpFilter<float> VesselKinematicsMonitor::_yawJumpFilter;
float VesselKinematicsMonitor::_rawHeading;

FirstOrderFilter VesselKinematicsMonitor::_rollBiasFilter;
FirstOrderFilter VesselKinematicsMonitor::_pitchBiasFilter;

// Rotational Velocity
DelayLine VesselKinematicsMonitor::_rollVelocityDelay;
DelayLine VesselKinematicsMonitor::_pitchVelocityDelay;
DelayLine VesselKinematicsMonitor::_yawVelocityDelay;
FirstOrderFilter VesselKinematicsMonitor::_rollVelocityFilter;
FirstOrderFilter VesselKinematicsMonitor::_rollVelocityBiasFilter;
FirstOrderFilter VesselKinematicsMonitor::_pitchVelocityFilter;
FirstOrderFilter VesselKinematicsMonitor::_pitchVelocityBiasFilter;
FirstOrderFilter VesselKinematicsMonitor::_netVRURotationalVelocity;

// Linear Velocity
DelayLine VesselKinematicsMonitor::_northVelocityDelay;
DelayLine VesselKinematicsMonitor::_eastVelocityDelay;
FirstOrderFilter VesselKinematicsMonitor::_northVelocityFilter;
FirstOrderFilter VesselKinematicsMonitor::_eastVelocityFilter;

// Heading Mode
HJTypes::HeadingMode _headingMode( HJTypes::HeadingMode::Error );

namespace
{
    // Vectors - File scoped variables excluded from the interface of
    //           VesselKinematicsMonitor to restrict the scope of the CwMtx library

    static Vector3 _rollPitchHeading( NAN, NAN, NAN );
    static Vector3 _rollPitchHeadingVelocity( NAN, NAN, NAN );

    static DoubleVector3 _northingsEastingsAltitudeAtGPS( HUGE_VAL, HUGE_VAL, HUGE_VAL );
    static Vector3 _northEastUpVelocity( NAN, NAN, NAN );

    static Vector3 _surgeSwayHeaveVelocityAtGPS( NAN, NAN, NAN );
    static Vector3 _surgeSwayHeaveAcceleration( NAN, NAN, NAN );

    static Vector3 _gpsAntennaOffset( NAN, NAN, NAN );

    static Vector3 _northingsEastingsAltitudeError( NAN, NAN, NAN );
    static Vector3 _surgeSwayHeaveVelocityError( NAN, NAN, NAN );

    static DoubleVector3 _northingsEastingsAltitudeAtVesselOrigin( HUGE_VAL, HUGE_VAL, HUGE_VAL );
    static Vector3 _surgeSwayHeaveVelocityAtVesselOrigin( NAN, NAN, NAN );

}

// Constant Data

// Sanity check values for Latitude Metres/Degree
// Minimum = 110 km
const double VesselKinematicsMonitor::_LatitudeMetresPerDegreeMinimum = 110.0 * 1000;
// Minimum = 112 km
const double VesselKinematicsMonitor::_LatitudeMetresPerDegreeMaximum = 112.0 * 1000;
// Default = 111 km
const double VesselKinematicsMonitor::_LatitudeMetresPerDegreeDefault = 111.0 * 1000;
// Default = 80 km
const double VesselKinematicsMonitor::_LongitudeMetresPerDegreeDefault = 80.0 * 1000;

// Local Functions
namespace
{

    // PENDING: NCF: Find the more descriptive name for the "F" Matrix.
    //               It is not named in the Station Keeping System
    //               Requirement Specification document. "F" is what
    //               was used in the JACM it was ported from.
    Matrix33 ToFMatrix( Vector3 rollPitchYawVelocity )
    {
        Matrix33 f;
        f.fill( 0 );

        // F = 0      -yaw    pitch
        //     yaw    0       -roll
        //    -pitch  roll    0
        f[0][1] = -rollPitchYawVelocity[2];
        f[0][2] = rollPitchYawVelocity[1];
        f[1][0] = rollPitchYawVelocity[2];
        f[1][2] = -rollPitchYawVelocity[0];
        f[2][0] = -rollPitchYawVelocity[1];
        f[2][1] = rollPitchYawVelocity[0];

        return f;
    }

}

// Class Implementation

// World Axes Positions
HJTypes::AngleDegreesBipolarLong VesselKinematicsMonitor::Latitude() { return Convert::DoubleTo<HJTypes::AngleDegreesBipolarLong>( _latitude.Value(), false, HJTypes::AngleDegreesBipolarLong::NotFitted ); }
HJTypes::AngleDegreesBipolarLong VesselKinematicsMonitor::Longitude() { return Convert::DoubleTo<HJTypes::AngleDegreesBipolarLong>( _longitude.Value(), false, HJTypes::AngleDegreesBipolarLong::NotFitted ); }

// Orientations
float VesselKinematicsMonitor::RawRoll() { return _rollPitchHeading[0]; }
float VesselKinematicsMonitor::RawPitch() { return _rollPitchHeading[1]; }
float VesselKinematicsMonitor::RawHeading() { return _rawHeading; }
float VesselKinematicsMonitor::RawContiguousHeading() { return _rollPitchHeading[2]; }

// Rotational Velocities
HJTypes::AngularVelocityBipolar VesselKinematicsMonitor::RollVelocity() { return Convert::FloatTo<HJTypes::AngularVelocityBipolar>( _rollPitchHeadingVelocity[0], false, HJTypes::AngularVelocityBipolar::NotFitted ); }
HJTypes::AngularVelocityBipolar VesselKinematicsMonitor::PitchVelocity() { return Convert::FloatTo<HJTypes::AngularVelocityBipolar>( _rollPitchHeadingVelocity[1], false, HJTypes::AngularVelocityBipolar::NotFitted ); }
float VesselKinematicsMonitor::RawYawVelocity() { return _rollPitchHeadingVelocity[2]; }

double VesselKinematicsMonitor::RawNorthings() { return _northingsEastingsAltitudeAtVesselOrigin[0]; }
double VesselKinematicsMonitor::RawEastings() { return _northingsEastingsAltitudeAtVesselOrigin[1]; }

HJTypes::AccelerationBipolar VesselKinematicsMonitor::SurgeAcceleration() { return Convert::FloatTo<HJTypes::AccelerationBipolar>( _surgeSwayHeaveAcceleration[0], false, HJTypes::AccelerationBipolar::NotFitted ); }
HJTypes::AccelerationBipolar VesselKinematicsMonitor::SwayAcceleration() { return Convert::FloatTo<HJTypes::AccelerationBipolar>( _surgeSwayHeaveAcceleration[1], false, HJTypes::AccelerationBipolar::NotFitted ); }
HJTypes::AccelerationBipolar VesselKinematicsMonitor::HeaveAcceleration() { return Convert::FloatTo<HJTypes::AccelerationBipolar>( _surgeSwayHeaveAcceleration[2], false, HJTypes::AccelerationBipolar::NotFitted ); }

float VesselKinematicsMonitor::RawSurgeVelocity() { return _surgeSwayHeaveVelocityAtVesselOrigin[0]; }
float VesselKinematicsMonitor::RawSwayVelocity() { return _surgeSwayHeaveVelocityAtVesselOrigin[1]; }
float VesselKinematicsMonitor::RawHeaveVelocity() { return _surgeSwayHeaveVelocityAtVesselOrigin[2]; }

// Diagnostics Interface

// UTM Northings-Eastings Axes Positions
HJTypes::DistanceSuperHighBipolarLong VesselKinematicsMonitor::Northings() { return Convert::DoubleTo<HJTypes::DistanceSuperHighBipolarLong>( RawNorthings(), false, HJTypes::DistanceSuperHighBipolarLong::NotFitted ); }
HJTypes::DistanceSuperHighBipolarLong VesselKinematicsMonitor::Eastings() { return Convert::DoubleTo<HJTypes::DistanceSuperHighBipolarLong>( RawEastings(), false, HJTypes::DistanceSuperHighBipolarLong::NotFitted ); }

// World Axes Linear Velocities
HJTypes::VelocityBipolar VesselKinematicsMonitor::NorthVelocity() { return Convert::FloatTo<HJTypes::VelocityBipolar>( _northEastUpVelocity[0], false, HJTypes::VelocityBipolar::NotFitted ); }
HJTypes::VelocityBipolar VesselKinematicsMonitor::EastVelocity() { return Convert::FloatTo<HJTypes::VelocityBipolar>( _northEastUpVelocity[1], false, HJTypes::VelocityBipolar::NotFitted ); }

HJTypes::AngularVelocityCoarse VesselKinematicsMonitor::NetVRURotationalVelocity() { return Convert::FloatTo<HJTypes::AngularVelocityCoarse>( _netVRURotationalVelocity.Get(), false, HJTypes::AngularVelocityCoarse::NotFitted ); }

// Body-Frame Linear Velocities
HJTypes::VelocityBipolar VesselKinematicsMonitor::SurgeVelocity() { return Convert::FloatTo<HJTypes::VelocityBipolar>( RawSurgeVelocity(), false, HJTypes::VelocityBipolar::NotFitted ); }
HJTypes::VelocityBipolar VesselKinematicsMonitor::SwayVelocity() { return Convert::FloatTo<HJTypes::VelocityBipolar>( RawSwayVelocity(), false, HJTypes::VelocityBipolar::NotFitted ); }
HJTypes::VelocityBipolar VesselKinematicsMonitor::HeaveVelocity() { return Convert::FloatTo<HJTypes::VelocityBipolar>( RawHeaveVelocity(), false, HJTypes::VelocityBipolar::NotFitted ); }

// Antenna Offset Compensation
HJTypes::DistanceSuperHighBipolarLong VesselKinematicsMonitor::NorthingsError() { return Convert::FloatTo<HJTypes::DistanceSuperHighBipolarLong>( _northingsEastingsAltitudeError[0], false, HJTypes::DistanceSuperHighBipolarLong::NotFitted ); }
HJTypes::DistanceSuperHighBipolarLong VesselKinematicsMonitor::EastingsError() { return Convert::FloatTo<HJTypes::DistanceSuperHighBipolarLong>( _northingsEastingsAltitudeError[1], false, HJTypes::DistanceSuperHighBipolarLong::NotFitted ); }

HJTypes::VelocityBipolar VesselKinematicsMonitor::SurgeVelocityError() { return Convert::FloatTo<HJTypes::VelocityBipolar>( _surgeSwayHeaveVelocityError[0], false, HJTypes::VelocityBipolar::NotFitted ); }
HJTypes::VelocityBipolar VesselKinematicsMonitor::SwayVelocityError() { return Convert::FloatTo<HJTypes::VelocityBipolar>( _surgeSwayHeaveVelocityError[1], false, HJTypes::VelocityBipolar::NotFitted ); }
HJTypes::VelocityBipolar VesselKinematicsMonitor::HeaveVelocityError() { return Convert::FloatTo<HJTypes::VelocityBipolar>( _surgeSwayHeaveVelocityError[2], false, HJTypes::VelocityBipolar::NotFitted ); }

HJTypes::LengthBipolar VesselKinematicsMonitor::AntennaOffsetX() { return Convert::FloatTo<HJTypes::LengthBipolar>( _gpsAntennaOffset[0], false, HJTypes::LengthBipolar::NotFitted ); }
HJTypes::LengthBipolar VesselKinematicsMonitor::AntennaOffsetY() { return Convert::FloatTo<HJTypes::LengthBipolar>( _gpsAntennaOffset[1], false, HJTypes::LengthBipolar::NotFitted ); }
HJTypes::LengthBipolar VesselKinematicsMonitor::AntennaOffsetZ() { return Convert::FloatTo<HJTypes::LengthBipolar>( _gpsAntennaOffset[2], false, HJTypes::LengthBipolar::NotFitted ); }

void VesselKinematicsMonitor::Init()
{
    _rollBiasFilter.Init( _BiasTimeConstant, ControlTimeStep );
    _pitchBiasFilter.Init( _BiasTimeConstant, ControlTimeStep );
    _rollVelocityBiasFilter.Init( _VelocityBiasTimeConstant, ControlTimeStep );
    _pitchVelocityBiasFilter.Init( _VelocityBiasTimeConstant, ControlTimeStep );
    _netVRURotationalVelocity.Init( _NetVRURotationalVelocityTimeConstant, ControlTimeStep );

    // Initialise all the internal state & reading variables
    Reset();
}

void VesselKinematicsMonitor::Reset()
{
    _latitudeDelay.Reset();
    _latitude.Reset();

    _longitudeDelay.Reset();
    _longitude.Reset();

    _northingsJumpFilter.Reset();
    _eastingsJumpFilter.Reset();

    _rollDelay.Reset();
    _rollFilter.Reset();
    _rollBiasFilter.Reset();

    _pitchDelay.Reset();
    _pitchFilter.Reset();
    _pitchBiasFilter.Reset();

    _yawDelay.Reset();
    _yawWrapFilter.Reset();
    _yawJumpFilter.Reset();

    _northVelocityDelay.Reset();
    _northVelocityFilter.Reset();

    _eastVelocityDelay.Reset();
    _eastVelocityFilter.Reset();

    _rollVelocityDelay.Reset();
    _rollVelocityFilter.Reset();
    _rollVelocityBiasFilter.Reset();

    _pitchVelocityDelay.Reset();
    _pitchVelocityFilter.Reset();
    _pitchVelocityBiasFilter.Reset();

    _yawVelocityDelay.Reset();

    _netVRURotationalVelocity.Reset();

    _rawHeading = NAN;
    _rollPitchHeading.fill( NAN );
    _rollPitchHeadingVelocity.fill( NAN );
    _northingsEastingsAltitudeAtGPS.fill( HUGE_VAL );
    _northEastUpVelocity.fill( NAN );
    _surgeSwayHeaveVelocityAtGPS.fill( NAN );
    _surgeSwayHeaveAcceleration.fill( NAN );
    _northingsEastingsAltitudeError.fill( NAN );
    _surgeSwayHeaveVelocityError.fill( NAN );
    _northingsEastingsAltitudeAtVesselOrigin.fill( HUGE_VAL );
    _surgeSwayHeaveVelocityAtVesselOrigin.fill( NAN );

    Status = ( ( _pgps == nullptr ) || ( _pvru == nullptr ) ) ? ErrorInvalidDevice : ErrorDefaulted;
}

void VesselKinematicsMonitor::HandleNewParametersLoaded()
{
    _northingsJumpFilter.Limit( Convert::ToFloat( ACUControlParameters::PositionJumpLimit() ) );
    _eastingsJumpFilter.Limit( Convert::ToFloat( ACUControlParameters::PositionJumpLimit() ) );
    _yawJumpFilter.Limit( DegreesToRadians( Convert::ToFloat( ACUControlParameters::HeadingJumpLimit() ) ) );
}

void VesselKinematicsMonitor::HandleMeasurementsUpdated()
{
    // For the Delay/Offset  we want a NAN/Invalid to reflect no delay - hence using the Convert
    // fallback to use 0 delay when the measurement is out of range.
    _gpsAntennaOffset[0] = Convert::ToFloat( ACUControlMeasurements::GPSAntennaOffsetX(), 0.0f );
    _gpsAntennaOffset[1] = Convert::ToFloat( ACUControlMeasurements::GPSAntennaOffsetY(), 0.0f );
    _gpsAntennaOffset[2] = Convert::ToFloat( ACUControlMeasurements::GPSAntennaOffsetZ(), 0.0f );

    _latitudeDelay.SetDelay( (uint_fast8_t)( Convert::ToFloat( ACUControlMeasurements::LatitudeDelay(), 0.0f ) / ControlTimeStep ) );
    _longitudeDelay.SetDelay( (uint_fast8_t)( Convert::ToFloat( ACUControlMeasurements::LongitudeDelay(), 0.0f ) / ControlTimeStep ) );

    _rollDelay.SetDelay( (uint_fast8_t)( Convert::ToFloat( ACUControlMeasurements::RollDelay(), 0.0f ) / ControlTimeStep ) );
    _pitchDelay.SetDelay( (uint_fast8_t)( Convert::ToFloat( ACUControlMeasurements::PitchDelay(), 0.0f ) / ControlTimeStep ) );
    _yawDelay.SetDelay( (uint_fast8_t)( Convert::ToFloat( ACUControlMeasurements::YawDelay(), 0.0f ) / ControlTimeStep ) );

    _rollVelocityDelay.SetDelay( (uint_fast8_t)( Convert::ToFloat( ACUControlMeasurements::RollVelocityDelay(), 0.0f ) / ControlTimeStep ) );
    _pitchVelocityDelay.SetDelay( (uint_fast8_t)( Convert::ToFloat( ACUControlMeasurements::PitchVelocityDelay(), 0.0f ) / ControlTimeStep ) );
    _yawVelocityDelay.SetDelay( (uint_fast8_t)( Convert::ToFloat( ACUControlMeasurements::YawVelocityDelay(), 0.0f ) / ControlTimeStep ) );

    _northVelocityDelay.SetDelay( (uint_fast8_t)( Convert::ToFloat( ACUControlMeasurements::NorthVelocityDelay(), 0.0f ) / ControlTimeStep ) );
    _eastVelocityDelay.SetDelay( (uint_fast8_t)( Convert::ToFloat( ACUControlMeasurements::EastVelocityDelay(), 0.0f ) / ControlTimeStep ) );

    _rollFilter.Init( Convert::ToFloat( ACUControlMeasurements::RollFilterTimeConstant() ), ControlTimeStep );
    _pitchFilter.Init( Convert::ToFloat( ACUControlMeasurements::PitchFilterTimeConstant() ), ControlTimeStep );

    _rollVelocityFilter.Init( Convert::ToFloat( ACUControlMeasurements::RollVelocityFilterTimeConstant() ), ControlTimeStep );
    _pitchVelocityFilter.Init( Convert::ToFloat( ACUControlMeasurements::PitchVelocityFilterTimeConstant() ), ControlTimeStep );

    _northVelocityFilter.Init( Convert::ToFloat( ACUControlMeasurements::NorthVelocityFilterTimeConstant() ), ControlTimeStep );
    _eastVelocityFilter.Init( Convert::ToFloat( ACUControlMeasurements::EastVelocityFilterTimeConstant() ), ControlTimeStep );
}

void VesselKinematicsMonitor::HandleExternalKinematicsInterfaceChanged( GPSDriver* pgpsDriver, VRUDriver* pvruDriver )
{
    _pgps = pgpsDriver;
    _pvru = pvruDriver;

    // Reset all the internal state & reading variables - we don't want them storing
    // values from before this Binding
    Reset();

    if ( ( _pgps != nullptr ) &&
         ( _pvru != nullptr ) )
    {
        // Trigger an initial Update of Angular Displacement, Velocity and Acceleration from the VRU.
        UpdateVRU();
    }
    else
    {
        Status = ErrorInvalidDevice;
    }
}


/// Updates the pre-calculated values for the local Eastings-Northings tangent plane.
/// This is a measure for how many metres there are in a local degree of
/// latitude or longitude due to the Earth not being perfectly spherical.
///
/// @see http://calgary.rasc.ca/latlong.htm
///
bool VesselKinematicsMonitor::UpdateEastingsNorthingsPlane()
{
    if ( double latitude;
         ( _pgps != nullptr ) &&
         _pgps->Latitude( latitude ) )
    {
        double theta = DegreesToRadians( latitude );

        double cos2 = Cos( 2 * theta );
        double cos4 = Cos( 4 * theta );
        EastingNorthingsPlane::LatitudeMetresPerDegree = 111132.95 - ( 559.82 * cos2 ) + ( 1.17 * cos4 );

        double cos1 = Cos( 1 * theta );
        double cos3 = Cos( 3 * theta );
        double cos5 = Cos( 5 * theta );
        EastingNorthingsPlane::LongitudeMetresPerDegree = ( 111412.88 * cos1 ) - ( 93.50 * cos3 ) + ( 0.12 * cos5 );
    }
    else if ( ( EastingNorthingsPlane::LatitudeMetresPerDegree >= _LatitudeMetresPerDegreeMinimum ) &&
              ( EastingNorthingsPlane::LatitudeMetresPerDegree <= _LatitudeMetresPerDegreeMaximum ) )
    {
        // Already has a reasonable value perhaps from when the GPS
        // was operating.  Keep.
    }
    else
    {
        // Give a hopefully usable default.  Roughly any latitude, 45
        // degrees longitude
        EastingNorthingsPlane::LatitudeMetresPerDegree = _LatitudeMetresPerDegreeDefault;
        EastingNorthingsPlane::LongitudeMetresPerDegree = _LongitudeMetresPerDegreeDefault;
    }

    // Now that the latitude and longitude metres per degree has changed, we need to recalculate the dependent variables:
    // Reset the filters first as we expect a jump
    bool updated = UpdateCartesianPosition( true );
    (void)ApplyAntennaOffsetCompensation();

    return updated;
}

void VesselKinematicsMonitor::InvalidateEastingsNorthingsPlane()
{
    EastingNorthingsPlane::LatitudeMetresPerDegree = 0;
    EastingNorthingsPlane::LongitudeMetresPerDegree = 0;
    (void)UpdateCartesianPosition( true );
    (void)ApplyAntennaOffsetCompensation();
}

void VesselKinematicsMonitor::UpdateVRU()
{
    if ( _pvru != nullptr )
    {
        _pvru->UpdateAll();
    }
}

void VesselKinematicsMonitor::Update()
{
    if ( Status != ErrorNotInitialised )
    {
        bool updated = true;

        updated &= UpdateGeographicPosition();
        updated &= UpdateCartesianPosition();
        updated &= UpdateOrientation();

        updated &= UpdateLinearVelocity();
        updated &= UpdateRotationalVelocity();

        updated &= ApplyAntennaOffsetCompensation();

        // Don't condition the update flag on the GPS Status update as none of
        // the code in this class actually depends on it.
        (void)UpdateGPSStatus();

        // Don't condition the update flag on the acceleration update as none of
        // the code in this class actually depends on it.
        (void)UpdateAcceleration();

        Status = updated ? ErrorOK : ErrorDevice;
    }

    // Signal that the Vessel Kinematics have been updated
    VesselKinematicsUpdated();
}

bool VesselKinematicsMonitor::UpdateGPSStatus()
{
    HJTypes::PercentageLowShort hdop = HJTypes::PercentageLowShort::NotFitted;
    HJTypes::CountShorter satelliteCount = HJTypes::CountShorter::NotFitted;
    HJTypes::PositionFixStatus status = HJTypes::PositionFixStatus::Unknown;
    HJTypes::TimeIntervalUltraHigh fixStatusTime = HJTypes::TimeIntervalUltraHigh::NotFitted;
    HJTypes::HeadingMode headingMode = HJTypes::HeadingMode::NotFitted;

    if ( _pgps != nullptr )
    {
        _pgps->HDOP( hdop );
        _pgps->SatelliteCount( satelliteCount );
        _pgps->FixStatus( status );
        _pgps->FixStatusTime( fixStatusTime );
        _pgps->HeadingMode( headingMode );
    }

    // Pull the trigger even if the status failed to update: This will cause the relevant classes
    // to handle this with the default initialisation of Unknown.
    LocalGPSStatusUpdated( status, satelliteCount, hdop, fixStatusTime, headingMode );

    return IsValid( hdop ) &&
           IsValid( satelliteCount ) &&
           IsValid( status ) &&
           IsValid( fixStatusTime ) &&
           IsValid( headingMode );
}

bool VesselKinematicsMonitor::UpdateGeographicPosition()
{
    // Latitude
    if ( double latitude;
         ( _pgps != nullptr ) &&
         _pgps->Latitude( latitude ) )
    {
        (void)_latitude.Step( _latitudeDelay.Step( latitude ) );
    }
    else
    {
        _latitudeDelay.Reset();
        _latitude.Reset();
    }

    // Longitude
    if ( double longitude;
         ( _pgps != nullptr ) &&
         _pgps->Longitude( longitude ) )
    {
        (void)_longitude.Step( _longitudeDelay.Step( longitude ) );
    }
    else
    {
        _longitudeDelay.Reset();
        _longitude.Reset();
    }

    return IsFinite( _latitude.Value() ) &&
           IsFinite( _longitude.Value() );
}

bool VesselKinematicsMonitor::UpdateCartesianPosition( bool resetBeforeUpdate /* = false */ )
{
    // Update these once here rather than everywhere that can cause a change to position or the EastingsNorthingsPlane.
    // Caution: The only time this is called without the jump filters having been reset is on a reliable tick,
    // so the filters should still work as long as this remains true and there are no other filters on Eastings and Northings.
    if ( double latitude = _latitude.Value(); IsFinite( latitude ) )
    {
        if ( resetBeforeUpdate )
        {
            _northingsJumpFilter.Reset();
        }

        _northingsEastingsAltitudeAtGPS[0] = _northingsJumpFilter.Step( latitude * EastingNorthingsPlane::LatitudeMetresPerDegree );
    }
    else
    {
        _northingsJumpFilter.Reset();
        _northingsEastingsAltitudeAtGPS[0] = HUGE_VAL;
    }

    if ( double longitude = _longitude.Value(); IsFinite( longitude ) )
    {
        if ( resetBeforeUpdate )
        {
            _eastingsJumpFilter.Reset();
        }
        _northingsEastingsAltitudeAtGPS[1] = _eastingsJumpFilter.Step( longitude * EastingNorthingsPlane::LongitudeMetresPerDegree );
    }
    else
    {
        _eastingsJumpFilter.Reset();
        _northingsEastingsAltitudeAtGPS[1] = HUGE_VAL;
    }

    // Altitude isn't provided by the GPS.
    // Assume that we're at sea level as we probably are and we don't control it anyway.
    _northingsEastingsAltitudeAtGPS[2] = 0.0f;

    return IsFinite( _northingsEastingsAltitudeAtGPS[0] ) &&
           IsFinite( _northingsEastingsAltitudeAtGPS[1] ) &&
           IsFinite( _northingsEastingsAltitudeAtGPS[2] );
}

bool VesselKinematicsMonitor::UpdateOrientation()
{
    // Roll and Pitch
    if ( VRUDriver::EulerAngles displacement;
         ( _pvru != nullptr ) &&
         _pvru->ReadAngularDisplacement( displacement ) )
    {
        float wrappedRoll = Max( DegreesToRadians( -52.0f ), Min( DegreesToRadians( 52.0f ), Wrap( _rollDelay.Step( displacement.Roll ) ) ) );
        float filteredRoll = _rollFilter.Step( wrappedRoll );
        _rollBiasFilter.Step( filteredRoll );
        _rollPitchHeading[0] = filteredRoll;

        float wrappedPitch = Max( DegreesToRadians( -52.0f ), Min( DegreesToRadians( 52.0f ), _pitchDelay.Step( displacement.Pitch ) ) );
        float filteredPitch = _pitchFilter.Step( wrappedPitch );
        _pitchBiasFilter.Step( filteredPitch );
        _rollPitchHeading[1] = filteredPitch;

        // NOTE: Currently we are only guaranteed to have a VRU. The VRU Yaw reading is not referenced,
        //       so cannot be used to set the Heading.
        //       Even if we were guaranteed a full AHRS with referenced Yaw, we still shouldn't use the AHRS Yaw
        //       if the GPS Heading is unavailable as the AHRS Yaw is calculated
        //       to magnetic North while the GPS Heading is true North.
        //       Also, Dick (a founding-father of Advanced Controls) was very uncomfortable about using the
        //       AHRS for heading control due to external interference factors (someone moves a large metallic
        //       object onto the vessel, magnetic interference, etc..). One would also have to consider
        //       magnetic declination for any given point in the world.
    }
    else
    {
        _rollDelay.Reset();
        _rollFilter.Reset();
        _rollBiasFilter.Reset();
        _rollPitchHeading[0] = NAN;

        _pitchDelay.Reset();
        _pitchFilter.Reset();
        _pitchBiasFilter.Reset();
        _rollPitchHeading[1] = NAN;
    }

    // Heading/Yaw
    if ( float heading;
         ( _pgps != nullptr ) &&
         _pgps->Heading( heading ) )
    {
        _rawHeading = heading;
        _rollPitchHeading[2] = _yawJumpFilter.Step( _yawWrapFilter.StepF( _yawDelay.Step( heading ) ) );
    }
    else
    {
        _rawHeading = NAN;
        _yawDelay.Reset();
        _yawWrapFilter.Reset();
        _yawJumpFilter.Reset();
        _rollPitchHeading[2] = NAN;
    }


    return IsFinite( _rollPitchHeading[0] ) &&
           IsFinite( _rollPitchHeading[1] ) &&
           IsFinite( _rollPitchHeading[2] );
}

bool VesselKinematicsMonitor::UpdateLinearVelocity()
{
    // North
    if ( float northVelocity;
         ( _pgps != nullptr ) &&
         _pgps->VelocityNorth( northVelocity ) )
    {
        _northEastUpVelocity[0] = _northVelocityFilter.Step( _northVelocityDelay.Step( northVelocity ) );
    }
    else
    {
        _northVelocityDelay.Reset();
        _northVelocityFilter.Reset();
        _northEastUpVelocity[0] = NAN;
    }

    // East
    if ( float eastVelocity;
         ( _pgps != nullptr ) &&
         _pgps->VelocityEast( eastVelocity ) )
    {
        _northEastUpVelocity[1] = _eastVelocityFilter.Step( _eastVelocityDelay.Step( eastVelocity ) );
    }
    else
    {
        _eastVelocityDelay.Reset();
        _eastVelocityFilter.Reset();
        _northEastUpVelocity[1] = NAN;
    }

    // Up
    // We're on the ocean, actually there could be a velocity here but the GPS doesn't report it.
    _northEastUpVelocity[2] = 0.0f;

    // Convert to Body Frame
    if ( IsFinite( _rollPitchHeading[0] ) &&
         IsFinite( _rollPitchHeading[1] ) &&
         IsFinite( _rollPitchHeading[2] ) &&
         IsFinite( _northEastUpVelocity[0] ) &&
         IsFinite( _northEastUpVelocity[1] ) &&
         IsFinite( _northEastUpVelocity[2] ) )
    {
        Matrix33 inverseDirectionCosines = ToInverseDirectionCosineMatrix( _rollPitchHeading );
        _surgeSwayHeaveVelocityAtGPS = inverseDirectionCosines * _northEastUpVelocity;
    }
    else
    {
        _surgeSwayHeaveVelocityAtGPS.fill( NAN );
    }

    return IsFinite( _northEastUpVelocity[0] ) &&
           IsFinite( _northEastUpVelocity[1] ) &&
           IsFinite( _northEastUpVelocity[2] ) &&
           IsFinite( _surgeSwayHeaveVelocityAtGPS[0] ) &&
           IsFinite( _surgeSwayHeaveVelocityAtGPS[1] ) &&
           IsFinite( _surgeSwayHeaveVelocityAtGPS[2] );
}

bool VesselKinematicsMonitor::UpdateRotationalVelocity()
{
    // Roll, Pitch and Heading
    if ( VRUDriver::EulerAngles angularVelocity;
         ( _pvru != nullptr ) &&
         _pvru->ReadAngularVelocity( angularVelocity ) )
    {
        float filteredRollVelocity = _rollVelocityFilter.Step( _rollVelocityDelay.Step( angularVelocity.Roll ) );
        float rollVelocityBias = _rollVelocityBiasFilter.Step( filteredRollVelocity );
        _rollPitchHeadingVelocity[0] = filteredRollVelocity - ( _rollVelocityBiasFilter.Enabled() ? rollVelocityBias : 0 );

        float filteredPitchVelocity = _pitchVelocityFilter.Step( _pitchVelocityDelay.Step( angularVelocity.Pitch ) );
        float pitchVelocityBias = _pitchVelocityBiasFilter.Step( filteredPitchVelocity );
        _rollPitchHeadingVelocity[1] = filteredPitchVelocity - ( _pitchVelocityBiasFilter.Enabled() ? pitchVelocityBias : 0 );

        float gpsRateOfTurn;
        _rollPitchHeadingVelocity[2] = _yawVelocityDelay.Step( ( ( _pgps != nullptr ) && _pgps->RateOfTurn( gpsRateOfTurn ) ) ? gpsRateOfTurn : angularVelocity.Yaw );

        _netVRURotationalVelocity.Step( Abs( angularVelocity.Roll ) + Abs( angularVelocity.Pitch ) + Abs( angularVelocity.Yaw ) );
    }
    else
    {
        _rollVelocityDelay.Reset();
        _rollVelocityFilter.Reset();
        _rollVelocityBiasFilter.Reset();

        _pitchVelocityDelay.Reset();
        _pitchVelocityFilter.Reset();
        _pitchVelocityBiasFilter.Reset();

        _yawVelocityDelay.Reset();

        _netVRURotationalVelocity.Reset();

        _rollPitchHeadingVelocity.fill( NAN );
    }

    return IsFinite( _rollPitchHeadingVelocity[0] ) &&
           IsFinite( _rollPitchHeadingVelocity[1] ) &&
           IsFinite( _rollPitchHeadingVelocity[2] );
}

bool VesselKinematicsMonitor::UpdateAcceleration()
{
    if ( VRUDriver::VesselAxes acceleration;
         ( _pvru != nullptr ) &&
         _pvru->ReadAcceleration( acceleration ) )
    {
        _surgeSwayHeaveAcceleration[0] = acceleration.X;
        _surgeSwayHeaveAcceleration[1] = acceleration.Y;
        _surgeSwayHeaveAcceleration[2] = acceleration.Z;
    }
    else
    {
        _surgeSwayHeaveAcceleration.fill( NAN );
    }

    return IsFinite( _surgeSwayHeaveAcceleration[0] ) &&
           IsFinite( _surgeSwayHeaveAcceleration[1] ) &&
           IsFinite( _surgeSwayHeaveAcceleration[2] );
}

bool VesselKinematicsMonitor::ApplyAntennaOffsetCompensation()
{
    bool updated = true;

    if ( ElementsAreFinite( _rollPitchHeading ) &&
         ElementsAreFinite( _rollPitchHeadingVelocity ) &&
         ElementsAreFinite( _northingsEastingsAltitudeAtGPS ) &&
         ElementsAreFinite( _surgeSwayHeaveVelocityAtGPS ) &&
         ElementsAreFinite( _gpsAntennaOffset ) )
    {
        // Northings-Eastings-Up Position
        Matrix33 directionCosines = ToDirectionCosineMatrix( _rollPitchHeading );

        _northingsEastingsAltitudeError = directionCosines * _gpsAntennaOffset;
        _northingsEastingsAltitudeAtVesselOrigin = Subtract( _northingsEastingsAltitudeAtGPS, _northingsEastingsAltitudeError );

        // Surge-Sway-Heave Velocity
        Matrix33 f = ToFMatrix( _rollPitchHeadingVelocity );

        _surgeSwayHeaveVelocityError = f * _gpsAntennaOffset;
        _surgeSwayHeaveVelocityAtVesselOrigin = _surgeSwayHeaveVelocityAtGPS - _surgeSwayHeaveVelocityError;
    }
    else
    {
        // Invalidate the compensated values as compensation isn't possible
        _northingsEastingsAltitudeError.fill( NAN );
        _northingsEastingsAltitudeAtVesselOrigin.fill( NAN );
        _surgeSwayHeaveVelocityError.fill( NAN );
        _surgeSwayHeaveVelocityAtVesselOrigin.fill( NAN );
        updated = false;
    }

    return updated;
}

bool VesselKinematicsMonitor::GetVelocityFeedback( AVX3Types::FrameReference reference,
                                                   HJTypes::VelocityBipolar& surge,
                                                   HJTypes::VelocityBipolar& sway )
{
    switch ( reference )
    {
    case AVX3Types::FrameReference::VesselOrigin:
        surge = Convert::FloatTo<HJTypes::VelocityBipolar>( _surgeSwayHeaveVelocityAtVesselOrigin[0] );
        sway = Convert::FloatTo<HJTypes::VelocityBipolar>( _surgeSwayHeaveVelocityAtVesselOrigin[1] );
        break;
    case AVX3Types::FrameReference::GPS:
        surge = Convert::FloatTo<HJTypes::VelocityBipolar>( _surgeSwayHeaveVelocityAtGPS[0] );
        sway = Convert::FloatTo<HJTypes::VelocityBipolar>( _surgeSwayHeaveVelocityAtGPS[1] );
        break;
    case AVX3Types::FrameReference::GPSToVesselOrigin:
        surge = Convert::FloatTo<HJTypes::VelocityBipolar>( _surgeSwayHeaveVelocityError[0] );
        sway = Convert::FloatTo<HJTypes::VelocityBipolar>( _surgeSwayHeaveVelocityError[1] );
        break;
    default:
        // Not Supported
        return false;
    }
    return true;
}
