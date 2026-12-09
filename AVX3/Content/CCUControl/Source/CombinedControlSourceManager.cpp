/// The CombinedControl Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the CCUControl System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "CombinedControlSourceManager.h"
#include "ControlModeManager.h"
#include "Indicator.h"

#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "MembershipManager.h"
#include "ControlSyncClient.h"
#include "Context.h"

#include "AVX3SystemModel/Layout/CombinedUnitMonitor.h"
#include "AVX3SystemModel/Layout/VesselIOExpander.h"
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "HJNetworkComms/NetworkService.h"

#include "Generated/NetworkMap.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::RTE::Math;
using namespace HamJet::Comms::Network;


namespace AVX3
{

    // Handle an incoming RemoteButtonInput message
    // Expected from: SDUConsole; MBUConsole
    //
    void CombinedControlSourceManager::HandleRemoteButtonInputMessage( const RemoteButtonInput& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Functions
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::OperatorHMI::UpdateRemoteButtonInput( message, pnode, sourceNetwork );
        SystemModels::AVX3::ThreeAxisControlSet::UpdateThreeAxisButtonInputs( message, pnode, sourceNetwork );
    }

    // Handle an incoming OperatorHMIButtonInput message
    // Expected from: SDUConsole
    //
    void CombinedControlSourceManager::HandleOperatorHMIButtonInputMessage( const OperatorHMIButtonInput& message,
                                                                            NetworkPortReference sourceNetwork,
                                                                            ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Functions
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::OperatorHMI::UpdateOperatorHMIButtonInput( message, pnode, sourceNetwork );
    }

    // Handle an incoming HybridButtonInput message
    // Expected from: SDUConsole
    //
    void CombinedControlSourceManager::HandleHybridButtonInputMessage( const HybridButtonInput& message,
                                                                        NetworkPortReference sourceNetwork,
                                                                        ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Functions
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::OperatorHMI::UpdateHybridButtonInput( message, pnode, sourceNetwork );
    }

    // Handle an incoming HybridButtonInput message
    // Expected from: XCIUControlInterface, SDUDisplay
    //
    void CombinedControlSourceManager::Handle( const ElectricAndHybridButtonInput& message,
                                               NetworkPortReference sourceNetwork,
                                               ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Functions
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::OperatorHMI::UpdateElectricAndHybridButtonInput( message, pnode, sourceNetwork );
    }

    // Handle an incoming ControlInput message
    // Expected from: CIUConsole; MBUConsole; xJUConsole; XCIUControlInterface
    //
    void CombinedControlSourceManager::HandleControlInputMessage( const ControlInput& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Functions
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::StandardControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
        SystemModels::AVX3::ThreeAxisControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
        SystemModels::AVX3::TargetedControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
        SystemModels::AVX3::NavigationControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
    }

    // Handle an incoming RemoteBackupButtonInput message
    // Expected from: SDUDisplay
    //
    void CombinedControlSourceManager::HandlRemoteBackupButtonInputMessage( const RemoteBackupButtonInput& message,
           NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Functions
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::OperatorHMI::UpdateRemoteBackupInputSources( message, pnode, sourceNetwork );
    }

    // Handle an incoming VesselControlInput message
    // Expected from: ACUControl
    //
    void CombinedControlSourceManager::HandleVesselControlInputMessage( const VesselControlInput& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::AdvancedController::UpdateAdvancedControlInput( message, pnode, sourceNetwork );
    }

    // Handle an incoming AdvancedControlsSetpointStatus message
    // Expected from: ACUControl
    //
    void CombinedControlSourceManager::HandleAdvancedControlsSetpointStatusMessage( const AdvancedControlsSetpointStatus& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::AdvancedController::UpdateAdvancedControlSetpointStatus( message, pnode, sourceNetwork );
    }

    /// Handle an incoming VesselVelocityFeedback message
    /// Expected from ACUControl Nodes
    ///
    void CombinedControlSourceManager::HandleVesselVelocityFeedbackMessage( const VesselVelocityFeedback& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::AdvancedController::UpdateHeadingAndVelocityFeedback( message, pnode, sourceNetwork );
    }


    // Handle an incoming ControlSync message
    // Expected from: CCUControl
    //
    void CombinedControlSourceManager::HandleControlSyncMessage( const ControlSync& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // Always trigger for all updates (may be our own Node, or our Peer)
        SystemModels::AVX3::RemoteController::UpdateControlSyncSources( message, pnode, sourceNetwork, true );
        // PENDING:(WLF:) In future the ControlSyncClient itself will be triggering the ControlSync message. And in that future
        // we should be synchronising to the Vessel Leader (if we are not it).
        // For now it's only used for Jet Feedback so just make sure it's N'Sync...
        ControlSyncClient::Synchronise( message.Count );
    }

    // Handle an incoming IlluminationInput message
    // Expected from: SDUConsole
    //
    void CombinedControlSourceManager::HandleIlluminationInputMessage( const IlluminationInput& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::OperatorHMI::UpdateIlluminationInput( message, pnode, sourceNetwork );
    }

    // Handle an incoming AlarmAcknowledge message
    // Expected from: SDUConsole; SDUDisplay
    //
    void CombinedControlSourceManager::HandleAlarmAcknowledgeMessage( const AlarmAcknowledge& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::OperatorHMI::UpdateAlarmAcknowledgement( message, pnode, sourceNetwork );
    }

    // Handle an incoming AutopilotInput message
    // Expected from: SDUAPI
    //
    void CombinedControlSourceManager::HandleAutopilotInputMessage( const AutopilotInput& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::Autopilot::UpdateAutopilotInputs( message, pnode, sourceNetwork );
    }

    // Handle an incoming AutopilotFeedback message
    // Expected from: CCUControl
    //
    void CombinedControlSourceManager::HandleAutopilotFeedbackMessage( const AutopilotFeedback& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // ALWAYS call the Processor as 'Leader', and so we ALWAYS pull the Triggers - regardless of Leadership
        // The Handling classes need to Synchronise between Leaders
        SystemModels::AVX3::AutopilotController::UpdateAutopilotFeedbackSources( message, pnode, sourceNetwork, true );
    }

    void CombinedControlSourceManager::HandleVesselExtendedDigitalInputMessage( const VesselExtendedDigitalInput& message,
                                                                                NetworkPortReference sourceNetwork,
                                                                                ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::VesselIOExpander::Update( message, pnode, sourceNetwork );
    }

    // Handle an incoming RemotePropulsionDemand message
    // Expected from: CCUControl
    //
    void CombinedControlSourceManager::HandleRemotePropulsionDemandMessage( const RemotePropulsionDemand& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // As below - Only pull the Trigger if this is for THIS Propulsion-Line - regardless of Leadership
        // This works for all uses of updating Outputs, and Synchronising between Leaders... At least I think it does...
        SystemModels::AVX3::RemoteDemandController::UpdateRemoteDemandSources( message, pnode, sourceNetwork,
                                                                               message.Location == Context::PropulsionLineLocation() );
    }

    // Handle an incoming RemotePropulsionVectorDemand message
    // Expected from: CCUControl
    //
    void CombinedControlSourceManager::HandleRemotePropulsionVectorDemandMessage( const RemotePropulsionVectorDemand& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // As above - Only pull the Trigger if this is for THIS Propulsion-Line - regardless of Leadership
        // This works for all uses of updating Outputs, and Synchronising between Leaders... At least I think it does...
        SystemModels::AVX3::RemoteDemandController::UpdateRemoteDemandSources( message, pnode, sourceNetwork,
                                                                               message.Location == Context::PropulsionLineLocation() );
    }

    // Handle an incoming BackupPropulsionDemand message
    // Expected from: CCUControl
    //
    void CombinedControlSourceManager::HandleBackupPropulsionDemandMessage( const BackupPropulsionDemand& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // ALWAYS call the Processor as 'Leader', and so we ALWAYS pull the Triggers - regardless of Leadership
        // The Handling classes need to Synchronise between Leaders
        SystemModels::AVX3::RemoteDemandController::UpdateBackupPropulsionDemandSources( message, pnode, sourceNetwork, true );
    }

    void CombinedControlSourceManager::HandleVesselControlStatusMessage( const VesselControlStatus& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // ALWAYS call the Processor as 'Leader', and so we ALWAYS pull the Triggers - regardless of Leadership
        // The Handling classes need to Synchronise between Leaders
        SystemModels::AVX3::RemoteDemandController::UpdateRemoteBackupOpenLoopControlSources( message, pnode, sourceNetwork, true );
    }


    // Handle an incoming AreaIllumination message
    // Expected from: CCUControl
    //
    void CombinedControlSourceManager::HandleAreaIlluminationMessage( const AreaIllumination& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Ignore Operating Condition - Area Illumination may be updated at any time.
        // We will only care that we got updated by ourselves OR by our Trusted Peer - and that's plenty good enough!

        // NOTE - this updates NO Source in the System Model - we don't track that 'cos it's pointless for this Node... See HLDM:830.
        // Either drink my own Kool-Aid, or if I am NOT Active or Stand-Down - I Will Follow (If you walk away, walk away; Walk away, walk away)
        if ( (sourceNetwork == LocalNetwork) || ( NodeTracker::FindTrusted( sourceAddress, sourceNetwork ) != nullptr ) )
        {
            Indicator::EnableIndication( message.VesselIndicationIsEnabled );
        }
    }

    // Handle an incoming RemoteErrorPage message
    // Expected from: CCUControl - INCLUDING OURSELVES (via Loop-back)
    //
    void CombinedControlSourceManager::HandleRemoteErrorPageMessage( const RemoteErrorPage& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // Always trigger for all updates (may be our own Node, or our Peer)
        SystemModels::AVX3::RemoteErrorController::UpdateRemoteErrorList( message, pnode, sourceNetwork, true );
    }

    // Handle an incoming PropulsionLineErrorPage message
    // Expected from: CCUControl - INCLUDING OURSELVES (via Loop-back)
    //
    void CombinedControlSourceManager::HandlePropulsionLineErrorPageMessage( const PropulsionLineErrorPage& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // PENDING:(WLF:) For now - trigger from anything advertising itself as 'Active' or 'Standby'
        // Later on we may want to 'Latch' so that we stay on the same Node if it goes to Stand-Down
        bool isLeader = ( pnode != nullptr ) &&
                        ( ( pnode->LeadershipState() == LeadershipState::Active ) ||
                          ( pnode->LeadershipState() == LeadershipState::Standby ) );
        SystemModels::AVX3::PropulsionErrorController::UpdatePropulsionLineErrorList( message, pnode, sourceNetwork, isLeader );
    }

    // Handle an incoming Notification message
    // Expected from: CCUControl - INCLUDING OURSELVES (via Loop-back)
    //
    void CombinedControlSourceManager::HandleNotificationMessage( const AVX3Protocol::Notification& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // NOTE: only our Peer's CombinedControlNotificationController will be bound, so we'll only ever trigger off our Peer
        SystemModels::AVX3::RemoteNotificationController::NotificationIsRelevantFunction isRelevant( NotificationIsRelevant );
        SystemModels::AVX3::RemoteNotificationController::UpdateRemoteNotificationList( message, pnode, sourceNetwork, true, isRelevant );
    }

    // Handle an incoming PropulsionLineStatus message
    // Expected from: CCUControl - INCLUDING OURSELVES (via Loop-back)
    //
    void CombinedControlSourceManager::HandlePropulsionLineStatusMessage( const PropulsionLineStatus& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // PENDING:(WLF:) For now - trigger from anything advertising itself as 'Active' or 'Standby'
        // Later on we may want to 'Latch' so that we stay on the same Node if it goes to Stand-Down
        bool isLeader = ( pnode != nullptr ) &&
                        ( ( pnode->LeadershipState() == LeadershipState::Active ) ||
                          ( pnode->LeadershipState() == LeadershipState::Standby ) );
        SystemModels::AVX3::PropulsionLine::UpdatePropulsionLineMode( message, pnode, sourceNetwork, isLeader );
    }

    void CombinedControlSourceManager::HandlePropulsionControlFeedbackMessage( const PropulsionControlFeedback& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Ignore this message if the control method is not direct-surface:
        // we shouldn't be seeing this message in that mode!
        if ( ControlModeManager::ControlMethod() != HJTypes::ControlMethod::DirectSurface )
        {
            return;
        }
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // PENDING:(WLF:) For now - trigger from anything advertising itself as 'Active' or 'Standby'
        // Later on we may want to 'Latch' so that we stay on the same Node if it goes to Stand-Down
        bool isLeader = ( pnode != nullptr ) &&
                        ( ( pnode->LeadershipState() == LeadershipState::Active ) ||
                          ( pnode->LeadershipState() == LeadershipState::Standby ) );
        SystemModels::AVX3::PropulsionLine::UpdateDirectSurfaceControlFeedback( message, pnode, sourceNetwork, isLeader );
    }

    void CombinedControlSourceManager::HandlePropulsionVectorControlFeedbackMessage( const PropulsionVectorControlFeedback& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Ignore this message if the control method is not thrust vector
        // we shouldn't be seeing this message in that mode!
        if ( ControlModeManager::ControlMethod() != HJTypes::ControlMethod::ThrustVector )
        {
            return;
        }
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // PENDING:(WLF:) For now - trigger from anything advertising itself as 'Active' or 'Standby'
        // Later on we may want to 'Latch' so that we stay on the same Node if it goes to Stand-Down
        bool isLeader = ( pnode != nullptr ) &&
                        ( ( pnode->LeadershipState() == LeadershipState::Active ) ||
                          ( pnode->LeadershipState() == LeadershipState::Standby ) );
        SystemModels::AVX3::PropulsionLine::UpdateVectorControlFeedback( message, pnode, sourceNetwork, isLeader );
    }

    void CombinedControlSourceManager::HandlePropulsionIndicationFeedbackMessage( const PropulsionIndicationFeedback& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // PENDING:(WLF:) For now - trigger from anything advertising itself as 'Active' or 'Standby'
        // Later on we may want to 'Latch' so that we stay on the same Node if it goes to Stand-Down
        bool isLeader = ( pnode != nullptr ) &&
                        ( ( pnode->LeadershipState() == LeadershipState::Active ) ||
                          ( pnode->LeadershipState() == LeadershipState::Standby ) );
        SystemModels::AVX3::PropulsionLine::UpdateIndicationFeedback( message, pnode, sourceNetwork, isLeader );
    }

    void CombinedControlSourceManager::HandlePropulsionLineOutputMessage( const LinearPropulsionLineOutput& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // PENDING:(WLF:) For now - trigger from anything advertising itself as 'Active' or 'Standby'
        // Later on we may want to 'Latch' so that we stay on the same Node if it goes to Stand-Down
        bool isLeader = ( pnode != nullptr ) &&
                        ( ( pnode->LeadershipState() == LeadershipState::Active ) ||
                          ( pnode->LeadershipState() == LeadershipState::Standby ) );
        SystemModels::AVX3::PropulsionOutputController::UpdatePropulsionOutput( message, pnode, sourceNetwork, isLeader );
    }

    void CombinedControlSourceManager::Handle( const PowertrainOutput& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // PENDING:(WLF:) For now - trigger from anything advertising itself as 'Active' or 'Standby'
        // Later on we may want to 'Latch' so that we stay on the same Node if it goes to Stand-Down
        bool isLeader = ( pnode != nullptr ) &&
                        ( ( pnode->LeadershipState() == LeadershipState::Active ) ||
                          ( pnode->LeadershipState() == LeadershipState::Standby ) );
        SystemModels::AVX3::PropulsionOutputController::Update( message, pnode, sourceNetwork, isLeader );
    }

    /// Handle an incoming PropulsionControlResponse message
    /// Expected from CCUControl Nodes
    ///
    void CombinedControlSourceManager::HandlePropulsionControlResponseMessage( const PropulsionControlResponse& message,
                                                                               NetworkPortReference sourceNetwork,
                                                                               ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND determine Leadership for 'pullTrigger'
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            bool isLeader = NodeTracker::IsPropulsionLineLeader( pnode );
            SystemModels::AVX3::PropulsionOutputController::UpdatePropulsionControlResponse( message,
                                                                                             pnode, sourceNetwork, isLeader );
        }
    }

    void CombinedControlSourceManager::HandleStationOverridesMessage( const StationOverrides& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::OperatorHMI::UpdateStationOverrides( message, pnode, sourceNetwork );
        SystemModels::AVX3::ThreeAxisControlSet::UpdateStationOverrides( message, pnode, sourceNetwork );
    }


    // Handle an incoming LeadershipStatus message
    // Expected from: OTHER CCUControl Nodes
    // Used to disable sources from PEER Remote Controller when it isn't Active/Stand-down and isn't sending source messages
    //
    void CombinedControlSourceManager::HandleLeadershipStatusMessage( const LeadershipStatus& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::RemoteController::EnableDisableLeadershipDependentSources( message, pnode );
    }

    // Manually handle our OWN Leadership State change
    // Used to disable sources from THIS CCU when it isn't Active/Stand-down and isn't sending source messages
    //
    void CombinedControlSourceManager::HandleLeadershipStateChanged()
    {
        // Since we don't call HandleLeadershipStatusMessage() for this CCUControl's LeadershipStatus
        // message, MANUALLY handle the state change for the local remote demand controller instead...
        SystemModels::AVX3::Node* pnode = NodeTracker::Find( NodeTracker::LocalAddress, NodeTracker::LocalNetworkPortReference );
        auto* pcontrolNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::CombinedControlUnit::CCUControlNode>( pnode );

        if ( pcontrolNode != nullptr )
        {
            // If state has changed to NOT Active or StandDown, it means it is not sending any source messages
            // and we need to disable its sources so they don't count as non-functional.
            // Enabling already enabled sources, or disabling already disabled sources has no effect
            pcontrolNode->Unit().SetSourcesEnabled( LeadershipManager::IsLeading( Group::Vessel ) );
        }
    }

    /// Handle an incoming JetOilStatus message
    ///
    void CombinedControlSourceManager::HandleJetOilStatusMessage( const JetOilStatus& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }

        // Find the Node this came from - the 'Update' function will do the rest...
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::JetReverse::UpdateJetOilSensors( message, pnode, sourceNetwork );
    }

    void CombinedControlSourceManager::HandleJetFeedbackMessage( const LinearJetFeedback& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }

        // Port Outer CCU always sees two instances of the same JetFeedback message.
        // One from the loop-back and one from the around-the-ring-and-back.
        // ONLY ever handle the loop-back message from ourselves if the message was sent by us.
        bool fromLocalNetwork = sourceNetwork == LocalNetwork;
        if ( fromLocalNetwork ||
             ( ( NetworkService::Port( sourceNetwork ) != nullptr) &&
               ( NetworkService::Port( sourceNetwork )->LocalAddress() != sourceAddress ) ) )
        {
            // We get to receive the JetFeedback messages from other CCUControl nodes in other CCUs.
            // Check if the location is the one we care about.
            if ( message.Location == Context::PropulsionLineLocation() )
            {
                // Find the Node this came from - the 'Update' function will do the rest...
                SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );

                // BUT we want to handle the loop-back JetFeedback message as if it was received from SystemNetwork0, just like
                // the PCUPropulsionLine node receives JetFeedback message from its local jet bus.
                // Source being updated by Local Network is considered Never Redundant in our System Model. We don't want this
                // special handling applied here.
                sourceNetwork = fromLocalNetwork ? NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) : sourceNetwork;
                SystemModels::AVX3::JetSteering::UpdateJetFeedbackSources( message, pnode, sourceNetwork );
                SystemModels::AVX3::JetReverse::UpdateJetFeedbackSources( message, pnode, sourceNetwork );
            }
        }
    }

    /// Handle an incoming ElectricMachineFeedback message
    ///
    void CombinedControlSourceManager::Handle( const ElectricMachineFeedback& message,
                                               NetworkPortReference sourceNetwork,
                                               ISO11783Protocol::Address sourceAddress )
    {
        // Note: we update feedback even when stopped so that we can command ShaftEngagement for JetSetup.

        // Find the Node this came from - the 'Update' function will do the rest...
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::ElectricMachineInterface::UpdateElectricMachineFeedbackSources( message, pnode, sourceNetwork );
    }

    void CombinedControlSourceManager::HandleUnitStatusMessage( const AVX3Protocol::UnitStatus& message,
            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Functions
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( auto* pccuControlNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::CombinedControlUnit::CCUControlNode>( pnode );
             pccuControlNode != nullptr )
        {
            SystemModels::AVX3::CombinedUnitMonitor::UpdateUnitStatusList( message, pccuControlNode, sourceNetwork );
        }
        else
        {
            // Ignore
        }
    }

    /// Handle an incoming ElectricalSystemErrorPage message
    /// Expected from ESIUControlInterface Nodes
    ///
    void CombinedControlSourceManager::Handle( const ElectricalSystemErrorPage& message,
                                               NetworkPortReference sourceNetwork,
                                               ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // Always trigger for all updates (may be our own Node, or our Peer)
        SystemModels::AVX3::ElectricalSystemErrorController::UpdateElectricalSystemErrorList( message, pnode, sourceNetwork, true );
    }

    /// Handle an incoming EnergyStorageSystemStatus message
    /// Expected from ESIUControlInterface Nodes
    ///
    void CombinedControlSourceManager::Handle( const EnergyStorageSystemStatus& message,
                                               NetworkPortReference sourceNetwork,
                                               ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from - the 'Update' function will do the rest...
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::EnergyStorageSystem::Update( message, pnode, sourceNetwork, true );
    }

    /// Handle an incoming ElectricalSystemStatus message
    /// Expected from ESIUControlInterface Nodes
    ///
    void CombinedControlSourceManager::Handle( const ElectricalSystemStatus& message,
                                               NetworkPortReference sourceNetwork,
                                               ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from - the 'Update' function will do the rest...
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::ElectricalSystem::Update( message, pnode, sourceNetwork, true );
    }

    /// Handle an incoming AlarmReset message
    /// Expected from XCIUControlInterface Nodes (And maybe SDUDisplay one day)
    ///
    void CombinedControlSourceManager::Handle( const AlarmReset& message,
                                               NetworkPortReference sourceNetwork,
                                               ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Functions
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::OperatorHMI::UpdateAlarmReset( message, pnode, sourceNetwork );
    }

    bool CombinedControlSourceManager::NotificationIsRelevant( NotificationID id, SystemModels::AVX3::NotificationSubCode subCode )
    {
        // All Notifications are always relevant to the CCU
        (void)id;
        (void)subCode;
        return true;
    }

}
// namespace AVX3
