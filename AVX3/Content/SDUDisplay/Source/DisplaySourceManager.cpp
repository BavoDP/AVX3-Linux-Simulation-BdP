/// The Display Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the SDUDisplay System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

//Includes
#include "HamRTime/Macros.h"

#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "DisplaySourceManager.h"

#include "SDUDisplay.h"
#include "Context.h"
#include "DisplayNotificationDatabase.h"


using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Collections;


namespace AVX3
{

    /// Handle an incoming ControlSync message
    ///
    void DisplaySourceManager::HandleControlSyncMessage( const ControlSync& message,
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
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this Unit is our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteController::UpdateControlSyncSources( message,
                    pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming AreaIllumination message
    ///
    void DisplaySourceManager::HandleAreaIlluminationMessage( const AreaIllumination& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Ignore Operating Condition - Area Illumination may be updated at any time.
        // We will only care that we get updated by a Trusted Active Leader of the Remote System - and that's plenty good enough!

        // Find the Node this came from - and check that we TRUST it...
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this is our Leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteController::UpdateAreaIllumination( message,
                    pnode, sourceNetwork, isLeader );
            // We have only added ONE AreaIlluminationLevel Source - the one for THIS Area...
            // That's the only one that will get updated, and that will cause an 'Updated' Trigger...
        }
    }

    /// Handle an incoming RemoteAvailabilityIndication message
    ///
    void DisplaySourceManager::HandleRemoteAvailabilityIndicationMessage( const RemoteAvailabilityIndication& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't care about being Operational or not!!!
        // Find the Node this came from - and check that we TRUST it...
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this is our Leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteController::UpdateRemoteAvailabilitySources( message,
                    pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming SDUDisplayStatus message
    ///
    void DisplaySourceManager::HandleSDUDisplayStatusMessage( const SDUDisplayStatus& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't care about being Operational or not!!!
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::SupportInterface::UpdateWifiAccessPoint( message, pnode, sourceNetwork );
    }

    /// Handle an incoming OperatorHMIButtonInput message
    ///
    void DisplaySourceManager::HandleOperatorHMIButtonInputMessage( const OperatorHMIButtonInput& message,
                                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Find the Node this came from and attempt to update the possible System Function
        // Important: The SDUDisplay ALWAYS updates button sources from the bound SDUConsole, even if not Operating
        // Important: The SDUDisplay ALWAYS trusts buttons from the bound SDUConsole, even if they have different System Keys
        // Note: This message can be used to update a Display Controller, Operator HMI, Shared Gearbox Input, Three Axis Control Set
        // We only care about the Display Controller here...
        SystemModels::AVX3::Node* pnode = NodeTracker::Find( sourceAddress, sourceNetwork );
        SystemModels::AVX3::DisplayController::UpdateDisplayButtonInputs( message, pnode, sourceNetwork );

        if ( OperatingConditionManager::IsOperational() )
        {
            // If we're Operational, also update AssociatedAlarmAckOrSilenceHMI *if* we trust the sender
            // *and* the Operating Position the message relates to matches ours
            const auto& context = SDUDisplay::Context();
            if ( ( message.Area == context.Local.AreaIndex ) &&
                 ( message.ControlStation == context.LocalOperatingPosition.ControlStationIndex ) &&
                 ( message.OperatingPosition == context.LocalOperatingPosition.OperatingPositionIndex ) )
            {
                // This is used for AlarmAckOrSilence inputs from associated Operating Positions
                // Find the Node this came from and attempt to update the possible System Functions
                SystemModels::AVX3::Node* ptrustedNode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
                SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI::UpdateAssociatedAlarmAckOrSilenceButtonInputs( message, ptrustedNode, sourceNetwork );
            }
        }
    }

    /// Handle an incoming HybridButtonInput message
    /// Expected from: SDUConsole, XCIUControlInterface
    void DisplaySourceManager::HandleHybridButtonInputMessage( const HybridButtonInput& message,
                                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Find the Node this came from and attempt to update the possible System Function
        // Important: The SDUDisplay ALWAYS updates button sources from the bound SDUConsole, even if not Operating
        // Important: The SDUDisplay ALWAYS trusts buttons from the bound SDUConsole, even if they have different System Keys
        // Note: This message can be used to update a Display Controller, Operator HMI, Shared Gearbox Input, Three Axis Control Set
        // We only care about the Display Controller here...
        SystemModels::AVX3::Node* pnode = NodeTracker::Find( sourceAddress, sourceNetwork );
        SystemModels::AVX3::DisplayController::UpdateDisplayButtonInputs( message, pnode, sourceNetwork );
    }

    /// Handle an incoming ControlInput message
    ///
    void DisplaySourceManager::HandleControlInputMessage( const ControlInput& message,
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
        SystemModels::AVX3::StandardControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
        SystemModels::AVX3::ThreeAxisControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
        SystemModels::AVX3::TargetedControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
    }

    /// Handle an incoming PropulsionControlFeedback message
    ///
    void DisplaySourceManager::HandlePropulsionControlFeedbackMessage( const PropulsionControlFeedback& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // PENDING: We should only get this message when either the PCU Propulsion-Line's Leader VCU or the CCU is in ControlMethod::DirectSurface
        // Should we check for this or can we assume the PCU/CCU is doing its job?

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
            SystemModels::AVX3::PropulsionLine::UpdateDirectSurfaceControlFeedback( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming PropulsionIndicationFeedback message
    ///
    void DisplaySourceManager::HandlePropulsionIndicationFeedbackMessage( const PropulsionIndicationFeedback& message,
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
            SystemModels::AVX3::PropulsionLine::UpdateIndicationFeedback( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming PropulsionVectorControlFeedback message
    ///
    void DisplaySourceManager::HandlePropulsionVectorControlFeedbackMessage( const PropulsionVectorControlFeedback& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // PENDING: We only get this message when the PCU Propulsion-Line's Leader VCU is in ControlMethod::ThrustVector.
        // Should we check for this or can we assume the PCU Propulsion-Line is doing its job?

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
            SystemModels::AVX3::PropulsionLine::UpdateVectorControlFeedback( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming RemotePropulsionDemand message
    ///
    void DisplaySourceManager::HandleRemotePropulsionDemandMessage( const RemotePropulsionDemand& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this VCU is our leader
            // NOTE that this Processor only updates the Common Sources IF we are in the correct Control Method!!!
            // I.e. Updates arriving in a RemotePropulsionVectorDemandMessage are only applied if ControlMethod is currently ThrustVector,
            // and Updates arriving in a RemotePropulsionDemandMessage are only applied if ControlMethod is currently DirectSurface.
            // This is in alignment with the decision in HLDM #207.
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteDemandController::UpdateRemoteDemandSources( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming RemotePropulsionVectorDemand message
    ///
    void DisplaySourceManager::HandleRemotePropulsionVectorDemandMessage( const RemotePropulsionVectorDemand& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this VCU is our leader
            // NOTE that this Processor only updates the Common Sources IF we are in the correct Control Method!!!
            // I.e. Updates arriving in a RemotePropulsionVectorDemandMessage are only applied if ControlMethod is currently ThrustVector,
            // and Updates arriving in a RemotePropulsionDemandMessage are only applied if ControlMethod is currently DirectSurface.
            // This is in alignment with the decision in HLDM #207.
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteDemandController::UpdateRemoteDemandSources( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming LinearPropulsionLineOutput message
    ///
    void DisplaySourceManager::HandlePropulsionLineOutputMessage( const LinearPropulsionLineOutput& message,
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
            SystemModels::AVX3::PropulsionOutputController::UpdatePropulsionOutput( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming PowertrainOutput message
    ///
    void DisplaySourceManager::Handle( const PowertrainOutput& message,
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
            SystemModels::AVX3::PropulsionOutputController::Update( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming PropulsionLineStatus message
    ///
    void DisplaySourceManager::HandlePropulsionLineStatusMessage( const PropulsionLineStatus& message,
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
            SystemModels::AVX3::PropulsionLine::UpdatePropulsionLineMode( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming JetOilStatus message
    ///
    void DisplaySourceManager::HandleJetOilStatusMessage( const JetOilStatus& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from - the 'Update' function will do the rest...
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::JetSteering::UpdateJetOilSensors( message, pnode, sourceNetwork );
        SystemModels::AVX3::JetReverse::UpdateJetOilSensors( message, pnode, sourceNetwork );
    }

    /// Handle an incoming Notification message
    ///
    void DisplaySourceManager::HandleNotificationMessage( const Notification& message,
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
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this Unit is our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteNotificationController::NotificationIsRelevantFunction isRelevant( NotificationIsRelevant );
            SystemModels::AVX3::RemoteNotificationController::UpdateRemoteNotificationList( message,
                    pnode, sourceNetwork, isLeader, isRelevant );
        }
    }

    /// Handle an incoming AutopilotFeedback message
    ///
    void DisplaySourceManager::HandleAutopilotFeedbackMessage( const AutopilotFeedback& message,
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
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this VCU is our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::AutopilotController::UpdateAutopilotFeedbackSources( message,
                    pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming VesselVelocityFeedback message
    ///
    void DisplaySourceManager::HandleVesselVelocityFeedbackMessage( const VesselVelocityFeedback& message,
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
        SystemModels::AVX3::AdvancedController::UpdateHeadingAndVelocityFeedback( message, pnode, sourceNetwork );
    }

    /// Handle an incoming GPSStatus message
    ///
    void DisplaySourceManager::HandleGPSStatusMessage( const GPSStatus& message,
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
        SystemModels::AVX3::AdvancedController::UpdateGPSStatus( message, pnode, sourceNetwork );
    }

    /// Handle an incoming AdvancedControlsSetpointStatus message
    ///
    void DisplaySourceManager::HandleAdvancedControlsSetpointStatusMessage( const AdvancedControlsSetpointStatus& message,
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
        SystemModels::AVX3::AdvancedController::UpdateAdvancedControlSetpointStatus( message, pnode, sourceNetwork );
    }

    /// Handle an incoming VesselStatus message
    ///
    void DisplaySourceManager::HandleVesselStatusMessage( const VesselStatus& message,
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
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this Unit is our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteController::UpdateVesselStatusSources( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming StationOverrides message
    ///
    void DisplaySourceManager::HandleStationOverridesMessage( const StationOverrides& message,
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
        // In the SDUDisplay we only care about Three-Axis Gain - which can be overridden by Three-Axis Control Sets...
        SystemModels::AVX3::ThreeAxisControlSet::UpdateStationOverrides( message, pnode, sourceNetwork );
    }


    /// Handle an incoming LeadershipStatus message
    /// Used to enable/disable sources
    ///
    void DisplaySourceManager::HandleLeadershipStatusMessage( const LeadershipStatus& message,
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
        SystemModels::AVX3::RemoteController::EnableDisableLeadershipDependentSources( message, pnode );
    }

    /// Handle an incoming JetFeedback message
    ///
    void DisplaySourceManager::HandleJetFeedbackMessage( const LinearJetFeedback& message,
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
        SystemModels::AVX3::JetSteering::UpdateJetFeedbackSources( message, pnode, sourceNetwork );
        SystemModels::AVX3::JetReverse::UpdateJetFeedbackSources( message, pnode, sourceNetwork );
    }

    void DisplaySourceManager::HandleVesselControlStatusMessage( const HamJet::Protocols::AVX3Protocol::VesselControlStatus& message,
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
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this Unit is our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteDemandController::UpdateRemoteBackupOpenLoopControlSources( message, pnode, sourceNetwork, isLeader );
        }
    }

    void DisplaySourceManager::HandleEnergyStorageSystemStatusMessage( const EnergyStorageSystemStatus& message,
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

    void DisplaySourceManager::HandleElectricalSystemStatusMessage( const ElectricalSystemStatus& message,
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

    void DisplaySourceManager::HandleElectricalSystemCountersMessage( const ElectricalSystemCounters& message,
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

    void DisplaySourceManager::HandleElectricMachineFeedbackMessage( const ElectricMachineFeedback& message,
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
        SystemModels::AVX3::ElectricMachineInterface::UpdateElectricMachineFeedbackSources( message, pnode, sourceNetwork );
    }

    /// Handle an incoming PropulsionControlResponse message
    ///
    void DisplaySourceManager::HandlePropulsionControlResponseMessage( const PropulsionControlResponse& message,
                                                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND determine Leadership for 'pullTrigger'
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if( pnode != nullptr )
        {
            bool isLeader = NodeTracker::IsPropulsionLineLeader( pnode );
            SystemModels::AVX3::PropulsionOutputController::UpdatePropulsionControlResponse( message, pnode, sourceNetwork, isLeader );
        }
    }

    void DisplaySourceManager::Handle( const FFSStatus& message,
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
            SystemModels::AVX3::FFSController::Update( message, pnode, sourceNetwork, isLeader );
        }
    }


    /// Handle an incoming ElectricMachineOutput message
    ///
    void DisplaySourceManager::HandleElectricMachineOutputMessage( const ElectricMachineOutput& message,
                                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND check it was a PCUPropulsionLineNode (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            bool isLeader = NodeTracker::IsPropulsionLineLeader( pnode );
            SystemModels::AVX3::PropulsionOutputController::UpdateElectricMachineOutput( message, pnode, sourceNetwork, isLeader );
        }
    }

    void DisplaySourceManager::HandlePropulsionLineCountersMessage( const PropulsionLineCounters& message,
                                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND check it was a PCUPropulsionLineNode (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            bool isLeader = NodeTracker::IsPropulsionLineLeader( pnode );
            SystemModels::AVX3::PropulsionLine::UpdatePropulsionLineCounters( message, pnode, sourceNetwork, isLeader );
        }

    }

    bool DisplaySourceManager::NotificationIsRelevant( NotificationID id, SystemModels::AVX3::NotificationSubCode subCode )
    {
        bool subCodeIndicatesRelevancy = false;
        bool relevant = true;
        if ( id == NotificationID::None )
        {
            return true;
        }
        else if ( id == NotificationID::TooManyNotifications )
        {
            // Don't need to ever show anything for this one
            return false;
        }
        else if ( !StaticMap<NotificationID, bool>::ContainsKey( NotificationDatabase::FilterOnSubCodeMap,
                                                                 NUM_ELEMS( NotificationDatabase::FilterOnSubCodeMap ), id ) )
        {
            // Notification missing from relevancy map
            _DEBUG_ASSERT_( false );
            // Default to relevant
        }
        else
        {
            subCodeIndicatesRelevancy = StaticMap<NotificationID, bool>::Find( NotificationDatabase::FilterOnSubCodeMap,
                                                                               NUM_ELEMS( NotificationDatabase::FilterOnSubCodeMap ), id, false );
        }
        if ( subCodeIndicatesRelevancy )
        {
            relevant = ( ( Context::IsBoundToOperatingPosition() ) &&
                         ( Context::AreaIndex() == subCode.AreaIndex ) &&
                         ( Context::ControlStationIndex() == subCode.ControlStationIndex ) &&
                         ( Context::OperatingPositionIndex() == subCode.OperatingPositionIndex ) );
        }

        return relevant;
    }

}
