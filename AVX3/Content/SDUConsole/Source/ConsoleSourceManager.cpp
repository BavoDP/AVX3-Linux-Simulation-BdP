/// The Console Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the SDUConsole System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "HamRTime/Macros.h"

#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "ConsoleSourceManager.h"
#include "Context.h"

#include "SDUConsole.h"
#include "NotificationDatabase.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Collections;


namespace AVX3
{

    void ConsoleSourceManager::HandleControlSyncMessage( const ControlSync& message,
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

    void ConsoleSourceManager::HandleAreaIlluminationMessage( const AreaIllumination& message,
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

    void ConsoleSourceManager::HandleSDUDisplayStatusMessage( const SDUDisplayStatus& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Important: The SDUDisplay ALWAYS trusts buttons from the bound SDUConsole, even if they have different System Keys
        // and we are not operational. Therefore we'll use NodeTracker::Find here, without checking for trust.
        SystemModels::AVX3::Node* pnode = NodeTracker::Find( sourceAddress, sourceNetwork );
        SystemModels::AVX3::DisplayController::UpdateDisplayButtonAvailability( message, pnode, sourceNetwork );
    }

    void ConsoleSourceManager::HandleIndicatedNotificationMessage( const IndicatedNotification& message,
                                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Only update Indicated Notification if we trust the SDUDisplay, otherwise we should let it expire so we handle it ourselves
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::NotificationIndicator::Update( message, pnode, sourceNetwork );
    }

    void ConsoleSourceManager::HandlePropulsionLineStatusMessage( const PropulsionLineStatus& message,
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

    void ConsoleSourceManager::HandleNotificationMessage( const Notification& message,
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
            SystemModels::AVX3::RemoteNotificationController::UpdateRemoteNotificationList( message,
                pnode, sourceNetwork, isLeader, isRelevant );
        }
    }

    void ConsoleSourceManager::HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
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

    void ConsoleSourceManager::HandleRemoteAvailabilityIndicationMessage( const HamJet::Protocols::AVX3Protocol::RemoteAvailabilityIndication& message,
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

    // Handle OperatorHMIButtonInput messages
    // Normally SDUConsole is the *sender* of these messages, but if there is an external Associated Alarm Ack Or Silence Controller
    // (interfaced by an XCIU) we need to handle the message to update the AlarmAckOrSilence button source.
    void ConsoleSourceManager::HandleOperatorHMIButtonInputMessage( const OperatorHMIButtonInput& message,
                                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        if ( OperatingConditionManager::IsOperational() )
        {
            // If we're Operational, update AssociatedAlarmAckOrSilenceHMI *if* we trust the sender
            // *and* the Operating Position the message relates to matches ours
            const auto& context = SDUConsole::Context();
            if ( context.LocalOperatingPositionIsFitted &&
                 ( message.Area == context.Local.AreaIndex ) &&
                 ( message.ControlStation == context.LocalOperatingPosition.ControlStationIndex ) &&
                 ( message.OperatingPosition == context.LocalOperatingPosition.OperatingPositionIndex ) )
            {
                // This is used for AlarmAckOrSilence inputs from associated control stations
                // Find the Node this came from and attempt to update the possible System Functions
                // Note that the SDUConsole (us!) doesn't loop-back when sending these messages, but even if it did,
                // calling UpdateAssociatedAlarmAckOrSilenceButtonInputs with a pointer to our node
                // would do nothing as we don't build an AssociatedAlarmAckOrSilenceHMI for ourselves.
                SystemModels::AVX3::Node* ptrustedNode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
                SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI::UpdateAssociatedAlarmAckOrSilenceButtonInputs( message, ptrustedNode, sourceNetwork );
            }
        }
    }


    bool ConsoleSourceManager::NotificationIsRelevant( HamJet::Types::AVX3Types::NotificationID id,
            HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode )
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
        else if ( !StaticMap<NotificationID, bool>::ContainsKey( NotificationDatabase::FilterOnSubCodeMap, NUM_ELEMS( NotificationDatabase::FilterOnSubCodeMap ), id ) )
        {
            // Notification missing from relevancy map
            _DEBUG_ASSERT_( false );
            // Default to relevant
        }
        else
        {
            subCodeIndicatesRelevancy = StaticMap<NotificationID, bool>::Find( NotificationDatabase::FilterOnSubCodeMap, NUM_ELEMS( NotificationDatabase::FilterOnSubCodeMap ), id, false );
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
