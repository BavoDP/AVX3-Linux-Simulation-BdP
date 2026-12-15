/// A simple event based dispatcher done using the Reactor pattern.
///
/// The Reactor pattern works by managing many event handlers.  One
/// main loop waits for any events then dispatches the event to the
/// handler.  This leads to an efficient, thread free implementation
/// that scales quite well.
///

// Includes
#include "HamRTime/Extensions/Blocking/Win32Reactor.h"
#include "HamRTime/Diagnostics/Debug.h"


// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Blocking
{
    Reactor::Reactor()
        : _running(false), _finished(false)
    {
    }

    Reactor::~Reactor()
    {
        WaitStopped();
    }

    void Reactor::WaitStopped()
    {
        Stop();

        while (!_finished)
        {
            Sleep(10);
        }
    }

    void Reactor::Run()
    {
        _finished = false;

        // Calculate the list of event handlers once at startup.  This is easier
        // than doing it in every Wait()

        // Add all event handlers from all event handler groups
        for (EventHandlerGroupList::iterator eventHandlerGroup = _eventHandlerGroups.begin();
                eventHandlerGroup != _eventHandlerGroups.end();
                eventHandlerGroup++)
        {
            EventHandlerList& eventHandlers = (*eventHandlerGroup)->EventHandlers();

            for (EventHandlerList::iterator eventHandler = eventHandlers.begin();
                    eventHandler != eventHandlers.end();
                    eventHandler++)
            {
                _allEventHandlers.push_back(*eventHandler);
            }
        }

        // Add all stand alone event handlers
        for (EventHandlerList::iterator eventHandler = _eventHandlers.begin();
                eventHandler != _eventHandlers.end();
                eventHandler++)
        {
            _allEventHandlers.push_back(*eventHandler);
        }

        size_t total = _allEventHandlers.size();

        _DEBUG_ASSERT_(total > 0);
        _DEBUG_ASSERT_(total <= MAXIMUM_WAIT_OBJECTS);

        // Get the event handle for each event
        HANDLE *pevents = _eventHandles;

        for (size_t i = 0; i < total; i++)
        {
            pevents[i] = _allEventHandlers[i]->Event();
        }

        // Pre-tick each handler to start it up
        for (EventHandlerList::iterator eventHandler = _allEventHandlers.begin();
                eventHandler != _allEventHandlers.end();
                eventHandler++)
        {
            (*eventHandler)->Tick();
        }

        DWORD last = GetTickCount();

        _running = true;

        // Run
        while (_running)
        {
            DWORD code = WaitForMultipleObjects((DWORD)total, pevents, false, TickTime / 10);

            if (code == WAIT_TIMEOUT)
            {
            }
            else if (code >= WAIT_ABANDONED_0 && code < WAIT_ABANDONED_0 + (DWORD)total)
            {
                _DEBUG_ASSERT_(false);
            }
            else if (code == WAIT_FAILED)
            {
                DWORD error = GetLastError();
                // Record the error for debugging
                (void)error;
                _DEBUG_ASSERT_(false);
            }
            else
            {
                int i = code - WAIT_OBJECT_0;

                if (i < 0)
                {
                    _DEBUG_ASSERT_(false);
                }

                _allEventHandlers[i]->HandleEvent();
            }

            DWORD now = GetTickCount();

            int elapsed = (int)(now - last);

            if (elapsed > TickTime)
            {
                for (EventHandlerList::iterator eventHandler = _allEventHandlers.begin();
                        eventHandler != _allEventHandlers.end();
                        eventHandler++)
                {
                    (*eventHandler)->Tick();
                }

                Tick();

                last = now;
            }
        }

        _finished = true;
    }

    void Reactor::Stop()
    {
        _running = false;
    }
}
}
}
