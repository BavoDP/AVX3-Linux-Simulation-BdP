/// The base class for all Leadership implementations (and currently the ONLY Leadership implementation!).
/// This is the implementation interface for the static LeadershipManager class, providing most of the actual Leadership
/// functionality and the Leadership STM.
/// This design allows non-Leader Nodes to Doxygen-EXCLUDE Leadership and thus avoid a bunch of unnecessary Handler calls.
///

#pragma once

// Includes
#include <stdint.h>

#include "LeadershipSTM.h"
#include "RateLimitedSender.h"

#include "HamRTime/Patterns/Hermit.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "ISO11783Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"


// Types
namespace AVX3
{

class Leadership : public HamJet::RTE::Patterns::Hermit<Leadership>
{
public:

    /// Not default constructible
    ///
    Leadership() = delete;

    /// Construct...
    ///
    explicit Leadership( HamJet::Types::AVX3Types::Group groupToLead,
                         HamJet::Types::AVX3Types::Group localGroup = HamJet::Types::AVX3Types::Group::None );

    bool IsLeadershipEstablished() const;

    /// Returns true if we are Leader of the main Group, OR if there is a Local Group and we are leading that.
    bool IsLeading() const;

    /// Return true if this Node is leading the specified group
    /// Use Group::None for ANY group (true if we are Leader of the main Group, OR if there is a Local Group and we are leading that)
    bool IsLeading( HamJet::Types::AVX3Types::Group group ) const;

    /// Returns the Leadership State of this Node
    HamJet::Types::AVX3Types::LeadershipState State() const { return TranslateLeadershipState( _leadershipSTM.GetState() ); }

    bool PeerIsOK() const;

    bool LocalPeerIsOK() const;

    const HamJet::Models::SystemModels::AVX3::Node* PeerNode() const;


    /// Send Leadership Status every 50ms
    /// This is faster than the demand or feedback rate, because we want to keep the 'time until normal operation is resumed'
    /// (after a leader failure) as short as possible.
    ///
    /// @attribute Handler(CommandTick, 50)
    ///
    static void SendLeadershipStatus( bool forceChanged=false );

    /// Tick the Leadership - Checks whether we have a mandate, and checks up on our Peer (if we expect one)
    ///
    /// @attribute Handler(CommandTick, 10)
    ///
    static void Tick();

    /// Handle a received LeadershipStatus message - used to decide Leadership and track our Peer(s)
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus)
    ///
    static void HandleLeadershipStatus( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork );

    /// Handle a change in the Leadership STM
    ///
    /// @attribute Handler(LeadershipSTMStateChanged, Function)
    ///
    static void HandleLeadershipSTMStateChanged( const LeadershipSTM* psignallingSTM,
                                                 LeadershipSTM::State previous,
                                                 LeadershipSTM::State current );

    /// Reset all PeerTrackers on change of System Model
    ///
    /// @attribute Handler(SystemModelUpdated, Function)
    ///
    static void HandleSystemModelUpdated()
    {
        if ( Exists() )
        {
            // Negotiate LOCAL leadership BEFORE Group leadership
            if ( !Instance()._localPeer.Reset() )
            {
                // Go straight to negotiating Group leadership
                Instance()._leadershipSTM.LocalPeerIsMissing();
            }
            if ( !Instance()._peer.Reset() )
            {
                // Go straight to 'ACTIVE' and stay there - Do not pass GO, do not collect $200...
                Instance()._leadershipSTM.PeerIsMissing();
            }
        }
    }

private:

    /// Set to 'true' to enable extended Trace message output.
    static constexpr bool _Trace = false;

    enum class Redundancy : uint8_t
    {
        Invalid,
        NonRedundant,
        DualRedundantInternal,
        DualRedundantExternal
    };

    // An internal helper class to track a Peer
    struct PeerTracker
    {
    public:
        /// Construct a PeerTracker latched to no Node
        explicit PeerTracker( Redundancy mode, bool standbyIsLeaderToo =false ) :
            Mode( mode ),
            StandbyIsLeaderToo( standbyIsLeaderToo ),
            _platchedNode( nullptr ),
            _state( HamJet::Types::AVX3Types::LeadershipState::Uninitialised ),
            _isOperational( false )
        { }

        bool IsEnabled() const
        {
            return ( Mode == Redundancy::DualRedundantInternal ) || ( Mode == Redundancy::DualRedundantExternal );
        }

        /// Reset the Tracker and start looking for a Peer IF we expect one. In this case return 'true'.
        /// If the Tracker is disabled, return 'false'.
        bool Reset();

        /// Check whether the tracked Peer has expired.
        /// Will be true only if the Initial Wait Time has expired with no Peer being seen, or if a Peer is seen that later goes
        /// missing (for at least the Expiry Time).
        /// Disabled Trackers ALWAYS return 'false'.
        bool IsMissing() const { return IsEnabled() && _expiryTimer.IsExpired(); }

        /// Check whether this Peer is Operational.
        /// Disabled Trackers ALWAYS return 'true'.
        bool IsOperational() const { return !IsEnabled() || _isOperational; }

        /// Get whether this Node is Latched to a Peer Node.
        /// Disabled Trackers ALWAYS return 'nullptr'.
        bool IsLatched() const { return _platchedNode != nullptr; }

        /// Get whether the Latched Peer Node is Active
        /// Disabled Trackers ALWAYS return 'false'.
        bool IsActive()
        {
            return ( IsLatched() && ( _state == HamJet::Types::AVX3Types::LeadershipState::Active ) );
        }

        /// Get whether the Latched Peer Node is Standby
        /// Disabled Trackers ALWAYS return 'false'.
        bool IsStandby()
        {
            return ( IsLatched() && ( _state == HamJet::Types::AVX3Types::LeadershipState::Standby ) );
        }

        /// Process a received LeadershipStatus message, latching to this Peer if appropriate.
        /// If we still need a Peer and this could be it, OR if this is deemed to be a better Peer to latch to, then this
        /// function will latch to it.
        /// Returns 'true' if we are latched to this Peer.
        /// NOTE - Assumes that the 'Group', etc, has already been checked and this is indeed a potential Peer
        bool UpdateLatchedNode( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Get a pointer to the Peer Node (if it is currently latched and present)
        const HamJet::Models::SystemModels::AVX3::Node* PeerNode() const
        {
            return ( !IsEnabled() || !IsLatched() || IsMissing() ) ? nullptr : _platchedNode;
        }

        const Redundancy Mode;
        // This is set if a Node in Standby / Stand-Down Reserve should also be considered as a 'Leader' (as some Local Groups do).
        const bool StandbyIsLeaderToo;

    private:
        /// Latch to the given Peer Node.
        /// Assumes ALL valid checks have been done and this is indeed the droid we're looking for...
        void Latch( HamJet::Protocols::ISO11783Protocol::Address address,
                    HamJet::Comms::Network::NetworkPortReference network );

        /// Get whether a given GUID and NodeNumber matches the Latched Peer
        bool IsLatchedTo( HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber nodeNumber ) const;

        HamJet::RTE::Timing::ExpiryTimer _expiryTimer;

        // We can't latch to a Peer until we've seen a SystemCredentials message AND a LeadershipStatus message
        // Therefore we can't treat the Peer as missing on startup until at least 3 seconds in.
        static constexpr uint32_t _InitialWaitTime = 3000;
        HamJet::RTE::Timing::ExpiryTimer _initialWaitTimer;

        HamJet::Models::SystemModels::AVX3::Node* _platchedNode;
        HamJet::Types::AVX3Types::LeadershipState _state;
        bool _isOperational;
    };

    // Compare the state of a Peer to our own state. Updates the state machine if required.
    void HandlePeerUpdated( HamJet::Protocols::AVX3Protocol::LeadershipStatus peerStatus, PeerTracker& peer );

    void UpdateAndCheckMandate();


    static Redundancy DetermineRedundancy( HamJet::Types::AVX3Types::Group groupBeingLed );

    static HamJet::Types::AVX3Types::LeadershipState TranslateLeadershipState( LeadershipSTM::State state );


    using TrustingMemberCount = uint8_t;
    using FaultCount = uint8_t;
    using LeadershipStatusChangeDetector = HamJet::RTE::Utilities::ChangeDetector4<HamJet::Types::AVX3Types::LeadershipState,
                                                                                   TrustingMemberCount, FaultCount, bool>;
    LeadershipStatusChangeDetector _leadershipStatusChangeDetector;
    RateLimitedSender _leadershipStatusSender;

    const HamJet::Types::AVX3Types::Group _Group;
    const HamJet::Types::AVX3Types::Group _LocalGroup;

    // Store these locally for fast access
    const HamJet::Types::HJTypes::GUID28 _UnitGUID;
    const HamJet::Types::HJTypes::NodeNumber _NodeNumber;
    /// These values are updated every time the LeadershipStatus is sent.
    /// This way all other functions will act consistently with what was sent out, and our Peer will always have the same view
    /// of us as we have of ourselves, avoiding race conditions that could lead to both nodes going Stand-down/Standby
    /// (from which there is no escape).
    /// The LeadershipSTM is ONLY driven by receiving a message from our Peer, OR our Peer going missing on Tick.
    /// And it only uses these stored values in comparison to the ones sent from the Peer.
    TrustingMemberCount _trustingMemberCount;
    FaultCount _faultCount;
    FaultCount _muxSwitchingFaultCount;
    bool _isOperational;

    bool _hasMandate;
    const bool _AutomaticMandate;

    PeerTracker _peer;
    PeerTracker _localPeer;

    // LAST in the list so it is constructed AFTER everything else has been initialised
    LeadershipSTM _leadershipSTM;
};

}
// namespace AVX3
