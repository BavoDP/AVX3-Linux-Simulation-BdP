/// Manages the Leadership of a node following the leader-member model.
///
/// Current Leaders:
///     - VCUControl        : Vessel Group          : Support Group         : Dual-Redundant EXternal
///     - PCUPropulsionLine : PropulsionLine Group  : Vessel Group          : Dual-Redundant INternal (HAS MUX!)
///     - PCUBackupControl  : Backup Group          : PropulsionLine Group  : NonRedundant
///     - CCUControl        : Vessel Group          : Support Group         : ??? (HAS MUX!)
///     - SDUSupport        : Support Group         : None                  : NonRedundant
///     - STU Support Node  : Support Group         : None                  : NonRedundant
///

// Includes
#include "LeadershipManager.h"
#include "Leadership.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;


// Local data

Leadership* LeadershipManager::_pimplementation = nullptr;


// Local Functions

// Class Implementation
namespace AVX3
{
    /// Initialise the leadership manager with our node number
    ///
    void LeadershipManager::Init( Group groupToLead, Group localGroup /*= Group::None*/ )
    {
        // Check arguments for validity
        if ( groupToLead != Group::None )
        {
            // Create the Implementation - Done as 'new' so that non-Leaders aren't burdened with the size of this.
            // The Implementation handles everything from here - including whether it can start straight away or not...
            _pimplementation = new Leadership( groupToLead, localGroup );
        }
    }

    LeadershipState LeadershipManager::State()
    {
        if ( IsALeader() )
        {
            return _pimplementation->State();
        }
        return LeadershipState::Uninitialised;
    }

    bool LeadershipManager::IsLeadingMainOrLocalGroup()
    {
        if ( IsALeader() )
        {
            return _pimplementation->IsLeading();
        }
        return false;
    }

    bool LeadershipManager::IsLeading( Group group )
    {
        if ( IsALeader() )
        {
            return _pimplementation->IsLeading( group );
        }
        return false;
    }

    bool LeadershipManager::IsLeadershipEstablished()
    {
        if ( IsALeader() )
        {
            return _pimplementation->IsLeadershipEstablished();
        }
        return false;
    }

    bool LeadershipManager::PeerIsOK()
    {
        if ( IsALeader() )
        {
            return _pimplementation->PeerIsOK();
        }
        return false;
    }

    bool LeadershipManager::LocalPeerIsOK()
    {
        if ( IsALeader() )
        {
            return _pimplementation->LocalPeerIsOK();
        }
        return false;
    }

    const HamJet::Models::SystemModels::AVX3::Node* LeadershipManager::PeerNode()
    {
        if ( IsALeader() )
        {
            return _pimplementation->PeerNode();
        }
        return nullptr;
    }

}
// namespace AVX3
