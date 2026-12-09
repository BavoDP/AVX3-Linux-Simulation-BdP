/// Definition of Membership for members of no Group that can latch to anything they want by HEARTBEAT (NOT Leadership Status).
/// Not a SystemMembership, but implements the Membership base class in a limited way.
///
/// Leaders:
///     None (controlled manually)
/// Members:
///     HRJUConsole
///

#pragma once

// Includes
#include "Membership.h"


// Types

namespace AVX3
{
class PrivateMembership : public Membership
{
public:
    /// Manual Membership is always Override-able
    ///
    PrivateMembership() :
        Membership( nullptr ),
        _pleaderNode( nullptr ),
        _leaderType( HamJet::Types::AVX3Types::AppType::Unknown )
    { }

    /// Set the Type of Leader we wish to latch to and follow
    void SetLeaderType( HamJet::Types::AVX3Types::AppType leaderTypeToFollow );

    /// Return the currently followed "Leader" Node (if any)
    ///
    const HamJet::Models::SystemModels::AVX3::Node* LeaderNode() { return _pleaderNode; }

    /// Private Memberships aren't like the other SystemMembership-based ones.
    /// All of the usual pure virtual methods are very, very different indeed.


    /// @see Membership::CheckTimers
    ///
    void CheckTimers() override;

    /// @see Membership::HandleHeartbeatMessage
    ///
    void HandleHeartbeatMessage( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                 HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

    /// @see Membership::HandleLeadershipStatusMessage
    ///
    void HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override
    {
        // Not Required
    }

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
    const HamJet::Models::SystemModels::AVX3::Node* _pleaderNode;
    HamJet::Types::AVX3Types::AppType _leaderType;

};

}
// namespace AVX3
