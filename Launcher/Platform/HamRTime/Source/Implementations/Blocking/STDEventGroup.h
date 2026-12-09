/// Provides std-namespace-specific implementation for EventGroup class.
///
/// @file   STDEventGroup.h
/// @date   11/08/2015
///

#ifndef __STDEventGroup_H__
#define __STDEventGroup_H__

// Includes
#include <stdint.h>
#include <mutex>
#include <condition_variable>

#include "HamRTime/Blocking/EventGroup.h"

// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Blocking 
{
    /// Provides std-namespace-specific implementation for EventGroup class.
    ///
    class STDEventGroup : public EventGroup
    {
    public:
        void Set(uint32_t eventId) override;
        bool IsEventSet(uint32_t eventID) override;
        bool Wait(uint32_t eventId, uint32_t timeout = InfiniteTimeout) override;
        uint32_t WaitForAny(uint32_t timeout = InfiniteTimeout) override;
        STDEventGroup();
        ~STDEventGroup() = default;

    protected:
        uint32_t _eventSet;
        uint32_t _savedEventSet;
        std::mutex _mutex;
        std::condition_variable _cv;

        using Lock = std::unique_lock<std::mutex>;

        void WaitForNotification(Lock& lock, uint32_t eventId, uint32_t timeout);
        uint32_t ReadAndClearEvents();


    private:
        // Non-copyable and Non-movable
        STDEventGroup(const STDEventGroup& other) = delete;
        STDEventGroup& operator=(const STDEventGroup& rhs) = delete;
        STDEventGroup(STDEventGroup&& other) = delete;
        STDEventGroup& operator=(STDEventGroup&& rhs) = delete;
    };

}   // namespace Blocking
}   // namespace RTE
}   // namespace HamJet


// Global data

// Functions

#endif // __STDEventGroup_H__
