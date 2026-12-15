/// Manages all of the timers including ticking, etc.
///

#pragma once

// Includes
#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Collections/SinglyLinkedList.h"


// Defines

// Types
namespace HamJet {
namespace RTE {
namespace Timing
{
/// Manages all of the timers including ticking, etc.
class TimerManager
{
public:

    /// Tick every 1ms via the main SystemTick loop
    /// @attribute Handler(CommandTick, 1)
    static void TickAll();

    static void Add( Timer& timer );
    static void Remove( Timer& timer );

private:
    static HamJet::RTE::Collections::SinglyLinkedList<Timer>& GetTimers();

};

}
}
}
// Global data

// Macros

// Functions
