/// A static class providing useful functions regarding group member nodes
///

// Includes
#include "AVX3SystemTracking/GroupMemberNodeTracker.h"
#include "AVX3SystemModel/Caster.h"

using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;


// Types

namespace HamJet::SystemAccess::AVX3
{

AVX3Types::Group GroupMemberNodeTracker::_memberGroupType = AVX3Types::Group::None;
FixedSizeVector<AVX3Types::DesignReference, SystemConstraints::MaximumUnitsPerPropulsionLineBus> GroupMemberNodeTracker::_expectedLocalPropulsionLineBusUnits;

void GroupMemberNodeTracker::Init( AVX3Types::AppType appType )
{
    switch ( appType )
    {
    case AVX3Types::AppType::VCUControlNode:
    case AVX3Types::AppType::CCUControlNode:
        _memberGroupType = AVX3Types::Group::Vessel;
        break;
    case AVX3Types::AppType::PCUPropulsionLineNode:
        _memberGroupType = AVX3Types::Group::PropulsionLine;
        break;
    case AVX3Types::AppType::PCUBackupControlNode:
        _memberGroupType = AVX3Types::Group::Backup;
        break;
    default:
        // Shouldn't need GroupMemberNodeTracker if you aren't a group leader
        _TRACE_ASSERT_( false );
    }
}

void GroupMemberNodeTracker::AddExpectedLocalPropulsionLineBusUnit( AVX3Types::DesignReference unit )
{
    if ( !_expectedLocalPropulsionLineBusUnits.Add( unit ) )
    {
        _DEBUG_ASSERT_INFO_( false, "Too many expected local propulsion line bus units.");
    }
}

void GroupMemberNodeTracker::ClearExpectedLocalPropulsionLineBusUnits()
{
    _expectedLocalPropulsionLineBusUnits.Clear();
}

bool GroupMemberNodeTracker::IsExpectedLocalPropulsionLineBusUnit( AVX3Types::DesignReference unit )
{
    bool isExpected = false;
    if ( IsInRange( unit ) )
    {
        for ( const auto expectedUnit : _expectedLocalPropulsionLineBusUnits )
        {
            if ( expectedUnit == unit )
            {
                isExpected = true;
                break;
            }
        }
    }

    return isExpected;
}

bool GroupMemberNodeTracker::AllMembersOverrideable()
{
    bool allNodesOverrideable = false;

    if ( ( _memberGroupType == AVX3Types::Group::Vessel ) ||
         ( _memberGroupType == AVX3Types::Group::PropulsionLine ) ||
         ( _memberGroupType == AVX3Types::Group::Backup ) ||
         ( _memberGroupType == AVX3Types::Group::Support ) )
    {
        // Try to find a group member node that is Present and not Overrideable
        const auto* pnonOverrideableNode = Find( [] ( const Node& node )
            {
                return ( ( DetermineMembership( node.Type() ) == _memberGroupType ) &&
                         // If we have expected local bus units set, we need to filter out any Nodes from other Buses.
                         // Otherwise all units are being counted.
                         ( _expectedLocalPropulsionLineBusUnits.IsEmpty() ||
                           IsExpectedLocalPropulsionLineBusUnit( node.BaseUnit().DesignReference() ) ) &&
                         ( node.FirstPresentNetworkInfo() != nullptr ) &&
                         ( !node.IsOverrideable() ) );
            } );
        // If we didn't find one, then all must be overrideable
        allNodesOverrideable = ( pnonOverrideableNode == nullptr );
    }
    else
    {
        // Group type is unsupported. This can happen if AllMembersOverrideable() is called before GroupMemberNodeTracker
        // is initialised.
    }

    return allNodesOverrideable;
}

uint32_t GroupMemberNodeTracker::TrustingMemberCount( HJTypes::GUID28 localUnitGUID = HJTypes::GUID28::None )
{
    uint32_t trustingMemberCount = 0;

    if ( ( _memberGroupType == AVX3Types::Group::Vessel ) ||
         ( _memberGroupType == AVX3Types::Group::PropulsionLine ) ||
         ( _memberGroupType == AVX3Types::Group::Backup ) ||
         ( _memberGroupType == AVX3Types::Group::Support ) )
    {
        for ( const auto& iterator : Nodes() )
        {
            const Node& node = iterator.Item();

            // Only count nodes that don't match the localUnitGUID. Local nodes will likely have the
            // the same system key so they will not help to distinguish an impostor unit.
            if ( node.BaseUnit().UnitGUID() != localUnitGUID )
            {
                if ( DetermineMembership( node.Type() ) == _memberGroupType )
                {
                    // If we have expected local bus units set, we need to filter out any Nodes from other Buses.
                    // Otherwise all units are being counted.
                    if ( _expectedLocalPropulsionLineBusUnits.IsEmpty() ||
                         IsExpectedLocalPropulsionLineBusUnit( node.BaseUnit().DesignReference() ) )
                    {
                        trustingMemberCount += CountTrustingMembers( node );
                    }
                }
            }
        }
    }
    else
    {
        // Group type is unsupported. This can happen if TrustingMemberCount() is called before GroupMemberNodeTracker
        // is initialised.
    }

    return trustingMemberCount;
}

uint32_t GroupMemberNodeTracker::CountTrustingMembers( const Node& node )
{
    uint32_t trustingMemberCount = 0;

    for ( uint32_t j = 0; j < node.NetworkCount(); j++ )
    {
        // Check if node is present on any network
        if ( node.NetworkInfo( j )->Present )
        {
            if ( node.HasTrust() )
            {
                trustingMemberCount += 1;
            }
        }
    }
    return trustingMemberCount;
}


AVX3Types::Group GroupMemberNodeTracker::DetermineMembership( AVX3Types::AppType appType )
{
    // PENDING: Consider changing these to NodeType
    switch ( appType )
    {
    // Backup member nodes
    case AVX3Types::AppType::BIUConsoleNode:
        return AVX3Types::Group::Backup;

    // PropulsionLine member nodes
    case AVX3Types::AppType::PCUBackupControlNode:
    case AVX3Types::AppType::JCUControlNode:
    case AVX3Types::AppType::LCULocalControlNode:
    case AVX3Types::AppType::ESIUControlInterfaceNode:
    case AVX3Types::AppType::ESIUBusGuardianNode:
    case AVX3Types::AppType::PCXUInputOutputNode:
    case AVX3Types::AppType::DPIUExternalInterfaceNode:
        return AVX3Types::Group::PropulsionLine;

    // Remote member nodes
    case AVX3Types::AppType::ACUBusGuardianNode:
    case AVX3Types::AppType::ACUControlNode:
    case AVX3Types::AppType::CIUConsoleNode:
    case AVX3Types::AppType::FFCUConsoleNode:
    case AVX3Types::AppType::HRIURemoteInterfaceNode:
    case AVX3Types::AppType::MBUConsoleNode:
    case AVX3Types::AppType::NTUMonitorNode:
    case AVX3Types::AppType::PCUPropulsionLineNode:
    case AVX3Types::AppType::SDUAPINode:
    case AVX3Types::AppType::SDUConsoleNode:
    case AVX3Types::AppType::SDUDisplayNode:
    case AVX3Types::AppType::VCUGateKeeperNode:
    case AVX3Types::AppType::VDRIUBusGuardianNode:
    case AVX3Types::AppType::VDRIUExternalInterfaceNode:
    case AVX3Types::AppType::XCIUBusGuardianNode:
    case AVX3Types::AppType::XCIUControlInterfaceNode:
    case AVX3Types::AppType::XIUBusGuardianNode:
    case AVX3Types::AppType::XIUExternalInterfaceNode:
    case AVX3Types::AppType::xJUConsoleNode:
        // PENDING: ESIUs may be part of either the Vessel or Propulsion-Line group,
        // however there is only ONE vessel in the field with a Vessel group ESIU (F257, running P20.3),
        // and we don't allow that for new projects.
        // The consequence of counting the ESIU as a Propulsion-Line group member here is that Vessel-group ESIUs
        // will not be counted as a trusting member for the purposes of Leadership switch-over (http://hamctl/trac/ticket/9904)
        // and also won't be considered when checking if all members are overrideable - but ESIUs are currently
        // ALWAYS overrideable so it doesn't really matter anyway.
        return AVX3Types::Group::Vessel;

    // Support member nodes
    case AVX3Types::AppType::VCUControlNode:
    case AVX3Types::AppType::CCUControlNode:
        return AVX3Types::Group::Support;

    case AVX3Types::AppType::HRJUConsoleNode:
        // Not a member of any Group
        return AVX3Types::Group::None;

    case AVX3Types::AppType::RemoteSupportNode:
    case AVX3Types::AppType::ExternalSupportNode:
        // NOTE that Support Nodes are not a *Member* of any Group.
        // They are *Leaders* of the Support Group, but that's all. There is no definition for the Group it might be a Member of.
        return AVX3Types::Group::None;
    default:
        _DEBUG_ASSERT_INFO_( false, "Unknown AVX3Types::AppType - You have work to do here!!!" );
        return AVX3Types::Group::None;
    }
}

}
// namespace HamJet::SystemAccess::AVX3
