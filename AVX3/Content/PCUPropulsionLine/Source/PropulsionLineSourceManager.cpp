/// The PropulsionLine Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the PCUPropulsionLine System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

//Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "LeadershipManager.h"
#include "OperatingConditionManager.h"
#include "ControlSyncClient.h"
#include "Context.h"

#include "PCUPropulsionLine.h"
#include "PropulsionLineSourceManager.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;


namespace AVX3
{

    void PropulsionLineSourceManager::HandleBackupPropulsionDemandMessage( const BackupPropulsionDemand& message,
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
            SystemModels::AVX3::BackupDemandController::UpdateBackupPropulsionDemand( message,
                                                                                      pnode, sourceNetwork );

            SystemModels::AVX3::RemoteDemandController::UpdateBackupPropulsionDemandSources( message, pnode, sourceNetwork, true );
        }
    }

    void PropulsionLineSourceManager::HandleRemotePropulsionDemandMessage( const RemotePropulsionDemand& message,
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
            // Only update Remote Demands for our Local Location - we can get away with this as
            // the RemoteDemandController Sources for other Locations will stay at "Never Seen"
            // and won't actually expire...
            if ( HamJet::Types::IsValid( message.Location ) &&  Context::PropulsionLineLocation() == message.Location )
            {
                // ONLY pull Trigger if this VCU is our leader
                bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
                SystemModels::AVX3::RemoteDemandController::UpdateRemoteDemandSources( message,
                    pnode, sourceNetwork, isLeader );
            }
        }
    }

    void PropulsionLineSourceManager::HandleRemotePropulsionVectorDemandMessage( const RemotePropulsionVectorDemand& message,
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
            // Only update Remote Demands for our Local Location - we can get away with this as
            // the RemoteDemandController Sources for other Locations will stay at "Never Seen"
            // and won't actually expire...
            if ( HamJet::Types::IsValid( message.Location ) && Context::PropulsionLineLocation() == message.Location )
            {
                // ONLY pull Trigger if this VCU is our leader
                bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
                SystemModels::AVX3::RemoteDemandController::UpdateRemoteDemandSources( message,
                    pnode, sourceNetwork, isLeader );
            }
        }
    }

    void PropulsionLineSourceManager::HandleLocalPropulsionDemandMessage( const LocalPropulsionDemand& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Normally, there would be an IsOperational() check here, however, when a PLine is placed in local, the LCU sends LocalPropulsionDemands
        // with RequestingLocal=true, and the PCU will then follow the LCUs Overridden and Stopped states. The LCU can then stop the PLine, and
        // perform a JetSetup, so we allow the LocalDemandController::UpdateLocalPropulsionDemand() here ...

        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // Only the LocalDemandController for the Propulsion-Line we care about is bound
            // So there is no need to check Location here...
            SystemModels::AVX3::LocalDemandController::UpdateLocalPropulsionDemand( message,
                pnode, sourceNetwork );
        }
    }


    void PropulsionLineSourceManager::HandlePropulsionLineOutputMessage( const LinearPropulsionLineOutput& message,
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
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            // Only the Propulsion-Line we care about is bound
            // So there is no need to check Location here...

            // The Latched Source should be the Latched Leader but check anyway
            // If it's not there's no point triggering on a stale value, just wait for it to Expire and switch to the Deputy
            SystemModels::AVX3::PropulsionOutputController::UpdatePropulsionOutput( message,
                pnode, sourceNetwork, ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode ) );
        }
    }

    void PropulsionLineSourceManager::Handle( const PowertrainOutput& message,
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
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            // Only the Propulsion-Line we care about is bound
            // So there is no need to check Location here...

            // The Latched Source should be the Latched Leader but check anyway
            // If it's not there's no point triggering on a stale value, just wait for it to Expire and switch to the Deputy
            SystemModels::AVX3::PropulsionOutputController::Update( message, pnode, sourceNetwork,
                                                                    ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode ) );
        }
    }

    void PropulsionLineSourceManager::Handle( const PropulsionLineExtendedDigitalInput& message,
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
        SystemModels::AVX3::IOExpander::Update( message, pnode, sourceNetwork );
    }

    void PropulsionLineSourceManager::Handle( const PropulsionLineExtendedAnalogInput& message,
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
        SystemModels::AVX3::IOExpander::Update( message, pnode, sourceNetwork );
    }

    void PropulsionLineSourceManager::Handle( const DirectPropulsionControlDemand& message,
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
        SystemModels::AVX3::DirectPropulsionController::Update( message, pnode, sourceNetwork );
    }

    void PropulsionLineSourceManager::HandlePropulsionControlFeedbackMessage( const PropulsionControlFeedback& message,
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
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            // Only the Propulsion-Line we care about is bound
            // So there is no need to check Location here...

            // The Latched Source should be the Latched Leader but check anyway
            // If it's not there's no point triggering on a stale value, just wait for it to Expire and switch to the Deputy
            const bool isLeader = ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode );
            SystemModels::AVX3::PropulsionLine::UpdateDirectSurfaceControlFeedback( message, pnode, sourceNetwork, isLeader );
        }
    }

    void PropulsionLineSourceManager::HandlePropulsionVectorControlFeedbackMessage( const PropulsionVectorControlFeedback& message,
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
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            // Only the Propulsion-Line we care about is bound
            // So there is no need to check Location here...

            // The Latched Source should be the Latched Leader but check anyway
            // If it's not there's no point triggering on a stale value, just wait for it to Expire and switch to the Deputy
            const bool isLeader = ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode );
            SystemModels::AVX3::PropulsionLine::UpdateVectorControlFeedback( message, pnode, sourceNetwork, isLeader );
        }
    }

    void PropulsionLineSourceManager::HandlePropulsionIndicationFeedbackMessage( const PropulsionIndicationFeedback& message,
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
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            // Only the Propulsion-Line we care about is bound
            // So there is no need to check Location here...

            // The Latched Source should be the Latched Leader but check anyway
            // If it's not there's no point triggering on a stale value, just wait for it to Expire and switch to the Deputy
            SystemModels::AVX3::PropulsionLine::UpdateIndicationFeedback( message,
                pnode, sourceNetwork, ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode ) );
        }
    }

    void PropulsionLineSourceManager::HandlePropulsionLineCountersMessage( const PropulsionLineCounters& message,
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
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            // Only the Propulsion-Line we care about is bound
            // So there is no need to check Location here...

            // The Latched Source should be the Latched Leader but check anyway
            // If it's not there's no point triggering on a stale value, just wait for it to Expire and switch to the Deputy
            SystemModels::AVX3::PropulsionLine::UpdatePropulsionLineCounters( message,
                pnode, sourceNetwork, ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode ) );
        }
    }

    void PropulsionLineSourceManager::HandleJetFeedbackMessage( const LinearJetFeedback& message,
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
        // Only the Jet for the Propulsion-Line we care about is bound
        // So there is no need to check Location here...
        SystemModels::AVX3::JetSteering::UpdateJetFeedbackSources( message, pnode, sourceNetwork );
        SystemModels::AVX3::JetReverse::UpdateJetFeedbackSources( message, pnode, sourceNetwork );
    }

    /// Handle an incoming JetOilStatus message
    ///
    void PropulsionLineSourceManager::HandleJetOilStatusMessage( const JetOilStatus& message,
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

    /// Handle an incoming ElectricMachineFeedback message
    ///
    void PropulsionLineSourceManager::HandleElectricMachineFeedbackMessage( const ElectricMachineFeedback& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Note: we update feedback even when stopped so that we can command ShaftEngagement for JetSetup.

        // Find the Node this came from - the 'Update' function will do the rest...
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::ElectricMachineInterface::UpdateElectricMachineFeedbackSources( message, pnode, sourceNetwork );
    }

    void PropulsionLineSourceManager::HandleControlSyncMessage( const ControlSync& message,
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
            // ONLY pull Trigger if this VCU is our last-known Latched leader
            bool isLeader = MembershipManager::IsLastLatchedLeader( pnode->NodeGUID() );
            SystemModels::AVX3::RemoteController::UpdateControlSyncSources( message, pnode, sourceNetwork, isLeader );
            // If this is our last-known Latched Leader Synchronise ourselves to it for the sending of PropulsionControlSync's
            if ( isLeader )
            {
                ControlSyncClient::Synchronise( message.Count );
        }
    }
    }

    void PropulsionLineSourceManager::HandlePropulsionLineStatusMessage( const PropulsionLineStatus& message,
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
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            // The Latched Source should be the Latched Leader but check anyway
            // If it's not there's no point triggering on a stale value, just wait for it to Expire and switch to the Deputy
            bool isLeader = ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode );
            SystemModels::AVX3::PropulsionLine::UpdatePropulsionLineMode( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Used for Propulsion Line Error tracking.
    ///
    void PropulsionLineSourceManager::HandlePropulsionLineErrorPageMessage( const PropulsionLineErrorPage& message,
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
        auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppropulsionLineNode != nullptr )
        {
            // The Latched Source should be the Latched Leader but check anyway
            // If it's not there's no point triggering on a stale value, just wait for it to Expire and switch to the Deputy
            bool isLeader = ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode );
            SystemModels::AVX3::PropulsionErrorController::UpdatePropulsionLineErrorList( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming RemoteErrorPage message
    /// Expected from VCUControl Nodes
    ///
    void PropulsionLineSourceManager::HandleRemoteErrorPageMessage( const RemoteErrorPage& message,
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
            SystemModels::AVX3::RemoteErrorController::UpdateRemoteErrorList( message, pnode, sourceNetwork, isLeader );
        }
    }

    void PropulsionLineSourceManager::HandleVesselVelocityFeedbackMessage( const VesselVelocityFeedback& message,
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

    void PropulsionLineSourceManager::HandleExternalHybridFeedbackMessage( const ExternalHybridFeedback& message,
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
        SystemModels::AVX3::ExternalHybridControlInterface::Update( message, pnode, sourceNetwork );
    }


    void PropulsionLineSourceManager::HandleLeadershipStatusMessage( const LeadershipStatus& message,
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

    void PropulsionLineSourceManager::HandleRemoteElectricalSystemDemand( const RemoteElectricalSystemDemand& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from.
        // On systems with Propulsion-Line ESIUs we may see this message from other PCUs,
        // but we don't trust them so pnode will be nullptr and we will ignore the message (good!)
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this is from our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::ElectricalSystemController::UpdateElectricalSystemDemandSources( message, pnode, sourceNetwork, isLeader );
        }
    }

    void PropulsionLineSourceManager::Handle( const FiFiDemand& message,
                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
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
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteDemandController::Update( message,
                                                                pnode, sourceNetwork, isLeader );
        }
    }

    void PropulsionLineSourceManager::Handle( const FFSStatus& message,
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
        if ( auto* ppropulsionLineNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
             ppropulsionLineNode != nullptr )
        {
            // The Latched Source should be the Latched Leader but check anyway
            // If it's not there's no point triggering on a stale value, just wait for it to Expire and switch to the Deputy
            bool isLeader = ppropulsionLineNode->Unit().NodeIsLatchedLeader( ppropulsionLineNode );
            SystemModels::AVX3::FFSController::Update( message, pnode, sourceNetwork, isLeader );
        }
    }

    void PropulsionLineSourceManager::HandleElectricalSystemOperation( const ElectricalSystemOperation& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from.
        // On systems with Propulsion-Line ESIUs we may see this message from other PCUs,
        // but we don't trust them so pnode will be nullptr and we will ignore the message (good!)
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this is from our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::ElectricalSystemController::UpdateElectricalSystemOperationSources( message, pnode, sourceNetwork, isLeader );
        }
    }

}
// namespace AVX3
