/// Manages all of the timers including ticking, etc.
///

// Includes
#include "HamRTime/Timing/TimerManager.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Timing;
// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

void TimerManager::TickAll()
{
    Timer* pwalk = GetTimers().First();
    // Can't use a range based for loop here as
    // timers can remove themselves from the list during iteration
    while( pwalk != nullptr )
    {
        // Grab the pointer to the next list item now
        // incase the timer removes itself from the list
        // during the Tick callback.
        Timer* pnext = GetTimers().Next( *pwalk );
        pwalk->Tick();
        pwalk = pnext;
    }
}

void TimerManager::Add( Timer& timer )
{
    GetTimers().AddLast(timer);
}

void TimerManager::Remove( Timer& timer )
{
    bool found = GetTimers().Contains(timer);
    if (found)
    {
        GetTimers().Remove( timer );
    }
    _DEBUG_ASSERT_( found );
}

HamJet::RTE::Collections::SinglyLinkedList<Timer>& TimerManager::GetTimers()
{
    static HamJet::RTE::Collections::SinglyLinkedList<Timer> timers;

    return timers;
}

