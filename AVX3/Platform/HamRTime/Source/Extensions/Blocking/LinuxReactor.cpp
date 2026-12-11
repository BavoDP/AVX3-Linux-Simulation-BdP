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
                _finished = false; _running = true;
                // build _allEventHandlers from groups + standalone handlers, as Win32 does
                while (_running)
                {
                    std::vector<pollfd> fds;
                    for (auto* h : _allEventHandlers)
                        fds.push_back({ h->FileDescriptor(), POLLIN, 0 });
                    int n = poll(fds.data(), fds.size(), TickTime /*ms*/);
                    if (n > 0)
                        for (size_t i = 0; i < fds.size(); i++)
                            if (fds[i].revents & (POLLIN | POLLHUP | POLLERR))
                                _allEventHandlers[i]->HandleEvent();
                    Tick();   // ClientPipe::Tick() reconnects when not connected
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
