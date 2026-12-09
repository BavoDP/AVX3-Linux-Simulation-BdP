/// Jet Model.
/// Mathematical model of manufactured and installed Jet
///
/// Clarification note on steering and azimuths:
/// Both steering and azimuth are measured in radians, with 0 being dead-ahead
/// The convention used here is for steering (radians) to be positive to port
/// and for Azimuths (direction of thrust vector) to be positive to starboard.
/// There is a counter-intuitive relationship between steering and thrust:
/// positive (port) steering will result in positive Y (starboard) thrust
///


// Includes
#include "HJThrustModels/JetModel.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Physics/Physics.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::Control;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Constant data
static const float RPMThrustTolerance = 0.1f;

// Local Functions

// PENDING: Migrate these to HamRTime ErrorNo.h?
namespace
{
    ErrorNo FirstError( ErrorNo status1, ErrorNo status2 )
    {
        return ( status1 != ErrorOK ) ? status1
                                      : status2;
    }

    ErrorNo FirstError( ErrorNo status1, ErrorNo status2, ErrorNo status3 )
    {
        return ( status1 != ErrorOK ) ? status1 :
               ( status2 != ErrorOK ) ? status2
                                      : status3;
    }
}

HJTypes::AngleDegreesBipolar JetVariables::NozzleAngleInDegrees() const
{
    return Convert::FloatTo<HJTypes::AngleDegreesBipolar>( RadiansToDegrees( NozzleAngle ) );
}

HJTypes::LengthLow JetVariables::ReverseExtensionInMeters() const
{
    return Convert::FloatTo<HJTypes::LengthLow>( BucketCylinderStroke / 1000.0f );
}

// Class Implementation - public

void JetModel::Init( const JetParameters& jetParameters, uint16_t minimumShaftSpeed, uint16_t maximumShaftSpeed, float deadrise,
                     const SteeringLookup& steeringLookup, const ReverseLookup& reverseLookup )
{
    // Reality checks, don't count ourselves as good unless we pass these checks.
    _initialised = false;

    constexpr float maximumDeadrise = static_cast< float >( MATH_PI / 4.0 );
    if ( ( deadrise < -maximumDeadrise ) || ( maximumDeadrise < deadrise ) )
    {
        // deadrise should be between -45 deg and +45 deg
        return;
    }

    if ( minimumShaftSpeed > maximumShaftSpeed )
    {
        return;
    }

    if ( !steeringLookup.IsValid() ||
         !reverseLookup.IsValid() )
    {
        return;
    }

    _steeringLookup = steeringLookup;
    _reverseLookup = reverseLookup;
    _parameters = jetParameters;
    _minimumShaftSpeed = minimumShaftSpeed;
    _maximumShaftSpeed = maximumShaftSpeed;
    _deadrise = deadrise;

    _initialised = true;

    // Update will still calculate the Thrust Envelope even if we are missing the throttle calibration
    Update();
}


void JetModel::SWIGInit( const JetParameters& jetParameters, uint16_t minimumShaftSpeed, uint16_t maximumShaftSpeed, float deadrise,
                         const SWIGLookupData& steeringLookupData, const SWIGLookupData& reverseLookupData )
{
    // Copy and convert the data to the actual Lookup format, then call the usual Init method
    SteeringLookup::Table steeringPoints;
    for ( uint32_t i=0; i < steeringLookupData.Count; i++ )
    {
        steeringPoints[i] =
        {
            Convert::FloatTo<HJTypes::AngleDegreesBipolar>( steeringLookupData.Points[i].X ),
            Convert::FloatTo<HJTypes::PercentageBipolar>( steeringLookupData.Points[i].Y )
        };
    }

    ReverseLookup::Table reversePoints;
    for ( uint32_t i = 0; i < reverseLookupData.Count; i++ )
    {
        reversePoints[i] =
        {
            Convert::FloatTo<HJTypes::LengthLow>( reverseLookupData.Points[i].X ),
            Convert::FloatTo<HJTypes::PercentageBipolar>( reverseLookupData.Points[i].Y )
        };
    }

    Init( jetParameters, minimumShaftSpeed, maximumShaftSpeed, deadrise,
          SteeringLookup{ steeringPoints, steeringLookupData.Count },
          ReverseLookup{ reversePoints, reverseLookupData.Count } );

}

void JetModel::Reset()
{
    _initialised = false;
}

JetThrustEnvelopeResult JetModel::GetThrustEnvelope() const
{
    if ( !_initialised )
    {
        return { ErrorNotInitialised, {} };
    }

    return { ErrorOK, _thrustEnvelope };
}

JetSurfaceVariablesResult JetModel::CalculateJetSurfaceVariables( JetThrustInNewtons thrust, float vesselSpeed ) const
{
    if ( !_initialised )
    {
        return { ErrorNotInitialised, {} };
    }

    JetSurfaceVariablesResult srtVariables{};
    const auto [jetVariablesStatus, jetVariables] = CalculateJetVariables( thrust, vesselSpeed );

    srtVariables.Status = jetVariablesStatus;
    if ( srtVariables.Status == ErrorNo::ErrorOK )
    {
        srtVariables.Value.Steering = _steeringLookup.Get( jetVariables.NozzleAngleInDegrees() );
        srtVariables.Value.Reverse = _reverseLookup.Get( jetVariables.ReverseExtensionInMeters() );
        srtVariables.Value.ShaftSpeed = Convert::FloatTo<HJTypes::RPM>( jetVariables.ShaftSpeed );
    }

    return srtVariables;
}

JetThrustInNewtonsResult JetModel::CalculateThrusts( const JetSurfaceVariables& feedback, float vesselSpeed ) const
{
    if ( !_initialised )
    {
        return { ErrorNotInitialised, {} };
    }

    JetVariables jetVariables{};
    jetVariables.NozzleAngle = DegreesToRadians( _steeringLookup.InvertedGetAsFloat( feedback.Steering ) );
    jetVariables.BucketCylinderStroke = 1000.0f * _reverseLookup.InvertedGetAsFloat( feedback.Reverse );
    jetVariables.ShaftSpeed = Convert::ToFloat( feedback.ShaftSpeed );

    return CalculateThrusts( jetVariables, vesselSpeed );
}

JetThrustInNewtonsResult HamJet::Models::Control::JetModel::SWIGCalculateThrusts( float steering, float reverse, uint16_t shaftSpeed, float vesselSpeed ) const
{
    // Convert from SWIG-style to actual types and then call the normal function
    JetSurfaceVariables feedback
    {
        Convert::FloatTo<HJTypes::PercentageBipolar>( steering ),
        Convert::FloatTo<HJTypes::PercentageBipolar>( reverse ),
        Convert::IntegerTo<HJTypes::RPM>( shaftSpeed )
    };
    return CalculateThrusts( feedback, vesselSpeed );
}

JetThrustInNewtonsResult JetModel::CalculateThrusts( const JetVariables& jetVariables, float vesselSpeed ) const
{
    if ( !_initialised )
    {
        return { ErrorNotInitialised, {} };
    }

    const auto [flowProportionsStatus, flowProportions] = CalculateFlowProportions( jetVariables.NozzleAngle, jetVariables.BucketCylinderStroke );
    const auto [deadAheadThrustStatus, deadAheadThrust] = CalculateDeadAheadThrust( jetVariables.ShaftSpeed, vesselSpeed );

    // Both CalculateFlows and CalculateDeadAheadThrust only return ErrorNotInitialised under the condition checked above
    _DEBUG_ASSERT_( flowProportionsStatus == ErrorNo::ErrorOK &&
                    deadAheadThrustStatus == ErrorNo::ErrorOK );

    return
    {
        ErrorNo::ErrorOK,
        JetThrustInNewtons::Cartesian {
            flowProportions.X * deadAheadThrust,
            flowProportions.Y * deadAheadThrust
        }
    };
}

JetVariablesResult JetModel::CalculateJetVariables( JetThrustInNewtons thrust, float vesselSpeed ) const
{
    if ( !_initialised )
    {
        return { ErrorNotInitialised, {} };
    }

    // First stab for iteration - x&y on the unit circle, for the given azimuth

    float xRequest = Cos( thrust.Azimuth() );
    float yRequest = Sin( thrust.Azimuth() );

    float steering = LimitBipolar( yRequest * _parameters.SteeringSlope, _parameters.SteeringNozzleLimit );
    float bucketCylinderStroke = Limit( ( xRequest * _parameters.BucketCylinderSlope + _parameters.DefaultZeroSpeedBucketCylinderExtension ),
                                        _parameters.CutBucketCylinderExtension, _parameters.MaximumBucketCylinderExtension );
    auto [flowStatus, flowProportions] = CalculateFlowProportions( steering, bucketCylinderStroke );

    // Can assume the status is OK as CalculateFlowProportions will only report ErrorNotInitialised or ErrorOK, and we already checked the former
    _DEBUG_ASSERT_( flowStatus == ErrorNo::ErrorOK );

    // Figure out which sector we are in, and therefore which slope to use for iteration
    float slope;
    bool onSurge;

    if ( ( ( _azimuthPortAstern <= thrust.Azimuth() ) && ( thrust.Azimuth() <= _azimuthPortAhead ) ) ||
         ( ( _azimuthStarboardAhead <= thrust.Azimuth() ) && ( thrust.Azimuth() <= _azimuthStarboardAstern ) ) )
    {
        slope = xRequest / yRequest;
        onSurge = true;
    }
    else
    {
        slope = yRequest / xRequest;
        onSurge = false;
    }

    // Try first iteration
    CalculateSteeringReverseAndProportions( xRequest, yRequest, slope, onSurge, flowProportions.X, flowProportions.Y, steering, bucketCylinderStroke );

    // thrustRatio is magnitude of (proportionX,proportionY), which will be <= 1
    // 1.0-thrustRatio will be the 'wasted' thrust
    float thrustRatio = Magnitude( flowProportions.X, flowProportions.Y );

    float shaftSpeed = 0.0f;

    // Defensive programming, protection against a divide by 0 in the following calculation.
    // See Ticket 10079: Abrupt idle demand at some vectored demands when configured with high deadrise
    const bool thrustRatioValid = ( thrustRatio > 0.0f );
    // PENDING - This is like this because the Crossworks build throws assembly errors
    // if you try and pass an expression involving float arithmetic into the _DEBUG_ASSERT_ macro
    _DEBUG_ASSERT_( thrustRatioValid );
    if ( !thrustRatioValid )
    {
        // Not expected to happen, defensively keep steering and bucket set and reduce shaft speed to minimum.
        shaftSpeed = static_cast<float>( _minimumShaftSpeed );
    }
    else
    {
        float thrustRequired = thrust.Magnitude() / thrustRatio;
        if ( thrustRequired < _idleThrust )
        {
            // Inside the Idle Thrust envelope.
            // Iterate again. The azimuth won't change, but scale x&y down
            float factor = thrust.Magnitude() / _idleThrust;
            xRequest = factor * Cos( thrust.Azimuth() );
            yRequest = factor * Sin( thrust.Azimuth() );

            CalculateSteeringReverseAndProportions( xRequest, yRequest, slope, onSurge, flowProportions.X, flowProportions.Y, steering, bucketCylinderStroke );
        }
        else
        {
            // No further iteration required
        }
        const auto shaftSpeedResult = CalculateShaftSpeed( thrustRequired, vesselSpeed );
        // Can assume the status is OK as CalculateShaftSpeed will only report ErrorNotInitialised or ErrorOK, and we already checked the former
        _DEBUG_ASSERT_( shaftSpeedResult.Status == ErrorNo::ErrorOK );
        shaftSpeed = shaftSpeedResult.Value;
    }

    return { { ErrorOK }, { steering, bucketCylinderStroke, shaftSpeed } };
}

// CalculateDeadAheadThrust returns thrust in N, given shaft speed (rpm) and current vesselSpeed (m/s)
FloatResult JetModel::CalculateDeadAheadThrust( float shaftSpeed, float vesselSpeed ) const
{
    if ( !_initialised )
    {
        return { ErrorNotInitialised, {} };
    }

    _DEBUG_ASSERT_( vesselSpeed >= 0.0f );

    // Assume that the thrust reduces for velocity astern the same
    // as for velocity ahead. It's much more complex than this in practice.
    // The math here is loosly documented in http://hamctl/trac/wiki/CwfhJetThrustModel
    const auto [status, power] = CalculatePower( shaftSpeed );

    if ( status != ErrorOK )
    {
        return { status, {} };
    }

    // NozzleArea in m^2
    float nozzleArea = ( float )MATH_PI * Square( _parameters.NozzleRadius / 1000 );

    // pl - units are w m/kg
    float pl = power * _parameters.PumpEfficiency / nozzleArea / _parameters.WaterDensity;
    float qq = -2 * pl;

    float thrust = 0.0f;

    if ( vesselSpeed <= 0.1f )
    {
        // Velocity is low, so calculate using Bollard pull thrust equations

        // Jet Stream Velocity in m/s
        float streamVelocity = Power( 2 * pl, 1 / 3.0f );

        // Jet Stream Flow Rate in m^3/s
        float flowRate = streamVelocity * nozzleArea;

        // Low speed, so use the StaticReductionFactor (SRF) to calculate thrust
        thrust = ( 1 - _parameters.StaticReductionFactor ) * flowRate * _parameters.WaterDensity * streamVelocity;
    }
    else
    {
        float inletVelocity = vesselSpeed * ( 1 - _parameters.WakeFactor );
        float intakeEnergy = _parameters.InletEfficiency * Square( inletVelocity ) / 2;
        float pp = -2 * intakeEnergy;
        float p2 = SquareRoot( -4.0f / 3 * pp );
        float x = 3 * qq / pp / p2;

        if ( x <= 1.0f )
        {
            // For x < 1.0 theta becomes imaginary because Log( X^2 -1 ) is imaginary
            // This happens in cases where the shaft speed is low relative to the inlet velocity,
            // The resultant thrust in these cases is zero - return now to avoid potential numerical issues later on
            thrust = 0.0f;
        }
        else
        {
            float theta = Log( x + SquareRoot( x * x - 1 ) ) / 3;

            // Jet Stream Velocity in m/s
            float streamVelocity = p2 * ( Exp( theta ) + Exp( -theta ) ) / 2;

            float streamToVesselVelocityRatio = streamVelocity / vesselSpeed;

            // Jet Stream Flow Rate in m^3/s
            float flowRate = streamVelocity * nozzleArea;

            thrust = flowRate * _parameters.WaterDensity * ( streamVelocity - inletVelocity );
            if ( streamToVesselVelocityRatio > _parameters.MaximumStreamToVesselVelocityRatio )
            {
                // We've exceeded the MaxStreamToVesselVelocityRatio, so apply the thrust diminishment factor (TDF)
                thrust = thrust * ( 1 - _parameters.StaticReductionFactor *
                                    ( Square( 1 / _parameters.MaximumStreamToVesselVelocityRatio - 1 / streamToVesselVelocityRatio ) *
                                      Square( _parameters.MaximumStreamToVesselVelocityRatio ) ) );
            }
            else
            {
                // previous thrust calculation is sufficient
            }
        }
    }

    return { ErrorNo::ErrorOK, thrust };
}


// CalculateFlowProportions calculates the X & Y proportions of thrust, given the steering deflection in radians (positive to port)
// and the bucketCylinderStroke (in mm). Returns proportionX and proportionY - the surge and sway flows
// as a proportion -1..+1
// Note that, because of Z thrust and the duct and Nozzle efficiencies, the proportionX and proportionY magnitudes
// will not sum to 1
UnityScalarJetThrustResult JetModel::CalculateFlowProportions( float steering, float bucketCylinderStroke ) const
{
    if ( !_initialised )
    {
        return { ErrorNotInitialised, {} };
    }

    // generate nozzle efficiency vs steering deflection
    steering = LimitBipolar( steering, _parameters.SteeringNozzleLimit );
    float nozzleEfficiency = -0.197f * Square( steering ) - 0.0115f * Abs( steering ) + 1.0f;

    // BucketAngle when bucket fully down - CTL code called this betamax
    float bucketAngleFullDown = CalculateBucketAngle( _parameters.MaximumBucketCylinderExtension );

    float bucketAngle;
    float normalisedY;
    float normalisedZ;
    CalculateSplitterLocation( steering, bucketCylinderStroke, normalisedY, normalisedZ, bucketAngle );

    // proportionAhead is the proportion of flow that exits Astern (below the HorizontalSplitter)
    // and creates AheadThrust
    float proportionAhead = Limit( ChordArea( normalisedZ ) / ( float )MATH_PI, 0.0f, 1.0f );

    // proportionReverse is the proportion of flowing entering the Reverse Duct(s)
    float proportionReverse = 1.0f - proportionAhead;

    // xAhead is the proportion of X thrust resulting from the Ahead component
    float xAhead = nozzleEfficiency * Cos( steering ) * proportionAhead;

    // yAhead is the proportion of Y thrust resulting from the Ahead component
    float yAhead = nozzleEfficiency * Sin( steering ) * proportionAhead;

    // reversed flow to port and starboard reverse ducts
    float proportionPortDuct = AreaK( -normalisedY, normalisedZ ) / ( float )MATH_PI;
    float proportionStarboardDuct = proportionReverse - proportionPortDuct;

    // X, Y, and Z components of Port reverse duct flows
    float xReversePort = nozzleEfficiency * _parameters.DuctEfficiency *
        SquareRoot( Square( proportionPortDuct ) /
                    ( Square( Tan( _parameters.DuctOutletAngleInHorizontal ) ) +
                      ( 1 / Square( Cos( _parameters.DuctOutletAngleInVertical + bucketAngleFullDown - bucketAngle ) ) ) ) );

    float yReversePort = xReversePort * Tan( _parameters.DuctOutletAngleInHorizontal );

    float zReversePort = xReversePort * Tan( _parameters.DuctOutletAngleInVertical + bucketAngleFullDown - bucketAngle );


    // X, Y, and Z components of Starboard reverse duct flows
    float xReverseStarboard = nozzleEfficiency * _parameters.DuctEfficiency *
        SquareRoot( Square( proportionStarboardDuct ) /
                    ( Square( Tan( -_parameters.DuctOutletAngleInHorizontal ) ) +
                      ( 1 / Square( Cos( _parameters.DuctOutletAngleInVertical + bucketAngleFullDown - bucketAngle ) ) ) ) );

    float yReverseStarboard = xReverseStarboard * Tan( -_parameters.DuctOutletAngleInHorizontal );

    float zReverseStarboard = xReverseStarboard * Tan( _parameters.DuctOutletAngleInVertical + bucketAngleFullDown - bucketAngle );

    // resultant X,Y,Z thrust vector
    const float proportionX = xAhead - xReversePort - xReverseStarboard;
    const float proportionY = yAhead + yReversePort + yReverseStarboard;
    const float proportionZ = zReversePort + zReverseStarboard;

    // Dead Rise compensation
    // This converts from Jet referenced coordinates (above), to vessel reference coordinates (output parameters)
    // X is not affected.
    // deadrise angle is positive for port, negative for starboard
    const float deadriseCompensatedProportionY = proportionY * Cos( _deadrise ) + proportionZ * Sin( _deadrise );

    return
    {
        ErrorNo::ErrorOK,
        {
            proportionX,
            deadriseCompensatedProportionY
        }
    };
}


// CalculateShaftSpeed Calculates (iteratively) the ShaftSpeed required to produce the requested DeadAheadThrust at the specified vesselSpeed
// uses a binary search on the allowable shaftSpeed range to get a thrust within RPMThrustTolerance
FloatResult JetModel::CalculateShaftSpeed( float requestedThrust, float vesselSpeed ) const
{
    if ( !_initialised )
    {
        return { ErrorNotInitialised, {} };
    }

    float lowEstimate = _minimumShaftSpeed;
    float highEstimate = _maximumShaftSpeed;
    float errEstimate = 0;
    float midEstimate = ( lowEstimate + highEstimate ) / 2;
    uint_fast8_t loops = 0;
    float lastEstimate = 0;

    ErrorNo status = ErrorOK;
    do
    {
        const auto [achievedThrustStatus, achievedThrust] = CalculateDeadAheadThrust( midEstimate, vesselSpeed );
        status = achievedThrustStatus;

        errEstimate = requestedThrust - achievedThrust;

        if ( errEstimate < 0 )
        {
            highEstimate = midEstimate;
        }
        else
        {
            lowEstimate = midEstimate;
        }

        lastEstimate = midEstimate;
        midEstimate = ( lowEstimate + highEstimate ) / 2;
        loops++;
    } while ( ( status == ErrorOK ) && ( Abs( lastEstimate - midEstimate ) > RPMThrustTolerance && loops < 30 ) );

    return { status, midEstimate };
}

FloatResult JetModel::CalculatePower( float shaftSpeed ) const
{
    if ( !_initialised )
    {
        return { ErrorNotInitialised, {} };
    }

    // ImpellerRatingAt1000 is kW, but the method expects Watts so we multiply here
    return { ErrorOK, HamJet::RTE::Physics::JetPowerAtRPM( shaftSpeed, _parameters.ImpellerRatingAt1000 * 1000 ) };
}

FloatResult JetModel::CalculateTorque( float shaftSpeed ) const
{
    if ( !_initialised )
    {
        return { ErrorNotInitialised, {} };
    }

    if ( const auto [status, power] = CalculatePower( shaftSpeed );
         status == ErrorNo::ErrorOK )
    {
        return { ErrorNo::ErrorOK, HamJet::RTE::Physics::ToTorque( shaftSpeed, power ) };
    }
    else
    {
        return { status, {} };
    }
}

FloatResult JetModel::CalculateShaftSpeed( float torque ) const
{
    if ( !_initialised )
    {
        return { ErrorNotInitialised, {} };
    }

    // Torque = Power (W) * 60 / ( 2 * Pi * RPM)
    // Power (W) = ImpellerRatingAt1000 (kW) (RPM / 1000)^3 * 1000
    // Solve to get
    // RPM = 1000 * Sqrt( torque * 2 * Pi / ( ImpellerRatingAt1000 * 60 ) )
    const float shaftSpeed = 1000.0f * SquareRoot( torque * static_cast< float >( MATH_2PI ) /
                             ( _parameters.ImpellerRatingAt1000 * 60.0f ) );
    return { ErrorNo::ErrorOK, shaftSpeed };
}

void JetModel::SetMinimumShaftSpeed( float minimumShaftSpeed )
{
    // If throttle has been adjusted so high that the shaft speed would be over the Max Allowed, force to the maximum instead
    _minimumShaftSpeed = Min<uint16_t>( RoundToInt32( minimumShaftSpeed ), _maximumShaftSpeed );
}


// Class Implementation - private

// Calculate BucketAngle, which is the Angle (in radians) that the bucket has been rotated downwards for the
// given bucketCylinderStroke (in mm)
float JetModel::CalculateBucketAngle( float bucketCylinderStroke ) const
{
    // Entire length of cylinder, from Pivot to End
    float bucketCylinderPivotToBucketCylinderEnd = bucketCylinderStroke + _parameters.MinimumBucketCylinderPivotToBucketCylinderEnd;

    // Calculate bucketAngle, which is the Angle (in radians) between the BucketCylinderEnd and the BucketCylinderPivot
    // at the BucketPivot. Called beta in the documentation and prior source code

    float bucketAngleRatio = ( Square( bucketCylinderPivotToBucketCylinderEnd ) -
                               Square( _parameters.BucketCylinderPivotToBucketPivot ) -
                               Square( _parameters.BucketCylinderEndToBucketPivot ) ) /
        ( -2 * _parameters.BucketCylinderPivotToBucketPivot * _parameters.BucketCylinderEndToBucketPivot );

    return ACos( LimitBipolar( bucketAngleRatio, 1.0f ) );
}


// CalculateSplitterLocation calculates the Y and Z coordinates of the splitter intersection point and the bucketAngle
// for the given steeting and bucketCylinderStroke
// (Called GetYZ in CTL source)
//
//   steering               steering nozzle angle in radians - positive to port
//   bucketCylinderStroke   BucketCylinder stroke in mm (zero = raised bucket)
// Outputs:
//   normalisedY            Y coordinate, nondimensionalised by nozzle radius
//   normalisedZ            Z coordinate, nondimensionalised by nozzle radius
//   bucketAngle            is the Angle (in radians) that the bucket has been rotated downwards for the given cylinder stroke
//
void JetModel::CalculateSplitterLocation( float steering, float bucketCylinderStroke,
                                          float& normalisedY, float& normalisedZ, float& bucketAngle ) const
{
    // In the Jet referenced coordinate system (used here), a (ys,zs) coordinate of (0,0) refers to a splitter that is perfectly aligned with
    // the nozzle center (jet shaft centerline) - meaning that half of the flow will exit aft, whilst quarter of the flow will exit each of the
    // port and starboard reverse ducts

    bucketAngle = CalculateBucketAngle( bucketCylinderStroke );

    // verticalToSplitterAngle at the pivot, called alpha in documentation and prior source code
    float verticalToSplitterAngle = bucketAngle +
        _parameters.HorizontalSplitterToBucketCylinderEndAngle +
        _parameters.BucketCylinderPivotAngle - ( float )( MATH_PI / 2.0f );

    // zSplitterOffset, called zs in documentation and prior source code
    // distance of the SplitterIntersection from the JetShaft axis, in the z direction
    float zSplitterOffset = _parameters.BucketPivotOffset - _parameters.HorizontalSplitterToBucketPivot * Cos( verticalToSplitterAngle );

    normalisedZ = zSplitterOffset / _parameters.NozzleRadius;

    // SplitterToNozzlePivotOffset - previous documentation and source code called this ds or oa - this is the distance, given the current
    // bucket position, between the SplitterIntersection and the NozzleCenter (which is the NozzelPivot/JetCenterline intersection)
    float splitterToNozzleCenter = _parameters.HorizontalSplitterToBucketPivot * Sin( verticalToSplitterAngle ) -
        _parameters.BucketPivotToNozzlePivotOffset;

    // ySplitterOffset, called ys in documentation and prior source code
    // distance of the SplitterIntersection from the JetShaft axis, in the y direction
    float ySplitterOffset = splitterToNozzleCenter * Sin( steering );

    normalisedY = ySplitterOffset / _parameters.NozzleRadius;
}


ErrorNo JetModel::Update()
{
    const auto [idleThrustStatus, idleThrust] = CalculateDeadAheadThrust( _minimumShaftSpeed, 0.0f );
    if ( idleThrustStatus == ErrorNo::ErrorOK )
    {
        _idleThrust = idleThrust;
    }

    // Get angles at corners of thrust envelope
    // Note:- not symetrical port/stbd due to deadrise
    // Note: These are constant for a constant jet and deadrise.
    //    Quadrants
    //
    //                           +x
    //                            ^
    //           IV               |            I
    //          (+,-)             |          (+,+)
    //          (aheadPort)       |          (aheadStbd)
    //                            |
    //  -y <------------------------------------------------> +y
    //                            |
    //            III             |            II
    //           (-,-)            |           (-,+)
    //           (asternPort)     |           (asternStbd)
    //                            v
    //                           -x
    //
    // Azimuth's are angle with the x axis from -PI to +PI
    // Azimuth == 0, gives the x axis,
    // Azimuth == -PI/2, gives the -y axis,
    // Aximuth == +PI/2, gives the +y axis

    // Full Ahead, Dead Ahead, gives +x, 0
    const auto [aheadStatus, ahead] = CalculateFlowProportions( 0.0f, _parameters.MinimumBucketCylinderExtension );
    if ( aheadStatus != ErrorNo::ErrorOK )
    {
        return aheadStatus;
    }

    _DEBUG_ASSERT_( ahead.X > 0 );

    // Full Ahead, Full Port, gives +x, -y, Quadrant IV
    const auto [aheadPortStatus, aheadPort] = CalculateFlowProportions( -_parameters.SteeringNozzleLimit, _parameters.MinimumBucketCylinderExtension );
    if ( aheadPortStatus != ErrorNo::ErrorOK )
    {
        return aheadPortStatus;
    }

    _azimuthPortAhead = ATan2( aheadPort.Y, aheadPort.X );
    _DEBUG_ASSERT_( aheadPort.X > 0 );
    _DEBUG_ASSERT_( aheadPort.Y < 0 );

    // Full Ahead, Full Starboard, gives +x, +y, Quadrant I
    const auto [aheadStbdStatus, aheadStbd] = CalculateFlowProportions( _parameters.SteeringNozzleLimit, _parameters.MinimumBucketCylinderExtension );
    if ( aheadStbdStatus != ErrorNo::ErrorOK )
    {
        return aheadStbdStatus;
    }

    _azimuthStarboardAhead = ATan2( aheadStbd.Y, aheadStbd.X );
    _DEBUG_ASSERT_( aheadStbd.X > 0 );
    _DEBUG_ASSERT_( aheadStbd.Y > 0 );

    // Full Reverse, Dead Ahead, gives -x, 0
    const auto [asternStatus, astern] = CalculateFlowProportions( 0.0f, _parameters.MaximumBucketCylinderExtension );
    if ( asternStatus != ErrorNo::ErrorOK )
    {
        return asternStatus;
    }

    _DEBUG_ASSERT_( astern.X < 0 );

    // Full Reverse, Full Port, gives -x, -y, Quadrant III
    const auto [asternPortStatus, asternPort] = CalculateFlowProportions( -_parameters.SteeringNozzleLimit, _parameters.MaximumBucketCylinderExtension );
    if ( asternPortStatus != ErrorNo::ErrorOK )
    {
        return asternPortStatus;
    }

    _azimuthPortAstern = ATan2( asternPort.Y, asternPort.X );
    _DEBUG_ASSERT_( asternPort.X < 0 );
    _DEBUG_ASSERT_( asternPort.Y < 0 );

    // Full Reverse, Full Starboard, gives -x, +y, Quadrant II
    const auto [asternStbdStatus, asternStbd] = CalculateFlowProportions( _parameters.SteeringNozzleLimit, _parameters.MaximumBucketCylinderExtension );
    if ( asternStbdStatus != ErrorNo::ErrorOK )
    {
        return asternStbdStatus;
    }

    _azimuthStarboardAstern = ATan2( asternStbd.Y, asternStbd.X );
    _DEBUG_ASSERT_( asternStbd.X < 0 );
    _DEBUG_ASSERT_( asternStbd.Y > 0 );

    // Check _azPort2 < _azPort1 < 0 < _azStbd1 < _azStbd2
    _DEBUG_ASSERT_( _azimuthPortAstern < _azimuthPortAhead );
    _DEBUG_ASSERT_( _azimuthPortAhead < 0 );
    _DEBUG_ASSERT_( 0 < _azimuthStarboardAhead );
    _DEBUG_ASSERT_( _azimuthStarboardAhead < _azimuthStarboardAstern );

    const auto [maxThrustStatus, maxThrust] = CalculateDeadAheadThrust( _maximumShaftSpeed, 0.0f );

    if ( maxThrustStatus == ErrorNo::ErrorOK )
    {
        // Unleashed! Yes, the thrust envelope is now what might be possible, not what definitely will be.
        // With great power comes great responsibility.

        _thrustEnvelope.Set( maxThrust * Max( ahead.X, aheadPort.X, aheadStbd.X ),
                             maxThrust * Max( Abs( astern.X ), Abs( asternPort.X ), Abs( asternStbd.X ) ),
                             maxThrust * Max( Abs( aheadPort.Y ),
                                              Abs( aheadStbd.Y ),
                                              Abs( asternPort.Y ),
                                              Abs( asternStbd.Y ) ) );
    }

    return FirstError( idleThrustStatus, maxThrustStatus );
}


// Iteratively determine the required steering/reverse and resulting X&Y proportions, for a given X&Y request
void JetModel::CalculateSteeringReverseAndProportions( float requestX, float requestY, float slope, bool onSurge,
                                                       float& proportionX, float& proportionY, float& steering, float& reverse ) const
{
    // There is no convergance criteria, we just execute the loop nLoops times
    // Increased from 20 to 30 to handle HT810s. This shouldn't negatively affect other models of jet as if the timing's good enough for
    // one jet it should be good enough for all of them.
    constexpr uint_fast8_t nLoops = 30;

    for ( uint_fast8_t loops = 0; loops < nLoops; loops++ )
    {
        if ( onSurge )
        {
            // Adjust requestX, keeping requestY constant
            requestX = proportionY * slope;
        }
        else
        {
            // Adjust requestY, keeping requestX constant
            requestY = proportionX * slope;
        }

        // Estimate steering and reverse, for given requestX, requestY
        steering = LimitBipolar( ( steering + ( requestY - proportionY ) * _parameters.SteeringSlope ), _parameters.SteeringNozzleLimit );
        reverse = Limit( ( reverse + ( requestX - proportionX ) * _parameters.BucketCylinderSlope ), _parameters.CutBucketCylinderExtension,
                         _parameters.MaximumBucketCylinderExtension );

        // get X and Y proportions for given steering and reverse
        const auto [status, flowProportions] = CalculateFlowProportions( steering, reverse );
        if ( status == ErrorNo::ErrorOK )
        {
            proportionX = flowProportions.X;
            proportionY = flowProportions.Y;
        }
    }
}


// Calculates the area of the region on a unit circle bounded by a chord and its arc,
// given the apothem (the shortest distance between center and the chord)
//
// This algorithm is as specified in "Model of Jet Thrust for Manoeuvring", Nov 2002, Dick Borrett
//
float JetModel::ChordArea( float apothem )
{
    apothem = Limit( apothem, -1.0f, 1.0f );

    // Half angle of the segment (in radians)
    // Given we're talking radians on a unit circle, theta is also the area of the sector
    float theta = ACos( apothem );

    // Half length of Chord
    float halflength = Sin( theta );

    // ChordArea = (Area of sector) - (area of triangle),
    // where, (area of triangle) = 1/2 * base * height
    // and, base = 2 * halflength
    // and, height = apothem
    // so, (area of triangle) = 1/2 * (2*halflength) * apotherm
    //     (area of triangle) = halflength * apothem
    // and (Area of sector) = theta                     (non-obvious, but it's true!)
    return theta - ( halflength * apothem );
}


// Calculate the area bounded by a unit circle (which is centered on the yz plane),
// and two lines, the constant y line defined by y and the constant z line defined by z
//
// This relates to the proportion of Stream entering the reverse ducts, given the location
// of the SplitterIntersection given by (y,z)
//
// This algorithm is as specified in "Model of Jet Thrust for Manoeuvring", Nov 2002, Dick Borrett
//
float JetModel::AreaK( float y, float z )
{
    float areaK;

    if ( Magnitude( y, z ) > 1.0f )
    {
        // (y, z) is outside the circle

        if ( y > 0 && z <= 0 )
        {
            // top right quadrant -> no area
            areaK = 0.0;
        }
        else if ( y > 0 && z > 0 )
        {
            // bottom right quadrant -> right chord
            areaK = ChordArea( y );
        }
        else if ( z <= 0 && y <= 0 )
        {
            // top left quadrant -> top chord
            z = Abs( z );
            areaK = ChordArea( z );
        }
        else
        {
            // must be bottom left quadrant -> (area of unit circle) - (right chord area) - (top chord area)
            y = Abs( y );
            z = Abs( z );
            areaK = ( float )MATH_PI - ChordArea( y ) - ChordArea( z );
        }
    }
    else
    {
        // (y, z) is inside the circle

        // Here, P1 and P2 refer to the points on the circle, where the vertical (y) and horizontal (z) lines
        // intersect the unit circle
        float p1y = y;
        float p1z = -SquareRoot( 1.0f - Square( y ) );
        float p2y = SquareRoot( 1.0f - Square( z ) );
        float p2z = z;

        // Here,
        //   point C is the midpoint of the chord (P1,P2)
        //   o is it origin,
        //   and, oc is the apothem of the chord (P1,P2)
        float cy = ( p1y + p2y ) / 2.0f;
        float cz = ( p1z + p2z ) / 2.0f;
        float oc = Magnitude( cy, cz );

        areaK = ChordArea( oc ) + ( p2y - p1y ) * ( p2z - p1z ) / 2.0f;
    }

    return areaK;
}
