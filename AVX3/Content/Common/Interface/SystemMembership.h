/// A base class for the Support, Remote, PropulsionLine and Backup Membership implementations.
///

#pragma once

// Includes
#include "Membership.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Patterns/Functor.h"


// Types
namespace AVX3
{
    class SystemMembership : public Membership
    {
    public:
        /// @see Membership::CheckTimers
        ///
        /// Inheriting classes that also override this should be sure to call this function
        /// in their own implementation.
        ///
        void CheckTimers() override;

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

        /// @see Membership::HandleHeartbeatMessage
        ///
        void HandleHeartbeatMessage( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

        /// @see Membership::HandleLeadershipStatusMessage
        ///
        void HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

        /// Return the Group this Node is a Member of.
        /// MUST be implemented by inheriting classes.
        virtual HamJet::Types::AVX3Types::Group Group() const = 0;

    protected:
        /// Construct System Membership
        /// Protected as this should only be constructed by an inheriting class
        ///
        explicit SystemMembership( IsOverrideableFunctor* pisOverrideable );

        /// Update the Override Status from information about another Node in the System.
        /// If it is the Leader and we're override-able, we'll follow it.
        ///
        void UpdateOverrideStatus( HamJet::Types::HJTypes::GUID32 senderNodeGUID,
                                   bool senderIsOverridden );

        /// Update the Override Status from information about another Node in the System.
        /// If it is the Leader and we're overridden, we'll follow it.
        ///
        void UpdateStoppedStatus( HamJet::Types::HJTypes::GUID32 senderNodeGUID,
                                  bool senderIsStopped );

        /// Returns whether we trusted this SystemKey
        /// Will also kick off the fetching of our Node Record(s) if necessary
        bool UpdateLeaderSystemKey( HamJet::Types::HJTypes::Key32 systemKey,
                                    HamJet::Protocols::ISO11783Protocol::Address senderSourceAddress,
                                    HamJet::Comms::Network::NetworkPortReference senderSourceNetwork );

        void UpdateLeaderTrustWithoutSystemKey( bool trust );

        bool HasLeader() const;

        void SetLeader( HamJet::Types::HJTypes::GUID32 nodeGUID );

        void ClearLeader();

        /// Update the Leadership Status of a Leader for the Group this Node is a Member of.
        /// Called on reception of LeadershipStatus messages and filtered for Leaders of the Group this Node is a Member of.
        virtual void UpdateLeaderStatus( HamJet::Types::HJTypes::GUID32 senderNodeGUID,
                                         HamJet::Types::AVX3Types::LeadershipState senderLeadershipState ) = 0;

    private:
        /// True to turn debug/trace messages on.
        static const bool _Trace = true;

        // Timeout after three missed messages.
        // Overridden is sent in Heartbeats for all MembershipManagers
        static constexpr uint32_t _OverrideTimeout = 3000;
        static constexpr uint32_t _StoppedTimeout = 3000;

        /// Callback used when we have successfully retrieved ALL Node Data from our glorious Leader.
        /// Used to trigger a re-load of the current Node Record.
        /// NOTE that we don't care about failure - all that will happen is that we will re-try at the next reception of a System Key that is
        /// different from our current one.
        ///
        void OnAllNodeDataRetrieved();
        HamJet::RTE::Patterns::Functor<SystemMembership, void> _onAllNodeDataRetrieved;

        /// Notify other classes that all node data we've just retrieved
        /// from the leader has been loaded.
        ///
        /// @attribute Trigger(AllRetrievedNodeDataLoaded, Function)
        ///
        void AllRetrievedNodeDataLoaded();

        HamJet::Types::HJTypes::GUID32 _leaderNodeGUID;
        HamJet::Types::HJTypes::GUID32 _lastSeenLeaderNodeGUID;
        bool _systemMembershipIsEstablished;

        HamJet::RTE::Timing::ExpiryTimer _leaderOverriddenTimer;
        HamJet::RTE::Timing::ExpiryTimer _leaderStoppedTimer;

    };
}
