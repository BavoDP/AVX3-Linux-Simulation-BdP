/// SDUSupport specific Node App
///

// Includes
#include "SDUSupport.h"
#include "MembershipManager.h"

#include "HJDataLinkComms/NodeMonitor.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HJIdentity/NodeIdentity.h"

using namespace HamJet::Types;
using namespace HamJet::SystemAccess::AVX3;
using HamJet::Characteristics::Identity::NodeIdentity;


using namespace HamJet::Drivers;

namespace AVX3
{
    // Class Implementation
    SDUSupport::SDUSupport()
    {
        // -----------------------------------------------------------------------------
        // Customize our Manual Membership
        MembershipManager::DisableManualMembershipActivities();
        ManualMembership* pmembership = MembershipManager::GetManualMembership();
        if ( pmembership != nullptr )
        {
            pmembership->SetLeaderGroup( AVX3Types::Group::Vessel );
        }
    }

    uint8_t SDUSupport::GetCCUControlAddresses( BusStatus::AddressArray& recordedAddresses )
    {
        uint8_t count = 0;
        for ( auto node : NodeTracker::Nodes() )
        {
            if ( ( node.Item().Type() == AVX3Types::AppType::CCUControlNode ) &&
                 ( node.Item().FirstPresentNetworkInfo() != nullptr ) )
            {
                recordedAddresses[count] = node.Item().FirstPresentNetworkInfo()->Address;
            }

            count++;
        }

        return count;
    }
}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HJTypes::NodeNumber NodeIdentity::ReadNodeNumber()
{
    // SDUSupport is always node 4!
    return static_cast<HJTypes::NodeNumber>( 4 );
}
