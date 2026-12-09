/// A static wrapper for an Election Monitor for the SDUDisplay only, to hook up code-gen triggers
/// and provide easy access to the Rightful Leader Node.
/// The SDUSupport uses its Manual Membership to host the Election Monitor,
/// but the SDUDisplay doesn't have that privilege.
/// Used to keep track of the Rightful Leader of the Vessel Group, as opposed to the Latched Leader.
/// This should be used to request and command the Rightful Leader of the Remote System,
/// so that those procedures work even in the case that this SDU or a VCU/CCU have been replaced.
///

#include "RemoteElectionMonitor.h"
#include "HJTypes/Types.h"
#include "HJTypes/Convert.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// We know we're looking at the remote system - i.e. the 'Vessel' Group.
// This can be lead by VCUs or CCUs.
ElectionMonitor RemoteElectionMonitor::_electionMonitor( Group::Vessel );


const Node* RemoteElectionMonitor::RightfulLeaderNode()
{
    GUID32 leaderNodeGUID = _electionMonitor.RightfulLeaderNode();

    return IsInRange( leaderNodeGUID ) ? NodeTracker::FindNode( leaderNodeGUID ) : nullptr;
}

const Node* RemoteElectionMonitor::TrustworthyRightfulLeaderNode()
{
    if ( _electionMonitor.LeadersTrustingMemberCount() > 0 )
    {
        return RightfulLeaderNode();
    }

    return nullptr;
}

void RemoteElectionMonitor::CheckTimers()
{
    _electionMonitor.CheckTimers();
}

void RemoteElectionMonitor::HandleLeadershipStatusMessage( const LeadershipStatus& message,
                                                           Address sourceAddress,
                                                           NetworkPortReference sourceNetwork )
{
    _electionMonitor.UpdateLeaderStatus( Convert::ToNodeGUID(message.UnitGUID, message.NodeNumber), message.LeaderGroup, message.LeadershipState, message.TrustingMemberCount );
}
