/// Provides stub implementation for EventGroup class.
///
/// @file   STDEventGroupImpl.h
/// @date   28/05/2015
///

#ifndef __StubEventGroup_H__
#define __StubEventGroup_H__

// Includes
#include <stdint.h>
#include "HamRTime/Blocking/EventGroup.h"

#include <mutex>
#include <condition_variable>


// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Blocking
{
    /// Provides stubbed EventGroup class.
    ///
    class StubEventGroup : public EventGroup
    {
    public:
        void Set(uint32_t eventId) override;
        bool IsEventSet(uint32_t eventID) override;
        bool Wait( uint32_t eventId, uint32_t timeout = InfiniteTimeout ) override;
        uint32_t WaitForAny( uint32_t timeout = InfiniteTimeout ) override;
        StubEventGroup();
        ~StubEventGroup() = default;

    protected:

    private:
        uint32_t _lastEventId;

        // Non-copyable and Non-movable
        StubEventGroup(const StubEventGroup& other) = delete;
        StubEventGroup& operator=(const StubEventGroup& rhs) = delete;
        StubEventGroup(StubEventGroup&& other) = delete;
        StubEventGroup& operator=(StubEventGroup&& rhs) = delete;
    };

}   // namespace Blocking
}   // namespace RTE
}   // namespace HamJet


// Global data

// Functions

#endif // __StubEventGroup_H__
