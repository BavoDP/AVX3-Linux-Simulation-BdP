/// A virtual, priority based Mux.
/// Needs to be based on a static priority rather than first-in-first-served to avoid race conditions.
/// As there is no physical latching Mux, it needs to be based upon a consensus of present Peers.
/// The design for this class is detailed in http://hamctl/svn/FutureProducts/Hybrid/Software%20Architecture/Negotiated%20Multiplexer.vsdx
///

#pragma once

#include <stdint.h>
#include "HamRTime/Math/Arithmetic.h"
#include "HJDataUtilities/BaseTypes.h"

namespace AVX3
{
    // This is kept here for now as we don't have any need to re-use it elsewhere, but conceptually this is a Protocol,
    // or at least a Type, and could be generated or put somewhere else if we did need to re-use it.
    //
    // PENDING: This can use UnpackUsingNativeWidth and PackUsingNativeWidth once these are added to BaseTypes.h.
    // See http://hamctl-reviewboard/reviews/r/6474/
    struct NegotiatedMultiplexerData
    {
        using PriorityT = uint32_t;

        NegotiatedMultiplexerData( PriorityT priority, bool wantMux, bool hasMux ) :
            Priority( priority ),
            WantMux( wantMux ),
            HasMux( hasMux )
        {}

        explicit NegotiatedMultiplexerData( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Priority( HamJet::Types::UnpackUsingNativeWidth<decltype( Priority )>( unpacker ) ),
            WantMux( HamJet::Types::UnpackUsingNativeWidth<decltype( WantMux )>( unpacker ) ),
            HasMux( HamJet::Types::UnpackUsingNativeWidth<decltype( HasMux )>( unpacker ) )
        {
            // Consume the end fill bits, probably doesn't matter but it's the right thing to do in case
            // multiple objects are in the same unpacker.
            unpacker.Skip( EndFillBits );
        }

        PriorityT Priority;
        bool WantMux;
        bool HasMux;

        static constexpr uint32_t EndFillBits = 6;
        static constexpr uint32_t Width =
        {
            HamJet::Types::NativeWidth<decltype( Priority )>() +
            HamJet::Types::NativeWidth<decltype( WantMux )>() +
            HamJet::Types::NativeWidth<decltype( HasMux )>() +
            EndFillBits
        };
        static_assert( ( Width % 8 ) == 0,
                       "Must fill with 0xFF to a multiple of 8 bytes, for the ease of consumers sizing buffers,\
                       and so we can manage future extensions if required" );
        // Encoded (packed) size in bytes. Note that Width already includes rounding up to the next byte boundary.
        static constexpr uint32_t EncodedSize = ( Width / 8 );

        // Always Valid and InRange:
        constexpr bool IsValid() const { return true; }
        constexpr bool IsInRange() const { return true; }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackUsingNativeWidth( Priority, packer );
            HamJet::Types::PackUsingNativeWidth( WantMux, packer );
            HamJet::Types::PackUsingNativeWidth( HasMux, packer );
            packer.Skip( EndFillBits );
        }

        bool IsHigherPriority( const NegotiatedMultiplexerData& other ) const
        {
            // Multiplexers must be tolerant of seeing their own data reflected to them, therefore this is a strict less-than check.
            return ( Priority < other.Priority );
        }

        bool IsLowerPriority( const NegotiatedMultiplexerData& other ) const
        {
            // Multiplexers must be tolerant of seeing their own data reflected to them, therefore this is a strict greater-than check.
            return ( Priority > other.Priority );
        }
    };

    class NegotiatedMultiplexer
    {
    public:
        // A lower value is a higher priority. Should be based on something that is not expected to dynamically change during operation
        // (eg Unit GUID, Propulsion Line Location, etc).
        using Priority = NegotiatedMultiplexerData::PriorityT;
        static constexpr uint32_t ExpectedTickRate = 100;
        static constexpr uint32_t InitialWaitTime = 500;
        static constexpr uint32_t ClaimingMuxWaitTime = 300;
        static constexpr uint32_t PeerExpiryTime = 500;
        static_assert( ClaimingMuxWaitTime < PeerExpiryTime,
                       "To not re-claim the Mux after relinquishing it, a Peer must claim it before we retry." );

        constexpr explicit NegotiatedMultiplexer( Priority priority ) : _priority( priority ) {}

        /// Tick along the Negotiated Multiplexer. Once enough time has passed without any Peer Data coming in that would cause us to Lose,
        /// the Mux will change state to gradually go through the process of claiming the mux.
        ///
        void Tick();

        /// Handle Data from a Peer (any and all Peers).
        /// This may cause the Mux to be lost or relinquished, based on a negotiation between our own and our peer's Data.
        ///
        void HandlePeerData( const NegotiatedMultiplexerData& peerData );

        /// If we do not have the information required, or are in an unsuitable state to hold the mux, we can attempt to relinquish it.
        /// This may not succeed: if there is no other Peer who will take the mux, we must unwillingly hold on to it.
        /// Will have no effect at all if not in a state where the mux can be reqlinquished.
        /// Can and should be called repeatedly whenever required.
        ///
        void SetSuitability( bool isSuitable );

        /// Do we have the mux?
        /// If we do, no other Peer does.
        ///
        bool HasMux() const;

        /// Do we want the mux?
        /// We may or may not have it, whether or not we want it.
        /// We will not want the mux when we are attempting to relinquish it, when we see a Peer that we Lose to, or when first starting up.
        ///
        bool WantMux() const;

        /// Our Data, wrapped up ready to send to our Peers.
        ///
        NegotiatedMultiplexerData Data() const { return { _priority, WantMux(), HasMux() }; }

    private:
        bool ILose( const NegotiatedMultiplexerData& peerData ) const;

        enum class State
        {
            Standby,
            ClaimingMux,
            Active,
            StandDown,
        };

        State _state = State::Standby;
        Priority _priority;
        uint32_t _waitTimeout = InitialWaitTime;
        bool _isSuitable = true;
    };
}
