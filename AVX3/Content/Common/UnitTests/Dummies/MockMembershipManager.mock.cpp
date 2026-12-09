/// Mock the Membership Manager for Unit Tests
/// Really a stub at this point as it just tricks the Unit Tests into linking correctly.
///

// Includes
#include "HamRTime/Diagnostics/Trace.h"

#include "MembershipManager.h"

using namespace HamJet::Protocols;
using namespace HamJet::Comms;


// Class Implementation
namespace AVX3
{

    bool MembershipManager::IsOverridden()
    {
        return false;
    }

    bool MembershipManager::IsStopped()
    {
        return false;
    }

    bool IsLastSeenLeader( const HamJet::Models::SystemModels::AVX3::Unit& )
    {
        return true;
    }
}
