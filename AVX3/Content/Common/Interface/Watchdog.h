/// Software watchdog that watches multiple runnables.
/// Feeds the uPDriver watchdog only once all runnables feed it.
///
/// @file   Watchdog.h
/// @date   31/10/2016
///

#ifndef __WATCHDOG_H__
#define __WATCHDOG_H__

// Includes
#include <stdint.h>

// Defines

// Types

// Global data

// Macros

// Functions

namespace AVX3
{
class Watchdog
{
public:
    /// Enum of all software watchdog types. Call Feed() with one of these.
    enum FoodType : uint8_t
    {
        /// Main thread.
        Main = 0,
        /// Command thread.
        Command = 1,

        FoodTypeCount
    };

    /// Initialise the Watchdog with a bit field of FoodTypes to expect
    /// If the Watchdog is never initialised it will default to expecting UINT8_MAX
    /// Watchdogs, and will therefore never feed the uPDriver Watchdog.
    /// If the Watchdog is initialised to expect 0 Watchdogs, it will always feed 
    /// the uPDriver Watchdog every Tick.
    ///
    static void Init( uint8_t fitted );

    /// Feed the given software watchdog type. 
    /// Will feed the uPDriver Watchdog next Tick if all have been fed.
    ///
    static void Feed( FoodType food );

    /// Check if all fitted Watchdog FoodTypes have been fed, and Feed the
    /// uPDriver Watchdog if so.
    ///
    /// @attribute Handler(CommandTick, 50)
    ///
    static void Tick();

    /// Return bit field of watchdog types seen since last time.
    ///
    static uint8_t Seen();

    /// Return bit field of fitted watchdog types.
    ///
    static uint8_t Fitted() { return _fitted; }

private:
    /// Private constructor as this is a static class
    Watchdog() = delete;

    /// Types of watchdog we've seen this time round. Needs to be an array
    /// of bytes rather than a bitfield so we have multi-thread access to
    /// it without read-modify-write problems.
    ///
    static bool _seen[FoodType::FoodTypeCount];

    /// Bit field of watchdog types fitted on this module.
    ///
    static uint8_t _fitted;

    static_assert( FoodType::FoodTypeCount < sizeof( _fitted ) * 8, "Too many food types to fit in bit field" );
};

} // namespace AVX3

#endif // __WATCHDOG_H__
