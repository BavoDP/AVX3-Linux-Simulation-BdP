/// Provides Linux implementation for EventGroup class.
///
/// @file   LinuxEventGroup.h
/// @date   11/08/2015
///

#ifndef __LINUXEVENTGROUP_H__
#define __LINUXEVENTGROUP_H__

// Includes
#include <stdint.h>
#include <pthread.h>

#include "HamRTime/Blocking/EventGroup.h"

// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Blocking 
{
    class LinuxEventGroup : public EventGroup
    {
    public:
        void Set(uint32_t eventId) override;
        bool IsEventSet(uint32_t eventId) override;
        bool Wait(uint32_t eventId, uint32_t timeout = InfiniteTimeout) override;
        uint32_t WaitForAny(uint32_t timeout = InfiniteTimeout) override;
        LinuxEventGroup();
        ~LinuxEventGroup() = default;

    protected:
        uint32_t _eventSet;
        uint32_t _savedEventSet;
        pthread_mutex_t _mutex;
        pthread_cond_t _cv;

        uint32_t WaitForNotification(uint32_t eventId, uint32_t timeout);

    private:
        // Non-copyable and Non-movable
        LinuxEventGroup(const LinuxEventGroup& other) = delete;
        LinuxEventGroup& operator=(const LinuxEventGroup& rhs) = delete;
        LinuxEventGroup(LinuxEventGroup&& other) = delete;
        LinuxEventGroup& operator=(LinuxEventGroup&& rhs) = delete;
    };

}   // namespace Blocking
}   // namespace RTE
}   // namespace HamJet


// Global data

// Functions

#endif // __LinuxEventGroup_H__
