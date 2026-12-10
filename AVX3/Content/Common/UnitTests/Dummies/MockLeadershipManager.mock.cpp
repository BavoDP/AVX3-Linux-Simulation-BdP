/// Mock the Leadership Manager for Unit Tests
/// Allows simplified control of the leadership states.
///
///

// Includes
#include "LeadershipManager.h"


// Class Implementation
namespace AVX3
{
    bool LeadershipManager::IsLeadingMainOrLocalGroup()
    {
        return true;
    }

    bool LeadershipManager::IsLeading( HamJet::Types::AVX3Types::Group group )
    {
        return true;
    }

    HamJet::Types::AVX3Types::LeadershipState LeadershipManager::State()
    {
        return HamJet::Types::AVX3Types::LeadershipState::Active;
    }

} // namespace AVX3
