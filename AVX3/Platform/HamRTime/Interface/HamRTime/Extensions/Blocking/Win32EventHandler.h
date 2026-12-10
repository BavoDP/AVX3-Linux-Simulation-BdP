/// Event Handler and collections of Event Handlers
///
#pragma once

// Includes
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <vector>

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Blocking
{
    /// An event handler managed by the reactor.
    class EventHandler
    {
    public:
        /// The event that is set when a new client is connected or new
        /// data arrives.
        ///
        virtual HANDLE Event() const = 0;

        /// Called when the event is set.
        virtual void HandleEvent() = 0;

        virtual void Tick() {}
    };

    /// A list of event handlers.
    typedef std::vector<EventHandler*> EventHandlerList;

    /// An event handler group. Provides a way to group event handlers that
    /// represents a function such as one simulated CAN port or one type of IO.
    ///
    class EventHandlerGroup
    {
    public:
        /// Gets the list of event handlers in this group.
        ///
        EventHandlerList& EventHandlers() { return _eventHandlers; }

    protected:
        EventHandlerList _eventHandlers;
    };

    /// A list of event handler groups.
    typedef std::vector<class EventHandlerGroup*> EventHandlerGroupList;
}
}
}
