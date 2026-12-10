/// Definition of Membership for members of no Group.
/// Not a SystemMembership, but implements the Membership base class in a manually controllable way.
///
/// Leaders:
///     None (controlled manually)
/// Members:
///     SDUSupport
///

#pragma once

// Includes
#include "Membership.h"

#include "HamRTime/Timing/ExpiryTimer.h"
#include "ElectionMonitor.h"


// Types

namespace AVX3
{
    class ManualMembership : public Membership
    {
    public:
        /// Manual Membership is always Override-able
        ///
        ManualMembership() :
            Membership( nullptr ),
            _currentSystemKey( HamJet::Types::HJTypes::Key32::None )
        { }

        /// Copy the System Key of the current best Active VCU (the one with the most Trusting Members).
        /// This will force that VCU to treat this Member as its Leader.
        ///
        void MimicActiveSystemKey();

        /// Return the current system key
        ///
        HamJet::Types::HJTypes::Key32 CurrentSystemKey() const { return _currentSystemKey; };

        /// Override any Members that are following us.
        ///
        void Override();

        /// Stop any Members that are following us.
        ///
        void Stop();

        /// Undo any current changes and relinquish Leadership.
        ///
        void Relinquish();

        /// Set the Group Type we wish to track the Leader of
        void SetLeaderGroup( HamJet::Types::AVX3Types::Group leaderGroupToTrack );

        /// Return the currently followed "Leader" Node (if any)
        /// This uses an Election Monitor to find the best Leader, rather than the usual "first come first served" Leadership.
        ///
        const HamJet::Models::SystemModels::AVX3::Node* LeaderNode() const;

        /// Return the detected "Leader" Nodes that we are NOT following (if any)
        /// Optional - nodes from a particular unit
        ///
        ElectionMonitor::CandidateLeaderNodesList NonLeaderNodes( HamJet::Types::HJTypes::GUID28 unitGUID ) const;

        /// Manual Memberships aren't like the other SystemMembership-based ones.
        /// All of the usual pure virtual methods are very, very different indeed.
        /// PENDING: It may be required to use these to recognise another Leader of the Support Group
        /// and Relinquish in that case. But then this is no longer just Manual Membership.
        /// In the words of Saitama, I'll leave tomorrow's problems to tomorrow's me.

        /// @see Membership::CheckTimers
        ///
        void CheckTimers() override;

        /// @see Membership::HandleHeartbeatMessage
        ///
        void HandleHeartbeatMessage( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override
        {
            // Not Required
        }

        /// @see Membership::HandleLeadershipStatusMessage
        ///
        void HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

        /// @see Membership::HandleSystemCredentialsMessage
        ///
        void HandleSystemCredentialsMessage( const HamJet::Protocols::AVX3Protocol::SystemCredentials& message,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

        /// @see Membership::IsMembershipEstablished
        ///
        bool IsMembershipEstablished() const override;

        /// @see Membership::IsLeader
        ///
        bool IsLeader( const HamJet::Models::SystemModels::AVX3::Unit& unit ) const override;

        /// @see Membership::IsLeader
        ///
        bool IsLeader( HamJet::Types::HJTypes::GUID32 nodeGUID ) const override;

        /// @see Membership::IsLastSeenLeader
        ///
        bool IsLastSeenLeader( const HamJet::Models::SystemModels::AVX3::Unit& unit ) const override;

        /// @see Membership::IsLastLatchedLeader
        ///
        bool IsLastLatchedLeader( HamJet::Types::HJTypes::GUID32 nodeGUID ) const override;

    private:
        ElectionMonitor _electionMonitor;
        HamJet::Types::HJTypes::Key32 _currentSystemKey;

    };
}
