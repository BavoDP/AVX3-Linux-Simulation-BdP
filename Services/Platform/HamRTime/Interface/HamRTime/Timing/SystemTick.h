/// Definition of the main System Tick.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/ISettable.h"

// Defines

// Types

// Global data

// Macros

// Functions

namespace HamJet {
namespace RTE {
namespace Timing
{
    class SystemTick
    {
    public:
        /// SystemTick Init
        ///
        /// @param  period       The amount of time in ms between each system tick
        /// @param  ptickEvent   Event used to signal that a tick has occurred - may be 'nullptr'
        ///
        static void Init( uint32_t period, HamJet::RTE::Blocking::ISettable* ptickEvent );

        // Kill the SystemTick - used in non-embedded environments to exit cleanly
        static void Kill();

        // Set the tick event to indicate a tick has occurred
        static void Tick();

        // Wait a specified number of milliseconds
        static void Wait( uint32_t delay );

        // Return the current tick count
        static uint32_t GetTickCount();

        // Return the current tick count as a uint16_t
        static uint16_t GetTickCountShort() { return static_cast<uint16_t>( GetTickCount() ); }

        static bool HasTicked() { return ( ( _ptickEvent != nullptr ) && ( _ptickEvent->IsSet() ) ); }

        static const uint32_t TicksPerSec = 1000; // Note: This will be incorrect if we do not set period as 1 ms.
        static const uint32_t TickCountWrapsAt = UINT32_MAX;

    protected:
        // Spin the tickCount for the given time in milliseconds.
        // NOTE: This method does not set the tick event. It is intended to fast forward the counter and test wrapping.
        static void Spin( uint32_t ms );

    private:
        static HamJet::RTE::Blocking::ISettable* _ptickEvent;
        static uint32_t _period;

    };

}
}
}
