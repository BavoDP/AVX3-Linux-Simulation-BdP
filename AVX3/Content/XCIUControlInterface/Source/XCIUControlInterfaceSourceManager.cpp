/// The XCIUControlInterface Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the XCIUControl System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "XCPAlarmManager.h"
#include "XCIUControlInterfaceSourceManager.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;


namespace AVX3
{
    /// Handle an incoming JetFeedback message
    ///
    void XCIUControlInterfaceSourceManager::HandleJetFeedbackMessage( const LinearJetFeedback& message,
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
        // We're only interested in Reverse Linear Feedback... Don't care about Steering
        SystemModels::AVX3::JetReverse::UpdateJetFeedbackSources( message, pnode, sourceNetwork );
    }

    /// Handle an incoming PropulsionControlFeedback message
    ///
    void XCIUControlInterfaceSourceManager::HandlePropulsionControlFeedbackMessage( const PropulsionControlFeedback& message,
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

    /// Handle an incoming PropulsionVectorControlFeedback message
    ///
    void XCIUControlInterfaceSourceManager::HandlePropulsionVectorControlFeedbackMessage( const PropulsionVectorControlFeedback& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // PENDING: We should only get this message when either the PCU Propulsion-Line's Leader VCU or the CCU is in ControlMethod::ThrustVector.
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

    /// Handle an incoming PropulsionIndicationFeedback message
    ///
    void XCIUControlInterfaceSourceManager::HandlePropulsionIndicationFeedbackMessage( const PropulsionIndicationFeedback& message,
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

    /// Handle an incoming LinearPropulsionLineOutput message
    ///
    void XCIUControlInterfaceSourceManager::HandlePropulsionLineOutputMessage( const LinearPropulsionLineOutput& message,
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
    void XCIUControlInterfaceSourceManager::Handle( const PowertrainOutput& message,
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

    /// Handle an incoming ExternalHybridOutput message
    ///
    void XCIUControlInterfaceSourceManager::HandleExternalHybridOutputMessage( const ExternalHybridOutput& message,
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
            SystemModels::AVX3::PropulsionOutputController::UpdateExternalHybridOutput( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming ControlSync message
    ///
    void XCIUControlInterfaceSourceManager::HandleControlSyncMessage( const ControlSync& message,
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
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteController::UpdateControlSyncSources( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming RemoteAvailabilityIndication message
    ///
    void XCIUControlInterfaceSourceManager::HandleRemoteAvailabilityIndicationMessage( const RemoteAvailabilityIndication& message,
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
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteController::UpdateRemoteAvailabilitySources( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming Notification message
    ///
    void XCIUControlInterfaceSourceManager::HandleNotificationMessage( const Notification& message,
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
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteNotificationController::NotificationIsRelevantFunction isRelevant( NotificationIsRelevant );
            SystemModels::AVX3::RemoteNotificationController::UpdateRemoteNotificationList( message, pnode, sourceNetwork, isLeader, isRelevant );
        }
    }

    /// Handle an incoming PropulsionLineStatus message
    ///
    void XCIUControlInterfaceSourceManager::HandlePropulsionLineStatusMessage( const PropulsionLineStatus& message,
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
    void XCIUControlInterfaceSourceManager::HandleJetOilStatusMessage( const JetOilStatus& message,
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
        SystemModels::AVX3::JetSteering::UpdateJetOilSensors( message, pnode, sourceNetwork );
        SystemModels::AVX3::JetReverse::UpdateJetOilSensors( message, pnode, sourceNetwork );
    }

    /// Handle an incoming SupplyStatus message
    ///
    void XCIUControlInterfaceSourceManager::HandleSupplyStatusMessage( const SupplyStatus& message,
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
            SystemModels::AVX3::PropulsionLine::UpdateSupplyABStatus( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming AutopilotInput message
    /// Expected from SDUAPI Nodes
    ///
    void XCIUControlInterfaceSourceManager::HandleAutopilotInputMessage( const AutopilotInput& message,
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
        SystemModels::AVX3::Autopilot::UpdateAutopilotInputs( message, pnode, sourceNetwork );
    }

    /// Handle an incoming AutopilotFeedback message
    /// Expected from VCUControl Nodes
    ///
    void XCIUControlInterfaceSourceManager::HandleAutopilotFeedbackMessage( const AutopilotFeedback& message,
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
        // ALWAYS call the Processor as 'Leader', and so we ALWAYS pull the Triggers - regardless of Leadership
        // The Handling classes need to Synchronise between Leaders
        SystemModels::AVX3::AutopilotController::UpdateAutopilotFeedbackSources( message, pnode, sourceNetwork, true );
    }

    /// Handle an incoming AdvancedControlsSetpointStatus message
    ///
    void XCIUControlInterfaceSourceManager::HandleAdvancedControlsSetpointStatusMessage( const AdvancedControlsSetpointStatus& message,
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

    /// Handle an incoming GPSStatus message
    ///
    void XCIUControlInterfaceSourceManager::HandleGPSStatusMessage( const GPSStatus& message,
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

    /// Handle an incoming NorthEastVelocity message
    ///
    void XCIUControlInterfaceSourceManager::HandleNorthEastVelocityMessage( const NorthEastVelocity& message,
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
        SystemModels::AVX3::AdvancedController::UpdateGPSDynamics( message, pnode, sourceNetwork );
    }

    /// Handle an incoming VesselVelocityFeedback message
    ///
    void XCIUControlInterfaceSourceManager::HandleVesselVelocityFeedbackMessage( const VesselVelocityFeedback& message,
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

    /// Handle an incoming GeographicCoordinates message
    ///
    void XCIUControlInterfaceSourceManager::HandleGeographicCoordinatesMessage( const GeographicCoordinates& message,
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
        SystemModels::AVX3::AdvancedController::UpdateGPSPosition( message, pnode, sourceNetwork );
    }

    /// Handle an incoming ControlInput message
    ///
    void XCIUControlInterfaceSourceManager::HandleControlInputMessage( const ControlInput& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Functions
        // Note: We only care about the Standard and Three-Axis Control Sets here - it's for Operator Position Feedback reporting...
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::StandardControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
        SystemModels::AVX3::ThreeAxisControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
    }


    /// Handle an incoming LeadershipStatus message
    /// Used to enable/disable sources
    ///
    void XCIUControlInterfaceSourceManager::HandleLeadershipStatusMessage( const LeadershipStatus& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::RemoteController::EnableDisableLeadershipDependentSources( message, pnode );
    }


    void XCIUControlInterfaceSourceManager::HandleIndicatedNotificationMessage( const IndicatedNotification& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::NotificationIndicator::Update( message, pnode, sourceNetwork );
    }

    void XCIUControlInterfaceSourceManager::HandleElectricalSystemErrorPageMessage( const ElectricalSystemErrorPage& message,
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

    void XCIUControlInterfaceSourceManager::HandleEnergyStorageSystemStatusMessage( const EnergyStorageSystemStatus& message,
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

    void XCIUControlInterfaceSourceManager::HandlePropulsionLineErrorPageMessage( const PropulsionLineErrorPage& message,
        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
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

    bool XCIUControlInterfaceSourceManager::NotificationIsRelevant( NotificationID id, SystemModels::AVX3::NotificationSubCode subCode )
    {
        // ONLY Alarm and Warning Notifications are relevant to the XCIU.
        // To determine this we need to put through a Notification Database...
        (void)subCode;
        // This is an indexing function - not a search. So it is O(1) (constant time) - so there is a saving in doing it now rather than
        // all the way down in the XCPAlarmManager...
        if ( auto* pdata = XCPAlarmManager::NotificationDatabase().GetNotification( id ); pdata != nullptr )
        {
            return ( pdata->Level() == NotificationData::NotificationLevel::Alarm ) ||
                   ( pdata->Level() == NotificationData::NotificationLevel::Warning );
        }
        return false;
    }

}
// namespace AVX3
