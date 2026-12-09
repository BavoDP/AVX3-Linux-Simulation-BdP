/// Vessel Backup Controller
///
/// Static class to control Vessel Backup
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Patterns/Steppable.h"
#include "HJNetworkComms/NetworkService.h"
#include "SystemModelBase/PropulsionLineMap.h"

#include "LatchingButtonReceiver.h"
#include "ControlPanel.h"
#include "RateLimitedSender.h"

namespace AVX3
{
class RemoteBackupController
{
public:
    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function )
    ///
    static void HandleSystemModelUpdated();

    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

    /// Check if the Peer RemoteBackupController is Synchronised with us.
    ///
    static bool IsSynchronised();

    /// Gets the status of Remote Backup Control for propulsion lines
    ///
    static bool IsActive( HamJet::Types::HJTypes::PropulsionLineLocation location ) { return _isActive[location]; }
    static const HamJet::Models::System::PropulsionLineSpecific<bool>& IsActive() { return _isActive; }

    /// Return true if remote backup controller is active at least for one propulsion line
    ///
    static bool IsActiveOnAnyPropulsionLine() { return _isActive.Any( [] ( const bool& isActive ) { return isActive; } ); }

    /// Send Vessel Control Status message
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void SendVesselControlStatus( bool changed = false );

    /// Update and send Backup Propulsion Demand message
    ///
    static void UpdateAndSendBackupDemand( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                           HamJet::Comms::Network::NetworkPortReference networkReference );

    /// Update a RemotePropulsionDemand message for a given Propulsion-Line from the Remote Backup Controller.
    /// Assumes that IsActive() has already been checked for the Location.
    ///
    /// Returns whether the message could be populated from the Remote Backup Controller. Hint - it ALWAYS succeeds...
    ///
    static bool UpdateDemandMessageFromRemoteBackup( HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                                     const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );

    /// @attribute Handler(RemoteBackupInputsUpdated, Function)
    ///
    static void HandleRemoteBackupInputsUpdated( HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle RemoteBackupControl source updates
    ///
    /// @attribute Handler(RemoteBackupControlUpdated, Function)
    ///
    static void HandleRemoteBackupControlUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle RemotePropulsionDemand source updates. If we are in remote it will map demands
    /// from Remote to the outputs.
    ///
    /// @attribute Handler(RemotePropulsionDemandUpdated, Function)
    ///
    static void HandleRemotePropulsionDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle PowertrainOutput source updates from the leader
    ///
    /// @attribute Handler(PowertrainOutputUpdated, Function)
    ///
    static void HandlePowertrainOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle DirectSurfaceControlFeedbackUpdated from the leader
    ///
    /// @attribute Handler(DirectSurfaceControlFeedbackUpdated, Function)
    ///
    static void HandleDirectSurfaceControlFeedbackUpdated( const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

private:

    /// True to turn on Debug messages
    static const bool _Trace = false;

    enum class Button : uint_fast8_t
    {
        OnOffPortOuter = 0,
        OnOffStarboardOuter,
        OnOffAll,
        ZeroSpeed,
        Idle,
        ReverseIncrement,
        ReverseDecrement,
        SteeringIncrement,
        SteeringDecrement,
        ThrottleIncrement,
        ThrottleDecrement,
        Count
    };

    struct FeedbackTracker
    {
        FeedbackTracker() = delete;

        explicit FeedbackTracker( HamJet::Types::HJTypes::JetAxis jetAxis ) :
            JetAxis( jetAxis ),
            LastInRangeFeedback( HamJet::Types::HJTypes::SignalBipolar::NotFitted )
        {}

        /// We trust the always in range feedback out of all propulsion lines.
        /// If there isn't such a feedback, we average the currently in range values.
        /// This works for <= 2 jets systems.
        ///
        HamJet::Types::HJTypes::PercentageBipolar GetTrustedFeedback( HamJet::Models::SystemModels::AVX3::SystemModel::PropulsionLineVector& propulsionLines );

        HamJet::Types::HJTypes::JetAxis JetAxis;
        HamJet::Types::HJTypes::PercentageBipolar LastInRangeFeedback;
    };

    // Private constructor as static class
    RemoteBackupController() = delete;

    static void ResetTrackingToDefaults();

    // Same number of steps as individual propulsion line backup.
    static constexpr uint32_t _Steps = 14u;
    using PercentageBipolarSteppable = HamJet::Data::Utilities::SteppableHamJetType<HamJet::Types::HJTypes::PercentageBipolar, _Steps>;
    using PercentageUnipolarSteppable = HamJet::Data::Utilities::SteppableHamJetType<HamJet::Types::HJTypes::PercentageUnipolar, _Steps>;

    static bool RemoteBackupSteeringInOpenLoop();
    static bool RemoteBackupReverseInOpenLoop();

    // Adjust demand to the pending demand
    static void AdjustToPendingDemand( PercentageBipolarSteppable& demand, HamJet::Types::HJTypes::PercentageBipolar& pendingDemand );

    static bool _isEnabled;
    static HamJet::Models::System::PropulsionLineSpecific<bool> _isActive;
    // NOTE: only the active one is tracked, otherwise value is set to default.
    static HamJet::Models::System::PropulsionLineSpecific<bool> _forceOpenLoopSteering;
    static HamJet::Models::System::PropulsionLineSpecific<bool> _forceOpenLoopReverse;
    static HamJet::Models::System::PropulsionLineSpecific<bool> _steeringFeedbackIsInRange;
    static HamJet::Models::System::PropulsionLineSpecific<bool> _reverseFeedbackIsInRange;

    static constexpr auto _TotalButtonCount = static_cast<uint32_t>( Button::Count );
    // Buttons identified by UserHMI::GlobalIndex()
    using ButtonID = uint8_t;
    static LatchingButtonStateReceiver<ButtonID> _buttons[_TotalButtonCount];

    static PercentageBipolarSteppable _reverse;
    static PercentageBipolarSteppable _steering;
    static PercentageUnipolarSteppable _throttle;


    static HamJet::Types::HJTypes::PercentageBipolar _pendingReverse;
    static HamJet::Types::HJTypes::PercentageBipolar _pendingSteering;
    static FeedbackTracker _reverseFeedbackTracker;
    static FeedbackTracker _steeringFeedbackTracker;

    static ControlPanel _controlPanel;
    static HamJet::Models::System::PropulsionLineSpecific<RateLimitedSender> _backupPropulsionDemandSender;

    static RateLimitedSender _vesselControlStatusSender;
};

}
