/// Implements common code for the Remote System Membership (Support and Vessel Groups).
///

// Includes
#include "RemoteMembership.h"
#include "HJNetworkComms/NetworkService.h"

#include "HJTypes/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Comms::Network;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

RemoteMembership::RemoteMembership( IsOverrideableFunctor* pisOverrideable ) :
    SystemMembership( pisOverrideable ),
    _deputyTrustEstablished( false ),
    _deputyNodeGUID( GUID32::None )
{
}

void RemoteMembership::HandleSystemCredentialsMessage( const AVX3Protocol::SystemCredentials& message,
                                                       ISO11783Protocol::Address sourceAddress,
                                                       NetworkPortReference sourceNetwork )
{
    // Is sender my leader?
    if ( IsLeader( Convert::ToNodeGUID( message.UnitGUID, message.NodeNumber ) ) )
    {
        // Sender is our leader - check if we trust them (and if we need to start fetching our Node Record(s))
        if ( UpdateLeaderSystemKey( message.SystemKey, sourceAddress, sourceNetwork ) )
        {
            // All good, the Leader we've latched to is trustworthy and we can continue (this is the 99.99% case)
        }
        else if ( _deputyTrustEstablished )
        {
            // This branch can happen in two scenarios:
            // 1) The Leader we've latched to is the true Leader of the System and we just don't have the latest data yet.
            //    The Deputy is in fact behind the curve, just like we are.
            //    In this case we can wait and will start to trust the Leader once we get the new data.
            // 2) The Leader we've latched to is an outsider, for example a replacement unit or one that has been wiped.
            //    The Deputy is the actual Leader we should use, as our initial pick was no good!
            //
            // We can't really distinguish the two cases, but we can make a wager:
            // If we're Overridden and don't switch and 1) is actually true, we're golden.
            // If we're Overridden and don't switch and 2) is actually true, we could wait for the outsider to get the new data first.
            // If we're Overridden and do switch and 1) is actually true, then we have switched when we should have waited.
            // If we're Overridden and do switch and 2) is actually true, then we have switched when we could have waited.
            //
            // So in the case we're Overridden, the safest thing to do is to wait.
            //
            // If we're not Overridden then it doesn't matter if 1) is true, as we can't get new data anyway.
            // This could happen if the power is cut during a rebinding. This forces us to consider only case 2).
            // If we don't switch, we are letting the outsider/useless Leader hold us hostage for no reason!
            // If we do switch, then we've maximised the odds of the operator being able to drive the vessel before fixing the problem.
            //
            // Note that this check is done only on receipt of System Credentials from our Latched Leader.
            // This guarantees that we've given our current Leader a chance to prove itself, so we don't create a race condition.
            if ( !IsOverridden() )
            {
                SwitchToDeputy();
            }
        }
        else
        {
            // Nothing we can do, we don't have any trustworthy Leaders
        }
    }
    else
    {
        // Sender isn't our leader - check if they are our deputy
        if ( Convert::ToNodeGUID( message.UnitGUID, message.NodeNumber ) == _deputyNodeGUID )
        {
            // Record deputy trust
            _deputyTrustEstablished = IsTrustEstablished( message.SystemKey );
        }
    }
}

void RemoteMembership::UpdateLeaderStatus( GUID32 senderNodeGUID,
                                           AVX3Types::LeadershipState senderLeadershipState )
{
    // Is sender my leader?
    if ( IsLeader( senderNodeGUID ) )
    {
        if ( senderLeadershipState == AVX3Types::LeadershipState::Active ||
             senderLeadershipState == AVX3Types::LeadershipState::StandDown )
        {
            // Our leader is still leading so reset expiry timer
            _leaderTimer.Start( _LeaderExpiryTimeout );
            _switchoverGraceTimer.Stop();
        }
        else
        {
            // Leader is no longer leading - check if we have a ('Active') deputy
            if ( _deputyNodeGUID != GUID32::None )
            {
                // Switch to the Deputy
                SwitchToDeputy();
            }
            else
            {
                // Start a grace Timer to allow the Standby time to get its act together before we raise a Fault and
                // drop out of 'Operational'
                _switchoverGraceTimer.StartIfNotAlreadyRunning( _LeaderExpiryTimeout );
            }
        }
    }
    else
    {
        // Sender is not our leader
        if ( senderLeadershipState == AVX3Types::LeadershipState::Active )
        {
            // Sender is active - check if we need a leader or deputy
            if ( !HasLeader() || _switchoverGraceTimer.IsRunning() )
            {
                // Latch sender as the leader and indicate that a leader is found
                SetLeader( senderNodeGUID );

                _leaderTimer.Start( _LeaderExpiryTimeout );
                _switchoverGraceTimer.Stop();
            }
            else if ( GUID32::None == _deputyNodeGUID )
            {
                // Latch sender as the deputy
                _deputyNodeGUID = senderNodeGUID;
                _deputyTimer.Start( _LeaderExpiryTimeout );
            }
            else if ( _deputyNodeGUID == senderNodeGUID )
            {
                // Sender is the deputy
                _deputyTimer.Start( _LeaderExpiryTimeout );
            }
            else
            {
                // Do nothing
            }
        }
        else
        {
            // Sender isn't active - do nothing
        }
    }

}

void RemoteMembership::SwitchToDeputy()
{
    SetLeader( _deputyNodeGUID );
    // The deputy has just been promoted to leader
    // so record trust for the new leader.
    UpdateLeaderTrustWithoutSystemKey( _deputyTrustEstablished );
    _deputyTrustEstablished = false;
    _deputyNodeGUID = GUID32::None;

    // Restart timer as we have a new leader
    _leaderTimer.Start( _LeaderExpiryTimeout );
    _switchoverGraceTimer.Stop();
}

void RemoteMembership::CheckTimers()
{
    SystemMembership::CheckTimers();

    if ( _leaderTimer.IsExpired() )
    {
        // Leader has timed out - check if we have a ('Active') deputy to switch to
        _leaderTimer.Stop();
        if ( _deputyNodeGUID != GUID32::None )
        {
            // Switch to the Deputy
            SwitchToDeputy();
        }
        else
        {
            // Start a grace Timer to allow the Standby time to get its act together before we raise a Fault and
            // drop out of 'Operational'
            _switchoverGraceTimer.Start( _LeaderExpiryTimeout );
        }
    }
    if ( _switchoverGraceTimer.IsExpired() )
    {
        // NOW we're screwed...
        _switchoverGraceTimer.Stop();
        ClearLeader();
        HandleLeaderLost();
    }
    if ( _deputyTimer.IsExpired() )
    {
        // Deputy timer has timed out - clear latched deputy
        // NOTE that this will also happen if the deputy switches from 'Active' to 'Standby' as the message rate then drops to
        // a level that will cause this Timer to expire
        _deputyTimer.Stop();
        _deputyNodeGUID = GUID32::None;
    }
}
