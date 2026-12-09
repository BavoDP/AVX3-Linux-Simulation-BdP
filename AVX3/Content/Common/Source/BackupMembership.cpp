/// Defines Membership for a member of the Backup Group.
///
/// Leaders:
///     PCUBackupControl
/// Members:
///     BIUConsole
///

// Includes
#include "BackupMembership.h"
#include "HJNetworkComms/NetworkService.h"

#include "HJTypes/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Comms::Network;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

BackupMembership::BackupMembership( IsOverrideableFunctor* pisOverrideable ) :
    SystemMembership( pisOverrideable )
{
}

void BackupMembership::HandleHeartbeatMessage( const AVX3Protocol::Heartbeat& message,
                                               ISO11783Protocol::Address sourceAddress,
                                               NetworkPortReference sourceNetwork )
{
    // Backup Membership is a bit different - there is no Leadership Status to latch onto, so we latch onto Heartbeats from any PCUBackupControl
    // that we can see...
    if ( AVX3Types::NodeType::PCUBackupControl == message.NodeType )
    {
        UpdateLeaderStatus( Convert::ToNodeGUID( message.UnitGUID, message.NodeNumber ), message.LeadershipState );
        UpdateOverrideStatus( Convert::ToNodeGUID( message.UnitGUID, message.NodeNumber ), message.IsOverridden );
        UpdateStoppedStatus( Convert::ToNodeGUID( message.UnitGUID, message.NodeNumber ), message.IsStopped );
    }
}

void BackupMembership::HandleLeadershipStatusMessage( const AVX3Protocol::LeadershipStatus& message,
                                                      ISO11783Protocol::Address sourceAddress,
                                                      NetworkPortReference sourceNetwork )
{
    // Do nothing
    (void)message;
    (void)sourceAddress;
    (void)sourceNetwork;
}

void BackupMembership::HandleSystemCredentialsMessage( const AVX3Protocol::SystemCredentials& message,
                                                       ISO11783Protocol::Address sourceAddress,
                                                       NetworkPortReference sourceNetwork )
{
    // Is sender my leader?
    if ( IsLeader( Convert::ToNodeGUID( message.UnitGUID, message.NodeNumber ) ) )
    {
        // Sender is our leader - check if we trust them (and if we need to start fetching our Node Record(s))
        (void)UpdateLeaderSystemKey( message.SystemKey, sourceAddress, sourceNetwork );
    }
    else
    {
        // Sender isn't our leader - do nothing
    }
}

void BackupMembership::UpdateLeaderStatus( GUID32 senderNodeGUID,
                                           AVX3Types::LeadershipState senderLeadershipState)
{
    // Is sender my leader?
    if ( IsLeader( senderNodeGUID ) )
    {
        if ( senderLeadershipState == AVX3Types::LeadershipState::Active ||
             senderLeadershipState == AVX3Types::LeadershipState::StandDown )
        {
            // Our leader is still leading so reset expiry timer
            _leaderTimer.Start( _LeaderExpiryTimeout );
        }
        else
        {
            ClearLeader();
        }
    }
    else
    {
        // Sender is not our leader
        if ( senderLeadershipState == AVX3Types::LeadershipState::Active )
        {
            // Sender is active - check if we need a leader
            if ( !HasLeader() )
            {
                // Latch sender as my leader and indicate that a leader is found
                SetLeader( senderNodeGUID );
                _leaderTimer.Start( _LeaderExpiryTimeout );
            }
            else
            {
                // We already have a leader - do nothing
            }
        }
        else
        {
            // Sender isn't active - do nothing
        }
    }
}

void BackupMembership::CheckTimers()
{
    SystemMembership::CheckTimers();

    if (_leaderTimer.IsExpired())
    {
        // Leader has timed out and is therefore missing.
        ClearLeader();
    }

}
