/// Notifies one or more waiting threads that an event has occurred.
///
#pragma once

// Includes
#include <stdint.h>

// Defines & Macros

// Types

namespace HamJet::RTE::Blocking
{
    /// Use in time-outs to wait forever.
    ///
    static const uint32_t InfiniteTimeout = UINT32_MAX;

    // Forward-declaration of single Event class
    class Event;

    /// Groups a number of Events together so that they can be waited on
    /// together for "one of many".
    /// All Events must be part of a 'Group'.
    ///
    class EventGroup
    {
    public:
        EventGroup() : _nextId{ 1 } {}

        static EventGroup* Create();

        /// Create a new Event from this Group.
        ///
        Event MakeEvent();

        /// Signal the specified Event(s).
        ///
        virtual void Set(uint32_t eventId) = 0;

        /// Check whether the event WAS set the last time Wait or WaitForAny returned.
        /// Returning whether the event is currently set would be a race condition with the next time the event is set
        /// as all events are cleared when this event group unblocks.
        /// This means it is ONLY valid until the next call to Wait or WaitForAny of this EventGroup!
        /// This also means that a thread should only block in one place per EventGroup. Subsequent blocks on the same
        /// event group may mean the event you want to wait for somewhere else will be reset.
        ///
        /// This function may be used by the thread that was blocking on Wait or WaitForAny to
        /// check if an event it cares about was fired, after it has unblocked.
        ///
        /// It should not be used by the setting thread like:
        /// pEvent->Set();
        /// bool b = pEvent->IsSet();
        /// as this is a race with the thread that is blocked on the event and should never be relied on.
        ///
        /// Example usage that relies on this behaviour:
        /// for (;;)
        /// {
        ///     mainTaskEventGroup.WaitForAny();
        ///     if (mainTaskEventGroup.IsEventSet(systemTickEventId)
        ///     {
        ///         mainTick.Tick();
        ///     }
        /// }
        ///
        /// @param eventId    the ID of the event to check.
        ///
        virtual bool IsEventSet(uint32_t eventId) = 0;

        /// Wait until the specific Event(s) in this group is/are set, or the
        /// specified time-out occurs.
        /// If signalled, the Event(s) is/are automatically reset.
        ///
        /// @param      eventId     event(s) to wait for
        /// @param      timeout     time to wait in milliseconds
        /// @return     true if the event(s) was/were set within the time-out, false if the time-out expired
        ///
        virtual bool Wait(uint32_t eventId, uint32_t timeout = InfiniteTimeout) = 0;

        /// Wait until ANY of the Events in this group are set, or the
        /// specified time-out occurs.
        /// Any signalled Events are automatically reset.
        ///
        /// @param      timeout     time to wait in milliseconds
        /// @return     a bit-mask of all set Events, 0 if the time-out expired
        ///
        virtual uint32_t WaitForAny(uint32_t timeout = InfiniteTimeout) = 0;

    protected:
        uint32_t _nextId;

    private:
        // Non-copyable and Non-movable
        EventGroup(const EventGroup& other) = delete;
        EventGroup& operator=(const EventGroup& rhs) = delete;
        EventGroup(EventGroup&& other) = delete;
        EventGroup& operator=(EventGroup&& rhs) = delete;
    };

}
