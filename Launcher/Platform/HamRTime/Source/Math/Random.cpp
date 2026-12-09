/// A pseudo-random number generator.
///

// Includes
#include "HamRTime/Math/Random.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

// Local data

// Constant data
namespace
{
    // A default seed to fall back on when it cannot be set properly:
    constexpr uint32_t DefaultSeed = 703;
}

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Math
{
    // We'd like to use tick count, but it won't be initialised at this point.
    // Rely on the user to call SetSeed with a better seed before use.
    Random GlobalRandom( DefaultSeed );

    Random::Random( uint32_t seed )
    {
        SetSeed( seed );
    }

    void Random::SetSeed( uint32_t seed )
    {
        // If a seed is provided it *should* be less than the Modulo.
        // We handle this case below as it may happen with no GUID,
        // or happen accidentally with the SystemTick Seed.

        if ( seed == SystemTickSeed )
        {
            // A seed of zero is invalid as anything times zero is zero
            // Use the tick count as the default seed.
           seed = Timing::SystemTick::GetTickCount();
        }

        // The seed must be strictly less than the Modulo
        if ( seed >= _Modulo )
        {
            seed = seed % _Modulo;
        }

        // And after all that, if it's still 0, fall back to the default
        if ( seed == SystemTickSeed )
        {
            seed = DefaultSeed;
        }

        _seed = seed;
    }

    uint32_t Random::Next( uint32_t lessThan /*= _Modulo*/ )
    {
        _DEBUG_ASSERT_( lessThan <= _Modulo );
        _seed = ( static_cast<uint64_t>( _A ) * _seed ) % _Modulo;
        return ( _seed % lessThan );
    }

}
}
}
