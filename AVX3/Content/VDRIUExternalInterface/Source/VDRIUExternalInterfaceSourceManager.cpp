/// The VDRIUExternalInterface Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the VDRIUExternal System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "VDRIUExternalInterfaceSourceManager.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Comms::Network;


namespace AVX3
{

    /// Handle an incoming PropulsionIndicationFeedback message
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const PropulsionIndicationFeedback& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND determine Leadership for 'pullTrigger'
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            PropulsionLine::UpdateIndicationFeedback( message, pnode, sourceNetwork,
                                                      NodeTracker::IsPropulsionLineLeader( pnode ) );
        }
    }

    /// Handle an incoming PropulsionControlFeedback message
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const PropulsionControlFeedback& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND determine Leadership for 'pullTrigger'
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            // We're actually only interested in the Common Control Feedback...
            PropulsionLine::UpdateDirectSurfaceControlFeedback( message, pnode, sourceNetwork,
                                                                NodeTracker::IsPropulsionLineLeader( pnode ) );
        }
    }

    /// Handle an incoming PropulsionVectorControlFeedback message
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const PropulsionVectorControlFeedback& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // PENDING: We should only get this message when either the PCU Propulsion-Line's Leader VCU or the CCU is in ControlMethod::ThrustVector.
        // Should we check for this or can we assume the PCU Propulsion-Line is doing its job?

        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND determine Leadership for 'pullTrigger'
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            // We're actually only interested in the Common Control Feedback...
            PropulsionLine::UpdateVectorControlFeedback( message, pnode, sourceNetwork,
                                                         NodeTracker::IsPropulsionLineLeader( pnode ) );
        }
    }

    /// Handle an incoming ControlSync message
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const ControlSync& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            RemoteController::UpdateControlSyncSources( message, pnode, sourceNetwork,
                                                        MembershipManager::IsLeader( pnode->BaseUnit() ) );
        }
    }

    /// Handle an incoming PropulsionLineStatus message
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const PropulsionLineStatus& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND determine Leadership for 'pullTrigger'
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            PropulsionLine::UpdatePropulsionLineMode( message, pnode, sourceNetwork,
                                                      NodeTracker::IsPropulsionLineLeader( pnode ) );
        }
    }

    /// Handle an incoming JetOilStatus message
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const JetOilStatus& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from - the 'Update' function will do the rest...
        auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        JetSteering::UpdateJetOilSensors( message, pnode, sourceNetwork );
        JetReverse::UpdateJetOilSensors( message, pnode, sourceNetwork );
    }

    /// Handle an incoming SupplyStatus message
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const SupplyStatus& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND determine Leadership for 'pullTrigger'
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            PropulsionLine::UpdateSupplyABStatus( message, pnode, sourceNetwork,
                                                  NodeTracker::IsPropulsionLineLeader( pnode ) );
        }
    }

    /// Handle an incoming LeadershipStatus message
    /// Used to enable/disable sources
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const LeadershipStatus& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        RemoteController::EnableDisableLeadershipDependentSources( message, pnode );
    }

    /// Handle an incoming RemotePropulsionDemand message
    /// Expected from VCUControl Nodes
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const RemotePropulsionDemand& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            // ONLY pull Trigger if this is from our leader
            RemoteDemandController::UpdateRemoteDemandSources( message, pnode, sourceNetwork, MembershipManager::IsLeader( pnode->BaseUnit() ) );
        }

    }

    /// Handle an incoming RemotePropulsionVectorDemand message
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const RemotePropulsionVectorDemand& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            // ONLY pull Trigger if this is from our leader
            RemoteDemandController::UpdateRemoteDemandSources( message, pnode, sourceNetwork, MembershipManager::IsLeader( pnode->BaseUnit() ) );
        }
    }

    /// Handle an incoming Notification message
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const Notification& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            // ONLY pull Trigger if this VCU is our leader
            RemoteNotificationController::NotificationIsRelevantFunction isRelevant( NotificationIsRelevant );
            RemoteNotificationController::UpdateRemoteNotificationList( message, pnode, sourceNetwork,
                                                                        MembershipManager::IsLeader( pnode->BaseUnit() ), isRelevant );
        }
    }

    /// Handle an incoming PropulsionLineOutput message
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const LinearPropulsionLineOutput& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND determine Leadership for 'pullTrigger'
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            PropulsionOutputController::UpdatePropulsionOutput( message, pnode, sourceNetwork,
                                                                NodeTracker::IsPropulsionLineLeader( pnode ) );
        }
    }

    /// Handle an incoming PropulsionControlResponse message
    /// Expected from PCUPropulsionLine/CCUControl Nodes
    ///
    void VDRIUExternalInterfaceSourceManager::Handle( const PropulsionControlResponse& message,
            NetworkPortReference sourceNetwork,
            Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND determine Leadership for 'pullTrigger'
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            PropulsionOutputController::UpdatePropulsionControlResponse( message, pnode, sourceNetwork,
                                                                         NodeTracker::IsPropulsionLineLeader( pnode ) );
        }
    }

    void VDRIUExternalInterfaceSourceManager::Handle( const PropulsionLineErrorPage& message,
                                                      NetworkPortReference sourceNetwork,
                                                      Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND determine Leadership for 'pullTrigger'
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            PropulsionErrorController::UpdatePropulsionLineErrorList( message, pnode, sourceNetwork,
                                                                      NodeTracker::IsPropulsionLineLeader( pnode ) );
        }
    }

    void VDRIUExternalInterfaceSourceManager::Handle( const FFSStatus& message,
                                                      NetworkPortReference sourceNetwork,
                                                      Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND determine Leadership for 'pullTrigger'
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            FFSController::Update( message, pnode, sourceNetwork, NodeTracker::IsPropulsionLineLeader( pnode ) );
        }
    }

    void VDRIUExternalInterfaceSourceManager::Handle( const FiFiDemand& message,
                                                      NetworkPortReference sourceNetwork,
                                                      Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from.
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            // ONLY pull Trigger if this is from our leader
            RemoteDemandController::Update( message, pnode, sourceNetwork, MembershipManager::IsLeader( pnode->BaseUnit() ) );
        }
    }

    bool VDRIUExternalInterfaceSourceManager::NotificationIsRelevant( AVX3Types::NotificationID id, NotificationSubCode subCode )
    {
        // All Notifications are always relevant to the VDRIU
        ( void )id;
        ( void )subCode;
        return true;
    }

}
