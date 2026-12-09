/// Static class to control FiFi demand
///

#pragma once

// Includes
#include <optional>
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/SystemModel.h"

#include "LatchingButtonReceiver.h"

namespace AVX3
{
class FiFiDemandController
{
public:

    /// Send the FiFiDemand message slow rate or on change
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void SendFiFiDemand( bool changed=false );

    /// Check if the Peer FiFiDemandController is Synchronised with us
    /// when it comes to our local class variable
    ///
    static bool IsSynchronised();

    /// @attribute Handler(FiFiDemandUpdated, Function )
    ///
    static void HandleFiFiDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(FiFiButtonInputUpdated, Function)
    ///
    static void HandleFiFiButtonInputUpdated( HamJet::Models::SystemModels::AVX3::FireFightingControlSet& fifiControlSet,
                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(FiFiThrottleInputUpdated, Function)
    ///
    static void HandleFiFiThrottleInputUpdated( HamJet::Models::SystemModels::AVX3::FireFightingControlSet& fifiControlSet,
                                                const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ControlTransferredOrReasserted, Function)
    ///
    static void HandleControlTransferredOrReasserted();

    /// @attribute Handler(FFSStatusUpdated, Function)
    ///
    static void HandleFFSStatusUpdated( HamJet::Models::SystemModels::AVX3::FFSController& ffsController,
                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// ControlMode and ControlAction have been updated
    ///
    /// @attribute Handler(ControlModeAndActionUpdated, Function)
    ///
    static void HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle a change in a Node's Faults
    ///
    /// @attribute Handler(NodeFaultsChanged, Function)
    ///
    static void HandleNodeFaultsChanged( const HamJet::Models::SystemModels::AVX3::Node& node,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork );

    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function)
    ///
    static void HandleSystemModelUpdated();

    /// Get the value from active FiFi Throttle Controller if applicable. If not, returns nullopt.
    /// Active means station in control + FiFi is active on the target propulsion line.
    ///
    static std::optional<HamJet::Types::HJTypes::PercentageBipolar> ActiveFiFiThrottleControlInput( HamJet::Types::HJTypes::PropulsionLineLocation location );

    /// Update the FiFi Control Set Throttle Demand
    /// This is the pre-scale value 0%-100%.
    ///
    static void UpdateFiFiControlSetThrottleDemand( HamJet::Types::HJTypes::PropulsionLineLocation location, HamJet::Types::HJTypes::PercentageShorter demand );

private:
    /// True to turn on Debug messages
    static const bool _Trace = false;

    // Private constructor as static class
    FiFiDemandController() = delete;
    ~FiFiDemandController() = delete;

    /// @attribute Trigger(FiFiThrottleIdleRequested, Function)
    ///
    static void FiFiThrottleIdleRequested( HamJet::Types::HJTypes::PropulsionLineLocation location );

    /// Check if the in-control HRIU has relevant faults
    /// Returns true if the criteria condition has changed
    ///
    static bool CheckRelevantHRIUFaults( const HamJet::Models::SystemModels::AVX3::RemoteControlSet* pinControlSet );

    /// Update the denial reason and FiFiAllowed field
    /// Return true if any of the fields have changed
    ///
    static bool UpdateDenialReasonAndFiFiAllowedField();

    // Buttons identified by UserHMI::GlobalIndex()
    using ButtonID = uint8_t;

    static LatchingButtonStateReceiver<ButtonID> _onOffButton[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumFireFightingControlSetsPerControlStation];
    static LatchingButtonStateReceiver<ButtonID> _throttleIdleButton[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumFireFightingControlSetsPerControlStation];

    // Deadband value from Systems
    static constexpr HamJet::Types::HJTypes::SignalBipolar ThrottleInputDeadband = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 0.1 );
    static inline HamJet::Types::HJTypes::SignalBipolar _throttleInput[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumFireFightingControlSets];

    // This is used to track the active FiFi Control Set.
    static HamJet::Models::SystemModels::AVX3::FireFightingControlSet* _pactiveControlSet[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumFireFightingControlSetsPerControlStation];

    static HamJet::Models::SystemModels::AVX3::ControlStation* _pinControlStation;
    static HamJet::Models::System::PropulsionLineSpecific< HamJet::RTE::Utilities::ChangeDetector<bool> > _fifiRequestInputIsActive;
    static HamJet::Models::System::PropulsionLineSpecific< HamJet::Types::HJTypes::JETfighterRequestDeniedReason > _vesselFiFiDenialReason;
    static HamJet::RTE::Utilities::ChangeDetector<bool> _inThrustHold;
    static HamJet::RTE::Utilities::ChangeDetector<bool> _inAdvancedControlMode;
    static HamJet::RTE::Utilities::ChangeDetector<bool> _relevantHRIUFaultIsActive;

    static HamJet::Protocols::AVX3Protocol::FiFiDemand _demand;

};
}
// namespace AVX3
