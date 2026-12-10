/// Static class to periodically flush all PWMs.
///
/// This ensures that the PWMs are flushed at just the right rate to be responsive to changes,
/// but not flushed unnecessarily rapidly.
/// Flush can be enabled & disabled by a 'gating' function if (for example) a Mux is used.
///
/// @file   PWMFlusher.h
/// @date   30/05/16
///

#ifndef __PWMFLUSHER_H__
#define __PWMFLUSHER_H__

// Includes
#include <stdint.h>
#include "HJHAL/HAL.h"


namespace AVX3
{
    // Types
    /// Static class to periodically flush all PWMs.
    ///
    class PWMFlusher
    {
    public:
        /// Initialise the PWMFlusher with a "Is Enabled" Function that is checked on each pull
        /// of the chain.
        /// If the function returns 'true', the PWMs will be Flushed.
        /// Providing 'nullptr' ALWAYS enables the Flush.
        ///
        static void Init( bool (* pflushIsEnabled )() = nullptr )
        {
            _pflushIsEnabled = pflushIsEnabled;
        }

        /// Request a Flush next time around
        /// This should be called by classes that control PWMs
        ///
        /// @param urgent       Only set if the flush is urgent, for example flashing an LED
        ///                     with specific timing.
        ///
        ///
        static void RequestFlush( bool urgent );

        /// Flush all the PWMs if there have been any Flush Requests since the last Flush
        /// AND the Flush is 'Enabled'
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Flush();

    private:
        /// Private constructor as this is a static class
        PWMFlusher() = delete;

        static bool (* _pflushIsEnabled )();
        static bool _flushRequested;
    };

} // namespace AVX3

#endif // __PWMFLUSHER_H__
