/// A pseudo-random number generator.
///

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Math
{
    /// A pseudo-random number generator.
    /// Implements the Park-Miller 'Minimal Standard' generator.
    ///
    /// Recommended usage for a properly unpredictable pseudo-random number is:
    /// Random rng(Random::SystemTickSeed);
    /// auto v = rng.Next();
    /// Making the rng function scope static can be a cheap way to lazily initialise on first call, if you don't mind a predictable sequence.
    /// There is also a global instance provided via GlobalRandom which is well suited to certain use cases (and very poorly suited to others).
    ///
    class Random
    {
    public:
        static constexpr uint32_t SystemTickSeed = 0;

        /// Create a new generator with the given seed.
        /// Setting the seed to SystemTickSeed will cause it to use the SystemTick tick count.
        /// Setting the seed greater than MaxValue will cause it to use the default seed.
        ///
        explicit Random( uint32_t seed );

        /// Setting the seed to SystemTickSeed will cause it to use the SystemTick tick count.
        /// Setting the seed greater than the Modulo will cause it to use the provided seed % Modulo.
        ///
        void SetSeed( uint32_t seed );

        /// Get a new random number between 0 and INT32_MAX - 1 inclusive.
        /// Optionally supply a number which any generated output must be strictly
        /// less-than. Will have no effect if this number is larger than INT32_MAX.
        ///
        uint32_t Next( uint32_t lessThan=_Modulo );

    private:
        // Multiplier
        static constexpr uint32_t _A = 16807;
        static constexpr uint32_t _Modulo = INT32_MAX;

        uint32_t _seed;
    };

    // Global data
    /// The Global Random Number Generator.
    /// Should be seeded with something unique to the Application, for example in embedded applications the Node GUID.
    /// This will make it more unique to the Application instance but also repeatable across power cycles and very predictable,
    /// which may be a positive or a negative depending on the use case.
    extern Random GlobalRandom;

    // Macros

    // Functions

}
}
}
