/// Software controlled tick which tracks its own tick count and fires events on ticks.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/Event.h"

// Defines

// Types

// Global data

// Macros

// Functions

namespace HamJet {
namespace RTE {
namespace Timing
{
    class SoftwareTick 
    {
    public:
        /// SoftwareTick Init
        ///
        /// @param  pTickEvent   Event used to signal that a tick has occurred - may be 'nullptr'
        ///
        SoftwareTick(HamJet::RTE::Blocking::ISettable* pTickEvent);

        // Set the tick event to indicate a tick has occurred
        void Tick();

        // Return the current tick count
        uint32_t GetTickCount() const;

        bool HasTicked() const { return _pTickEvent->IsSet(); }

        static const uint32_t  TicksPerSec = 1000; // Note: This will be incorrect if we do not set period as 1 ms.
        static const uint32_t TickCountWrapsAt = UINT32_MAX;

    private:
        HamJet::RTE::Blocking::ISettable* _pTickEvent;
        uint32_t   _period;
        uint32_t _tickCount;
    };

} // namespace Timing
} // namespace RTE
} // namespace HamJet
