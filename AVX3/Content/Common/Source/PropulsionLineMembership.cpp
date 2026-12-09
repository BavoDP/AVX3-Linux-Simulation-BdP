/// Defines Membership for a member of the PropulsionLine Group.
///
/// Leaders:
///     PCUPropulsionLine
/// Members:
///     JCUControl
///     PCUBackupControl
///     LCULocalControl
///     PCXUInputOutput
///     DPIUExternalInterface
///     Propulsion-Line mounted ESIUControlInterface + ESIUBusGuardian
///

// Includes
#include "PropulsionLineMembership.h"
#include "HJNetworkComms/NetworkService.h"
#include "MuxManager.h"

#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJTypes/Convert.h"


using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Comms::Network;


// Class Implementation

PropulsionLineMembership::PropulsionLineMembership( IsOverrideableFunctor* pisOverrideable ) :
    SystemMembership( pisOverrideable ),
    _localPCUGUID( GUID28::Invalid )
{
}

void PropulsionLineMembership::HandleSystemCredentialsMessage( const AVX3Protocol::SystemCredentials& message,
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

void PropulsionLineMembership::UpdateLeaderStatus( HJTypes::GUID32 senderNodeGUID,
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
            // Start a grace Timer to allow the Standby time to get its act together before we raise a Fault and
            // drop out of 'Operational'
            _switchoverGraceTimer.StartIfNotAlreadyRunning( _LeaderExpiryTimeout );
        }
    }
    else
    {
        // Sender is not our leader
        if ( senderLeadershipState == AVX3Types::LeadershipState::Active )
        {
            // Sender is active - check if we need a leader
            if ( !HasLeader() || _switchoverGraceTimer.IsRunning() )
            {
                // We need a leader - check if the sender's UNIT GUID matches the one we got in a LocalUnitIdentity message
                if ( Convert::ToUnitGUID( senderNodeGUID ) == _localPCUGUID )
                {
                    // Latch sender as my leader and indicate that a leader is found
                    SetLeader( senderNodeGUID );

                    _leaderTimer.Start( _LeaderExpiryTimeout );
                    _switchoverGraceTimer.Stop();
                }
                else
                {
                    // Sender is from a different Propulsion Line Bus - do nothing
                }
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

void PropulsionLineMembership::HandleLocalUnitIdentityMessage( const AVX3Protocol::LocalUnitIdentity& message,
                                                               ISO11783Protocol::Address sourceAddress,
                                                               NetworkPortReference sourceNetwork )
{
    _localPCUGUID = message.GUID;
}

void PropulsionLineMembership::CheckTimers()
{
    SystemMembership::CheckTimers();

    if ( _leaderTimer.IsExpired() )
    {
        // Leader has timed out and is therefore missing
        _leaderTimer.Stop();
        // Start a grace Timer to allow the Standby time to get its act together before we raise a Fault and
        // drop out of 'Operational'
        _switchoverGraceTimer.Start( _LeaderExpiryTimeout );
    }
    if ( _switchoverGraceTimer.IsExpired() )
    {
        _switchoverGraceTimer.Stop();
        // Clear the latched leader and let any handlers know that Leader is missing
        ClearLeader();
    }
}
