/// Notifies one or more waiting threads that an event has occurred.
///

// Includes
#include "HamRTime/Blocking/EventGroup.h"
#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Diagnostics/Debug.h"

// Class Implementation

namespace HamJet::RTE::Blocking
{
    Event EventGroup::MakeEvent()
    {
        const auto id = _nextId;

        _nextId <<= 1;
        _DEBUG_ASSERT_(_nextId != 0);

        return Event(*this, id);
    }
}
