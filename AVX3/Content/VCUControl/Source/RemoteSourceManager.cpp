/// The Remote Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the VCUControl System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "HamRTime/Math/Math.h"
#include "HamRTime/Macros.h"

#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLineUnitMonitor.h"
#include "AVX3SystemModel/Layout/RemoteUnitMonitor.h"
#include "AVX3SystemModel/Layout/CrossBusUnitMonitor.h"
#include "AVX3SystemModel/Layout/VesselIOExpander.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "OperatingConditionManager.h"

#include "Indicator.h"
#include "ControlModeManager.h"
#include "NotificationController.h"
#include "RemoteSourceManager.h"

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

    /// Handle an incoming RemoteButtonInput message
    /// Expected from SDUConsole, PCUBackupControl, MBUConsole, and XCIUControlInterface Nodes
    ///
    void RemoteSourceManager::HandleRemoteButtonInputMessage( const RemoteButtonInput& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Functions
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::OperatorHMI::UpdateRemoteButtonInput( message, pnode, sourceNetwork );
        SystemModels::AVX3::SharedGearboxInput::UpdateSharedGearboxInput( message, pnode, sourceNetwork );
        SystemModels::AVX3::ThreeAxisControlSet::UpdateThreeAxisButtonInputs( message, pnode, sourceNetwork );
    }

    // Handle an incoming OperatorHMIButtonInput message
    // Expected from: SDUConsole
    //
    void RemoteSourceManager::HandleOperatorHMIButtonInputMessage( const OperatorHMIButtonInput& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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
    void RemoteSourceManager::HandleHybridButtonInputMessage( const HybridButtonInput& message,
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
    void RemoteSourceManager::HandleElectricAndHybridButtonInputMessage( const ElectricAndHybridButtonInput& message,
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

    /// Handle an incoming ControlInput message
    /// Expected from CIUConsole, MBUConsole, xJUConsole, and XCIUControlInterface Nodes
    ///
    void RemoteSourceManager::HandleControlInputMessage( const ControlInput& message,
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

    /// Handle an incoming SecondaryControlInput message
    /// Expected from FFCUConsole Nodes
    ///
    void RemoteSourceManager::Handle( const SecondaryControlInput& message,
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
        SystemModels::AVX3::FireFightingControlSet::Update( message, pnode, sourceNetwork );
    }

    // Handle an incoming RemoteBackupButtonInput message
    // Expected from: SDUDisplay
    //
    void RemoteSourceManager::HandlRemoteBackupButtonInputMessage( const RemoteBackupButtonInput& message,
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

    /// Handle an incoming VesselControlInput message
    /// Expected from ACUControl Nodes
    ///
    void RemoteSourceManager::HandleVesselControlInputMessage( const VesselControlInput& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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

    /// Handle an incoming AdvancedControlsSetpointStatus message
    /// Expected from ACUControl Nodes
    ///
    void RemoteSourceManager::HandleAdvancedControlsSetpointStatusMessage( const AdvancedControlsSetpointStatus& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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
    void RemoteSourceManager::HandleVesselVelocityFeedbackMessage( const VesselVelocityFeedback& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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

    /// Handle an incoming ControlSync message
    /// Expected from VCUControl Nodes
    ///
    void RemoteSourceManager::HandleControlSyncMessage( const ControlSync& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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
    }

    /// Handle an incoming RemoteErrorPage message
    /// Expected from VCUControl Nodes
    ///
    void RemoteSourceManager::HandleRemoteErrorPageMessage( const RemoteErrorPage& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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

    /// Handle an incoming PropulsionLineStatus message
    /// Expected from PCUPropulsionLine Nodes
    ///
    void RemoteSourceManager::HandlePropulsionLineStatusMessage( const PropulsionLineStatus& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND check it was a PCUPropulsionLineNode (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            bool isLeader = ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode );
            SystemModels::AVX3::PropulsionLine::UpdatePropulsionLineMode( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming PropulsionLineErrorPage message
    /// Expected from PCUPropulsionLine Nodes
    ///
    void RemoteSourceManager::HandlePropulsionLineErrorPageMessage( const PropulsionLineErrorPage& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Find the Node this came from AND check it was a PCUPropulsionLineNode (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            SystemModels::AVX3::PropulsionErrorController::UpdatePropulsionLineErrorList( message,
                pnode, sourceNetwork, ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode ) );
        }
    }

    /// Handle an incoming BackupErrorPage message
    /// Expected from PCUBackupControl Nodes
    ///
    void RemoteSourceManager::HandleBackupErrorPageMessage( const BackupErrorPage& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::PropulsionErrorController::UpdateBackupErrorList( message, pnode, sourceNetwork );
    }

    /// Handle an incoming PropulsionControlFeedback message
    /// Expected from PCUPropulsionLine Nodes
    ///
    void RemoteSourceManager::HandlePropulsionControlFeedbackMessage( const PropulsionControlFeedback& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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
        // Find the Node this came from AND check it was a PCUPropulsionLineNode (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            SystemModels::AVX3::PropulsionLine::UpdateDirectSurfaceControlFeedback( message,
                pnode, sourceNetwork, ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode ) );
        }
    }

    /// Handle an incoming PropulsionVectorControlFeedback message
    /// Expected from PCUPropulsionLine Nodes
    ///
    void RemoteSourceManager::HandlePropulsionVectorControlFeedbackMessage( const PropulsionVectorControlFeedback& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Ignore this message if the control method is not thrust vector
        // we shouldn't be seeing this message in that mode!
        if (ControlModeManager::ControlMethod() != HJTypes::ControlMethod::ThrustVector )
        {
            return;
        }
        // Find the Node this came from AND check it was a PCUPropulsionLineNode (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            SystemModels::AVX3::PropulsionLine::UpdateVectorControlFeedback( message,
                pnode, sourceNetwork, ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode ) );
        }
    }

    /// Handle an incoming PropulsionIndicationFeedback message
    /// Expected from PCUPropulsionLine Nodes
    ///
    void RemoteSourceManager::HandlePropulsionIndicationFeedbackMessage( const PropulsionIndicationFeedback& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND check it was a PCUPropulsionLineNode (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            SystemModels::AVX3::PropulsionLine::UpdateIndicationFeedback( message,
                pnode, sourceNetwork, ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode ) );
        }
    }

    /// Handle an incoming LinearPropulsionLineOutput message
    /// Expected from PCUPropulsionLine Nodes
    ///
    void RemoteSourceManager::HandlePropulsionLineOutputMessage( const LinearPropulsionLineOutput& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND check it was a PCUPropulsionLineNode (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            SystemModels::AVX3::PropulsionOutputController::UpdatePropulsionOutput( message,
                pnode, sourceNetwork, ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode ) );
        }
    }

    /// Handle an incoming PowertrainOutput message
    /// Expected from PCUPropulsionLine Nodes
    ///
    void RemoteSourceManager::Handle( const PowertrainOutput& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND check it was a PCUPropulsionLineNode (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            SystemModels::AVX3::PropulsionOutputController::Update( message, pnode, sourceNetwork,
                                                                    ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode ) );
        }
    }

    /// Handle an incoming PropulsionControlResponse message
    /// Expected from PCUPropulsionLine/CCUControl Nodes
    ///
    void RemoteSourceManager::HandlePropulsionControlResponseMessage( const PropulsionControlResponse& message,
                                                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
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
            SystemModels::AVX3::PropulsionOutputController::UpdatePropulsionControlResponse( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming IlluminationInput message
    /// Expected from SDUConsole Nodes
    ///
    void RemoteSourceManager::HandleIlluminationInputMessage( const IlluminationInput& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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

    /// Handle an incoming AlarmAcknowledge message
    /// Expected from SDUConsole, SDUDisplay Nodes
    ///
    void RemoteSourceManager::HandleAlarmAcknowledgeMessage( const AlarmAcknowledge& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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

    /// Handle an incoming AutopilotInput message
    /// Expected from SDUAPI Nodes
    ///
    void RemoteSourceManager::HandleAutopilotInputMessage( const AutopilotInput& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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

    /// Handle an incoming AutopilotFeedback message
    /// Expected from VCUControl Nodes
    ///
    void RemoteSourceManager::HandleAutopilotFeedbackMessage( const AutopilotFeedback& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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

    void RemoteSourceManager::HandleVesselExtendedDigitalInputMessage( const VesselExtendedDigitalInput& message,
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

    /// Handle an incoming RemotePropulsionDemand message
    /// Expected from VCUControl Nodes
    ///
    void RemoteSourceManager::HandleRemotePropulsionDemandMessage( const RemotePropulsionDemand& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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
        SystemModels::AVX3::RemoteDemandController::UpdateRemoteDemandSources( message, pnode, sourceNetwork, true );
    }

    /// Handle an incoming RemotePropulsionVectorDemand message
    /// Expected from VCUControl Nodes
    ///
    void RemoteSourceManager::HandleRemotePropulsionVectorDemandMessage( const RemotePropulsionVectorDemand& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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
        SystemModels::AVX3::RemoteDemandController::UpdateRemoteDemandSources( message, pnode, sourceNetwork, true );
    }

    /// Handle an incoming AreaIllumination message
    /// Expected from VCUControl Nodes
    ///
    void RemoteSourceManager::HandleAreaIlluminationMessage( const AreaIllumination& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Ignore Operating Condition - Area Illumination may be updated at any time.
        // We will only care that we got updated by ourselves (and are therefore Leading) OR
        // by our Trusted Peer if we are not Leading - and that's plenty good enough!

        // NOTE - this updates NO Source in the System Model - we don't track that 'cos it's pointless for this Node... See HLDM:830.
        // Either drink my own Kool-Aid; OR if I am NOT Active or Stand-Down AND I trust the sender - I Will Follow (If you walk away, walk away; Walk away, walk away)
        if ( ( sourceNetwork == HamJet::Comms::Network::LocalNetwork ) ||
             ( !LeadershipManager::IsLeading( Group::Vessel ) && (NodeTracker::FindTrusted( sourceAddress, sourceNetwork ) != nullptr) ) )
        {
            Indicator::EnableIndication( message.VesselIndicationIsEnabled );
        }
    }

    /// Handle an incoming Notification message
    /// Expected from VCUControl Nodes
    ///
    void RemoteSourceManager::HandleNotificationMessage( const AVX3Protocol::Notification& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        // NOTE: only our Peer's RemoteNotificationController will be bound, so we'll only ever trigger off our Peer
        SystemModels::AVX3::RemoteNotificationController::NotificationIsRelevantFunction isRelevant( NotificationIsRelevant );
        SystemModels::AVX3::RemoteNotificationController::UpdateRemoteNotificationList( message, pnode, sourceNetwork, true, isRelevant );
    }

    void RemoteSourceManager::HandleStationOverridesMessage( const AVX3Protocol::StationOverrides& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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


    /// Handle an incoming LeadershipStatus message
    /// Expected from THE OTHER VCUControl Node
    /// Used to disable sources from PEER VCU when it isn't Active/Standdown and isn't sending
    /// source messages
    ///
    void RemoteSourceManager::HandleLeadershipStatusMessage( const LeadershipStatus& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::RemoteController::EnableDisableLeadershipDependentSources( message, pnode );
    }

    void RemoteSourceManager::HandleUnitStatusMessage( const AVX3Protocol::UnitStatus& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Functions
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        auto* ppcuBackupControlNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUBackupControlNode>( pnode );
        auto* ppcuPropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        auto* pvcuControlNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::VesselControlUnit::VCUControlNode>( pnode );
        auto* pntuMonitorNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::NetworkTeeUnit::NTUMonitorNode>( pnode );
        if ( ppcuBackupControlNode != nullptr )
        {
            SystemModels::AVX3::BackupUnitMonitor::UpdateUnitStatusList( message, ppcuBackupControlNode, sourceNetwork );
        }
        else if ( ppcuPropulsionLineNode != nullptr )
        {
            SystemModels::AVX3::PropulsionLineUnitMonitor::UpdateUnitStatusList( message, ppcuPropulsionLineNode, sourceNetwork );
        }
        else if ( pvcuControlNode != nullptr )
        {
            SystemModels::AVX3::RemoteUnitMonitor::UpdateUnitStatusList( message, pvcuControlNode, sourceNetwork );
        }
        else if ( pntuMonitorNode != nullptr )
        {
            SystemModels::AVX3::CrossBusUnitMonitor::UpdateUnitStatusList( message, pntuMonitorNode, sourceNetwork );
        }
        else
        {
            // PENDING: Implement
        }
    }


    /// Handle an incoming ElectricalSystemErrorPage message
    /// Expected from ESIUControlInterface Nodes
    ///
    void RemoteSourceManager::HandleElectricalSystemErrorPageMessage( const ElectricalSystemErrorPage& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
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
    void RemoteSourceManager::HandleEnergyStorageSystemStatusMessage( const EnergyStorageSystemStatus& message,
                                                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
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
    void RemoteSourceManager::HandleElectricalSystemStatusMessage( const ElectricalSystemStatus& message,
                                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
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
    void RemoteSourceManager::HandleAlarmResetMessage( const AlarmReset& message,
                                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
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

    void RemoteSourceManager::Handle( const FiFiDemand& message, NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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
        SystemModels::AVX3::RemoteDemandController::Update( message, pnode, sourceNetwork, true );
    }

    void RemoteSourceManager::Handle( const FFSStatus& message, NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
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
            SystemModels::AVX3::FFSController::Update( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Manually handle our OWN Leadership State change
    /// Used to disable sources from THIS VCU when it isn't Active/Standdown and isn't sending source messages
    ///
    void RemoteSourceManager::HandleLeadershipStateChanged()
    {
        // Since we don't call HandleLeadershipStatusMessage() for this VCUControl's LeadershipStatus
        // message, MANUALLY handle the state change for the local remote demand controller instead...
        SystemModels::AVX3::Node* pnode = NodeTracker::Find( NodeTracker::LocalAddress, NodeTracker::LocalNetworkPortReference );
        auto* pcontrolNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::VesselControlUnit::VCUControlNode>( pnode );

        if ( pcontrolNode != nullptr )
        {
            // If state has changed to NOT Active or StandDown, it means it is not sending any source messages
            // and we need to disable its sources so they don't count as non-functional.
            // Enabling already enabled sources, or disabling already disabled sources has no effect
            pcontrolNode->Unit().SetSourcesEnabled( LeadershipManager::IsLeading( Group::Vessel ) );
        }
    }

    bool RemoteSourceManager::NotificationIsRelevant( HamJet::Types::AVX3Types::NotificationID id, HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode )
    {
        // All Notifications are always relevant to the VCU
        (void)id;
        (void)subCode;
        return true;
    }

}
// namespace AVX3
