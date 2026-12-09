//
/// Provides an Operating System Abstraction Layer
///
/// @file   OSAL.h
/// @date   14/04/2015
///

#pragma once

// Includes
#include <stdint.h>

// Defines

namespace HamJet {
namespace RTE
{
    // Types

    /// Provides an Operating System Abstraction Layer.
    ///
    class OSAL
    {
    public:
        /// Initialises the operating system
        static void Init();

        static bool Initialised();

        static void EnterISR();
        static void ExitISR();

        /// Disable Interrupts, and return the prior state
        static bool DisableInterrupts();

        /// Restore interrupts to the passed in state, which is intended to the the state returned by DisableInterrupts()
        /// DisableInterrupts() and RestoreInterrupts() are intended to by used as a pair
        static void RestoreInterrupts(bool enable);

        static uint16_t IdleThreadStackFree();
        static uint16_t ProcessStackFree();

        /// Performs a decrement on *ptarget, in an atomic manner.
        /// This method is thread and interrupt safe - stores to *ptarget are guaranteed to occur fully either before,
        /// or after the decrement. (A store from another bit of code that is executed during the decrement will cause
        /// the decrement to retry, and result in storedvalue-1). Note that there is no bounds checking, so decrement
        /// of 0 will result in a wrap
        static void AtomicDecrement(uint32_t* ptarget);
    };

    // Global data

    // Macros

    // Functions

}
}
