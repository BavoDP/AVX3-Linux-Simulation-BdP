/// Helper functions that can be used inside threads.
///
#pragma once

// Includes
#include <stdint.h>

// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Threading
{
    class ThreadHelper
    {
    public:
        /// Suspend execution of the currently running thread for the given
        /// number of milliseconds.
        ///
        /// This may sleep for slightly less than the given number of
        /// milliseconds in certain implementation (not mentioning any names).
        ///
        static void Sleep(uint32_t milliseconds);

        /// The unique identifier of the currently running thread
        static uint32_t ID();

    private:
        // Private constructor as this is a static class.
        ThreadHelper() = default;
    };

}
}
}
