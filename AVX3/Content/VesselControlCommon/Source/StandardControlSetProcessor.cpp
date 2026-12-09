/// A StandardControlSet Processor converts a set of Inputs from a
/// StandardControlSet into a set of Demands for a Propulsion-Line, applying
/// the required dead-bands, filtering, helm curves etc.
///

// Includes
#include "StandardControlSetProcessor.h"
#include "VesselControlAdjustments.h"
#include "VesselControlParameters.h"
#include "RemoteDemandTarget.h"

#include "Utilities.h"
#include "HJTypes/Utilities.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Collections/Span.h"

using namespace AVX3;

using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;


// Class Implementation

bool StandardControlSetProcessor::UpdateDemandMessage( RemotePropulsionDemand& message, const PropulsionLine& propulsionLine,
                                                       const ControlSetProcessorData::StandardControlSet& controlSet,
                                                       const ControlSetProcessorData::PropulsionLineSummary& propulsionLineSummary )
{
    auto target = RemoteDemandTarget::GetInputTarget( propulsionLine );
    // Give up and return false if this isn't valid...
    if ( target == InputTarget::None )
    {
        // Give up!
        return false;
    }

    // Convert::TypeTo<>() is clever enough to handle clipping to PercentageLowShorter::Maximum all by itself!
    message.MinimumThrottle = Convert::TypeTo<PercentageLowShorter>( MinimumThrottle() );

    // PENDING:(WLF:)#7911: TEMPORARY! In future we should leave the message as-is. The caller will be responsible for managing sensible defaults...
    // But for now, the Propulsion Controller response to `Unknown`s is to enter Throttle Shutdown and the Jet Surfaces fail set (stay where they
    // are) - as well as raise a squillion Alarms (give or take)...
    message.Reverse = PercentageBipolar::Unknown;
    message.Throttle = PercentageUnipolar::Unknown;
    message.Steering = PercentageBipolar::Unknown;

    if ( propulsionLine.Role() == JetRole::Boost )
    {
        // No Steering Nozzle - ALWAYS Not Fitted
        message.Steering = PercentageBipolar::NotFitted;
    }
    else
    {
        AllocateSteeringDemandToAnyPropulsionLine( message, controlSet.SteeringDemand );
    }

    switch ( target )
    {
    case InputTarget::Port:
        AllocateDemandsToTargetedPropulsionLine( message, controlSet.PortReverse, controlSet.PortThrottle );
        break;
    case InputTarget::Starboard:
        AllocateDemandsToTargetedPropulsionLine( message, controlSet.StbdReverse, controlSet.StbdThrottle );
        break;
    case InputTarget::Centre:
        if ( controlSet.CentreIsTargeted() )
        {
            // This means we have a 'Centre Lever'??? Is that right???
            AllocateDemandsToTargetedPropulsionLine( message, controlSet.CentreReverse, controlSet.CentreThrottle );
        }
        else
        {
            AllocateCalculatedDemandsToCentrePropulsionLine( message,
                                                             controlSet.PortReverse, controlSet.PortThrottle, propulsionLineSummary.PortGearboxOutput,
                                                             controlSet.StbdReverse, controlSet.StbdThrottle, propulsionLineSummary.StbdGearboxOutput );
        }
        break;
    case InputTarget::All:
    case InputTarget::None:
    default:
        // Unknown or not supported input target
        _DEBUG_ASSERT_( false );
        break;
    }
    if ( HJTypes::Utilities::IsBoostRole( propulsionLine.Role() ) )
    {
        // No Reverse Duct - Forget wot we just said... ALWAYS Not Fitted
        // Yes - This is a bit bollocks... But I figure it's easier than separating Reverse and Throttle setting above...
        message.Reverse = PercentageBipolar::NotFitted;
    }
    // PENDING:(WLF:)#7911: TEMPORARY!
    // ALWAYS return true as we have ALWAYS updated the values to what this Control Set Processor wants to send...
    return true;
}

bool StandardControlSetProcessor::ParametersAreValid( const InputDemandPair* pthrottleLeverCurveData,
                                                      const uint32_t leverCurveDataCount,
                                                      const PercentageShort maximumIdleThrottleAdjustment )
{
    if ( leverCurveDataCount == 0 )
    {
        // No curve is valid!
        return true;
    }
    ThrottleLeverCurve curve{ Span<const InputDemandPair*>(&pthrottleLeverCurveData[0], &pthrottleLeverCurveData[leverCurveDataCount-1]) };
    if ( !curve.IsValid() )
    {
        // If a curve is specified it must be valid!
        return false;
    }
    if ( ( pthrottleLeverCurveData[0].Input != Zero<PercentageUnipolar> ) ||
         ( pthrottleLeverCurveData[0].Demand != Zero<PercentageUnipolar> ) )
    {
        // First point must be zero. This is enforced because otherwise it
        // makes things like idle throttle adjustment more complicated. If you want to raise
        // the idle RPM there are better ways to do that!
        return false;
    }
    if ( pthrottleLeverCurveData[1].Demand <= maximumIdleThrottleAdjustment )
    {
        // Second point must be greater than the idle throttle adjustment
        return false;
    }
    return true;
}

void StandardControlSetProcessor::HandleNewParametersLoaded()
{
    _throttleLeverCurve = ThrottleLeverCurve{ DEPRECATEDVesselControlParameters::ThrottleLeverCurve() };
}

void StandardControlSetProcessor::AllocateSteeringDemandToAnyPropulsionLine( RemotePropulsionDemand& message,
                                                                             PercentageBipolar steeringDemand )
{
    if ( IsInRange( steeringDemand ) )
    {
        // Adjust by the Dead-Ahead Adjustment
        message.Steering = Utilities::AdjustBipolarDemand( steeringDemand, VesselControlAdjustments::DeadAheadAdjustment() );
    }
}

void StandardControlSetProcessor::AllocateDemandsToTargetedPropulsionLine( RemotePropulsionDemand& message,
                                                                           PercentageBipolar reverseDemand,
                                                                           PercentageUnipolar throttleDemand )
{
    if ( IsInRange( reverseDemand ) )
    {
        message.ControlInputAtZeroSpeedPosition = ( reverseDemand == _ZeroSpeed );
        // Adjust by the Zero-Speed Adjustment
        message.Reverse = Utilities::AdjustBipolarDemand( reverseDemand, VesselControlAdjustments::ZeroSpeedAdjustment() );
    }
    else
    {
        message.ControlInputAtZeroSpeedPosition = true;
    }


    if ( IsInRange( throttleDemand ) )
    {
        message.Throttle = AdjustThrottleDemand( throttleDemand );
    }
}

void StandardControlSetProcessor::AllocateCalculatedDemandsToCentrePropulsionLine( RemotePropulsionDemand& message,
                                                                                   PercentageBipolar portReverseDemand,
                                                                                   PercentageUnipolar portThrottleDemand,
                                                                                   GearboxState portGearboxState,
                                                                                   PercentageBipolar stbdReverseDemand,
                                                                                   PercentageUnipolar stbdThrottleDemand,
                                                                                   GearboxState stbdGearboxState )
{
    // PENDING: Do we want to use CheckedFixed for calculation or fine with float?
    // Need all these to be in range in order to calculate demand for centre jet
    if ( IsInRange( DEPRECATEDVesselControlParameters::CentreDemandAllocationBias() ) &&
         IsInRange( portReverseDemand ) &&
         IsInRange( portThrottleDemand ) &&
         IsInRange( stbdReverseDemand ) &&
         IsInRange( stbdThrottleDemand ) )
    {
        float centreThrust, centreReverse, centreThrottle;

        float portReverse = Convert::ToFloat( portReverseDemand );
        float portThrottle = Convert::ToFloat( AdjustThrottleDemand( portThrottleDemand ) );
        float stbdReverse = Convert::ToFloat( stbdReverseDemand );
        float stbdThrottle = Convert::ToFloat( AdjustThrottleDemand( stbdThrottleDemand ) );

        if ( DEPRECATEDVesselControlParameters::CentreDemandAllocationIsCalculated() )
        {
            // The following algorithm is documented in "Levers.vsd -> Act Centre Jet Demands"
            // Step 1: calculate thrusts (approximations only) for port and stbd
            float portThrust = CalculateThrust( portReverse, portThrottle );
            float stbdThrust = CalculateThrust( stbdReverse, stbdThrottle );

            bool portDriveLineIsEngaged = ( ( portGearboxState == GearboxState::Drive ) || ( portGearboxState == GearboxState::NotFitted ) );
            bool stbdDriveLineIsEngaged = ( ( stbdGearboxState == GearboxState::Drive ) || ( stbdGearboxState == GearboxState::NotFitted ) );

            // Step 3: calculate centre thrust based on whether drive-line is engaged
            if ( !portDriveLineIsEngaged && !stbdDriveLineIsEngaged )
            {
                // Both Port outer and Stbd outer drive-lines are NOT engaged
                // Centre thrust is the average of port and stbd
                centreThrust = ( portThrust + stbdThrust ) / 2.0f;
            }
            else if ( portDriveLineIsEngaged && stbdDriveLineIsEngaged )
            {
                // Both Port outer and Stbd outer drive-lines are engaged
                // Centre thrust is controlled by CentreDemandAllocationBias parameter:
                // When CentreDemandAllocationBias is 100%, centre thrust is the average of port and stbd thrust
                // When CentreDemandAllocationBias is 0%, centre thrust is the same as the minimum thrust (in terms of bipolar value)
                float minimumThrust = ( portThrust > stbdThrust ? stbdThrust : portThrust );
                centreThrust = minimumThrust + ( Convert::ToFloat( DEPRECATEDVesselControlParameters::CentreDemandAllocationBias() ) / 100.0f ) *
                                                                                        HamJet::RTE::Math::Abs( ( portThrust - stbdThrust ) * 0.5f );
            }
            else
            {
                // Either Port outer or Stbd outer drive-line is NOT engaged
                // Centre thrust is the same as the one with a drive-line that is not engaged
                centreThrust = ( !portDriveLineIsEngaged ? portThrust : stbdThrust );
            }

            // Step 5: calculate the throttle and reverse demand from the required centre thrust
            if ( ( centreThrust <= IdleThrustBucketUp() ) && ( centreThrust >= IdleThrustBucketDown() ) )
            {
                // We can provide the required thrust while throttle is at idle.
                // Idle throttle. Use bucket to generate the required thrust.
                centreThrottle = Convert::ToFloat<PercentageUnipolar>( MinimumThrottle() );
                // centreThrust provides the direction, so use _IdleThrustBucketUp here.
                centreReverse = ( centreThrust / IdleThrustBucketUp() ) * 100.0f;
            }
            else
            {
                if ( centreThrust > IdleThrustBucketUp() )
                {
                    // Bucket fully up. Use throttle to generate the required thrust.
                    centreReverse = 100.0f;
                }
                // ( centreThrust < _IdleThrustBucketDown )
                else
                {
                    // Bucket fully down. Use throttle to generate the required thrust.
                    centreReverse = -100.0f;
                }
                centreThrottle = CalculateThrottle( centreThrust, centreReverse );
            }
        }
        else
        {
            // Take the average of port and stbd
            centreReverse = ( portReverse + stbdReverse ) / 2.0f;
            centreThrottle = ( portThrottle + stbdThrottle ) / 2.0f;
        }

        message.Reverse = Convert::FloatTo<PercentageBipolar>( centreReverse );
        message.ControlInputAtZeroSpeedPosition = ( message.Reverse == _ZeroSpeed );

        // Adjust by the Zero-Speed Adjustment
        message.Reverse = Utilities::AdjustBipolarDemand( message.Reverse, VesselControlAdjustments::ZeroSpeedAdjustment() );

        message.Throttle = Convert::FloatTo<PercentageUnipolar>( centreThrottle );
    }
    else
    {
        message.ControlInputAtZeroSpeedPosition = true;

        // msg.Reverse is left as it is
        // msg.Throttle is left as it is
    }
}


PercentageUnipolar StandardControlSetProcessor::MinimumThrottle()
{
    return Convert::TypeTo<PercentageUnipolar>( ControlSetProcessorData::DetermineIdleThrottle() );
}

PercentageUnipolar StandardControlSetProcessor::AdjustThrottleDemand( PercentageUnipolar demand )
{
    PercentageUnipolar adjustedDemand = PercentageUnipolar::Error;
    if ( _throttleLeverCurve.IsValid() )
    {
        // Apply throttle lever curve. We do this at the same time as applying the minimum throttle
        // adjustment, which means that we basically squash the first section of the lever curve and
        // leave the specified points unchanged (so if the curve says 40% lever = 50% demand, that
        // will always be true).
        // The first point in the curve specified by parameters is 0 demand, and the first point is
        // above the maximum idle throttle adjustment (we checked this in ParametersAreValid), so
        // we're free to set the first point to the current MinimumThrottle without anything weird
        // happening.
        _throttleLeverCurve.SetToPoint( 0, MinimumThrottle() );
        adjustedDemand = _throttleLeverCurve.Get( demand );
    }
    if ( adjustedDemand == PercentageUnipolar::Error )
    {
        adjustedDemand = Convert::ScaleToReducedRange( demand, MinimumThrottle(), Convert::ConstantTo<PercentageUnipolar>( 100 ) );
    }
    return adjustedDemand;
}


float StandardControlSetProcessor::CalculateThrust( float reverse, float throttle )
{
    // MUST be kept aligned with CalculateThrottle
    // This is not a good approximation but it is how MECS works.
    // See \\hamtech\Controls\CT7.2(Mecs)\Specs\System\Multi-jet support.doc
    // From MECS\Source\Shared\Demand.c:
    // "-----------------------------------------------------------
    //   Should use
    //          Thrust = k.Reverse.Throttle.Throttle
    //   but this involves calculating square roots so assume that
    //          Thrust = k.Reverse.Throttle
    //  ------------------------------------------------------------"
    //
    // NOTE: the comment above from the MECS code base should probably say:
    //          Thrust = k.Reverse.RPM

    return reverse * ( throttle + _IdleRPMInPercentage ) / ( 100.0f + _IdleRPMInPercentage );
}

float StandardControlSetProcessor::CalculateThrottle( float thrust, float reverse )
{
    // MUST be kept aligned with CalculateThrust
    return  ( thrust * ( 100.0f + _IdleRPMInPercentage ) / reverse ) - _IdleRPMInPercentage;
}

float StandardControlSetProcessor::IdleThrustBucketUp()
{
    return CalculateThrust( 100.0f, Convert::ToFloat( MinimumThrottle() ) );
}

float StandardControlSetProcessor::IdleThrustBucketDown()
{
    return CalculateThrust( -100.0f, Convert::ToFloat( MinimumThrottle() ) );
}
