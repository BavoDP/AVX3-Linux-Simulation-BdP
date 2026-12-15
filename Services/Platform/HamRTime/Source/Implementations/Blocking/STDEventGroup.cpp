/// Notifies one or more waiting threads that an event has occurred.
///
/// @file   STDEventGroup.cpp
/// @date   11/08/2015
///

// Includes
#include <stdint.h>
#include <chrono>

#include "STDEventGroup.h"
#include "HamRTime/Blocking/EventGroup.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

namespace HamJet {
namespace RTE {
namespace Blocking
{
    EventGroup* EventGroup::Create()
    {
        EventGroup* pSTDEventGroup = new STDEventGroup();
        _DEBUG_ASSERT_(pSTDEventGroup != nullptr);
        return pSTDEventGroup;
    }

    STDEventGroup::STDEventGroup()
    {
        _eventSet = 0;
        _savedEventSet = _eventSet;
    }

    void STDEventGroup::Set(uint32_t eventId)
    {
        std::unique_lock<std::mutex> lock(_mutex);
        _eventSet |= eventId;
        _cv.notify_all();
    }

    bool STDEventGroup::IsEventSet(uint32_t eventId)
    {
        return (_savedEventSet & eventId) != 0;
    }

    void STDEventGroup::WaitForNotification(Lock& lock, uint32_t eventId, uint32_t timeout)
    {
        if (timeout == InfiniteTimeout)
        {
            _cv.wait(lock,
                [=]() { return (_eventSet & eventId) != 0; });
        }
        else
        {
            _cv.wait_for(lock,
                std::chrono::milliseconds(timeout),
                [=]() { return (_eventSet & eventId) != 0; });
        }
    }

    uint32_t STDEventGroup::ReadAndClearEvents()
    {
        // Interface states that we do Auto-Reset of events.
        // This should be called while the mutex for Wait/WaitForAny is still locked
        _savedEventSet = _eventSet;
        _eventSet = 0;
        return _savedEventSet;
    }

    bool STDEventGroup::Wait(uint32_t eventId, uint32_t timeout)
    {
        std::unique_lock<std::mutex> lock(_mutex);

        WaitForNotification(lock, eventId, timeout);

        return ReadAndClearEvents() != 0;
    }

    uint32_t STDEventGroup::WaitForAny(uint32_t timeout)
    {
        std::unique_lock<std::mutex> lock(_mutex);

        WaitForNotification(lock, uint32_t (-1), timeout);

        return ReadAndClearEvents();
    }

}   // namespace Blocking
}   // namespace RTE
}   // namespace HamJet
