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

#pragma once

// Includes
#include "SystemMembership.h"
#include "AVX3Protocol/Protocol.h"


// Types

namespace AVX3
{
class PropulsionLineMembership : public SystemMembership
{
public:
    /// Construct Membership for a Propulsion Line Group Member
    ///
    PropulsionLineMembership( IsOverrideableFunctor* pisOverrideable );


    /// @see Membership::HandleSystemCredentialsMessage
    ///
    void HandleSystemCredentialsMessage( const HamJet::Protocols::AVX3Protocol::SystemCredentials& message,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

    /// @see Membership::HandleLocalUnitIdentityMessage
    ///
    void HandleLocalUnitIdentityMessage( const HamJet::Protocols::AVX3Protocol::LocalUnitIdentity& message,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

    /// @see Membership::CheckTimers
    ///
    void CheckTimers() override;

protected:
    HamJet::Types::AVX3Types::Group Group() const override { return HamJet::Types::AVX3Types::Group::PropulsionLine; }

    void UpdateLeaderStatus( HamJet::Types::HJTypes::GUID32 senderNodeGUID,
                             HamJet::Types::AVX3Types::LeadershipState senderLeadershipState ) override;

private:
    // For Membership that responds to LeadershipStatus messages, this should be 150ms
    // For Membership that only responds to Heartbeats, this should be 3000ms
    static constexpr uint32_t _LeaderExpiryTimeout = 150;

    // The PCU GUID we are allowed to latch to.
    // E.g. Every JCUControl must only latch to the PCUPropulsionLine node on its PropulsionLine Bus.
    HamJet::Types::HJTypes::GUID28 _localPCUGUID;


    HamJet::RTE::Timing::ExpiryTimer _leaderTimer;
    HamJet::RTE::Timing::ExpiryTimer _switchoverGraceTimer;

};

}
