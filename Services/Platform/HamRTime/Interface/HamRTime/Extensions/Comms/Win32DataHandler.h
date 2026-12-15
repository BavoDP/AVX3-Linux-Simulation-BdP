/// Data Handler with Dispatch routine.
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
    /// Handles received data
    ///
    class DataHandler
    {
    public:
        /// Called when a data received event is triggerd.
        ///
        /// @param psource   the event handler indicating data has been received
        /// @param pbuffer   the received data
        /// @param count     the number of bytes received
        ///
        virtual bool Dispatch( Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count ) = 0;

        /// Called when the data receiver becomes connected
        ///
        virtual void Connected( Blocking::EventHandler* psource ) = 0;

    protected:

        static const uint16_t _Invalid = 0xFFFF;
    };

    // Global data

    // Macros

    // Functions

}
}
}
