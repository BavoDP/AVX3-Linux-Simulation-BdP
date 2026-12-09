/// A ThreeAxisControlSet Processor converts a set of Inputs from a ThreeAxisControlSet into a set of Demands for a Propulsion-Line,
/// applying the required dead-bands, filtering, Sway Compensation etc.
///

// Includes
#include "ThreeAxisControlSetProcessor.h"

#include "ControlModeManager.h"
#include "VesselControlAdjustments.h"
#include "VesselControlParameters.h"
#include "VesselControlMeasurements.h"
#include "RemoteDemandTarget.h"
#include "Transfer.h"
#include "VesselPowerDirector.h"

#include "Utilities.h"

#include "SystemModelManager.h"
#include "AVX3SystemModel/Caster.h"

#include "HJDataUtilities/Convert.h"
#include "HJTypes/Utilities.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"

using HamJet::RTE::Diagnostics::Debug;


using namespace AVX3;

using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Models;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3::Caster;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;


// Defines & Macros

// Global Data

// Local Data

PercentageBipolar ThreeAxisControlSetProcessor::_swayInput = PercentageBipolar::Error;
PercentageBipolar ThreeAxisControlSetProcessor::_surgeInput = PercentageBipolar::Error;
PercentageBipolar ThreeAxisControlSetProcessor::_yawInput = PercentageBipolar::Error;

LockableButtonStateReceiver ThreeAxisControlSetProcessor::_gainDecrementButton{};
LockableButtonStateReceiver ThreeAxisControlSetProcessor::_gainIncrementButton{};


// Constant Data

// Local Functions

// Class Implementation

bool ThreeAxisControlSetProcessor::UpdateDemandMessage( RemotePropulsionDemand& message, const SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                        const ControlSetProcessorData::ThreeAxisControlSet& controlSet,
                                                        SignalBipolar netReverseMoment, bool isSingleJetSystem )
{
    auto target = RemoteDemandTarget::GetInputTarget( propulsionLine );
    // Give up and return false if this isn't valid...
    if ( target == InputTarget::None )
    {
        // Give up!
        return false;
    }
    if ( !HJTypes::Utilities::IsBoostRole( propulsionLine.Role() ) )
    {
        static constexpr PercentageBipolar ZeroSpeed = Convert::ConstantTo<PercentageBipolar>( 0 );
        message.ControlInputAtZeroSpeedPosition = ( ( !IsInRange( controlSet.Surge ) || ( controlSet.Surge == ZeroSpeed ) ) &&
                                                    ( !IsInRange( controlSet.Sway ) || ( controlSet.Sway == ZeroSpeed ) ) &&
                                                    ( !IsInRange( controlSet.Yaw ) || ( controlSet.Yaw == ZeroSpeed ) ) );
        // PENDING:(WLF:) What about signals OOR??? Does that get carried thru our
        // calculations??? Or do I need to check for it???
        // PENDING: What about expiry?
        // PENDING: If one of the values goes OOR, do we give up completely or do we calculate what we can?
        // For now: If any value is OOR, give up!

        // Update inputs from Three-Axis Control Set Demands.
        if ( ControlModeManager::ControlAction() == ControlAction::Manoeuvring )
        {
            _surgeInput = controlSet.Surge;
            // We should always have no sway input on single/centre
            _swayInput = isSingleJetSystem ? PercentageBipolar( 0 )
                                           : controlSet.Sway;
            _yawInput = controlSet.Yaw;
        }
        else
        {
            // Use the last tracked inputs.
        }
        // If single jet - update without sway / If not single jet - just update
        return isSingleJetSystem ? UpdateGatedSwayDemandMessage( message, target, controlSet, netReverseMoment )
                                 : UpdateThreeAxisDemandMessage( message, target, controlSet, netReverseMoment );
    }
    // else - is Boost Jet - leave for the Caller to determine - 3-Axis control don't do no Boost Jet handling...
    // Basically this should only come through once or twice for a Boost Jet until it automagically disengages and becomes "non-utilized".
    // So we leave the message values unchanged (the message are `static` after all).

    // ALWAYS succeed at this point...
    return true;
}

bool ThreeAxisControlSetProcessor::UpdateThreeAxisDemandMessage( RemotePropulsionDemand& message, InputTarget target,
                                                                 const ControlSetProcessorData::ThreeAxisControlSet& controlSet,
                                                                 SignalBipolar netReverseMoment )
{
    bool allUpdated = false;

    if ( !IsInRange( VesselControlMeasurements::MaximumAheadThrottle() ) ||
         !IsInRange( VesselControlMeasurements::MaximumSwayThrottle() ) ||
         !IsInRange( VesselControlMeasurements::MaximumAsternThrottle() ) ||
         !IsInRange( VesselControlMeasurements::MaximumYawThrottle() ) ||
         !IsInRange( DEPRECATEDVesselControlParameters::FullAheadDemand() ) ||
         !IsInRange( VesselControlMeasurements::ThreeAxisMaximumThrottle() ) ||
         !IsInRange( DEPRECATEDVesselControlParameters::ThreeAxisIdleThrottleMaximum() ) ||
         !IsInRange( DEPRECATEDVesselControlParameters::ThreeAxisFullThrottleMinimum() ) ||
         !IsInRange( VesselControlMeasurements::SwayHeadingCompensation() ) ||
         !IsInRange( VesselControlMeasurements::SwaySurgeCompensation() ) ||
         !IsInRange( _swayInput ) ||
         !IsInRange( _surgeInput ) ||
         !IsInRange( _yawInput ) )
    {
        // PENDING:(WLF:)#7911: TEMPORARY! This should get the same treatment as `TargetedControlSetProcessor::UpdateDemandMessage()`.
        // I.e. - Leave the message as-is and let the caller handle it...
        // But for now, the Propulsion Controller response to `Unknown`s is to enter Throttle Shutdown and the Jet Surfaces fail set (stay where they
        // are) - as well as raise a squillion Alarms (give or take)...
        // But we currently only want to do that for XCIU-based Three-Axis Controllers (to reduce the Alarm Cluster)...
        if ( !controlSet.IsExternal )
        {
            // One of the values is invalid, set all to invalid and give up
            message.Reverse = PercentageBipolar::Unknown;
            message.Throttle = PercentageUnipolar::Unknown;
            message.Steering = PercentageBipolar::Unknown;
            // Return true as we still want to send the Demand with Error values
            allUpdated = true;
        }
        // else - Leave the message as-is. The caller is responsible for managing sensible defaults...
    }
    else
    {
        // Centre jet always set to zero speed, dead ahead, idle until systems work out the math!
        if ( target == InputTarget::Centre )
        {
            message.Reverse = Convert::IntegerTo<PercentageBipolar>( 0 );
            message.Steering = Convert::IntegerTo<PercentageBipolar>( 0 );
            // This is a change in behaviour to always apply the idle adjustment to all jets to avoiding engine beating
            // when some jets are idling at different speeds. As the centre jet is never utilized (for three axis control)
            // the gain will not be applied and it will remain at the idle throttle resulting in zero speed, dead ahead.
            CheckedFixed32 idle = MinimumThrottleExcludingGainAndIdleLift();
            message.Throttle = Convert::IntegerTo<PercentageUnipolar>( Convert::CheckedFixed32To<PercentageShort>( idle ) );
            message.MinimumThrottle = Convert::TypeTo<PercentageLowShorter>( Convert::CheckedFixed32To<PercentageShort>( idle ) );
        }
        else
        {
            ProcessDemandMessageUpdate( message, target, netReverseMoment, true );
        }
        // Message updated successfully
        allUpdated = true;
    }
    return allUpdated;
}

bool ThreeAxisControlSetProcessor::UpdateGatedSwayDemandMessage( RemotePropulsionDemand& message, InputTarget target,
                                                                 const ControlSetProcessorData::ThreeAxisControlSet& controlSet,
                                                                 SignalBipolar netReverseMoment )
{
    if ( !IsInRange( VesselControlMeasurements::MaximumAheadThrottle() ) ||
         !IsInRange( VesselControlMeasurements::MaximumAsternThrottle() ) ||
         !IsInRange( VesselControlMeasurements::MaximumYawThrottle() ) ||
         !IsInRange( DEPRECATEDVesselControlParameters::FullAheadDemand() ) ||
         !IsInRange( VesselControlMeasurements::ThreeAxisMaximumThrottle() ) ||
         !IsInRange( DEPRECATEDVesselControlParameters::ThreeAxisIdleThrottleMaximum() ) ||
         !IsInRange( DEPRECATEDVesselControlParameters::ThreeAxisFullThrottleMinimum() ) ||
         !IsInRange( _surgeInput ) ||
         !IsInRange( _yawInput ) )
    {
        // PENDING:(WLF:)#7911: This should get the same treatment as `TargetedControlSetProcessor::UpdateDemandMessage()`.
        // I.e. - Leave the message as-is and let the caller handle it...
        // For now, we only want to do that for XCIU-based Three-Axis Controllers - which never do "Gated Sway"...
        // The Propulsion Controller response to `Unknown`s is to enter Throttle Shutdown and the Jet Surfaces fail set (stay where they
        // are) - as well as raise a squillion Alarms (give or take)...

        // One of the values is invalid, set all to invalid and give up
        message.Reverse = PercentageBipolar::Unknown;
        message.Throttle = PercentageUnipolar::Unknown;
        message.Steering = PercentageBipolar::Unknown;
    }
    else
    {
        if ( target != InputTarget::Centre )
        {
            // Every jet but Centre jet always set to zero speed - this method should always be run on single/centre jets only
            message.Reverse = Convert::IntegerTo<PercentageBipolar>( 0 );
            message.Steering = Convert::IntegerTo<PercentageBipolar>( 0 );
            message.Throttle = Convert::IntegerTo<PercentageUnipolar>( 0 );
            message.MinimumThrottle = Convert::IntegerTo<PercentageLowShorter>( 0 );
        }
        else
        {
            ProcessDemandMessageUpdate( message, target, netReverseMoment, false );
        }
    }
    // PENDING:(WLF:)#7911: TEMPORARY!
    // ALWAYS return true as we have ALWAYS updated the values to what this Control Set Processor wants to send...
    return true;
}


CheckedFixed32 ThreeAxisControlSetProcessor::MinimumThrottle( bool isUtilized, PercentageShort additionalIdleLift )
{
    if ( !IsInRange( ControlSetProcessorData::DetermineIdleThrottle() ) ||
         !IsInRange( DEPRECATEDVesselControlParameters::ThreeAxisIdleThrottleMaximum() ) ||
         !IsInRange( VesselControlMeasurements::ThreeAxisMaximumThrottle() ) ||
         ( ControlSetProcessorData::DetermineIdleThrottle() > VesselControlMeasurements::ThreeAxisMaximumThrottle() ) )
    {
        // Bad Variables - default to absolute Idle
        return CheckedFixed32( 0 );
    }

    uint32_t adjustedIdle = ControlSetProcessorData::DetermineIdleThrottle();
    additionalIdleLift = IsInRange( additionalIdleLift ) ? additionalIdleLift : PercentageShort( PercentageShort::NominalMinimum );
    uint32_t idle = adjustedIdle + additionalIdleLift;
    uint32_t idleMax = DEPRECATEDVesselControlParameters::ThreeAxisIdleThrottleMaximum();
    uint32_t fullMax = VesselControlMeasurements::ThreeAxisMaximumThrottle();
    // PENDING:(WLF:) Max Throttle Adjustment will need to come in here at some point...

    uint32_t span = fullMax - idle;

    // NOTE: Gain from Adjustments is ALWAYS in-range - it defaults to '0' when invalid
    //       Gain from Override may be 'Not-Fitted' or 'OK' or 'OutOfLimit' or something otherwise valid...
    PercentageShort gain = ControlSetProcessorData::DetermineGain();

    bool applyGain = !VesselPowerDirector::ConserveEnergyInThreeAxisControl();

    // For Gain 'Not-Fitted' or 'OK' or 'OutOfLimit' - set to allow the maximum throttle range (by setting the minimum to minimum)
    gain = IsInRange( gain ) && applyGain ? gain
                                          : PercentageShort( PercentageShort::Minimum );

    // Gain only affects utilized and available propulsion lines
    uint32_t gainAppliedIdle = isUtilized ? ( idleMax * gain ) / PercentageShort::Span : PercentageShort::NominalMinimum;

    // For the definition of this equation, see Systems Team SYSML "3Axis Controls.vsd/MISC Gain Maths"
    // Arithmetic is done this way to avoid rounding issues
    return CheckedFixed32( ( idle * PercentageShort::Span ) +
                           ( span * gainAppliedIdle ),
                           ( PercentageShort::Span * PercentageShort::Span ) );
}


CheckedFixed32 ThreeAxisControlSetProcessor::MinimumThrottleExcludingGainAndIdleLift()
{
    return MinimumThrottle( false, PercentageShort::NotFitted );
}

CheckedFixed32 ThreeAxisControlSetProcessor::MaximumThrottle()
{
    if ( !IsInRange( ControlSetProcessorData::DetermineIdleThrottle() ) ||
         !IsInRange( DEPRECATEDVesselControlParameters::ThreeAxisFullThrottleMinimum() ) ||
         !IsInRange( VesselControlMeasurements::ThreeAxisMaximumThrottle() ) ||
         ( ControlSetProcessorData::DetermineIdleThrottle() > VesselControlMeasurements::ThreeAxisMaximumThrottle() ) )
    {
        // Bad Variables - Flag an Error!
        CheckedFixed32 result( 0 );
        result.SetFlags( BaseFixed::StatusFlags::Error );
        return result;
    }

    uint32_t adjustedIdle = ControlSetProcessorData::DetermineIdleThrottle();
    uint32_t fullMin = DEPRECATEDVesselControlParameters::ThreeAxisFullThrottleMinimum();
    uint32_t fullMax = VesselControlMeasurements::ThreeAxisMaximumThrottle();
    // PENDING:(WLF:) Max Throttle Adjustment will need to come in here at some point...

    uint32_t span = fullMax - adjustedIdle;

    // NOTE: Gain from Adjustments is ALWAYS in-range - it defaults to '0' when invalid
    //       Gain from Override may be 'Not-Fitted' or 'OK' or 'OutOfLimit' or something otherwise valid...
    PercentageShort gain = ControlSetProcessorData::DetermineGain();
    // For Gain 'Not-Fitted' or 'OK' or 'OutOfLimit' - set to allow the maximum throttle range
    gain = IsInRange( gain ) ? gain
                             : PercentageShort( PercentageShort::Maximum );

    // For the definition of this equation, see Systems Team SYSML "3Axis Controls.vsd/MISC Gain Maths"
    // Arithmetic is done this way to avoid rounding issues
    return CheckedFixed32( ( adjustedIdle * PercentageShort::Span * PercentageShort::Span ) +
                           ( span * ( ( gain * PercentageShort::Span ) + ( fullMin * ( Convert::ConstantTo<PercentageShort>( 100 ) - gain ) ) ) ),
                           ( PercentageShort::Span * PercentageShort::Span * PercentageShort::Span ) );
}


/// Computes the intersection between a line from the point (x, y) to the
/// origin and a line that runs from (bx, 0) to (0, by). Used to find the
/// corresponding Reverse/Throttle boundary point.
///
void ThreeAxisControlSetProcessor::FindIntersection( const CheckedFixed32& x,
                                                     const CheckedFixed32& y,
                                                     const CheckedFixed32& bx,
                                                     const CheckedFixed32& by,
                                                     CheckedFixed32& ix,
                                                     CheckedFixed32& iy )
{
    if ( x == 0 )
    {
        ix = 0;
        iy = by;
    }
    else if ( y == 0 )
    {
        ix = bx;
        iy = 0;
    }
    else
    {
        // Equation of co-ordinate line <==> Equation of boundary line
        // On axes n, f(n), where n = ix at intersection
        // f(n) = y/x * n <==> f(n) = -by/bx * n + by
        // => y/x * ix == -by/bx * ix + by
        // => (y/x + by/bx) * ix == by
        // => ix == by / (y/x + by/bx)
        // and iy = ix * y / x
        ix = by / ( ( y / x ) + ( by / bx ) );
        // Now plug bx back into co-ordinate line equation to get by
        iy = ( ix * y ) / x;
    }
}

void ThreeAxisControlSetProcessor::ConvertToPolarCoordinates( const CheckedFixed32& x,
                                                              const CheckedFixed32& y,
                                                              CheckedFixed32& angle,
                                                              CheckedFixed32& magnitude )
{
    /// PENDING: This is a pretty bad approximation. Do we want a better one?
    /// atan(float) can be pretty quick on an STM32F4 with an FPU.

    /// Angle = (0.0 - 1.0) where:
    ///     y = 0 (x axis) = 0 deg = 0.0
    ///     x = 0 (y axis) = 90 deg = 1.0
    /// Approximation to ((atan(x / y)) / 90deg) is:
    ///     y >= x ? x / 2 / y : 1.0 - y / 2 / x
    /// Magnitude is approximated by x + y (clipped to 1.0).
    if ( y == 0 )
    {
        angle = 1;
        magnitude = x;
    }
    else if ( x == 0 )
    {
        angle = 0;
        magnitude = y;
    }
    else
    {
        if ( y >= x )
        {
            // X/Y is 1 at 45 degrees, or 0.5
            angle = x / 2 / y;
        }
        else
        {
            // Y/X is 1 at 45 degrees, or 0.5
            angle = 1 - y / 2 / x;
        }

        magnitude = x + y;

        magnitude = magnitude > 1 ? 1 : magnitude;
    }
}

void ThreeAxisControlSetProcessor::ProcessDemandMessageUpdate( RemotePropulsionDemand& message, InputTarget target,
                                                               SignalBipolar netReverseMoment, bool swayIsRelevant )
{
    bool isAhead = _surgeInput >= 0;
    // Assume "toPort" if sway isn't relevant, because swayInput should be zero
    bool isToPort = swayIsRelevant ? ( _swayInput <= 0 ) : true;
    bool isClockwise = _yawInput >= 0;

    // Absolute Values
    CheckedFixed32 absSway = Convert::ToCheckedFixed32( _swayInput );
    absSway = Abs( absSway );
    CheckedFixed32 absSurge = Convert::ToCheckedFixed32( _surgeInput );
    absSurge = Abs( absSurge );
    CheckedFixed32 absYaw = Convert::ToCheckedFixed32( _yawInput );
    absYaw = Abs( absYaw );

    CheckedFixed32 inputAngle;
    CheckedFixed32 throttleMagnitude;
    CheckedFixed32 reverseMagnitude;

    TransformStick( isAhead, absSway, absSurge, inputAngle, throttleMagnitude, reverseMagnitude );

    // Compute Z Axis
    CheckedFixed32 zSteering;
    CheckedFixed32 zThrottle;

    ComputeZAxis( isClockwise, throttleMagnitude, absYaw, zSteering, zThrottle );

    // Compute Reverse
    PercentageBipolar reverse = ComputeReverse( isAhead, isToPort, inputAngle, reverseMagnitude, target );

    // Compute Throttle

    const auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( message.Location );
    bool isAvailable = ( ppropulsionLine != nullptr ) && ppropulsionLine->IsAvailable();

    CheckedFixed32 idleThrottle = MinimumThrottle( isAvailable, PercentageShort::NotFitted );
    CheckedFixed32 fullThrottle = MaximumThrottle();

    PercentageUnipolar throttle = ComputeThrottle( isAhead, inputAngle, throttleMagnitude, zThrottle, idleThrottle, fullThrottle, swayIsRelevant );

    // Convert idle throttle to message's Minimum Throttle.

    // Can't go straight to a PercentageLowShorter as that would effectively SCALE this
    // to PercentageLowShorter::Maximum - which is not 100%!
    // So we go from CheckedFixed32 => PercentageShort => PercentageLowShorter.
    // Convert::TypeTo<>() is clever enough to handle clipping to PercentageLowShorter::Maximum
    // all by itself!
    PercentageLowShorter minimumThrottle = Convert::TypeTo<PercentageLowShorter>( Convert::CheckedFixed32To<PercentageShort>( idleThrottle ) );
    Debug::WriteLineIf( _Trace, "%s: (Min=%u)", __FUNCTION__, minimumThrottle.BaseValue() );

    // Compute Steering
    PercentageBipolar steering = ComputeSteering( zSteering, netReverseMoment, swayIsRelevant );

    // Pack the new values into the RemotePropulsionDemand message
    message.Steering = steering;
    message.Reverse = reverse;
    message.Throttle = throttle;
    message.MinimumThrottle = minimumThrottle;
}

void ThreeAxisControlSetProcessor::TransformStick( bool isAhead,
                                                   const CheckedFixed32& absSway,
                                                   const CheckedFixed32& absSurge,
                                                   CheckedFixed32& inputAngle,
                                                   CheckedFixed32& throttleMagnitude,
                                                   CheckedFixed32& reverseMagnitude )
{
    {
        CheckedFixed32 inputMagnitude;

        // Translate absolute value co-ordinates to vector
        ConvertToPolarCoordinates( absSway, absSurge, inputAngle, inputMagnitude );

        // Compute the location of the reverse/throttle boundary
        CheckedFixed32 ix;
        CheckedFixed32 iy;
        CheckedFixed32 boundaryMagnitude;
        // swayInput = sway; bx = Aside Boundary
        // surgeInput = surge; by = Ahead/Astern Boundary
        if ( isAhead )
        {
            FindIntersection( absSway, absSurge,
                CheckedFixed32( _AsideBoundary, 100 ), CheckedFixed32( _AheadBoundary, 100 ),
                ix, iy );
        }
        else
        {
            FindIntersection( absSway, absSurge,
                CheckedFixed32( _AsideBoundary, 100 ), CheckedFixed32( _AsternBoundary, 100 ),
                ix, iy );
        }

        // Boundary magnitude, the angle will be the same as the input angle
        CheckedFixed32 unusedAngle;
        ConvertToPolarCoordinates( ix, iy, unusedAngle, boundaryMagnitude );

        // Throttle magnitude is from the boundary to the limit, scaled over that
        if ( inputMagnitude <= boundaryMagnitude )
        {
            // Inside the boundary triangle - i.e. no throttle
            throttleMagnitude = 0;
        }
        else if ( boundaryMagnitude < 1 )
        {
            // Boundary does not touch the outside of the greater triangle
            throttleMagnitude = ( ( inputMagnitude - boundaryMagnitude ) / ( 1 - boundaryMagnitude ) );
        }
        else
        {
            // Take as inside the triangle - i.e. no throttle
            throttleMagnitude = 0;
        }

        // Reverse magnitude is from zero to the boundary, scaled over that
        if ( inputMagnitude < boundaryMagnitude )
        {
            reverseMagnitude = ( inputMagnitude / boundaryMagnitude );
        }
        else
        {
            reverseMagnitude = 1;
        }
    }
}

void ThreeAxisControlSetProcessor::ComputeZAxis( bool isClockwise,
                                                 const CheckedFixed32& throttleMagnitude,
                                                 const CheckedFixed32& absYaw,
                                                 CheckedFixed32& zSteering,
                                                 CheckedFixed32& zThrottle )
{
    // Steering throttle.
    // Throttle is available on steering in the reverse control zone.
    // Diminishes with increasing stick deflection so that when the stick is fully over the stick and Z axis throttle matches.
    CheckedFixed32 tmp;
    const CheckedFixed32 CentredBoundary( _ZHelmCentredBoundary, 100 );
    const CheckedFixed32 OverBoundary( _ZHelmOverBoundary, 100 );
    const CheckedFixed32 MaxThrottle( VesselControlMeasurements::MaximumYawThrottle(), 100 );

    // Boundary moves with increasing throttle magnitude
    CheckedFixed32 boundary = CentredBoundary + ( throttleMagnitude * ( OverBoundary - CentredBoundary ) );

    // Helm demand is from the centre to the boundary
    if ( absYaw >= boundary )
    {
        tmp = 1;
    }
    else
    {
        tmp = ( absYaw / boundary );
    }

    // Work out which direction (we have already translated to Absolute Value!)
    if ( isClockwise )
    {
        // Yaw is to Starboard
        zSteering = tmp;
    }
    else
    {
        // Yaw is To Port
        zSteering = ( 0 - tmp );
    }

    // Throttle demand changes from the maximum when centred to the stick maximum when fully over
    if ( absYaw <= boundary )
    {
        tmp = 0;
    }
    else
    {
        // Throttle per degree is constant to make the stick throttle diminish as the stick throttle comes in.
        // More stick throttle -> higher boundary -> less throttle
        tmp = ( absYaw - boundary ) / ( 1 - CentredBoundary );
    }

    zThrottle = ( tmp * MaxThrottle );
}

PercentageBipolar ThreeAxisControlSetProcessor::ComputeReverse( bool isAhead,
                                                                bool isToPort,
                                                                const CheckedFixed32& inputAngle,
                                                                const CheckedFixed32& reverseMagnitude,
                                                                InputTarget target )
{
    CheckedFixed32 fwd, rev, forwardRange, reverseRange;
    const CheckedFixed32 MinimumBucketDemand( _FullReverseDemand, 100 );
    const CheckedFixed32 MaximumBucketDemand( DEPRECATEDVesselControlParameters::FullAheadDemand(), 100 );
    const CheckedFixed32 SwaySurgeCompensationDemand( VesselControlMeasurements::SwaySurgeCompensation(), 100 );

    // Now have a demanded angle and magnitude. Turn this into a port/stbd bucket demand...
    if ( isAhead )
    {
        // Ahead - bucket(s) from one side goes from fully down to FullAheadDemand and
        //         bucket(s) from the other side goes from SwaySurgeCompensation(x%) up to FullAheadDemand
        // Unlike a previous version, this version crosses over the
        // ahead/astern boundary and has to be done using biased
        // signed arithmetic.
        //  B1 := RvMag * (-1.0 + (1.0 - -1.0) * (1-Angle));
        //  B2 := RvMag * ( 0.x + (1.0 -  0.x) * (1-Angle));

        // Capped at zero.
        reverseRange = ( MaximumBucketDemand >= MinimumBucketDemand )
                        ? ( MaximumBucketDemand - MinimumBucketDemand )
                        : 0;
        forwardRange = ( MaximumBucketDemand >= SwaySurgeCompensationDemand )
                        ? ( MaximumBucketDemand - SwaySurgeCompensationDemand )
                        : 0;

        rev = ( MinimumBucketDemand + reverseRange * ( 1 - inputAngle ) );
        fwd = ( SwaySurgeCompensationDemand + forwardRange * ( 1 - inputAngle ) );
    }
    else
    {
        // Astern - bucket(s) from one side goes to fully down
        //          bucket(s) from the other side goes from SwaySurgeCompensation(x%) up to down
        //  B1 := RvMag * -1.0;
        //  B2 := RvMag * (0.x + (-1.0 - 0.x) * (1-Angle));

        // Capped at zero.
        forwardRange = ( SwaySurgeCompensationDemand > MinimumBucketDemand )
                        ? ( SwaySurgeCompensationDemand - MinimumBucketDemand )
                        : 0;

        rev = MinimumBucketDemand;
        // Reversed to negate sign
        fwd = SwaySurgeCompensationDemand - forwardRange * ( 1 - inputAngle );
    }

    // Mix in reverse magnitude
    rev = ( rev * reverseMagnitude );
    fwd = ( fwd * reverseMagnitude );

    PercentageBipolar reverse = Convert::ConstantTo<PercentageBipolar>( 0 );
    if ( target == InputTarget::Port )
    {
        if ( isToPort )
        {
            reverse = Convert::CheckedFixed32To<PercentageBipolar>( rev );
        }
        else
        {
            reverse = Convert::CheckedFixed32To<PercentageBipolar>( fwd );
        }
    }
    else if ( target == InputTarget::Starboard )
    {
        if ( isToPort )
        {
            reverse = Convert::CheckedFixed32To<PercentageBipolar>( fwd );
        }
        else
        {
            reverse = Convert::CheckedFixed32To<PercentageBipolar>( rev );
        }
    }
    else if ( target == InputTarget::Centre )
    {
        // If centre has been targeted on a non-single jet configuration, we should be zero-speeding before we get here
        // Centre is always "toPort"
         reverse = Convert::CheckedFixed32To<PercentageBipolar>( fwd );
    }
    else
    {
        // PENDING: What to do for unsupported Targets?
        // For now: Leave at zero-speed...
    }

    // Ensure Reverse is within Nominal Limits
    reverse = ClampToNominalLimits( reverse );
    // PENDING:(WLF:) Is this the correct point to apply the Zero-Speed Adjustment?
    reverse = Utilities::AdjustBipolarDemand( reverse, VesselControlAdjustments::ZeroSpeedAdjustment() );

    Debug::WriteLineIf( _Trace, "%s: %s Reverse = %d", __FUNCTION__, ToString( target ), reverse.BaseValue() );

    return reverse;
}

PercentageUnipolar ThreeAxisControlSetProcessor::ComputeThrottle( bool isAhead,
                                                                  const CheckedFixed32& inputAngle,
                                                                  const CheckedFixed32& throttleMagnitude,
                                                                  const CheckedFixed32& zThrottle,
                                                                  const CheckedFixed32& idleThrottle,
                                                                  const CheckedFixed32& fullThrottle,
                                                                  bool swayIsRelevant )
{
    // PENDING:(WLF:) Implement bA1 'over'??? Comes from a parameter...
    CheckedFixed32 along;
    CheckedFixed32 thMax;
    CheckedFixed32 aside;

    if ( swayIsRelevant )
    {
        aside = CheckedFixed32( VesselControlMeasurements::MaximumSwayThrottle(), 100 );
    }
    else
    {
        aside = CheckedFixed32( 1.0 );
    }

    if ( isAhead )
    {
        along = ( CheckedFixed32( VesselControlMeasurements::MaximumAheadThrottle(), 100 ) / aside );
    }
    else
    {
        along = ( CheckedFixed32( VesselControlMeasurements::MaximumAsternThrottle(), 100 ) / aside );
    }

    if ( along <= 1 )
    {
        thMax = ( along + ( inputAngle * ( 1 - along ) ) );
    }
    else
    {
        thMax = ( along - ( inputAngle * ( along - 1 ) ) );
    }

    CheckedFixed32 rawThrottle = swayIsRelevant ? ( throttleMagnitude * thMax * aside ) : ( throttleMagnitude * thMax );

    CheckedFixed32 gainAppliedThrottle = ( idleThrottle + ( ( fullThrottle - idleThrottle ) * rawThrottle ) );

    CheckedFixed32 totalThrottle = ( zThrottle + gainAppliedThrottle );

    PercentageUnipolar throttle = Convert::CheckedFixed32To<PercentageUnipolar>( totalThrottle );
    if ( throttle > PercentageUnipolar::Maximum )
    {
        throttle = PercentageUnipolar::Maximum;
    }

    Debug::WriteLineIf( _Trace, "%s: Throttle = %u ", __FUNCTION__, throttle.BaseValue() );

    return throttle;
}

PercentageBipolar ThreeAxisControlSetProcessor::ComputeSteering( const CheckedFixed32& zSteering,
                                                                 SignalBipolar netReverseMoment,
                                                                 bool swayIsRelevant )
{
    CheckedFixed32 steering = zSteering;
    const CheckedFixed32 MaxSpan( _JetFeedbackMaxSpan, 1000 );

    if ( swayIsRelevant && IsInRange( netReverseMoment ) )
    {
        CheckedFixed32 maxComp( VesselControlMeasurements::SwayHeadingCompensation(), _MaxHelmCompensation );
        netReverseMoment = ClampToNominalLimits( netReverseMoment );
        CheckedFixed32 moment = Convert::ToCheckedFixed32( netReverseMoment );

        if ( ( moment >= MaxSpan ) || ( -moment >= MaxSpan ) )
        {
            if ( netReverseMoment >= 0 )
            {
                steering = ( steering + maxComp );
            }
            else
            {
                steering = ( steering - maxComp );
            }
        }
        else
        {
            steering = ( steering + ( moment * maxComp / MaxSpan ) );
        }
    }
    else
    {
        // PENDING: On Feedback invalid, disable Sway Heading Compensation (leave steering untouched)???
    }

    // Keep helm + compensation within range
    // Normalise first so that the conversion to DemandBipolar doesn't overflow.
    if ( steering > 1 )
    {
        steering = 1;
    }
    else if ( steering < -1 )
    {
        steering = -1;
    }
    else
    {
        // Steering is OK
    }

    PercentageBipolar computedSteering = Convert::CheckedFixed32To<PercentageBipolar>( steering );
    computedSteering = ClampToNominalLimits( computedSteering );
    // PENDING:(WLF:) Is this the correct point to apply the Dead-Ahead Adjustment?
    computedSteering = Utilities::AdjustBipolarDemand( computedSteering, VesselControlAdjustments::DeadAheadAdjustment() );

    Debug::WriteLineIf( _Trace, "%s: Steering = %d", __FUNCTION__, computedSteering.BaseValue() );

    return computedSteering;
}


void ThreeAxisControlSetProcessor::HandleThreeAxisButtonInputsUpdated( SystemModels::AVX3::ThreeAxisControlSet& controlSet,
                                                                       const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    // Only handle buttons from the in-control Three Axis Control Set.
    // If the Control Set in-control is not a ThreeAxisControlSet, these pointers will be nullptr.
    auto* pthreeAxisInControlSet = Cast<SystemModels::AVX3::ThreeAxisControlSet>( Transfer::ControlSetInControl() );
    if ( pthreeAxisInControlSet != &controlSet )
    {
        // The control set that the buttons got updated on is not the in control one. Ignore.
    }
    else
    {
        static SystemModels::AVX3::ThreeAxisControlSet* ppriorThreeAxisControlSet = nullptr;
        if ( ppriorThreeAxisControlSet != pthreeAxisInControlSet )
        {
            // Lock the button receiver when the Control Set in-control changes.
            // Holding GainIncrement on the Control Set in-control, then transferring to another control set should not increment the gain.
            // Holding GainIncrement on the not Control Set in-control, then doing the same, then releasing should not increment the gain.
            // Holding GainIncrement on power up, then releasing, should not increment the gain.
            ppriorThreeAxisControlSet = pthreeAxisInControlSet;
            _gainIncrementButton.Lock();
            _gainDecrementButton.Lock();
        }

        if ( _gainDecrementButton.Update( controlSet.GainDecrementInput().Value( ButtonState::IsUnknown ) ) == ButtonEvent::ShortPress )
        {
            VesselControlAdjustments::IncDecThreeAxisGain( IncDec::Decrement );
        }

        if ( _gainIncrementButton.Update( controlSet.GainIncrementInput().Value( ButtonState::IsUnknown ) ) == ButtonEvent::ShortPress )
        {
            VesselControlAdjustments::IncDecThreeAxisGain( IncDec::Increment );
        }
    }
}
