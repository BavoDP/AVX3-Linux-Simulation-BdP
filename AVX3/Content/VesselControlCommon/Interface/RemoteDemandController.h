/// Remote Demand Controller
///
/// Static class to generate RemotePropulsionDemand messages based on input from various RemoteControlSets or RemoteBackupController (and Shared
/// Backup Gearbox buttons if any are enabled in the Binding Data); *OR* RemotePropulsionVectorDemand messages based on input from an Advanced
/// Controller.
///
/// Sends RemotePropulsionDemand *OR* RemotePropulsionVectorDemand messages in response to 'Demand' Control-Syncs.
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3SystemModel/SystemModel.h"
#include "SystemModelBase/PropulsionLineMap.h"

#include "GearboxDemandSTM.h"
#include "LatchingButtonReceiver.h"
#include "RampControl.h"

#include "ControlModeSTM.h"
#include "ControlSetProcessorData.h"


namespace AVX3
{
class RemoteDemandController
{
public:
    /// @attribute Handler(SystemNetwork0Established, Function)
    ///
    static void HandleSystemNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// @attribute Handler(SystemNetwork1Established, Function)
    ///
    static void HandleSystemNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// Check if the Peer RemoteDemandController is Synchronised with us when it comes to SRT/XY Demands.
    ///
    static bool IsSynchronised();

    /// Monitor the Three Axis Control Setup Input expiries every 100ms via the main SystemTick loop so that
    /// the command can be cleared and stopped when the timer expires.
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void CheckThreeAxisControlSetupCommandState();

    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function )
    ///
    static void HandleSystemModelUpdated();

    /// This should be triggered from both the local and the Peer RemoteDemandController, whichever is Leading.
    /// In the case of Active/Stand-down, this will be both. If we're Leading this function will ignore the Peer.
    ///
    /// @attribute Handler(DemandSync, Function)
    ///
    static void HandleDemandSync( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController );

    /// This should be triggered from both the local and the Peer RemoteDemandController, whichever is Leading.
    /// In the case of Active/Stand-down, this will be both. If we're Leading this function will ignore the Peer.
    ///
    /// @attribute Handler(FeedbackSync, Function)
    ///
    static void HandleFeedbackSync( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController );

    /// @attribute Handler(FiFiDemandUpdated, Function )
    ///
    static void HandleFiFiDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(SharedGearboxInputUpdated, Function)
    ///
    /// Handle shared gearbox button update. Used to update the gearbox state machine
    /// for a particular PLine after a button press on a BIU.
    ///
    static void HandleSharedGearboxInputUpdated( HamJet::Models::SystemModels::AVX3::SharedGearboxInput& sharedGearboxInput,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(RemoteGearboxInputUpdated, Function)
    ///
    /// Handle remote gearbox button update. Used to update the gearbox state machines
    /// after button press(es) on an SDU.
    ///
    static void HandleRemoteGearboxInputUpdated( HamJet::Models::SystemModels::AVX3::OperatorHMI &operatorHMI,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags);

    /// @attribute Handler(ControlShaftEngagementFeedbackUpdated, Function)
    ///
    /// Used to update the gearbox state machine for a particular PLine with the gearbox's
    /// current feedback, and to force Neutral when the PCU requests it.
    ///
    static void HandleControlShaftEngagementFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle PowertrainOutputUpdated function.
    ///
    /// Used to force the gearbox state machine for a particular PLine to align with the gearbox's
    /// current output, when we're not in Remote.
    ///
    /// @attribute Handler(PowertrainOutputUpdated, Function)
    ///
    static void HandlePowertrainOutputUpdated( const HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(RemoteGearboxDemandUpdated, Function)
    ///
    /// Used to synchronise the gearbox state machine with the Active Leader VCU when we're in Standby
    ///
    static void HandleRemoteGearboxDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(AdvancedControlInputUpdated, Function)
    ///
    /// Used to determine which is the active advanced controller
    ///
    static void HandleAdvancedControlsInputUpdated( HamJet::Models::SystemModels::AVX3::AdvancedController& advancedController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(PropulsionLineModeUpdated, Function)
    ///
    static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Manually control the Remote Demand. Currently only the Gearbox Demand can be controlled.
    /// Only obeyed by the VCUControl when 'Overridden'.
    /// Only commands to set the Gearbox state to Neutral or Drive are permitted (not Back-flush).
    /// The commanded state is passed to the Gearbox Demand State Machine as normal,
    /// so commands requiring a disallowed or inhibited transition will not be effected.
    ///
    /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemotePropulsionDemand)
    ///
    static bool HandleRemotePropulsionDemandCommand( const HamJet::Protocols::AVX3Protocol::RemotePropulsionDemandParameterPairs& fields,
                                                     HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    /// Manually control the Three Axis Control Input.
    /// Only obeyed by the VCUControl when ControlModeSTM is in Thrust External Input Control Mode.
    ///
    /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNThreeAxisControlSetupControlInput)
    ///
    static bool HandleThreeAxisControlSetupControlInputCommand(
                                                    const HamJet::Protocols::AVX3Protocol::ThreeAxisControlSetupControlInputParameterPairs& fields,
                                                    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    /// Tick the gearbox state machines along. Required so that the ExpiryTimers are checked.
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// Handle ControlModeSTM State Change
    ///
    /// @attribute Handler(ControlModeSTMStateChanged, Function)
    ///
    static void HandleControlModeSTMStateChanged( ControlModeSTM::State previous, ControlModeSTM::State current );

    static void SetSingleJetSystem( bool isSingleJetSystem ) { _isSingleJetSystem = isSingleJetSystem; }

    /// The last used Steering Input.
    /// Set to Not Fitted when there is nothing In Control or the Control Set is not Standard.
    /// Set to follow the Autopilot Input when the Autopilot is engaged.
    /// Does not include any Adjustments or Parameters (such as Dead Ahead or Helm Curve)
    /// But it does include input conditioning (such as Dead-band, if applicable)
    ///
    static HamJet::Types::HJTypes::SignalBipolar RemoteSteeringInput() { return _remoteSteeringInput; }

    /// @attribute Handler(FiFiThrottleIdleRequested, Function)
    ///
    static void HandleFiFiThrottleIdleRequested( HamJet::Types::HJTypes::PropulsionLineLocation location );

private:
    /// True to turn on Debug messages
    static const bool _Trace = false;

    struct RampControls
    {
        RampControl<HamJet::Types::HJTypes::PercentageBipolar> Steering;
        RampControl<HamJet::Types::HJTypes::PercentageBipolar> Reverse;
        RampControl<HamJet::Types::HJTypes::PercentageUnipolar> Throttle;
    };

    // Private constructor as static class
    RemoteDemandController() = delete;

    /// Set up Propulsion Lines and Ramps from System Model data
    ///
    static void SetUpPropulsionLines();

    /// Clear the last command value and stop the Three Axis Control Setup command timer.
    /// Should be called once a command expires, and 'Thrust With External Input' is exited.
    ///
    static void ClearAndStopLastThreeAxisControlSetupCommand();

    /// Update a RemotePropulsionDemand message for a given Propulsion-Line from a set of ControlSetProcessor data.
    /// Assumes that the arguments have been checked already. Does not handle Ramping or Gearboxes at all,
    /// it only populates RequestingRemote, Steering, Reverse and Throttle.
    ///
    /// Returns whether the message could be populated from the given data. If premoteControlSet is
    /// nullptr or not supported, it will return false. In this case the message will not be modified.
    ///
    static bool UpdateDemandMessageFromControlSetProcessorData( HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                                                const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                ControlSetProcessorData::StandardControlSet& standardControlSet,
                                                                ControlSetProcessorData::ThreeAxisControlSet& threeAxisControlSet,
                                                                ControlSetProcessorData::TargetedControlSet& targetedControlSet,
                                                                ControlSetProcessorData::PropulsionLineSummary& propulsionLineSummary );

    static void SendRemotePropulsionDemands( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel,
                                             HamJet::Models::SystemModels::AVX3::RemoteControlSet* pinControlSet );

    static void SendRemotePropulsionVectorDemands( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );

    /// Overrides the throttle for FiFi control if applicable
    /// Return true if throttle is being overridden. Otherwise, false.
    /// This also handles the ramping of the throttle.
    ///
    static bool FiFiOverrideThrottleIfApplicable( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                  RampControl<HamJet::Types::HJTypes::PercentageUnipolar>& throttleRamp,
                                                  HamJet::Types::HJTypes::PercentageShortishisher& throttle,
                                                  HamJet::Types::HJTypes::PercentageUnipolar idleThrottle);

    // Networks
    static HamJet::Comms::Network::NetworkPortReference _systemNetwork0Reference;
    static HamJet::Comms::Network::NetworkPortReference _systemNetwork1Reference;

    // All (well, almost all) Propulsion-Line specific data is wrapped in this struct and then bundled into a single `PropulsionLineSpecific<>`,
    // rather than having a `PropulsionLineSpecific<T>` per data field.
    // This, combined with removing repeated, redundant lookups that this approach allows, saves code size with no downside
    // to readability or encapsulation.
    struct PropulsionLineData
    {
        HamJet::Models::SystemModels::AVX3::PropulsionLine* pModel = nullptr;
       using GearboxButtonReceiver = LatchingButtonStateReceiver<HamJet::Types::AVX3Types::DesignReference>;
        GearboxButtonReceiver GearboxButton{};
    // PENDING:(WLF:)#7911: Timeout chosen entirely by me as what seemed sensible at the time...
        static constexpr uint32_t DemandUpdateExpiryTime = 2000;
        HamJet::RTE::Timing::ExpiryTimer DemandUpdateExpiry{};

        RampControls RampController{};
        bool IsNonUtilizedBoostJet = false;
        bool IsFiFiActive = false;
        HamJet::Types::HJTypes::PercentageUnipolar FiFiThrottle = HamJet::Types::HJTypes::PercentageUnipolar::Minimum;
    };
    static inline HamJet::Models::System::PropulsionLineSpecific<PropulsionLineData> _propulsionLines{};

    // This is left as a separate `PropulsionLineSpecific<bool>` for ease of updating from `RemoteBackupController`.
    // There are plenty of other `PropulsionLineSpecific<bool>`'s around so the code size impact is small.
    static inline HamJet::Models::System::PropulsionLineSpecific<bool> _remoteBackupControllerIsActive{ false };

    // Last 'In-Control' Control Set - used to detect when to apply Ramps
    static HamJet::Models::SystemModels::AVX3::RemoteControlSet* _plastInControlSet;
    static HamJet::Models::SystemModels::AVX3::AdvancedController* _pactiveAdvancedController;

    static bool _autopilotEngaged;

    static bool _isSingleJetSystem;
    static HamJet::Types::HJTypes::SignalBipolar _remoteSteeringInput;

    // Holds the commanded inputs for three axis setup control
    static ControlSetProcessorData::ThreeAxisControlSet _threeAxisSetupControlInput;

    // Don't allow anyone to command the input with an expiry greater than 3 s.
    // As specified in ????? PENDING: needs system definition
    static constexpr uint32_t _ThreeAxisControlSetupInputMaxExpiryTime = 3000;
    static HamJet::RTE::Timing::ExpiryTimer _threeAxisControlSetupInputExpiry;

};

}
// namespace AVX3
