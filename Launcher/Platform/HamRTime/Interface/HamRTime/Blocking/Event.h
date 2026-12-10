/// Notifies one or more waiting threads that an event has occurred.
///
#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/EventGroup.h"
#include "HamRTime/Blocking/ISettable.h"


// Defines & Macros

// Types

namespace HamJet::RTE::Blocking
{
    /// Notifies one or more waiting threads that an event has occurred.
    ///
    class Event : public ISettable
    {
    public:
        /// These can only be constructed as part of an EventGroup. Usually by
        /// calling EventGroup::MakeEvent()
        ///
        Event(HamJet::RTE::Blocking::EventGroup& parent, uint32_t eventId)
            : _parent(parent), _eventId(eventId)
        { }

        Event(const Event& other) = default;

        // The C++11 standard says this is the way to force the compiler to generate
        // a move constructor. We need to force because this inherits from a virtual class.
        // MSVS_v120's (2013) compiler doesn't comply with this and will instead only generate the
        // move constructor if we don't declare one here.
        // PENDING: VisualStudio 2015 fixes this.
        //
#if !defined TOOLCHAIN_MSVS_v120
        Event(Event&& other) = default;
#endif

        /// Signal the event to release waiting threads.
        ///
        void Set() override { _parent.Set( _eventId ); }

        bool IsSet() override { return _parent.IsEventSet(_eventId); }

        /// Wait until this Event is set or the specified time-out occurs.
        /// If signalled, the Event is automatically reset.
        ///
        /// @return     true if the event was set within the time-out, false if the time-out expired
        ///
        bool Wait(uint32_t timeout =InfiniteTimeout)
        {
            return _parent.Wait(_eventId, timeout);
        }

        uint32_t Id() const { return _eventId; }

    private:
        /// Delete the default constructor as these can only be constructed as
        /// part of an EventGroup.
        ///
        Event() = delete;

        EventGroup& _parent;
        const uint32_t _eventId;

        // Non-copyable and Non-move-assignable
        Event& operator=(const Event& rhs) = delete;
        Event& operator=(Event&& rhs) = delete;

    };

}
