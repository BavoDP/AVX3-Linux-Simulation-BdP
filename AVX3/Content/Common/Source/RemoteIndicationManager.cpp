/// A simple class for basic Indication enable/disable control for those Remote system Nodes that don't have a RemoteIlluminationManager.
/// A Remote system Node should have this OR RemoteIlluminationManager - not both.
///
/// Required as the Remote and Propulsion-Line and Backup systems all do things a little differently...
/// Managed directly through message reception as not all Nodes have a System Model.
///

// Includes
#include "RemoteIndicationManager.h"
#include "MembershipManager.h"
#include "Node.h"
#include "Indicator.h"

#include "AVX3SystemTracking/NodeTracker.h"

using namespace AVX3;
using namespace HamJet::Protocols::AVX3Protocol;
using HamJet::Comms::Network::NetworkPortReference;
using HamJet::Protocols::ISO11783Protocol::Address;


// Class Implementation
void RemoteIndicationManager::HandleNodeRecordLoaded()
{
    // ONLY use this to ENABLE Indication if we don't have a Node Record!
    // If we DO have one, we want to leave the "Didn't see a Trusted Leader" Timer running...
    if ( !Node::NodeRecordExists() )
    {
        Indicator::EnableIndication( true );
    }
}

void RemoteIndicationManager::Handle( const AreaIllumination& message, NetworkPortReference sourceNetwork, Address sourceAddress )
{
    // Find the Node this came from
    // PENDING:-NVIS: This could be painful for a Propulsion-Line-Group ESIU. It has to support BOTH RemoteIndicationManager AND
    // PropulsionLineIndicationManager as it can be either.
    // One way around all these unnecessary trips through the Node Table could be to push SystemMembership::Group() down to
    // IMembership with the appropriate changes to `VesselOrPropulsionLineMembership`; and then check that the Group was
    // 'Vessel' before bothering to look for a Trusted Node...
    auto* pnode = HamJet::SystemAccess::AVX3::NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    // ONLY update if this is our TRUSTED Leader
    if ( (pnode != nullptr) && MembershipManager::IsLeader( pnode->BaseUnit() ) )
    {
        // We ONLY listen to our Leader - and Leadership is ONLY dependent on TRUST - i.e. having the same System Key...
        Indicator::EnableIndication( message.VesselIndicationIsEnabled );
    }
}
