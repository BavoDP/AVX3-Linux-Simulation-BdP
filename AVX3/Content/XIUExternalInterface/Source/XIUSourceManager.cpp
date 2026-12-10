/// The XIU Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the XIUExternalInterface System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "XIUSourceManager.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;


namespace AVX3
{

    /// Handle an incoming PropulsionIndicationFeedback message
    ///
    void XIUSourceManager::HandlePropulsionIndicationFeedbackMessage( const PropulsionIndicationFeedback& message,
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

    /// Handle an incoming PropulsionControlFeedback message
    ///
    void XIUSourceManager::HandlePropulsionControlFeedbackMessage( const PropulsionControlFeedback& message,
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
            // We're actually only interested in the Common Control Feedback...
            SystemModels::AVX3::PropulsionLine::UpdateDirectSurfaceControlFeedback( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming PropulsionVectorControlFeedback message
    ///
    void XIUSourceManager::HandlePropulsionVectorControlFeedbackMessage( const PropulsionVectorControlFeedback& message,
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
            // We're actually only interested in the Common Control Feedback...
            SystemModels::AVX3::PropulsionLine::UpdateVectorControlFeedback( message, pnode, sourceNetwork, isLeader );
        }
    }

    void XIUSourceManager::HandlePropulsionLineOutputMessage( const LinearPropulsionLineOutput& message,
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

    /// Handle an incoming ControlSync message
    ///
    void XIUSourceManager::HandleControlSyncMessage( const ControlSync& message,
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
            SystemModels::AVX3::RemoteController::UpdateControlSyncSources( message,
                    pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming PropulsionLineStatus message
    ///
    void XIUSourceManager::HandlePropulsionLineStatusMessage( const PropulsionLineStatus& message,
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
    void XIUSourceManager::HandleJetOilStatusMessage( const JetOilStatus& message,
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
        SystemModels::AVX3::JetReverse::UpdateJetOilSensors( message, pnode, sourceNetwork );
    }

    /// Handle an incoming SupplyStatus message
    ///
    void XIUSourceManager::HandleSupplyStatusMessage( const SupplyStatus& message,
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

    /// Handle an incoming LeadershipStatus message
    /// Used to enable/disable sources
    ///
    void XIUSourceManager::HandleLeadershipStatusMessage( const LeadershipStatus& message,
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

}
