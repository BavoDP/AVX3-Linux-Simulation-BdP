/// A TargetedControlSet Processor converts a set of Inputs from a TargetedControlSet into a set of Demands for a Propulsion-Line.
/// All dead-bands, filtering, helm curves etc. are expected to have already been applied and this is largely just a pass-through.
///

// Includes
#include "TargetedControlSetProcessor.h"
#include "VesselControlAdjustments.h"

#include "Utilities.h"
#include "HJTypes/Utilities.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

using namespace AVX3;

using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;


// Class Implementation

bool TargetedControlSetProcessor::UpdateDemandMessage( RemotePropulsionDemand& message, const PropulsionLine& propulsionLine,
                                                       const ControlSetProcessorData::TargetedControlSet& controlSetData )
{
    // It's the callers responsibility to check this is valid, however we'll give up and return false if it hasn't
    if ( !IsValid( message.Location ) )
    {
        // Give up!
        return false;
    }

    bool allUpdatedSuccessfully = true;
    // Convert::TypeTo<>() is clever enough to handle clipping to PercentageLowShorter::Maximum all by itself!
    message.MinimumThrottle = Convert::TypeTo<PercentageLowShorter>( MinimumThrottle() );
    // Steering...
    if ( propulsionLine.Role() == JetRole::Boost )
    {
        // No Steering Nozzle - ALWAYS Not Fitted
        message.Steering = PercentageBipolar::NotFitted;
    }
    else
    {
        // NOTE that for a *non-utilized Boost* Jet this is set to dead-ahead by the RemoteDemandController itself - we don't
        // even come through here...
        PercentageBipolar demand = controlSetData.SteeringDemand( message.Location );
        if ( IsInRange( demand ) )
        {
            message.Steering = Utilities::AdjustBipolarDemand( demand, VesselControlAdjustments::DeadAheadAdjustment() );
        }
        else
        {
            allUpdatedSuccessfully = false;
            // Leave the message as-is. The caller is responsible for managing sensible defaults...
        }
    }
    // Reverse...
    if ( HJTypes::Utilities::IsBoostRole( propulsionLine.Role() ) )
    {
        // No Reverse Duct - ALWAYS Not Fitted
        message.Reverse = PercentageBipolar::NotFitted;
    }
    else
    {
        PercentageBipolar demand = controlSetData.ReverseDemand( message.Location );
        if ( IsInRange( demand ) )
        {
            // NOTE: It is assumed that Dead-band has been applied already (by the External Controller) so we can just check for ZERO here.
            message.ControlInputAtZeroSpeedPosition = ( demand == _ZeroSpeed );
            message.Reverse = Utilities::AdjustBipolarDemand( demand, VesselControlAdjustments::ZeroSpeedAdjustment() );
        }
        else
        {
            message.ControlInputAtZeroSpeedPosition = true;
            allUpdatedSuccessfully = false;
            // Leave the message.Reverse as-is. The caller is responsible for managing sensible defaults...
        }
    }
    // Throttle...
    {
        // NOTE that for a *non-utilized* Boost Jet this is set to idle by the RemoteDemandController itself - we don't
        // even come through here...
        PercentageUnipolar demand = controlSetData.ThrottleDemand( message.Location );
        if ( IsInRange( demand ) )
        {
            message.Throttle = AdjustThrottleDemand( demand );
        }
        else
        {
            allUpdatedSuccessfully = false;
            // Leave the message as-is. The caller is responsible for managing sensible defaults...
        }
    }
    // Did we update EVERYTHING successfully???
    return allUpdatedSuccessfully;
}


PercentageUnipolar TargetedControlSetProcessor::MinimumThrottle()
{
    return Convert::TypeTo<PercentageUnipolar>( ControlSetProcessorData::DetermineIdleThrottle() );
}

PercentageUnipolar TargetedControlSetProcessor::AdjustThrottleDemand( PercentageUnipolar demand )
{
    return Convert::ScaleToReducedRange( demand, MinimumThrottle(), Convert::ConstantTo<PercentageUnipolar>( 100 ) );
}
