/// A miniature and simplified Source-like structure for caching data from an external system.
/// This does not require anything of T or its members, except that it is copy assignable and default constructible,
/// and enforces as few constraints or opinions on its users as possible.
///

#pragma once

#include <stdint.h>
#include <type_traits>

namespace HamJet::RTE::Utilities
{
    // It is expected that it is more likely to have many of these with the exact same timeout,
    // than many different timeouts. Therefore the code-size vs size in memory tips
    // towards this being templated on TicksUntilExpiry, rather than holding it as a const member.
    // Note that Tick may be called at any rate as defined by the user.
    // This allows a small tick count to cover any range required, and without introducing a dependency on any specific Timer.
    template<typename T, uint8_t TicksUntilExpiry>
    struct ExpiringCache
    {
    public:
        static_assert( TicksUntilExpiry > 0, "1 tick is the minimum supported (a 0 ticks to expiry cache might as well just be T)" );
        static_assert( std::is_copy_assignable_v<T>, "T must be copy constructible" );
        static_assert( std::is_default_constructible_v<T>, "T must be default constructible" );

        ExpiringCache() :
            // Init to a non-Functional state
            _value{},
            _ageInTicks( TicksUntilExpiry )
        {}

        /// A cache is Functional as long as it has not Expired.
        /// Checks for the validity of the Value are left up to the user.
        /// For fail-safe behaviour, this should always be checked before accessing Value.
        ///
        bool IsFunctional() const { return _ageInTicks < TicksUntilExpiry; }

        /// Even if not Functional, will return the last Set value indefinitely.
        /// This allows a choice of fail-set or fail-safe behaviour, depending on the user.
        ///
        const T& Value() const { return _value; }

        /// Should be called at a consistent rate by the user.
        /// The TicksUntilExpiry should be chosen in accordance with this known rate.
        /// The Cache becomes non-Functional immediately on the Nth tick since the last Set, where N is the TicksUntilExpiry.
        ///
        void Tick()
        {
            // Doesn't tick if it's already expired, to avoid wrapping the age
            if ( IsFunctional() )
            {
                ++_ageInTicks;
            }
        }

        /// Sets the value and resets the age in ticks.
        ///
        void Set( T value )
        {
            _value = value;
            _ageInTicks = 0;
        }

        /// Reset to a non-Functional state, identical to first construction
        ///
        void Reset()
        {
            _value = T{};
            _ageInTicks = TicksUntilExpiry;
        }

    private:
        T _value;
        // It is unlikely that a uint8_t age here will save us any space, as it will be padded to the alignment of T.
        // If T is a collection of uint8_t, perhaps we will save a little space.
        // If it is a collection of uint32_t, we will not save any space over using a uint32_t.
        uint8_t _ageInTicks;
    };
}