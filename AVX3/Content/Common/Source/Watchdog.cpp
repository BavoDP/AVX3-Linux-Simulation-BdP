/// Software watchdog that watches multiple runnables.
/// Feeds the uPDriver watchdog only once all runnables feed it.
///
/// @file   Watchdog.cpp
/// @date   31/10/2016
///

// Includes
#include "Watchdog.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HJHAL/HAL.h"

// Defines

// Types

// Global data

// Macros

// Functions

namespace AVX3
{

bool Watchdog::_seen[FoodType::FoodTypeCount];

/// Set the default such that if we're not Initialised, we expect an impossible amount of Food
uint8_t Watchdog::_fitted = UINT8_MAX;


void Watchdog::Init( uint8_t fitted )
{
    _fitted = fitted;
    for ( uint32_t i = 0; i < FoodType::FoodTypeCount; i++ )
    {
        _seen[i] = false;
    }
}

void Watchdog::Feed( FoodType food )
{
    if ( food >= FoodType::FoodTypeCount )
    {
        // We can't eat this!
        _DEBUG_ASSERT_(false);
    }
    else
    {
        // Food should be one of the types in fitted.
        _DEBUG_ASSERT_( ( Fitted() & ( 1 << food ) ) != 0 );
        _seen[food] = true;

    }
}

void Watchdog::Tick()
{
    if ( Seen() == Fitted() )
    {
        // We've now been fed by all of them, so feed hardware watchdog.
        HamJet::Drivers::HAL::FeedWatchdog();

        // And reset all "seen flags".
        for ( uint8_t i = 0; i < FoodType::FoodTypeCount; i++ )
        {
            _seen[i] = false;
        }
    }
}

uint8_t Watchdog::Seen()
{
    // Make bitfield from our array of bools
    uint8_t bits = 0;
    for ( uint8_t i = 0; i < FoodType::FoodTypeCount; i++ )
    {
        if ( _seen[i] )
        {
            bits |= ( 1 << i );
        }
    }
    return bits;
}

} // namespace AVX3

