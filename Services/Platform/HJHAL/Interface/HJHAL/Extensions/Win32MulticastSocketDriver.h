/// Win32 Implementation of a Multicast Socket.
/// Hardcoded to be UDP for now as that's the most useful thing in this environment.
///

#pragma once

// Includes
#include "HJHAL/Extensions/Win32SocketDriver.h"
#include "HJDataUtilities/IPackable.h"
#include <windows.h>

// Types
namespace HamJet {
namespace Drivers {
    class Win32MulticastSocketDriver : public Win32SocketDriver
    {
    public:
        /// Win32MulticastSocketDriver Constructor
        ///
        /// @param  port   broadcast UDP port to use as the emulated can bus
        ///
        explicit Win32MulticastSocketDriver( const uint16_t port );

    };
}
}
