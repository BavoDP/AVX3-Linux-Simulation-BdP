/// Notifies one or more waiting threads that an event has occurred.
///
/// @file   StubEventGroup.cpp
/// @date   28/05/2015
///

// Includes
#include "HamRTime/Blocking/EventGroup.h"
#include "StubEventGroup.h"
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
        EventGroup* pStubEventGroup = new StubEventGroup();
        _DEBUG_ASSERT_(pStubEventGroup != nullptr);
        return pStubEventGroup;
    }

    StubEventGroup::StubEventGroup()
        : _lastEventId(0)
    {
    }

    void StubEventGroup::Set(uint32_t eventId)
    {
        _lastEventId = eventId;
    }

    bool StubEventGroup::IsEventSet(uint32_t eventId)
    {
        return _lastEventId == eventId;
    }


    bool StubEventGroup::Wait( uint32_t eventId, uint32_t timeout )
    {
        // Avoid unused-parameter warning.
        (void)eventId;
        (void)timeout;
        return true;
    }

    uint32_t StubEventGroup::WaitForAny( uint32_t timeout )
    {
        // Avoid unused-parameter warning.
        (void)timeout;
        return 0;
    }

}   // namespace Blocking
}   // namespace RTE
}   // namespace HamJet
