/// Helper functions for debuggering code.
///
#pragma once

// Includes
#include "HamRTime/Compatibility.h"

// Defines

// Types

// Global data

// Macros

// Functions

namespace HamJet {
namespace RTE {
namespace Diagnostics
{
    /// Functions for communicating with the attached Debugger.
    ///
    class Debugger
    {
    public:
        /// Signals a breakpoint to the attached Debugger. May return or
        /// halt if no Debugger is attached.
        ///
        static void Break();

        /// Returns True if a debugger is attached to this process.
        static bool IsAttached();

    }; // Debugger

}
}
}

