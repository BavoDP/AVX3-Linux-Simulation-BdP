///
/// An interface to the Periodic Triggers required for HamNP
/// internal classes.
///
/// MainTick and CommandTick MUST be called every tick with
/// the tick count every 1ms.
///
/// @file   PeriodicTriggerInterface.h
/// @date   02/03/2016
///

#ifndef __PERIODICTRIGGERINTEROP_H__
#define __PERIODICTRIGGERINTEROP_H__

// Includes
#include <stdint.h>

// Defines

// Global data

// Macros

// Functions

namespace HamJet {
namespace Comms {
namespace Network
{
    // Types

    class PeriodicTriggerInterop
    {
    public:
        /// @attribute Trigger(MainTick, Periodic)
        ///
        static bool MainTick(uint32_t tickCount);

        /// @attribute Trigger(CommandTick, Periodic)
        ///
        static bool CommandTick(uint32_t tickCount);

    private:
        /// Private constructor as this is a static class
        PeriodicTriggerInterop() = default;
        ~PeriodicTriggerInterop() = default;

    };

} // namespace Network
} // namespace Comms
} // namespace HamJet

#endif // __PERIODICTRIGGERINTEROP_H__