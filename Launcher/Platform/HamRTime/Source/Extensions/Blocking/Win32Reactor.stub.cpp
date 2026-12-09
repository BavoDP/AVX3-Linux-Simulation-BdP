/// A Stub for a simple event based dispatcher done using the Reactor pattern.
///
/// The Reactor pattern works by managing many event handlers.  One
/// main loop waits for any events then dispatches the event to the
/// handler.  This leads to an efficient, thread free implementation
/// that scales quite well.
///
/// @file   StubReactor.cpp
/// @date   17/07/2007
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
        : _running( false ), _finished( false )
    {
    }

    Reactor::~Reactor()
    {
    }

    void Reactor::WaitStopped()
    {
    }

    void Reactor::Run()
    {
    }

    void Reactor::Stop()
    {
        _running = false;
    }

} // namespace Blocking
} // namespace RTE
} // namespace HamJet
