/// The Set Point for the Advanced Controller.
/// Used to determine the Error between where we are
/// and where we want to be.
///
/// @file VesselSetPoint.cpp
/// @date 13/04/2018
///

#include "VesselSetPoint.h"
#include "VesselKinematicsMonitor.h"
#include "ACUControlParameters.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"
#include "HJThrustModels/Matrices.h"

using AVX3::VesselSetPoint;

using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Models::Control;

VesselSetPoint::VesselSetPoint() :
    _northingsSetPoint( NAN ),
    _eastingsSetPoint( NAN ),
    _headingSetPoint( NAN ),
    _surgeSetPointError( NAN ),
    _swaySetPointError( NAN ),
    _headingSetPointError( NAN ),
    _headingSetPointDelta( NAN ),
    _type( HJTypes::SetpointType::None )
{}


void VesselSetPoint::InitialiseFilters( HJTypes::VesselAxisTimeIntervals timeConstants, float timeStep )
{
    _surgeErrorFilter.Init( Convert::ToFloat( timeConstants.Surge ), timeStep );
    _swayErrorFilter.Init( Convert::ToFloat( timeConstants.Sway ), timeStep );
    _headingErrorFilter.Init( Convert::ToFloat( timeConstants.Yaw ), timeStep );
    _headingDeltaFilter.Init( Convert::ToFloat( timeConstants.Yaw ), timeStep );
}

float VesselSetPoint::MooringLength()
{
    // Mooring length is from the origin, not the bow. Add half the waterline length to the mooring line length (when possible).

    HJTypes::LengthHigh waterlineLength = AVX3::ACUControlParameters::WaterlineLength();

    if ( HamJet::Types::IsInRange( waterlineLength ) )
    {
        return _MooringLineLength + ( Convert::ToFloat<HJTypes::LengthHigh>( waterlineLength ) / 2.0f );
    }

    return _MooringLineLength;
}

void VesselSetPoint::Set( HJTypes::SetpointType type, double northings, double eastings, float heading )
{
    if ( ( ( type == HJTypes::SetpointType::Tracking ) ||
           ( type == HJTypes::SetpointType::PositionAndHeading ) ||
           ( type == HJTypes::SetpointType::Mooring ) ) &&
         IsFinite( northings ) &&
         IsFinite( eastings ) &&
         IsFinite( heading ) )
    {
        _northingsSetPoint = northings;
        _eastingsSetPoint = eastings;
        _headingSetPoint = heading;
        _type = type;

        if ( type == HJTypes::SetpointType::Mooring )
        {
            // Mooring set-point is actually ahead from the current set-point by the mooring line length
            _northingsSetPoint += MooringLength() * Cos( heading );
            _eastingsSetPoint += MooringLength() * Sin( heading );
        }
        Trace::WriteLineIf( _Trace, "%s: %s Northings = %lf Eastings = %lf Heading = %f", __FUNCTION__ ,
                                        ToString( _type ), _northingsSetPoint, _eastingsSetPoint, _headingSetPoint );
    }
    else if ( ( type == HJTypes::SetpointType::HeadingOnly ) &&
              !IsFinite( northings ) &&
              !IsFinite( eastings ) &&
              IsFinite( heading ) )
    {
        _northingsSetPoint = northings;
        _eastingsSetPoint = eastings;
        _headingSetPoint = heading;
        _type = type;

        Trace::WriteLineIf( _Trace, "%s: %s Heading = %f", __FUNCTION__ ,
                                        ToString( _type ), _headingSetPoint );
    }
    else
    {
        Trace::WriteLineIf( _Trace, "%s: INVALID %s Northings = %lf Eastings = %lf Heading = %f", __FUNCTION__,
                                        ToString( type ), northings, eastings, heading );

        Clear();
    }

    // Set Point could have changed, update the Set Point Error
    UpdateError();
}

void VesselSetPoint::Capture( HJTypes::SetpointType type )
{
    Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );

    // Wipe the slate clean, give it a fresh start
    Clear();

    // Update here so that we get a fresh plane for the lifetime of this set-point
    VesselKinematicsMonitor::UpdateEastingsNorthingsPlane();

    double northings = VesselKinematicsMonitor::RawNorthings();
    double eastings = VesselKinematicsMonitor::RawEastings();
    float heading = VesselKinematicsMonitor::RawContiguousHeading();

    Set( type, northings, eastings, heading );
}

void VesselSetPoint::CapturePositionAndKeepHeading()
{
    Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );

    // Hold onto the existing heading set point
    float heading = _headingSetPoint;

    // Wipe the slate clean, give it a fresh start
    Clear();

    // Update here so that we get a fresh plane for the lifetime of this set-point
    VesselKinematicsMonitor::UpdateEastingsNorthingsPlane();

    double northings = VesselKinematicsMonitor::RawNorthings();
    double eastings = VesselKinematicsMonitor::RawEastings();

    Set( HJTypes::SetpointType::PositionAndHeading, northings, eastings, heading );
}

void VesselSetPoint::CaptureHeadingOnly()
{
    Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );

    // Wipe the slate clean, give it a fresh start
    Clear();

    float heading = VesselKinematicsMonitor::RawContiguousHeading();

    Set( HJTypes::SetpointType::HeadingOnly, NAN, NAN, heading );
}

void VesselSetPoint::ClearPositionAndKeepHeading()
{
    Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );

    // Hold onto the existing heading set point
    float heading = _headingSetPoint;

    // Wipe the slate clean, give it a fresh start
    Clear();

    Set( HJTypes::SetpointType::HeadingOnly, NAN, NAN, heading );
}

void VesselSetPoint::Move( double surgeOffset, double swayOffset, float headingOffset )
{
    if ( IsValid() &&
         IsFinite( surgeOffset ) &&
         IsFinite( swayOffset ) &&
         IsFinite( headingOffset ) )
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );

        double northingsOffset = surgeOffset * Cos( _headingSetPoint ) - swayOffset * Sin( _headingSetPoint );
        double eastingsOffset = swayOffset * Cos( _headingSetPoint ) + surgeOffset * Sin( _headingSetPoint );

        Set( _type, _northingsSetPoint + northingsOffset, _eastingsSetPoint + eastingsOffset, _headingSetPoint + headingOffset );
    }
    else
    {
        Trace::WriteLineIf( _Trace, "%s: INVALID", __FUNCTION__ );

        // Does not have a valid set point. Ignore.
    }
}

void VesselSetPoint::ChangeType( HJTypes::SetpointType type )
{
    // Note: This blindly changes the type, valid or not, mooring or not.
    //       You may get unintended behaviour by changing the type willy-nilly
    //       and may be an indication that Set should be used.
    _type = type;
}

void VesselSetPoint::Clear()
{
    Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );

    InvalidateSetPoint();
    InvalidateError();
    ResetFilters();
    VesselKinematicsMonitor::InvalidateEastingsNorthingsPlane();
}

void VesselSetPoint::UpdateError()
{
    DoubleVector3 northingsEastingsUp = { NAN, NAN, NAN };
    float heading = NAN;

    // Get updated Vessel Kinematics data
    {
        double rawNorthings = VesselKinematicsMonitor::RawNorthings();
        double rawEastings = VesselKinematicsMonitor::RawEastings();
        float rawHeading = VesselKinematicsMonitor::RawContiguousHeading();

        if ( IsFinite( rawNorthings ) &&
             IsFinite( rawEastings ) &&
             IsFinite( rawHeading ) )
        {
            northingsEastingsUp[0] = rawNorthings;
            northingsEastingsUp[1] = rawEastings;
            northingsEastingsUp[2] = 0;
            heading = rawHeading;
        }
    }

    float intendedHeading = NAN;

    // The Up Set Point is always 0 because we have no control over it anyway
    DoubleVector3 northingsEastingsUpSetPoint = { _northingsSetPoint, _eastingsSetPoint, 0 };

    switch ( _type )
    {
    case HJTypes::SetpointType::Tracking:
    case HJTypes::SetpointType::PositionAndHeading:
        if ( ElementsAreFinite( northingsEastingsUp ) &&
             IsFinite( _headingSetPoint ) &&
             ElementsAreFinite( northingsEastingsUpSetPoint ) )
        {
            Vector3 northingsEastingsUpSetPointError = Subtract( northingsEastingsUpSetPoint, northingsEastingsUp );

            // Convert the error to the body frame
            Vector3 orientation = { VesselKinematicsMonitor::RawRoll(), VesselKinematicsMonitor::RawPitch(), VesselKinematicsMonitor::RawContiguousHeading() };
            Matrix33 directionInverse = ToInverseDirectionCosineMatrix( orientation );
            Vector3 surgeSwayHeaveSetPointError = directionInverse * northingsEastingsUpSetPointError;
            _surgeSetPointError = surgeSwayHeaveSetPointError[0];
            _swaySetPointError = surgeSwayHeaveSetPointError[1];

            // In this mode the intended heading is the set point heading
            intendedHeading = _headingSetPoint;
        }
        else
        {
            InvalidateError();
        }
        break;

    case HJTypes::SetpointType::Mooring:
        if ( ElementsAreFinite( northingsEastingsUp ) &&
             ElementsAreFinite( northingsEastingsUpSetPoint ) &&
             IsFinite( MooringLength() ) )
        {
            Vector3 northingsEastingsUpSetPointError = Subtract( northingsEastingsUpSetPoint, northingsEastingsUp );

            _surgeSetPointError = Magnitude( northingsEastingsUpSetPointError[0],
                                             northingsEastingsUpSetPointError[1] ) - MooringLength();
            _swaySetPointError = 0;

            // The intended heading is the angle to the mooring point
            intendedHeading = ATan2( northingsEastingsUpSetPointError[1], northingsEastingsUpSetPointError[0] );

        }
        else
        {
            InvalidateError();
        }
        break;

    case HJTypes::SetpointType::HeadingOnly:
        if ( IsFinite( _headingSetPoint ) )
        {
            intendedHeading = _headingSetPoint;
            _surgeSetPointError = 0;
            _swaySetPointError = 0;
        }
        else
        {
            InvalidateError();
        }
        break;
    case HJTypes::SetpointType::None:
        // No set point, nothing to do
        break;

    }

    if ( IsFinite( intendedHeading ) && IsFinite( heading ) )
    {
        // The heading error is the angle between the actual heading and the intended heading
        _headingSetPointError = Wrap( intendedHeading - heading );

        // The heading delta is the angle between the intended heading and the set point heading
        // Will be zero when not in mooring mode
        _headingSetPointDelta = Wrap( _headingSetPoint - intendedHeading );
    }
    else
    {
        InvalidateError();
    }

    StepError();
}

bool VesselSetPoint::IsValid() const
{
    return ( IsFinite( _headingSetPoint ) &&
             IsFinite( _headingSetPointError ) &&
             IsFinite( _headingSetPointDelta ) &&
             ( ( _type == HJTypes::SetpointType::HeadingOnly ) ||
               ( IsFinite( _northingsSetPoint ) &&
                 IsFinite( _eastingsSetPoint ) &&
                 IsFinite( _surgeSetPointError ) &&
                 IsFinite( _swaySetPointError ) ) ) );
}

void VesselSetPoint::StepError()
{
    _surgeSetPointError = _surgeErrorFilter.Step( _surgeSetPointError );
    _swaySetPointError = _swayErrorFilter.Step( _swaySetPointError );
    _headingSetPointError = _headingErrorFilter.StepAngle( _headingSetPointError );
    _headingSetPointDelta = _headingDeltaFilter.StepAngle( _headingSetPointDelta );
}

void VesselSetPoint::InvalidateSetPoint()
{
    _northingsSetPoint = NAN;
    _eastingsSetPoint = NAN;
    _headingSetPoint = NAN;
    _type = HJTypes::SetpointType::None;
}

void VesselSetPoint::InvalidateError()
{
    _surgeSetPointError = NAN;
    _swaySetPointError = NAN;
    _headingSetPointError = NAN;
    _headingSetPointDelta = NAN;
}

void AVX3::VesselSetPoint::ResetFilters()
{
    _surgeErrorFilter.Reset();
    _swayErrorFilter.Reset();
    _headingErrorFilter.Reset();
    _headingDeltaFilter.Reset();
}
