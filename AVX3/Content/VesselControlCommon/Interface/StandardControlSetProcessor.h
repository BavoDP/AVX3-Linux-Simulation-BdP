/// A StandardControlSet Processor converts a set of Inputs from a StandardControlSet into a set of Demands for a Propulsion-Line,
/// applying the required dead-bands, filtering, helm curves etc.
///

#pragma once

// Includes
#include "ControlSetProcessorData.h"
#include "VesselControlParameters.h"
#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"
#include "HamRTime/Utilities/LinearInterpolater2D.h"
#include "HJDataUtilities/Lookup.h"


// Defines

// Types

namespace AVX3
{

class StandardControlSetProcessor
{
public:
    /// Update a RemotePropulsionDemand message for a given Propulsion-Line from a set of Inputs created from a Standard Control Set,
    /// and the Gearbox Outputs created from the vessel's set of Propulsion-Lines.
    /// Will return false and not update the message if bad arguments are given.
    /// Does not handle Ramping or Gearboxes at all (only populates RequestingRemote, Steering, Reverse and Throttle).
    ///
    /// @return     whether the message was updated successfully.
    ///
    static bool UpdateDemandMessage( HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                     const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                     const ControlSetProcessorData::StandardControlSet& controlSet,
                                     const ControlSetProcessorData::PropulsionLineSummary& propulsionLineSummary );

    /// Check whether the supplied parameters are valid
    ///
    /// @return true if valid, otherwise false
    ///
    static bool ParametersAreValid( const HamJet::Types::HJTypes::InputDemandPair* pthrottleLeverCurveData,
                                    const uint32_t leverCurveDataCount,
                                    const HamJet::Types::HJTypes::PercentageShort maximumIdleThrottleAdjustment );

    /// Handle new parameters loaded
    ///
    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

private:
    /// Allocate Steering Demand to the Demand Message (the same for all Targets)
    ///
    static void AllocateSteeringDemandToAnyPropulsionLine( HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                                           HamJet::Types::HJTypes::PercentageBipolar steeringDemand );

    /// Allocate Dual Inputs to the Demand message (the same for all Targets)
    ///
    static void AllocateDemandsToTargetedPropulsionLine( HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                                         HamJet::Types::HJTypes::PercentageBipolar reverseDemand,
                                                         HamJet::Types::HJTypes::PercentageUnipolar throttleDemand );

    /// Calculate and Allocate Dual Inputs to the Demand message for the Centre Target
    ///
    static void AllocateCalculatedDemandsToCentrePropulsionLine( HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                                                 HamJet::Types::HJTypes::PercentageBipolar portReverseDemand,
                                                                 HamJet::Types::HJTypes::PercentageUnipolar portThrottleDemand,
                                                                 HamJet::Types::HJTypes::GearboxState portGearboxState,
                                                                 HamJet::Types::HJTypes::PercentageBipolar stbdReverseDemand,
                                                                 HamJet::Types::HJTypes::PercentageUnipolar stbdThrottleDemand,
                                                                 HamJet::Types::HJTypes::GearboxState stbdGearboxState );

    /// Get the current Minimum Throttle according to the Idle Adjustment.
    static HamJet::Types::HJTypes::PercentageUnipolar MinimumThrottle();
    static HamJet::Types::HJTypes::PercentageUnipolar AdjustThrottleDemand( HamJet::Types::HJTypes::PercentageUnipolar demand );

    // Gives an approximation of thrust, reverse and throttle relationships.
    static float CalculateThrust( float reverseDemand, float throttleDemand );
    static float CalculateThrottle( float thrust, float reverse );

    static float IdleThrustBucketUp();
    static float IdleThrustBucketDown();

    // Approximate Idle RPM In Percentage
    // MECS assumes idle RPM is at 25% of 0 to full RPM.
    // PENDING: We have an IdleRPM Parameter in AVX3 - should we be using it here?
    static constexpr float _IdleRPMInPercentage = 25.0f;

    // Zero speed demand percentage.
    // Dead-band has been applied already so we can just check for ZERO here.
    static constexpr auto _ZeroSpeed = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageBipolar>( 0 );

    using ThrottleLeverCurve = HamJet::Data::Utilities::OneWayLookup<
        HamJet::Types::HJTypes::PercentageUnipolar,
        HamJet::Types::HJTypes::PercentageUnipolar,
        DEPRECATEDVesselControlParameters::MaximumThrottleLeverCurveCount>;
    static inline ThrottleLeverCurve _throttleLeverCurve{};

};

}
// namespace AVX3
