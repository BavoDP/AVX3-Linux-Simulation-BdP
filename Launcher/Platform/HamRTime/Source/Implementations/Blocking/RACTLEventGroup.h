/// Provides Rowley & Associates CTL-specific implementation for EventGroup class.
///
/// @file   RACTLEventGroup.h
/// @date   28/05/2015
///

#ifndef __RACTLEVENTGROUP_H__
#define __RACTLEVENTGROUP_H__

// Includes
#include <stdint.h>
#include <ctl_api.h>

#include "HamRTime/Blocking/EventGroup.h"

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Blocking
{
    /// Provides Rowley & Associates CTL-specific implementation for EventGroup class.
    ///
    class RACTLEventGroup : public EventGroup
    {
    public:
        RACTLEventGroup();
        virtual ~RACTLEventGroup() = default;
        void Set(uint32_t eventId) override;
        bool IsEventSet(uint32_t eventId) override;
        bool Wait(uint32_t eventId, uint32_t timeout = InfiniteTimeout) override;
        uint32_t WaitForAny(uint32_t timeout = InfiniteTimeout) override;
    protected:

        CTL_EVENT_SET_t _eventSet;
        CTL_EVENT_SET_t _savedEventSet;

    private:
        // Non-copyable and Non-movable
        RACTLEventGroup(const RACTLEventGroup& other) = delete;
        RACTLEventGroup& operator=(const RACTLEventGroup& rhs) = delete;
        RACTLEventGroup(RACTLEventGroup&& other) = delete;
        RACTLEventGroup& operator=(RACTLEventGroup&& rhs) = delete;

    };

// Global data

// Macros

// Functions

}   // namespace Blocking
}   // namespace RTE
}   // namespace HamJet

#endif // __RACTLEVENTGROUP_H__
