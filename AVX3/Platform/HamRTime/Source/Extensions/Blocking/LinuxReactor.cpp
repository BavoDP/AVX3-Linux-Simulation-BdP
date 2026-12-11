/// A simple event based dispatcher done using the Reactor pattern.
///
/// The Reactor pattern works by managing many event handlers.  One
/// main loop waits for any events then dispatches the event to the
/// handler.  This leads to an efficient, thread free implementation
/// that scales quite well.
///

// Includes
#include "HamRTime/Extensions/Blocking/LinuxReactor.h"
#include "HamRTime/Diagnostics/Debug.h"
#include <unistd.h>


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
                    usleep(10 * 1000); 
                }
            }

            void Reactor::Run()
            {
                _finished = false; _running = true;
                // build _allEventHandlers from groups + standalone handlers, as Win32 does
                while (_running)
                {
                    _pollFds.clear();
                    for (EventHandler* h : _allEventHandlers)
                        _pollFds.push_back({ h->FileDescriptor(), POLLIN, 0 });

                    int n = poll(_pollFds.data(), _pollFds.size(), TickTime);   // TickTime is ms
                    if (n > 0)
                        for (size_t i = 0; i < _pollFds.size(); i++)
                            if (_pollFds[i].revents & (POLLIN | POLLHUP | POLLERR))
                                _allEventHandlers[i]->HandleEvent();

                    for (EventHandler* h : _allEventHandlers) h->Tick();
                    Tick();  // ClientPipe::Tick() reconnects when not connected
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
