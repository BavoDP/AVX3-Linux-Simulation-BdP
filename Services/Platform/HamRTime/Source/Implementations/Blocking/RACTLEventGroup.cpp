/// Notifies one or more waiting threads that an event has occurred.
///
/// @file   RACTLEventGroup.cpp
/// @date   28/05/2015
///

// Includes
#include <stdint.h>
#include <ctl_api.h>

#include "RACTLEventGroup.h"

#include "HamRTime/Diagnostics/Debug.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

namespace
{
    using HamJet::RTE::Blocking::InfiniteTimeout;
 
    CTL_TIMEOUT_t timeoutType( uint32_t timeout )
    {        
        return (timeout == InfiniteTimeout) ? CTL_TIMEOUT_NONE : CTL_TIMEOUT_DELAY;
    }
    
    CTL_TIME_t timeoutMilliseconds( uint32_t timeout )
    {
        CTL_TIME_t ms = 0;
        
        if (timeout != InfiniteTimeout)
        {
            static const auto ticksPerSecond = ctl_get_ticks_per_second();

            // Correct for the ctl Tick period being something other than 1 ms.
            //
            _DEBUG_ASSERT_(timeout <= UINT32_MAX / ticksPerSecond);
            
            auto ticks = (timeout * ticksPerSecond) / 1000;
            
            ms = (ticks == 0) ? 1 : ticks;
        }
        
        return ms;
    }
}


// Class Implementation

namespace HamJet {
namespace RTE {
namespace Blocking
{
    EventGroup* EventGroup::Create()
    {
        EventGroup* pRACTLEventGroup = new RACTLEventGroup();
        _DEBUG_ASSERT_(pRACTLEventGroup != nullptr);
        return pRACTLEventGroup;
    }

    RACTLEventGroup::RACTLEventGroup()
    {
        ctl_events_init(&_eventSet, 0);
        _savedEventSet = _eventSet;
    }

    void RACTLEventGroup::Set(uint32_t eventId)
    {
        ctl_events_set_clear(&_eventSet, eventId, 0);
    }

    bool RACTLEventGroup::IsEventSet(uint32_t eventId)
    {
        return (_savedEventSet & eventId) != 0;
    }

    bool RACTLEventGroup::Wait(uint32_t eventId, uint32_t timeout /*=InfiniteTimeout*/)
    {        
        return ctl_events_wait( CTL_EVENT_WAIT_ANY_EVENTS_WITH_AUTO_CLEAR,
                                &_eventSet,
                                eventId,
                                timeoutType(timeout), 
                                timeoutMilliseconds(timeout) );
    }

    uint32_t RACTLEventGroup::WaitForAny(uint32_t timeout /*=InfiniteTimeout*/)
    {
        return (_savedEventSet = ctl_events_wait( CTL_EVENT_WAIT_ANY_EVENTS_WITH_AUTO_CLEAR,
                                &_eventSet,
                                // This will make a mask of all our made Events
                                _nextId - 1,
                                timeoutType(timeout), 
                                timeoutMilliseconds(timeout) ));
    }
    
}   // namespace Blocking
}   // namespace RTE
}   // namespace HamJet
