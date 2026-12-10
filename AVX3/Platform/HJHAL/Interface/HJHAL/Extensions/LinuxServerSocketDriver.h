///
/// An implementation of a Server Socket driver for Linux, used for sending and receiving raw bytes
/// over a socket.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxSocketDriver.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class LinuxServerSocketDriver : public LinuxSocketDriver
    {
    public:
        /// Constructor
        ///
        /// @param  psocketName   Socket name
        ///
        LinuxServerSocketDriver( const char* psocketName );

    private:
        /// Connect to the socket
        ///
        void ConnectSocket() override;

    };

    // Global data

    // Macros

    // Functions

}
}
// namespace Drivers
// namespace HamJet
