/// A client pipe that automatically connects and maintains the
/// connection to a server pipe.
///
/// @file   Win32ClientPipe.cpp
/// @date   17/07/2007
///

// Includes
#include "HamRTime/Extensions/Comms/Win32ClientPipe.h"
#include "HamRTime/Blocking/ISettable.h"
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
namespace Comms
{
    ClientPipe::ClientPipe( const char* name, DataHandler* pdataHandler, HamJet::RTE::Blocking::ISettable* pupEvent, ReadMode mode )
        : Pipe( pdataHandler ), _pupEvent( pupEvent )
    {
        // Avoid unused-parameter warning.
        (void)name;
        (void)mode;
    }

    ClientPipe::~ClientPipe()
    {
    }

    void ClientPipe::Restart()
    {
    }

    void ClientPipe::Close()
    {
    }

    void ClientPipe::Connect()
    {
    }

    void ClientPipe::HandleEvent()
    {
    }

    void ClientPipe::Tick()
    {
    }

} // namespace Comms
} // namespace RTE
} // namespace HamJet
