/// Implements common code for the Remote System Membership (Support and Vessel Groups).
///

#pragma once

// Includes
#include "SystemMembership.h"
#include "AVX3Protocol/Protocol.h"


// Defines & Macros

// Types

namespace AVX3
{
    class RemoteMembership : public SystemMembership
    {
    public:

        /// Construct a Membership Manager for a Vessel Group Member
        ///
        explicit RemoteMembership( IsOverrideableFunctor* pisOverrideable );

        /// @see BaseMembershipManager::HandleSystemCredentialsMessage
        ///
        void HandleSystemCredentialsMessage( const HamJet::Protocols::AVX3Protocol::SystemCredentials& message,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

        /// @see BaseMembershipManager::HandleSystemCredentialsMessage
        ///
        void CheckTimers();

    protected:

        void UpdateLeaderStatus( HamJet::Types::HJTypes::GUID32 senderNodeGUID,
                                 HamJet::Types::AVX3Types::LeadershipState senderLeadershipState ) override;

    private:
        /// Switch the Leader over to the Deputy (should only be called if we have one).
        /// NOTE that we only track 'Active' Deputies - a 'Standby' or 'Standdown' Leader is not counted as a Deputy.
        ///
        void SwitchToDeputy();

        /// Derived classes may insert their own special handling code for when the Leader is Lost
        ///
        virtual void HandleLeaderLost() = 0;

        // For Membership that responds to LeadershipStatus messages, this should be 150ms
        // For Membership that only responds to Heartbeats, this should be 3000ms
        static constexpr uint32_t _LeaderExpiryTimeout = 150;

        HamJet::RTE::Timing::ExpiryTimer _leaderTimer;
        HamJet::RTE::Timing::ExpiryTimer _deputyTimer;
        HamJet::RTE::Timing::ExpiryTimer _switchoverGraceTimer;

        bool _deputyTrustEstablished;
        // NOTE that we only track 'Active' Deputies - a 'Standby' or 'Standdown' Leader is not counted as a Deputy
        HamJet::Types::HJTypes::GUID32 _deputyNodeGUID;

    };

}