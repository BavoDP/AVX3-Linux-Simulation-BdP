/// The base class for all Leadership implementations.
/// This is the implementation interface for the static LeadershipManager class, providing most of the actual Leadership
/// functionality and the Leadership STM.
/// This design allows non-Leader Nodes to Doxygen-EXCLUDE Leadership and thus avoid a bunch of unnecessary Handler calls.
///

// Includes
#include "Leadership.h"
#include "LeadershipManager.h"

#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "FaultMonitor.h"
#include "Synchronisation.h"

#include "AVX3SystemTracking/GroupMemberNodeTracker.h"
#include "HJIdentity/NodeIdentity.h"
#include "HamRTime/Diagnostics/Trace.h"

using AVX3::LeadershipSTM;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using HamJet::Characteristics::Identity::NodeIdentity;

using namespace HamJet::RTE::Diagnostics;


// Local data


// Local Functions

// Class Implementation
namespace AVX3
{
/// Construct the Leadership implementation
///
Leadership::Leadership( Group groupToLead, Group localGroup /*= Group::None*/ ) :
    _Group( groupToLead ),
    _LocalGroup( localGroup ),
    _UnitGUID( NodeIdentity::UnitGUID() ),
    _NodeNumber( NodeIdentity::NodeNumber() ),
    // Get the initial status so that if we receive a LeadershipStatus message before sending our own we don't process it incorrectly
    _trustingMemberCount( (TrustingMemberCount)GroupMemberNodeTracker::TrustingMemberCount( NodeIdentity::UnitGUID() ) ),
    _faultCount( FaultMonitor::FaultCount() ),
    _muxSwitchingFaultCount( FaultMonitor::MuxSwitchingFaultCount() ),
    _isOperational( OperatingConditionManager::IsOperational() ),
    _hasMandate( false ),
    // The PCU Propulsion-Line Leaders don't need any trusting members to have a mandate.
    // This is because even without any members, they can still (and need to be allowed to) drive the Engine and Gearbox itself.
    // This does NOT apply to CCUControl Leaders as they need to trust something that can tell them *HOW* to drive the Engine and Gearbox.
    _AutomaticMandate( groupToLead == Group::PropulsionLine ),
    // Peer is NEVER Fast-Rate Standby
    _peer( DetermineRedundancy( groupToLead ) ),
    // Local Groups are expected to ALWAYS be Dual-Redundant Internal - and are ALWAYS Fast-Rate Standby
    _localPeer( localGroup != Group::None ? Redundancy::DualRedundantInternal : Redundancy::Invalid, true ),
    // LAST in the list so it is constructed AFTER everything else has been initialised
    _leadershipSTM()
{
    // Don't start no Leadership if ya ain't got no Group!
    _TRACE_ASSERT_( groupToLead != Group::None );

    // Don't attempt to change Leadership state if we have critical faults: stay in the Initial state
    if ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::NonFunctionalWithCriticalFaults )
    {
        // Negotiate LOCAL leadership BEFORE Group leadership
        if ( !_localPeer.Reset() )
        {
            // Go straight to negotiating Group leadership
            _leadershipSTM.LocalPeerIsMissing();
        }
        if ( !_peer.Reset() )
        {
            // Go straight to 'ACTIVE' and stay there - Do not pass GO, do not collect $200...
            _leadershipSTM.PeerIsMissing();
        }
    }
}


bool Leadership::IsLeadershipEstablished() const
{
    // For Leadership to be established we need to have a mandate, and be in an established state
    return ( _leadershipSTM.InEstablished() && _hasMandate );
}

bool Leadership::IsLeading() const
{
    return ( IsLeading( _Group ) || IsLeading( _LocalGroup ) );
}

bool Leadership::IsLeading( Group group ) const
{
    if ( group == Group::None )
    {
        return false;
    }
    else if ( _Group == group )
    {
        return (State() == LeadershipState::Active) || (State() == LeadershipState::StandDown);
    }
    else if ( _LocalGroup == group )
    {
        // We are counted as "Leading" the Local Group if we are any established state other than 'Reserve'
        return (State() == LeadershipState::Active) || (State() == LeadershipState::StandDown) ||
               (State() == LeadershipState::Standby) || (State() == LeadershipState::StandDownReserve);
    }
    else
    {
        return false;
    }
}

bool Leadership::PeerIsOK() const
{
    // Disabled Trackers ALWAYS return 'false' and 'true'.
    return ( !_peer.IsMissing() && _peer.IsOperational() );
}

bool Leadership::LocalPeerIsOK() const
{
    // Disabled Trackers ALWAYS return 'false' and 'true'.
    return ( !_localPeer.IsMissing() && _localPeer.IsOperational() );
}

const Node* Leadership::PeerNode() const
{
    // Disabled Trackers ALWAYS return 'nullptr'.
    return _peer.PeerNode();
}


void Leadership::SendLeadershipStatus( bool forceChanged /*=false*/ )
{
    if ( Exists() )
    {
        auto& me = Instance();

        // Always update these whether we actually send it or not
        me._trustingMemberCount = (TrustingMemberCount)GroupMemberNodeTracker::TrustingMemberCount( me._UnitGUID );
        me._faultCount = FaultMonitor::FaultCount();
        me._muxSwitchingFaultCount = FaultMonitor::MuxSwitchingFaultCount();
        me._isOperational = OperatingConditionManager::IsOperational();
        // Always send LeadershipStatus(es) if we're a Leader that needs to, no matter what the Operating Condition
        // NOTE that ONLY SDUSupport Nodes are expected to have Membership Activities Enabled manually
        if ( me._peer.IsEnabled() || ((me._Group == Group::Support) && MembershipManager::MembershipActivitiesAreEnabled()) )
        {
            auto myState = TranslateLeadershipState( me._leadershipSTM.GetState() );

            AVX3Protocol::LeadershipStatus message( me._Group,
                                                    me._UnitGUID, me._NodeNumber,
                                                    myState,
                                                    me._trustingMemberCount, me._faultCount, me._isOperational,
                                                    me._muxSwitchingFaultCount );
            bool changed = false;
            me._leadershipStatusChangeDetector.DetectChange( changed, message.LeadershipState,
                                                                      message.TrustingMemberCount,
                                                                      message.FaultCount,
                                                                      message.IsOperational );

            // Send Non-Leading messages (Standby/Reserve depending on Groups) as slow-rate/on change, and others as fast-rate
            bool immediately = me.IsLeading();
            me._leadershipStatusSender.SendAsRequired( &message, immediately, changed || forceChanged, MembershipManager::MembershipTxNetwork() );

            // Handle LeadershipStatus on the local network as well
            NodeTracker::HandleLeadershipStatus( message, NodeTracker::LocalNetworkPortReference, NodeTracker::LocalAddress );
        }
    }
}


void Leadership::Tick()
{
    if ( Exists() && (OperatingConditionManager::OperatingCondition() != OperatingCondition::NonFunctional) )
    {
        // This node is some type of Leader
        // Check whether we have a mandate, and check up on our Peer(s) (if we expect any)
        auto& me = Instance();

        me.UpdateAndCheckMandate();

        // Disabled Trackers ALWAYS return 'false' for 'IsMissing()'.
        if ( me._peer.IsMissing() )
        {
            me._leadershipSTM.PeerIsMissing();
        }
        if ( me._localPeer.IsMissing() )
        {
            me._leadershipSTM.LocalPeerIsMissing();
        }
    }
}

void Leadership::HandleLeadershipStatus( const AVX3Protocol::LeadershipStatus& message,
                                         ISO11783Protocol::Address sourceAddress, NetworkPortReference sourceNetwork )
{
    // Only handle this message if we've been initialised
    if ( Exists() )
    {
        if ( OperatingConditionManager::OperatingCondition() != OperatingCondition::NonFunctional )
        {
            auto& me = Instance();

            if ( (message.UnitGUID == me._UnitGUID) && (message.NodeNumber != me._NodeNumber) )
            {
                // Internal message!
                // - If there is Local Leadership it MUST be for the Local Group...
                if ( me._localPeer.IsEnabled() )
                {
                    if ( me._localPeer.UpdateLatchedNode( message, sourceAddress, sourceNetwork ) )
                    {
                        me.HandlePeerUpdated( message, me._localPeer );
                    }
                }
                // - OR if there isn't a Local Group, it could be our MAIN Leadership Group...
                else if ( (message.LeaderGroup == me._Group) && me._peer.IsEnabled() )
                {
                    if ( me._peer.UpdateLatchedNode( message, sourceAddress, sourceNetwork ) )
                    {
                        me.HandlePeerUpdated( message, me._peer );
                    }
                }
                else
                {
                    // Ignore the message - it's not intended for us...
                }
            }
            else if ( message.UnitGUID != me._UnitGUID )
            {
                // External message!
                // - Check it's for our MAIN Leadership Group, AND we're expecting a Peer, AND the Group is Externally Redundant...
                if ( (message.LeaderGroup == me._Group) &&
                     (me._peer.Mode == Redundancy::DualRedundantExternal) &&
                      me._peer.UpdateLatchedNode( message, sourceAddress, sourceNetwork ) )
                {
                    me.HandlePeerUpdated( message, me._peer );
                }
            }
            else
            {
                // Message from ourselves!!! Ignore it...
            }
        }
    }
}


void Leadership::HandleLeadershipSTMStateChanged( const LeadershipSTM* psignallingSTM,
                                                  LeadershipSTM::State previous, LeadershipSTM::State current )
{
    Trace::WriteLineIf( _Trace && (previous != current), "%s: %s => %s", __FUNCTION__, ToString( TranslateLeadershipState( previous ) ),
                                                                                       ToString( TranslateLeadershipState( current ) ) );
    // Don't bother signaling 'Started' or looping (Active->IWon()->Active etc) transitions.
    if ( (current != LeadershipSTM::State::Uninitialised) && (previous != current) )
    {
        LeadershipManager::LeadershipStateChanged();

        if ( !psignallingSTM->SubstateOfEstablished( previous ) && psignallingSTM->SubstateOfEstablished( current ) )
        {
            // We weren't in a stable state before, but we are now - check if that means we have now established Leadership
            if ( Instance().IsLeadershipEstablished() )
            {
                Trace::WriteLine( "%s: Leadership Established! State = %s", __FUNCTION__, ToString( TranslateLeadershipState( current ) ) );
                LeadershipManager::LeadershipEstablished();
            }
            else
            {
                // We're either not in a stable state still or we don't have the mandate yet.
                // If the latter, the trigger will be called in CheckMandate instead
                // Note: It is not possible to get out of an established Leadership State after becoming established,
                // short of a reset. So we don't check for disestablishment of Leadership here.
            }
        }
    }
}


void Leadership::UpdateAndCheckMandate()
{
    bool previousMandate = _hasMandate;
    if ( !IsValid( MembershipManager::SystemKey() ) )
    {
        _hasMandate = false;
    }
    else
    {
        // Make sure we update the mandate *before* calling any triggers, as handlers may check back with us what our status is.
        // http://hamctl/trac/ticket/4965
        // The PropulsionLine Leader (the PCUPropulsionLine) doesn't need any trusting members to have a mandate.
        // This is because even without any members, it can still (and needs to be allowed to) drive the Engine and Gearbox itself.
        _hasMandate = (_AutomaticMandate || (_trustingMemberCount > 0));
        if ( !_hasMandate && previousMandate )
        {
            // Just lost the mandate, our Leadership has been disestablished.
            Trace::WriteLine( "%s: All Members Lost Trust!", __FUNCTION__ );
            LeadershipManager::AllMembersLostTrust();
        }
        else if ( _hasMandate && !previousMandate )
        {
            // We just gained the mandate. If we're in a stable state too Leadership has just been established.
            if ( IsLeadershipEstablished() )
            {
                Trace::WriteLine( "%s: Leadership Established!", __FUNCTION__ );
                LeadershipManager::LeadershipEstablished();
            }
        }
        else
        {
            // No change to mandate, nothing to do...
        }
    }
}


void Leadership::HandlePeerUpdated( AVX3Protocol::LeadershipStatus peerStatus, Leadership::PeerTracker& peer )
{
    // Update the status of the peer and fight for leadership if we're in a contestable arrangement
    bool peerIsLocal = (&peer == &_localPeer);
    bool contestable = false;

    switch ( peerStatus.LeadershipState )
    {
    case LeadershipState::Uninitialised:
        if ( peerIsLocal )
        {
            _leadershipSTM.LocalPeerIsUninitialised();
            contestable = (_leadershipSTM.GetState() == LeadershipSTM::State::Uninitialised) ||
                          (_leadershipSTM.GetState() == LeadershipSTM::State::ActivatingLocal);
        }
        else
        {
            _leadershipSTM.PeerIsInitialising();
            contestable = (_leadershipSTM.GetState() == LeadershipSTM::State::LocalInitialised) ||
                          (_leadershipSTM.GetState() == LeadershipSTM::State::Activating);
        }
        break;
    case LeadershipState::LocalInitialised:
        if ( peerIsLocal )
        {
            // As the Local Peer we take no part in this - we should be going to Reserve and staying there
        }
        else
        {
            _leadershipSTM.PeerIsInitialising();
            contestable = (_leadershipSTM.GetState() == LeadershipSTM::State::LocalInitialised) ||
                          (_leadershipSTM.GetState() == LeadershipSTM::State::Activating);
        }
        break;
    case LeadershipState::Activating:
        contestable = true;
        break;
    case LeadershipState::Active:
        if ( peerIsLocal )
        {
            _leadershipSTM.LocalPeerIsLeading();
        }
        else
        {
            _leadershipSTM.PeerIsActive();
        }
        // If we're in Active too we need to fight to see who leaves it!
        contestable = (_leadershipSTM.GetState() == LeadershipSTM::State::Active);
        break;
    case LeadershipState::StandDown:
        if ( peerIsLocal )
        {
            _leadershipSTM.LocalPeerIsLeading();
        }
        else
        {
            _leadershipSTM.PeerHasStoodDown();
            // If we're in Stand-down too we need to fight to see who leaves it!
            // This shouldn't happen very often, only when comms are bad
            contestable = (_leadershipSTM.GetState() == LeadershipSTM::State::StandDown);
        }
        break;
    case LeadershipState::Standby:
        if ( peerIsLocal )
        {
            _leadershipSTM.LocalPeerIsLeading();
            // If we're in Standby too we need to fight to see who leaves it!
            contestable = (_leadershipSTM.GetState() == LeadershipSTM::State::Standby);
        }
        else
        {
            _leadershipSTM.PeerIsStandby();
        }
        break;
    case LeadershipState::StandDownReserve:
        if ( peerIsLocal )
        {
            _leadershipSTM.LocalPeerIsStandDownReserve();
            // If we're in Stand-down Reserve too we need to fight to see who leaves it!
            // This shouldn't happen very often, only when comms are bad
            contestable = (_leadershipSTM.GetState() == LeadershipSTM::State::StandDownReserve);
        }
        else
        {
            // The Group Peer that we were tracking has gone direct to "Stand-down Reserve"!
            // Count this as another case of "Peer has Stood-down"
            _leadershipSTM.PeerHasStoodDown();
            // There is no fight to be had here...
        }
        break;
    case LeadershipState::Reserve:
        if ( peerIsLocal )
        {
            _leadershipSTM.LocalPeerIsReserve();
        }
        break;
    default:
        // Do nothing
        break;
    }
    // We only contest the Leadership in certain circumstances. Basically if:
    //  - The Peer/LocalPeer is in the same State/LocalState as us (and we need to see who leaves it) OR
    //  - The Peer/LocalPeer is Activating
    // We DON'T contest if:
    //  - The Peer/LocalPeer is Standby/Reserve (respectively) - that is dealt with by the STM itself...
    if ( contestable )
    {
        // Determine if we're a better leader
        if ( _trustingMemberCount > peerStatus.TrustingMemberCount )
        {
            // Won the popular vote
            peerIsLocal ? _leadershipSTM.IWinLocal() : _leadershipSTM.IWin();
        }
        else if ( _trustingMemberCount < peerStatus.TrustingMemberCount )
        {
            // Lost the popular vote
            peerIsLocal ? _leadershipSTM.ILoseLocal() : _leadershipSTM.ILose();
        }
        else
        {
            // Next round: Fault Counts
            // "Mux Switching Fault Count" doesn't really apply to Group leadership - only to "Local" Leadership, but apply it
            // to both regardless as it's as good a reason as any...
            if ( _muxSwitchingFaultCount < peerStatus.MuxSwitchingFaultCount )
            {
                peerIsLocal ? _leadershipSTM.IWinLocal() : _leadershipSTM.IWin();
            }
            else if ( _muxSwitchingFaultCount > peerStatus.MuxSwitchingFaultCount )
            {
                peerIsLocal ? _leadershipSTM.ILoseLocal() : _leadershipSTM.ILose();
            }
            // Now compare TOTAL Fault Counts
            else if ( _faultCount < peerStatus.FaultCount )
            {
                peerIsLocal ? _leadershipSTM.IWinLocal() : _leadershipSTM.IWin();
            }
            else if ( _faultCount > peerStatus.FaultCount )
            {
                peerIsLocal ? _leadershipSTM.ILoseLocal() : _leadershipSTM.ILose();
            }
            else
            {
                // Next round: natural Leadership ability (DualRedundantExternal)
                if ( _UnitGUID < peerStatus.UnitGUID )
                {
                    peerIsLocal ? _leadershipSTM.IWinLocal() : _leadershipSTM.IWin();
                }
                else if ( _UnitGUID > peerStatus.UnitGUID )
                {
                    peerIsLocal ? _leadershipSTM.ILoseLocal() : _leadershipSTM.ILose();
                }
                else
                {
                    // Final round: natural Leadership ability (DualRedundantInternal)
                    if ( _NodeNumber < peerStatus.NodeNumber )
                    {
                        peerIsLocal ? _leadershipSTM.IWinLocal() : _leadershipSTM.IWin();
                    }
                    else if ( _NodeNumber > peerStatus.NodeNumber )
                    {
                        peerIsLocal ? _leadershipSTM.ILoseLocal() : _leadershipSTM.ILose();
                    }
                    else
                    {
                        // Competing with myself this whole time???
                        _DEBUG_ASSERT_INFO_( false, "Leadership UNRESOLVABLE!!! WTF???" );
                    }
                }
            }
        }
    }

    // Now that the dust has settled, apply extra checks...

    // If we have a Peer and we're not Operational and they are, we should Relinquish Leadership.
    // Note that Non-Redundant Leaders never have a Peer so will never Relinquish Leadership.
    // Once (if) we go into Standby, the Mux will switch automatically to our Peer if required.
    // We can use the un-cached value of IsOperational here safely without introducing a race condition, as this is an internal decision
    // and not a comparison. If we sent 'false' but we're actually now 'true', the Peer won't care and takes no action.
    // We're far better off comparing what the Peer tells us to what we actually are instead of what we told them last time (which may now be wrong).
    // Comparing to what we sent last time was actually causing a forced change in Leadership every single time we exited Setup. I think the
    // non-Leader Nodes might get Operational slightly quicker than the current Leaders (as they have less to do).
    if ( !OperatingConditionManager::IsOperational() && peer.IsOperational() )
    {
        Trace::WriteLineIf( _Trace, "%s: Relinquish %sLeadership from %s", __FUNCTION__, peerIsLocal ? "Local " : "",
                                                                           ToString( TranslateLeadershipState( _leadershipSTM.GetState() ) ) );
        peerIsLocal ? _leadershipSTM.RelinquishLocalLeadership() : _leadershipSTM.RelinquishLeadership();
    }

    if ( peerIsLocal )
    {
        // If this is our Local Peer and it has a lower "Mux Switching Fault Count" than us, then we should Relinquish LOCAL Leadership
        // so that it gets the Mux (the Mux follows Leadership)
        if ( _muxSwitchingFaultCount > peerStatus.MuxSwitchingFaultCount )
        {
            Trace::WriteLineIf( _Trace, "%s: Relinquish %sLeadership from %s", __FUNCTION__, "Local ",
                                                                               ToString( TranslateLeadershipState( _leadershipSTM.GetState() ) ) );
            _leadershipSTM.RelinquishLocalLeadership();
        }
        // If this is our Local Peer and it has a higher "Mux Switching Fault Count" than us, then we should
        // let our peer know we might be a better leader if we are not leading.
        // Doing so will reduce the mux switching time because the non-leader normally publishes its state on slow rate.
        else if ( !IsLeading( _LocalGroup ) && ( _muxSwitchingFaultCount < peerStatus.MuxSwitchingFaultCount ) )
        {
            SendLeadershipStatus( true );
        }
        else
        {
            // Do nothing. Skip
        }
    }

    // If our Peer is Active and we're StandDown, check for Synchronisation
    if ( peer.IsActive() &&
         ((_leadershipSTM.GetState() == LeadershipSTM::State::StandDown) || (_leadershipSTM.GetState() == LeadershipSTM::State::StandDownReserve)) )
    {
        // If we're not in Operational then assume synchronisation with our peer,
        // we're not controlling anything so we're not doing anyone any favours by staying in Stand-down.
        // We can use the un-cached value of IsOperational here safely without introducing a race condition, as this is purely an internal decision.
        if ( !OperatingConditionManager::IsOperational() ||
             Synchronisation::AllCriticalFunctionsAreSynchronised( peerIsLocal ? _LocalGroup : _Group ) )
        {
            _leadershipSTM.SynchronisedWithPeer();
        }
    }
}


Leadership::Redundancy Leadership::DetermineRedundancy( Group groupBeingLed )
{
    if ( groupBeingLed == Group::Vessel )
    {
        // VCUControl
        return Redundancy::DualRedundantExternal;
    }
    if ( groupBeingLed == Group::PropulsionLine )
    {
        // PCUPropulsionLine
        return Redundancy::DualRedundantInternal;
    }
    // PCUBackupControl
    // Support Nodes
    // Group::None
    return Redundancy::NonRedundant;
}

LeadershipState Leadership::TranslateLeadershipState( LeadershipSTM::State state )
{
    LeadershipState result = LeadershipState::Uninitialised;
    switch ( state )
    {
    case LeadershipSTM::State::Uninitialised:
        result = LeadershipState::Uninitialised;
        break;
    case LeadershipSTM::State::LocalInitialised:
        result = LeadershipState::LocalInitialised;
        break;
    case LeadershipSTM::State::Activating:
    case LeadershipSTM::State::ActivatingLocal:
        result = LeadershipState::Activating;
        break;
    case LeadershipSTM::State::Active:
        result = LeadershipState::Active;
        break;
    case LeadershipSTM::State::StandDown:
        result = LeadershipState::StandDown;
        break;
    case LeadershipSTM::State::Standby:
        result = LeadershipState::Standby;
        break;
    case LeadershipSTM::State::StandDownReserve:
        result = LeadershipState::StandDownReserve;
        break;
    case LeadershipSTM::State::Reserve:
        result = LeadershipState::Reserve;
        break;
    default:
        break;
    }
    return result;
}


// ===== PeerTracker Implementation =====

// Reset the Tracker and start looking for a Peer IF we expect one. In this case return 'true'.
// If the Tracker is disabled, return 'false'.
bool Leadership::PeerTracker::Reset()
{
    _platchedNode = nullptr;
    _state = LeadershipState::Uninitialised;
    _isOperational = false;
    if ( IsEnabled() )
    {
        _expiryTimer.Start( _InitialWaitTime );
        return true;
    }
    return false;
}


bool Leadership::PeerTracker::UpdateLatchedNode( const AVX3Protocol::LeadershipStatus& message,
                                                 ISO11783Protocol::Address sourceAddress, NetworkPortReference sourceNetwork )
{
    if ( !IsEnabled() )
    {
        return false;
    }
    // Assume Group, etc has already been checked and this MIGHT be our Peer...
    if ( !IsLatched() || ( (LeadershipState::Reserve == _state) && (message.LeadershipState != LeadershipState::Reserve) ) )
    {
        // We are not latched to anything, OR we are latched to a Peer that's in 'Reserve', and this one isn't...
        // Latch to this from now on...
        Latch( sourceAddress, sourceNetwork );
    }
    if ( IsLatchedTo( message.UnitGUID, message.NodeNumber ) )
    {
        Trace::WriteLineIf( _Trace && (_state != message.LeadershipState), "%s: %u-%u: Group = %s; State => %s", __FUNCTION__,
                                                                                    message.UnitGUID.BaseValue(), message.NodeNumber.BaseValue(),
                                                                                    ToString( message.LeaderGroup ),
                                                                                    ToString( message.LeadershipState ) );
        // We are latched to THIS...
        // Update the state of the Peer, and Restart the expiry timer
        _state = message.LeadershipState;
        _isOperational = message.IsOperational;
         if ( (_state == LeadershipState::Active) || (_state == LeadershipState::StandDown) ||
              ( StandbyIsLeaderToo && ((_state == LeadershipState::Standby) || (_state == LeadershipState::StandDownReserve)) ) )
        {
            // The peer is leading, so we will expire quickly
            _expiryTimer.Start( SystemConstraints::LeadershipExpiryTime );
        }
        else
        {
            // As the peer is not leading, we will only expect to hear from it once per second
             _expiryTimer.Start( SystemConstraints::SlowRateExpiryTime );
        }
        return true;
    }
    return false;
}

void Leadership::PeerTracker::Latch( ISO11783Protocol::Address address, NetworkPortReference network )
{
    if ( !IsEnabled() )
    {
        return;
    }
    // Leaders are very likely to have implemented the Address Book optimisation
    // Therefore this is the fastest way to find the droid we're looking for...
    auto* pnode = NodeTracker::Find( address, network );

    // Check if we are part of the same System as the node we found
    // If both SystemKeys are Invalid this is still our Peer (even though nobody will trust either of us!)
    if ( (pnode != nullptr) &&
         (pnode->HasTrust() || ((pnode->SystemKeyState() == NodeSystemKeyState::IsInvalid) && !IsValid( MembershipManager::SystemKey() ))) )
    {
        // We are part of the same System as the node we found
        _platchedNode = pnode;
    }
    else
    {
        _platchedNode = nullptr;
    }
}

bool Leadership::PeerTracker::IsLatchedTo( GUID28 guid, NodeNumber nodeNumber ) const
{
    // '_platchedNode' is ALWAYS 'nullptr' if we're not enabled...
    if ( _platchedNode != nullptr )
    {
        return ( (_platchedNode->BaseUnit().UnitGUID() == guid) &&
                 (_platchedNode->NodeNumber() == nodeNumber) );
    }
    return false;
}

}
// namespace AVX3
