/// Implements membership for units that can *either* belong to the Vessel or Propulsion-Line group,
/// depending on what bus they sit on. Membership must work pre-binding, so we rely on what messages
/// we can see to determine membership type. This class builds either a VesselMembership or a PropulsionLineMembership,
/// then defers all other calls to that.
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "HJDataUtilities/Builder.h"

#include "Membership.h"
#include "PropulsionLineMembership.h"
#include "VesselMembership.h"


namespace AVX3
{
    class VesselOrPropulsionLineMembership : public IMembership
    {
    public:

        explicit VesselOrPropulsionLineMembership( Membership::IsOverrideableFunctor* pisOverrideable );

        ~VesselOrPropulsionLineMembership() override = default;

        void SetBoundGroup( HamJet::Types::AVX3Types::Group boundGroup );

    private:
        void HandleSystemCredentialsMessage( const HamJet::Protocols::AVX3Protocol::SystemCredentials& message,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

        void HandleLocalUnitIdentityMessage( const HamJet::Protocols::AVX3Protocol::LocalUnitIdentity& message,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

        void HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

        void HandleHeartbeatMessage( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

        void CheckTimers();

        void SetSystemKey( HamJet::Types::HJTypes::Key32 systemKey ) override;

        HamJet::Types::HJTypes::Key32 SystemKey() const override;

        bool IsOverridden() const override;

        bool IsStopped() const override;

        bool IsOverrideable() const override;

        bool IsFollowingLeader() const override;

        void SetIsFollowingLeader( bool isFollowingLeader ) override;

        bool IsMembershipEstablished() const override;

        bool IsLeader( const HamJet::Models::SystemModels::AVX3::Unit& unit ) const override;

        bool IsLeader( HamJet::Types::HJTypes::GUID32 nodeGUID ) const override;

        bool IsLastSeenLeader( const HamJet::Models::SystemModels::AVX3::Unit& unit ) const override;

        bool IsLastLatchedLeader( HamJet::Types::HJTypes::GUID32 nodeGUID ) const override;

        void SetIsOverridden( bool isOverridden ) override;

        void SetIsStopped( bool isStopped ) override;

        using MembershipImplementation = HamJet::Data::Utilities::Builder<IMembership, VesselMembership, PropulsionLineMembership>;

        Membership::IsOverrideableFunctor* _pisOverrideable;
        MembershipImplementation _membership;

        HamJet::Types::HJTypes::Key32 _preGroupDeterminationSystemKey = HamJet::Types::HJTypes::Key32::None;
    };

}
