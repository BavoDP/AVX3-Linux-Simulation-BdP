/// Propulsion-Line Source Tracker
///
/// Static class to report source dysfunctionality
///

#pragma once

//Includes
#include "AVX3SystemModel/SystemModel.h"


namespace AVX3
{

class PropulsionLineSourceTracker
{
public:
    /// Handlers:

    /// @attribute Handler(JetControlSteeringFeedbackUpdated, Function)
    ///
    static void HandleJetControlSteeringFeedbackUpdated( HamJet::Models::SystemModels::AVX3::JetSteering& owner,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(JetControlReverseFeedbackUpdated, Function)
    ///
    static void HandleJetControlReverseFeedbackUpdated( HamJet::Models::SystemModels::AVX3::JetReverse& owner,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ElectricMachineFeedbackUpdated, Function)
    ///
    static void HandleElectricMachineFeedbackUpdated( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface& owner,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(RemotePropulsionDemandUpdated, Function)
    ///
    static void HandleRemoteDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ExtendedDigitalInputUpdated, Function)
    ///
    static void HandleExtendedDigitalInputUpdated( HamJet::Models::SystemModels::AVX3::IOExpander& owner,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ExtendedAnalogInputUpdated, Function)
    ///
    static void HandleExtendedAnalogInputUpdated( HamJet::Models::SystemModels::AVX3::IOExpander& owner,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(DirectPropulsionControlDemandUpdated, Function)
    ///
    static void HandleDirectPropulsionControlDemandUpdated( HamJet::Models::SystemModels::AVX3::DirectPropulsionController& owner,
                                                            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );


    /// Source Functionality Checkers:

    /// Is the Jet Steering Feedback Dysfunctional
    ///
    static bool IsJetSteeringFeedbackDysfunctional() { return _steeringFeedbackIsDysfunctional; }

    /// Is the Jet Reverse Feedback Dysfunctional
    ///
    static bool IsJetReverseFeedbackDysfunctional() { return _reverseFeedbackIsDysfunctional; }

    /// Is the Electric Machine Feedback Dysfunctional
    ///
    static bool IsElectricMachineFeedbackDysfunctional() { return _electricMachineFeedbackIsDysfunctional; }

    /// Is the Remote Steering Demand Dysfunctional
    ///
    static bool IsRemoteSteeringDemandDysfunctional() { return _remoteSteeringDemandIsDysfunctional; }

    /// Is the Remote Reverse Demand Dysfunctional
    ///
    static bool IsRemoteReverseDemandDysfunctional() { return _remoteReverseDemandIsDysfunctional; }

    /// Is the Remote Throttle Demand Dysfunctional
    ///
    static bool IsRemoteThrottleDemandDysfunctional() { return _remoteThrottleDemandIsDysfunctional; }

    /// Is the Remote Vector Demand Dysfunctional
    ///
    static bool IsRemoteVectorDemandDysfunctional() { return _remoteVectorDemandIsDysfunctional; }

    /// Is the Remote Gearbox Demand Dysfunctional
    ///
    static bool IsRemoteGearboxDemandDysfunctional() { return _remoteGearboxDemandIsDysfunctional; }

    /// Is the Extended Input Dysfunctional
    ///
    static bool IsExtendedInputDysfunctional() { return _extendedDigitalInputIsDysfunctional || _extendedAnalogInputIsDysfunctional; }

    /// Is the specified DP Demand Dysfunctional
    ///
    static bool IsDPDemandDysfunctional( HamJet::Types::HJTypes::DirectPropulsionControlPriority dpPriority )
    {
        // We use the Priority enum to map to our index P1 = 0, P2 = 1, etc.
        const uint_fast8_t index = static_cast<uint8_t>( dpPriority );
        if ( index < _MaximumDPs )
        {
            return _dpxDemandIsDysfunctional[index];
        }
        return false;
    }

private:
    // Private constructor as static class
    PropulsionLineSourceTracker() = delete;

    // Feedback Dysfunctional trackers:
    static inline bool _steeringFeedbackIsDysfunctional = false;
    static inline bool _reverseFeedbackIsDysfunctional = false;
    static inline bool _electricMachineFeedbackIsDysfunctional = false;

    // Demand trackers:
    static inline bool _remoteSteeringDemandIsDysfunctional = false;
    static inline bool _remoteReverseDemandIsDysfunctional = false;
    static inline bool _remoteThrottleDemandIsDysfunctional = false;
    static inline bool _remoteVectorDemandIsDysfunctional = false;
    static inline bool _remoteGearboxDemandIsDysfunctional = false;

    // Extended input:
    static inline bool _extendedDigitalInputIsDysfunctional = false;
    static inline bool _extendedAnalogInputIsDysfunctional = false;

    // DP Demand:
    static constexpr uint_fast8_t _MaximumDPs = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumDPUnitsPerPropulsionLineBus;
    static inline bool _dpxDemandIsDysfunctional[_MaximumDPs] = { false, false, false };
};

}
// namespace AVX3
