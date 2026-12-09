/// The static interface for the MembershipManager.
/// Creates a specific implementation on Initialisation, depending on the
/// Group the Node App is a member of.
///

// Includes

#include "MembershipManager.h"

#include "Node.h"
#include "OperatingConditionManager.h"

#include "HJIdentity/NodeIdentity.h"
#include "HJNetworkComms/NetworkService.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Comms;
using namespace HamJet::Characteristics;
using namespace HamJet::RTE::Timing;
using namespace HamJet::SystemAccess::AVX3;


// Class Implementation
namespace AVX3
{
    MembershipManager::MembershipImplementation MembershipManager::_membership;
    Network::NetworkPortReference MembershipManager::_txNetworkReference( Network::NoNetwork );
    AVX3Types::Group MembershipManager::_group( AVX3Types::Group::None );
    bool MembershipManager::_manualMembershipActivitiesAreEnabled( false );


    void MembershipManager::Init( AVX3Types::Group group,
                                  const Membership::IsOverrideableFunctor* pisOverrideable )
    {
        _group = group;

        switch ( group )
        {
        case AVX3Types::Group::None:
            _membership.Make<ManualMembership>();
            // Membership Activities for Support Group Nodes are ENABLED by default unless turned OFF
            EnableManualMembershipActivities();
            break;
        case AVX3Types::Group::Private:
            _membership.Make<PrivateMembership>();
            break;
        case AVX3Types::Group::Backup:
            _membership.Emplace<BackupMembership>( pisOverrideable );
            break;
        case AVX3Types::Group::Vessel:
            _membership.Emplace<VesselMembership>( pisOverrideable );
            break;
        case AVX3Types::Group::PropulsionLine:
            _membership.Emplace<PropulsionLineMembership>( pisOverrideable );
            break;
        case AVX3Types::Group::Support:
            _membership.Emplace<SupportMembership>( pisOverrideable );
            break;
        case AVX3Types::Group::VesselOrPropulsionLine:
            _membership.Emplace<VesselOrPropulsionLineMembership>( pisOverrideable );
            break;
        default:
            // Not yet implemented, trace assert as this is a programming error not dependent on any runtime data
            HamJet::RTE::Diagnostics::Trace::WriteLine( "%s, No Membership Implementation for Members of the %s group",
                                                        __FUNCTION__, AVX3Types::ToString( group ) );
            _TRACE_ASSERT_( false );
            break;
        }
        // Start with a blank Key - NodeDataManager has not been initialised yet...
        UpdateSystemKey( HJTypes::Key32::None );
    }

    void MembershipManager::HandleAllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference )
    {
        _txNetworkReference = networkReference;
    }

    bool MembershipManager::IsOverridden()
    {
        return _membership.Get().IsOverridden();
    }

    bool MembershipManager::IsStopped()
    {
        return _membership.Get().IsStopped();
    }

    bool MembershipManager::IsOverrideable()
    {
        return _membership.Get().IsOverrideable();
    }

    HJTypes::Key32 MembershipManager::SystemKey()
    {
        return _membership.Get().SystemKey();
    }

    void MembershipManager::ForceOverridden( bool isOverridden )
    {
        IMembership& membership = _membership.Get();

        if ( !membership.IsFollowingLeader() &&
             membership.IsOverridden() != isOverridden )
        {
            membership.SetIsOverridden( isOverridden );
        }
    }

    void MembershipManager::ForceStopped( bool isStopped )
    {
        IMembership& membership = _membership.Get();

        if ( !membership.IsFollowingLeader() &&
             membership.IsStopped() != isStopped )
        {
            membership.SetIsStopped( isStopped );
        }
    }

    bool MembershipManager::IsLeader( const HamJet::Models::SystemModels::AVX3::Unit& unit )
    {
        return _membership.Get().IsLeader( unit );
    }

    bool MembershipManager::IsLeader( HJTypes::GUID32 nodeGUID )
    {
        return _membership.Get().IsLeader( nodeGUID );
    }

    void MembershipManager::SetIsFollowingLeader( bool isFollowingLeader )
    {
        if ( _membership.Exists() )
        {
            _membership.Get().SetIsFollowingLeader( isFollowingLeader );
        }
    }

    bool MembershipManager::IsLastSeenLeader( const HamJet::Models::SystemModels::AVX3::Unit& unit )
    {
        return _membership.Get().IsLastSeenLeader( unit );
    }

    bool MembershipManager::IsLastLatchedLeader( HJTypes::GUID32 nodeGUID )
    {
        return _membership.Get().IsLastLatchedLeader( nodeGUID );
    }

    bool MembershipManager::IsMembershipEstablished()
    {
        return _membership.Get().IsMembershipEstablished();
    }

    ManualMembership* MembershipManager::GetManualMembership()
    {
        if ( _group != AVX3Types::Group::None )
        {
            return nullptr;
        }
        // Downcast should be safe:
        return static_cast<ManualMembership*>( &( _membership.Get() ) );
    }

    PrivateMembership* MembershipManager::GetPrivateMembership()
    {
        if ( _group != AVX3Types::Group::Private )
        {
            return nullptr;
        }
        // Downcast should be safe:
        return static_cast<PrivateMembership*>(&(_membership.Get()));
    }

    VesselOrPropulsionLineMembership* MembershipManager::GetVesselOrPropulsionLineMembership()
    {
        if ( _group != AVX3Types::Group::VesselOrPropulsionLine )
        {
            return nullptr;
        }
        // Downcast should be safe:
        return static_cast<VesselOrPropulsionLineMembership*>(&(_membership.Get()));
    }


    /// Call any expiry triggers if any timers have expired
    ///
    /// Has attribute Handler(CommandTick, 10)
    ///
    void MembershipManager::CheckTimers()
    {
        _membership.Get().CheckTimers();
    }

    void MembershipManager::SendSystemCredentials()
    {
        if ( !MembershipActivitiesAreEnabled() )
        {
            return;
        }

        // Always send SystemCredentials, no matter what the Operating Condition
        AVX3Protocol::SystemCredentials message( MembershipManager::SystemKey(),
                                                 Identity::NodeIdentity::UnitGUID(),
                                                 Identity::NodeIdentity::NodeNumber() );
        NodeTracker::HandleSystemCredentials( message, NodeTracker::LocalNetworkPortReference, NodeTracker::LocalAddress );
        Network::NetworkService::Send( &message, _txNetworkReference );
    }

    HJTypes::Key32 MembershipManager::ComputeSystemKey( HJTypes::Key32 bindingKey )
    {
        // SystemKey is BindingKey XOR PackageVersion hash UNLESS BindingKey is Invalid (i.e. no NodeRecord)
        if ( !IsValid( bindingKey ) )
        {
            return HJTypes::Key32::None;
        }
        else
        {
            return ( bindingKey ^ Identity::NodeIdentity::PackageVersion().Hash() );
        }
    }

    /// Update the SystemKey based on the new BindingKey and the SoftwareVersion
    /// Has ATattribute Handler(BindingKeyUpdated, Function)
    ///
    void MembershipManager::UpdateSystemKey( HJTypes::Key32 newBindingKey )
    {
        // We assume that caller checks the OperatingCondition is Stopped or
        // NonFunctional before updating the BindingKey and calling this trigger.
        _DEBUG_ASSERT_( (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) );

        _membership.Get().SetSystemKey( ComputeSystemKey( newBindingKey ) );
    }

    void MembershipManager::HandleHeartbeatMessage( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork )
    {
        _membership.Get().HandleHeartbeatMessage( message, sourceAddress, sourceNetwork );
    }

    void MembershipManager::HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                                           HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                           HamJet::Comms::Network::NetworkPortReference sourceNetwork )
    {
        _membership.Get().HandleLeadershipStatusMessage( message, sourceAddress, sourceNetwork );
    }

    void MembershipManager::HandleSystemCredentialsMessage( const HamJet::Protocols::AVX3Protocol::SystemCredentials& message,
                                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork )
    {
        _membership.Get().HandleSystemCredentialsMessage( message, sourceAddress, sourceNetwork );
    }

    void MembershipManager::HandleLocalUnitIdentityMessage( const HamJet::Protocols::AVX3Protocol::LocalUnitIdentity& message,
                                                           HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                           HamJet::Comms::Network::NetworkPortReference sourceNetwork )
    {
        _membership.Get().HandleLocalUnitIdentityMessage( message, sourceAddress, sourceNetwork );
    }
    void MembershipManager::EnableManualMembershipActivities()
    {
        _DEBUG_ASSERT_INFO_( _group == AVX3Types::Group::None, "This feature is only intended to be used by the SDU Support Node" );
        _manualMembershipActivitiesAreEnabled = true;
    }

    void MembershipManager::DisableManualMembershipActivities()
    {
        _DEBUG_ASSERT_INFO_( _group == AVX3Types::Group::None, "This feature is only intended to be used by the SDU Support Node" );
        _manualMembershipActivitiesAreEnabled = false;
    }

}
