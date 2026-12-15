/// Software controlled tick which tracks its own tick count and fires events on ticks.
///

// Includes
#include "HamRTime/Timing/SoftwareTick.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

// Class Implementation

namespace HamJet {
namespace RTE {
namespace Timing
{
    SoftwareTick::SoftwareTick(HamJet::RTE::Blocking::ISettable* pTickEvent)
        : _pTickEvent(pTickEvent), _tickCount(0)
    {
    }

    void SoftwareTick::Tick()
    {
        _tickCount++;

        if (_pTickEvent != nullptr)
        {
            _pTickEvent->Set();
        }
        else
        {
            // No tick event
            _DEBUG_ASSERT_(false);
        }
    }

    uint32_t SoftwareTick::GetTickCount() const
    {
        return _tickCount;
    }

} // namespace Timing
} // namespace RTE
} // namespace HamJet