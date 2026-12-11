/// A simple event based dispatcher done using the Reactor pattern.
///
/// The Reactor pattern works by managing many event handlers.  One
/// main loop waits for any events then dispatches the event to the
/// handler.  This leads to an efficient, thread free implementation
/// that scales quite well.
///

#pragma once

// Includes
#include "HamRTime/Extensions/Blocking/LinuxEventHandler.h"

// Defines

// Types

namespace HamJet {
    namespace RTE {
        namespace Blocking
        {
            /// A single threaded reactor that handles a set of groups and pipes.
            /// The reactor manages all of the groups and connects and dispatches
            /// as appropriate.
            ///
            class Reactor
            {
            public:
                Reactor();
                virtual ~Reactor();

                /// Start the reactor running.  Does not return.
                void Run();
                /// Stop the reactor running.  The reactor will stop later.
                void Stop();
                /// Stop the reactor and wait until it has finished
                void WaitStopped();

                bool IsFinished() const { return _finished; }
                bool IsRunning() const { return _running; }

                /// Add a new EventHandler group for this reactor to manage.
                void Add(EventHandlerGroup* pgroup) { _eventHandlerGroups.push_back(pgroup); }
                /// Add a new handler for this reactor to manage.
                void Add(EventHandler* phandler) { _eventHandlers.push_back(phandler); }

                EventHandlerList AllEventHandlers() { return _allEventHandlers; }
                EventHandlerGroupList AllEventHandlerGroups() { return _eventHandlerGroups; }

                static const int TickTime = 1000;

            protected:
                virtual void Tick() {}

            private:
                volatile bool _running;
                volatile bool _finished;

                EventHandlerList _eventHandlers;
                EventHandlerGroupList _eventHandlerGroups;

                EventHandlerList _allEventHandlers;

                // This is a little wasteful, we could allocate only what we need with a new[] - but we're in Linux so we don't care.
                // And it somehow avoids a problem with linking HamJet.SystemAccess.AVX3.Interop.v1
                void* _eventHandles[MAXIMUM_WAIT_OBJECTS];

            };
        }
    }
}
// namespace HamJet::RTE::Blocking


// Global data

// Macros

// Functions
