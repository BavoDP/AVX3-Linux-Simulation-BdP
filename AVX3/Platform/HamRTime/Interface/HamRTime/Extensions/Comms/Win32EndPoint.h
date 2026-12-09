///
/// Generic end point that can be written to and that counts data received events
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Extensions/Blocking/Win32EventHandler.h"

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Comms
{
    /// Generic end point that can be written to and that counts data received events
    ///
    class EndPoint : public Blocking::EventHandler
    {
    public:
        /// True if a client is connected to this end point.
        virtual bool Connected() = 0;

        /// Write data to the connected end point.  Returns failure if the
        /// end point is no longer connected.
        ///
        /// @return   true on success
        ///
        virtual bool Write(const uint8_t * pbuffer, uint32_t count) = 0;

        /// The number of messages received over this end point.
        virtual int MessageCount() const = 0;
    };

    // Global data

    // Macros

    // Functions

}
}
}
