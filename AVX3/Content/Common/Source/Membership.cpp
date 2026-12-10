/// A common base class for all Membership implementations.
/// Intended to be used as the implementation interface for the static MembershipManager class,
/// with Group specific implementations providing most of the actual functionality.
/// Interactions between implementations and this base are controlled via the protected
/// section of the interface.
/// Interactions with the rest of the application are handled through the private Triggers,
/// and through the static MembershipManager class forwarding calls to the public interface.
///

// Includes
#include "Membership.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Comms::Network;

// Class Implementation
Membership::Membership( IsOverrideableFunctor* pisOverrideable ) :
    _pisOverrideable( pisOverrideable ),
    _isOverridden( false ),
    _isStopped( false ),
    _isFollowingLeader( true ),
    _systemKey( Key32::None )
{}


void Membership::SetSystemKey( Key32 systemKey )
{
    HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: New key = %u", __FUNCTION__, systemKey.BaseValue() );
    _systemKey = systemKey;
    SystemKeyUpdated( systemKey );
}

Key32 Membership::SystemKey() const
{
    return _systemKey;
}

bool Membership::IsOverridden() const
{
    return _isOverridden;
}

bool Membership::IsStopped() const
{
    return _isStopped;
}

bool Membership::IsOverrideable() const
{
    if ( _pisOverrideable == nullptr )
    {
        // Default usage where a node is always override-able.
        return true;
    }
    else
    {
        // For specific cases where nodes need to do checks to determine if they are override-able or not.
        // Initialise this functor in the group specific manager if you wish to use it.
        return ( ( *_pisOverrideable )( ) );
    }
}

bool Membership::IsFollowingLeader() const
{
    return _isFollowingLeader;
}

void Membership::SetIsFollowingLeader( bool isFollowingLeader )
{
    _isFollowingLeader = isFollowingLeader;
}

void Membership::SetIsOverridden( bool isOverridden )
{
    _isOverridden = isOverridden;
    if ( _isOverridden )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: OverrideActive", __FUNCTION__ );
        OverrideActive();
    }
    else
    {
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: OverrideCancelled", __FUNCTION__ );
        OverrideCancelled();
    }
}

void Membership::SetIsStopped( bool isStopped )
{
    _isStopped = isStopped;
    if ( _isStopped )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: StoppedActive", __FUNCTION__ );
        StoppedActive();
    }
    else
    {
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: StoppedCancelled", __FUNCTION__ );
        StoppedCancelled();
    }
}

bool Membership::IsTrustEstablished( Key32 leaderSystemKey ) const
{
    // Trust is established if:
    //   - Member's system key is Valid AND
    //   - Leader's system key is Valid AND
    //   - Member's system key is the same as leader's system key
    //
    return ( IsValid( leaderSystemKey ) &&
           ( SystemKey() == leaderSystemKey ) );
}

void Membership::HandleLocalUnitIdentityMessage( const AVX3Protocol::LocalUnitIdentity& message,
                                                 ISO11783Protocol::Address sourceAddress,
                                                 NetworkPortReference sourceNetwork )
{
    // Completely ignore this message
    (void)message;
    (void)sourceAddress;
    (void)sourceNetwork;
}
