/// Implements membership for units that can *either* belong to the Vessel or Propulsion-Line group,
/// depending on what bus they sit on. Membership must work pre-binding, so we rely on what messages
/// we can see to determine membership type. This class builds either a VesselMembership or a PropulsionLineMembership,
/// then defers all other calls to that.
///

// Includes
#include "VesselOrPropulsionLineMembership.h"

#include "HJIdentity/NodeIdentity.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJTypes/Convert.h"

using namespace AVX3;
using namespace HamJet::Characteristics;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Comms::Network;

using HamJet::Models::SystemModels::AVX3::Unit;
using HamJet::Types::AVX3Types::Group;

VesselOrPropulsionLineMembership::VesselOrPropulsionLineMembership( Membership::IsOverrideableFunctor* pisOverrideable ) :
    _pisOverrideable( pisOverrideable )
{
}

void VesselOrPropulsionLineMembership::SetBoundGroup( Group boundGroup )
{
    // Destroy any existing membership
    auto systemKey = _preGroupDeterminationSystemKey;
    bool isStopped = true;
    bool isOverridden = true;

    if ( _membership.Exists() )
    {
        // Carry over the System Key from the previous membership
        systemKey = _membership.Get().SystemKey();
        // Carry over the status of IsStopped from the previous membership
        isStopped = _membership.Get().IsStopped();
        // Carry Override-able status from the previous membership
        isOverridden = _membership.Get().IsOverridden();
    }

    if ( boundGroup == Group::Vessel )
    {
        _membership.Emplace<VesselMembership>( _pisOverrideable );
        _membership.Get().SetSystemKey( systemKey );
        _membership.Get().SetIsStopped( isStopped );
        _membership.Get().SetIsOverridden( isOverridden );
    }
    else if ( boundGroup == Group::PropulsionLine )
    {
        _membership.Emplace<PropulsionLineMembership>( _pisOverrideable );
        _membership.Get().SetSystemKey( systemKey );
        _membership.Get().SetIsStopped( isStopped );
        _membership.Get().SetIsOverridden( isOverridden );
    }
    else
    {
        // Group::None is the only other valid option
        // Don't create membership - we'll latch to the next valid leader we see and
        // create membership then
        _DEBUG_ASSERT_( boundGroup == Group::None );
    }
}

void VesselOrPropulsionLineMembership::HandleSystemCredentialsMessage( const AVX3Protocol::SystemCredentials& message,
                                                            ISO11783Protocol::Address sourceAddress,
                                                            NetworkPortReference sourceNetwork )
{
    if ( _membership.Exists() )
    {
        _membership.Get().HandleSystemCredentialsMessage( message, sourceAddress, sourceNetwork );
    }
}

void VesselOrPropulsionLineMembership::HandleLeadershipStatusMessage( const AVX3Protocol::LeadershipStatus& message,
                                                                      ISO11783Protocol::Address sourceAddress,
                                                                      NetworkPortReference sourceNetwork )
{
    if ( !_membership.Exists() &&
         message.LeaderGroup == Group::Vessel )
    {
        // We can see a Vessel Group leader and we don't have a leader already
        // - we must be part of the Vessel Group!
        _membership.Emplace<VesselMembership>( _pisOverrideable );
        _membership.Get().SetSystemKey( _preGroupDeterminationSystemKey );
    }
    if ( _membership.Exists() )
    {
        _membership.Get().HandleLeadershipStatusMessage( message, sourceAddress, sourceNetwork );
    }
}

void VesselOrPropulsionLineMembership::HandleLocalUnitIdentityMessage( const AVX3Protocol::LocalUnitIdentity& message,
                                                                       ISO11783Protocol::Address sourceAddress,
                                                                       NetworkPortReference sourceNetwork )
{
    if ( !_membership.Exists() )
    {
        // We can see a Propulsion Group leader and we don't have a leader already
        // - we must be part of the Propulsion Group!
        _membership.Emplace<PropulsionLineMembership>( _pisOverrideable );
        _membership.Get().SetSystemKey( _preGroupDeterminationSystemKey );
    }
    if ( _membership.Exists() )
    {
        _membership.Get().HandleLocalUnitIdentityMessage( message, sourceAddress, sourceNetwork );
    }
}

void VesselOrPropulsionLineMembership::HandleHeartbeatMessage( const AVX3Protocol::Heartbeat& message, ISO11783Protocol::Address sourceAddress,
                                                    NetworkPortReference sourceNetwork )
{
    if ( _membership.Exists() )
    {
        _membership.Get().HandleHeartbeatMessage( message, sourceAddress, sourceNetwork );
    }
}

void VesselOrPropulsionLineMembership::CheckTimers()
{
    if ( _membership.Exists() )
    {
        _membership.Get().CheckTimers();
    }
}

void VesselOrPropulsionLineMembership::SetSystemKey( HJTypes::Key32 systemKey )
{
    if ( _membership.Exists() )
    {
        _membership.Get().SetSystemKey( systemKey );
    }
    else
    {
        _preGroupDeterminationSystemKey = systemKey;
    }
}

HJTypes::Key32 VesselOrPropulsionLineMembership::SystemKey() const
{
    if ( _membership.Exists() )
    {
        return _membership.Get().SystemKey();
    }
    else
    {
        return _preGroupDeterminationSystemKey;
    }
    return HJTypes::Key32::None;
}

bool VesselOrPropulsionLineMembership::IsOverridden() const
{
    if ( _membership.Exists() )
    {
        return _membership.Get().IsOverridden();
    }
    return false;
}

bool VesselOrPropulsionLineMembership::IsStopped() const
{
    if ( _membership.Exists() )
    {
        return _membership.Get().IsStopped();
    }
    return false;
}

bool VesselOrPropulsionLineMembership::IsOverrideable() const
{
    if ( _membership.Exists() )
    {
        return _membership.Get().IsOverrideable();
    }
    return false;
}

bool VesselOrPropulsionLineMembership::IsFollowingLeader() const
{
    if ( _membership.Exists() )
    {
        return _membership.Get().IsFollowingLeader();
    }
    return false;
}

void VesselOrPropulsionLineMembership::SetIsFollowingLeader( bool isFollowingLeader )
{
    if ( _membership.Exists() )
    {
         _membership.Get().SetIsFollowingLeader( isFollowingLeader );
    }
}

bool VesselOrPropulsionLineMembership::IsMembershipEstablished() const
{
    if ( _membership.Exists() )
    {
        return _membership.Get().IsMembershipEstablished();
    }
    return false;
}

bool VesselOrPropulsionLineMembership::IsLeader( const Unit& unit ) const
{
    if ( _membership.Exists() )
    {
        return _membership.Get().IsLeader( unit );
    }
    return false;
}

bool VesselOrPropulsionLineMembership::IsLeader( GUID32 nodeGUID ) const
{
    if ( _membership.Exists() )
    {
        return _membership.Get().IsLeader( nodeGUID );
    }
    return false;
}

bool VesselOrPropulsionLineMembership::IsLastSeenLeader( const Unit& unit ) const
{
    if ( _membership.Exists() )
    {
        return _membership.Get().IsLastSeenLeader( unit );
    }
    return false;
}

bool VesselOrPropulsionLineMembership::IsLastLatchedLeader( GUID32 nodeGUID ) const
{
    if ( _membership.Exists() )
    {
        return _membership.Get().IsLastLatchedLeader( nodeGUID );
    }
    return false;
}

void VesselOrPropulsionLineMembership::SetIsOverridden( bool isOverridden )
{
    if ( _membership.Exists() )
    {
        _membership.Get().SetIsOverridden( isOverridden );
    }
}

void VesselOrPropulsionLineMembership::SetIsStopped( bool isStopped )
{
    if ( _membership.Exists() )
    {
        _membership.Get().SetIsStopped( isStopped );
    }
}

