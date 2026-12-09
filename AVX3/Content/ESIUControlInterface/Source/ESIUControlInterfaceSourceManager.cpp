/// The ESIUControlInterface Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the ESIUControl System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "ControlSyncClient.h"

#include "ESIUControlInterfaceSourceManager.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;

using namespace HamJet::Comms;
using namespace HamJet::Protocols;

namespace
{
    template<typename PG>
    void HandlePropulsionLinePG( const PG& message,
                                 Network::NetworkPortReference sourceNetwork,
                                 ISO11783Protocol::Address sourceAddress,
                                 void( *UpdateSources )( const PG&, SystemModels::AVX3::Node*, Network::NetworkPortReference, bool ))
    {
        // Don't update anything if not Operational
        if ( !AVX3::OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND check it was a PCUPropulsionLineNode (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            bool isLeader = NodeTracker::IsPropulsionLineLeader( pnode );
            _TRACE_ASSERT_( UpdateSources != nullptr );
            UpdateSources( message, pnode, sourceNetwork, isLeader );
        }
    }
}

namespace AVX3
{
    /// Handle an incoming PropulsionControlResponse message
    ///
    void ESIUControlInterfaceSourceManager::HandlePropulsionControlResponseMessage( const PropulsionControlResponse& message,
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

    /// Handle an incoming ElectricMachineOutput message
    ///
    void ESIUControlInterfaceSourceManager::HandleElectricMachineOutputMessage( const ElectricMachineOutput& message,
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

    /// Handle an incoming HybridModeLimits message
    ///
    void ESIUControlInterfaceSourceManager::HandleHybridModeLimits( const HybridModeLimits& message,
                                                                    Network::NetworkPortReference sourceNetwork,
                                                                    ISO11783Protocol::Address sourceAddress )
    {
        HandlePropulsionLinePG<HybridModeLimits>( message,
                                                  sourceNetwork,
                                                  sourceAddress,
                                                  SystemModels::AVX3::PropulsionOutputController::UpdateHybridModeLimits );
    }

    /// Handle an incoming HybridModeLimits message
    ///
    void ESIUControlInterfaceSourceManager::HandlePowertrainLimits( const PowertrainLimits& message,
                                                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        HandlePropulsionLinePG<PowertrainLimits>( message,
                                                  sourceNetwork,
                                                  sourceAddress,
                                                  SystemModels::AVX3::PropulsionOutputController::UpdatePowertrainLimits );
    }

    /// Handle an incoming ControlSync message
    ///
    void ESIUControlInterfaceSourceManager::HandleControlSyncMessage( const ControlSync& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't care what Operating Condition we're in - all this does is synchronise...
        // We actually only use this for the Sync Count and the generation of Feedback Sync Trigger!

        // Find the Node this came from
        if ( const auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            // Only pull the Trigger if this Node is our most recently Latched Leader
            if ( MembershipManager::IsLastLatchedLeader( pnode->NodeGUID() ) )
            {
                ControlSyncClient::Synchronise( message.Count );
            }
        }

        // Find the Node this came from
        if ( const auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
            pnode != nullptr )
        {
            // Only pull the Trigger if this Node is our most recently Latched Leader
            if ( MembershipManager::IsLastLatchedLeader( pnode->NodeGUID() ) )
            {
                ControlSyncClient::Synchronise( message.Count );
            }
        }
    }

    void ESIUControlInterfaceSourceManager::Handle( const PropulsionControlSync& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't care what Operating Condition we're in - all this does is synchronise...

        // Find the Node this came from
        if ( const auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            // Only pull the Trigger if this Node is our most recently Latched Leader
            if ( MembershipManager::IsLastLatchedLeader( pnode->NodeGUID() ) )
            {
                ControlSyncClient::Synchronise( message.Count );
            }
        }
    }

    /// Handle an incoming LeadershipStatus message
    /// Used to enable/disable sources
    ///
    void ESIUControlInterfaceSourceManager::HandleLeadershipStatusMessage( const LeadershipStatus& message,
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

    /// Handle an incoming ElectricalSystemErrorPage message
    /// Expected from ESIUControlInterface Nodes
    ///
    void ESIUControlInterfaceSourceManager::HandleElectricalSystemErrorPageMessage( const ElectricalSystemErrorPage& message,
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

    /// Handle an incoming RemoteElectricalSystemDemand message
    ///
    void ESIUControlInterfaceSourceManager::HandleRemoteElectricalSystemDemand( const RemoteElectricalSystemDemand& message,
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
            // ONLY pull Trigger if this node is our leader (may be either a RemoteController or a PropulsionLine)
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );

            SystemModels::AVX3::ElectricalSystemController::UpdateElectricalSystemDemandSources( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming ElectricalSystemOperation message
    ///
    void ESIUControlInterfaceSourceManager::HandleElectricalSystemOperation( const ElectricalSystemOperation& message,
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
            // ONLY pull Trigger if this node is our leader (may be either a RemoteController or a PropulsionLine)
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );

            SystemModels::AVX3::ElectricalSystemController::UpdateElectricalSystemOperationSources( message, pnode, sourceNetwork, isLeader );
        }
    }

    void ESIUControlInterfaceSourceManager::HandlePropulsionControlFeedbackMessage( const PropulsionControlFeedback& message,
                                                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            bool isLeader = NodeTracker::IsPropulsionLineLeader( pnode );
            SystemModels::AVX3::PropulsionLine::UpdateDirectSurfaceControlFeedback( message, pnode, sourceNetwork, isLeader );
        }
    }

    void ESIUControlInterfaceSourceManager::HandlePropulsionVectorControlFeedbackMessage( const PropulsionVectorControlFeedback& message,
                                                                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            bool isLeader = NodeTracker::IsPropulsionLineLeader( pnode );
            SystemModels::AVX3::PropulsionLine::UpdateVectorControlFeedback( message, pnode, sourceNetwork, isLeader );
        }
    }

    void ESIUControlInterfaceSourceManager::HandlePropulsionLineStatus( const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message,
                                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            bool isLeader = NodeTracker::IsPropulsionLineLeader( pnode );
            SystemModels::AVX3::PropulsionLine::UpdatePropulsionLineMode( message, pnode, sourceNetwork, isLeader );
        }
    }

    void ESIUControlInterfaceSourceManager::HandlePropulsionIndicationFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionIndicationFeedback& message,
                                                                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        bool isLeader = NodeTracker::IsPropulsionLineLeader( pnode );
        SystemModels::AVX3::PropulsionLine::UpdateIndicationFeedback( message, pnode, sourceNetwork, isLeader );
    }
}
