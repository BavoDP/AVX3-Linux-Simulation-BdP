/// A virtual, priority based Mux.
/// Needs to be based on a static priority rather than first-in-first-served to avoid race conditions.
/// As there is no physical latching Mux, it needs to be based upon a consensus of present Peers.
/// The design for this class is detailed in http://hamctl/svn/FutureProducts/Hybrid/Software%20Architecture/Negotiated%20Multiplexer.vsdx
///

#include "NegotiatedMultiplexer.h"

using AVX3::NegotiatedMultiplexer;

void NegotiatedMultiplexer::Tick()
{
    // Silence is compliance: If we don't hear anything at all, progress through claiming the Mux.
    _waitTimeout = HamJet::RTE::Math::SubtractOnlyToZero( _waitTimeout, ExpectedTickRate );
    if ( _waitTimeout == 0 )
    {
        switch ( _state )
        {
        case State::Standby:
            _state = State::ClaimingMux;
            _waitTimeout = ClaimingMuxWaitTime;
            break;
        case State::ClaimingMux:
            _state = State::Active;
            break;
        break;
    case State::StandDown:
    case State::Active:
    default:
        // Nothing to do
        break;
    }
    }
}

void NegotiatedMultiplexer::HandlePeerData( const NegotiatedMultiplexerData& peerData )
{
    // PENDING: If we know how many Peers we have up-front, we can optimise this to win faster.
    if ( ILose( peerData ) )
    {
        _state = State::Standby;
        _waitTimeout = PeerExpiryTime;
    }
    // else: Do nothing
}

void NegotiatedMultiplexer::SetSuitability( bool isSuitable )
{
    _isSuitable = isSuitable;
    if ( !_isSuitable && HasMux() )
    {
        _state = State::StandDown;
    }
    // else: We are suitable, so nothing to do here, or we are not suitable but we don't have the Mux anyway.
    // Recording the current suitability is all we need to do right now.
}

bool NegotiatedMultiplexer::HasMux() const
{
    return ( ( _state == State::Active ) ||
             ( _state == State::StandDown ) );
}

bool NegotiatedMultiplexer::WantMux() const
{
    return ( ( _state == State::ClaimingMux ) ||
             ( _state == State::Active ) );
}

bool NegotiatedMultiplexer::ILose( const NegotiatedMultiplexerData& peerData ) const
{
    // We are tolerant of seeing our own data reflected to us, so we must never Lose to ourselves.
    if ( peerData.Priority == _priority )
    {
        return false;
    }

    if ( peerData.WantMux )
    {
        // A Peer wants the Mux. Lose (go to Standby and reset the timer) if:
        // 1) This Peer already has the Mux. This keeps us in Standby once another Peer has the Mux.
        // 2) We are StandDown, meaning we want to get rid of the Mux to any Peer who wants it.
        // 3) They outrank us. This is the final tie-breaker to ensure eventual stability.
        //    In normal situations if we Have the Mux and still Want it, another Peer will Lose to us
        //    (by this same logic here) even if it has a higher priority. So this accounts for flaky comms,
        //    timing issues etc by deferring simply to the highest priority that wants the Mux.
        return ( peerData.HasMux || ( _state == State::StandDown ) || peerData.IsHigherPriority( Data() ) );
    }
    else
    {
        // If we are not suitable, we mustn't volunteer ourselves to take the Mux off a Peer that already has it.
        // This way, if all Peers are unsuitable the Mux stays where it is rather than ping-ponging.
        return ( peerData.HasMux && !_isSuitable );
    }
}