/// The Backup Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the PCUBackupControl System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "PCUBackupControl.h"
#include "BackupSourceManager.h"
#include "Generated/NetworkMap.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Comms::Network;


namespace AVX3
{
    void BackupSourceManager::HandleBackupButtonInputMessage( const BackupButtonInput& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Ignore if this didn't come from the Backup Network - we will only see these on other Networks in a fault condition
        if ( NetworkStack::NetworkReference( NetworkPortID::BackupNetwork ) != sourceNetwork )
        {
            return;
        }
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            SystemModels::AVX3::BackupControlSet::UpdateBackupInputSources( message,
                pnode, sourceNetwork );
        }
    }

    void BackupSourceManager::HandleControlSyncMessage( const ControlSync& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from AND check it was a VCUControl (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        auto* pcontrolNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::VesselControlUnit::VCUControlNode>( pnode );
        if ( pcontrolNode != nullptr )
        {
            // ONLY pull Trigger if this VCU is the Active Leader of the Remote System
            SystemModels::AVX3::RemoteController::UpdateControlSyncSources( message,
                pnode, sourceNetwork, pcontrolNode->Unit().NodeIsLatchedLeader( pcontrolNode ) );
        }
    }

    void BackupSourceManager::HandleAreaIlluminationMessage( const AreaIllumination& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Ignore Operating Condition - Area Illumination may be updated at any time.
        // We will only accept updates by a Trusted Active Leader of the Remote System - and that's plenty good enough!

        // Find the Node this came from AND check it was a VCUControl (so we can determine Leadership for 'pullTrigger')
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        auto* pcontrolNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::VesselControlUnit::VCUControlNode>( pnode );
        if ( pcontrolNode != nullptr )
        {
            // ONLY pull Trigger if this VCU is the Active Leader of the Remote System
            SystemModels::AVX3::RemoteController::UpdateAreaIllumination( message,
                pnode, sourceNetwork, pcontrolNode->Unit().NodeIsLatchedLeader( pcontrolNode ) );
        }
    }

    void BackupSourceManager::HandlePropulsionLineStatusMessage( const PropulsionLineStatus& message,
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
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::PropulsionLine::UpdatePropulsionLineMode( message, pnode, sourceNetwork, isLeader );
        }
    }

    void BackupSourceManager::HandlePropulsionIndicationFeedbackMessage( const PropulsionIndicationFeedback& message,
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
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::PropulsionLine::UpdateIndicationFeedback( message,
                pnode, sourceNetwork, isLeader );
        }
    }

    void BackupSourceManager::HandlePropulsionControlFeedbackMessage( const PropulsionControlFeedback& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // PENDING: We only get this message when the PCU Propulsion-Line's Leader VCU is in ControlMethod::DirectSurface.
        // Should we check for this or can we assume the PCU Propulsion-Line is doing its job?

        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::PropulsionLine::UpdateDirectSurfaceControlFeedback( message,
                pnode, sourceNetwork, isLeader );
        }
    }

    void BackupSourceManager::HandlePropulsionVectorControlFeedbackMessage( const PropulsionVectorControlFeedback& message,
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
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::PropulsionLine::UpdateVectorControlFeedback( message,
                pnode, sourceNetwork, isLeader );
        }
    }

    void BackupSourceManager::Handle( const PowertrainOutput& message,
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
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::PropulsionOutputController::Update( message, pnode, sourceNetwork, isLeader );
        }
    }

    void BackupSourceManager::HandleBackupErrorPageMessage( const BackupErrorPage& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Find the Node this came from (we should be the only one Bound and Trusted!)
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr && MembershipManager::IsLeader( pnode->BaseUnit() ) )
        {
            SystemModels::AVX3::PropulsionErrorController::UpdateBackupErrorList( message,
                pnode, sourceNetwork );
        }
    }

    /// Used for Propulsion Line Error tracking.
    ///
    void BackupSourceManager::HandlePropulsionLineErrorPageMessage( const PropulsionLineErrorPage& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::PropulsionErrorController::UpdatePropulsionLineErrorList( message,
                pnode, sourceNetwork, isLeader );
        }
    }


    /// Used to disable sources from VCUs that aren't Active/Standdown and aren't sending source messages.
    ///
    void BackupSourceManager::HandleLeadershipStatusMessage( const LeadershipStatus& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if (!OperatingConditionManager::IsOperational())
        {
            return;
        }
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::RemoteController::EnableDisableLeadershipDependentSources( message, pnode );
    }
}
