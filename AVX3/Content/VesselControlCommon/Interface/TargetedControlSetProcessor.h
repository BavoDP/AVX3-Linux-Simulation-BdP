/// A TargetedControlSet Processor converts a set of Inputs from a TargetedControlSet into a set of Demands for a Propulsion-Line.
/// All dead-bands, filtering, helm curves etc. are expected to have already been applied and this is largely just a pass-through.
///

#pragma once

// Includes
#include "ControlSetProcessorData.h"
#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"


// Types

namespace AVX3
{

    class TargetedControlSetProcessor
    {
    public:
        /// Update a RemotePropulsionDemand message for a given Target from a Targeted Control Set.
        /// Will return false and not update the message if bad arguments are given. Does not handle Ramping or Gearboxes at all,
        /// it only populates RequestingRemote, Steering, Reverse and Throttle.
        ///
        /// @return     whether the message was updated successfully.
        ///
        static bool UpdateDemandMessage( HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                         const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                         const ControlSetProcessorData::TargetedControlSet& controlSetData );

    private:
        /// Get the current Minimum Throttle according to the Idle Adjustment.
        static HamJet::Types::HJTypes::PercentageUnipolar MinimumThrottle();
        static HamJet::Types::HJTypes::PercentageUnipolar AdjustThrottleDemand( HamJet::Types::HJTypes::PercentageUnipolar demand );

        // Approximate Idle RPM In Percentage
        // MECS assumes idle RPM is at 25% of 0 to full RPM.
        static constexpr float _IdleRPMInPercentage = 25.0f;

        // Zero speed demand percentage.
        // NOTE: It is assumed that Dead-band has been applied already (by the External Controller) so we can just check for ZERO here.
        static constexpr auto _ZeroSpeed = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageBipolar>( 0 );

    };

}
// namespace AVX3
