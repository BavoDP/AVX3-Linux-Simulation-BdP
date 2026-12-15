/// A class template that provides a way to store two heterogeneous objects as a single unit.
/// Similar to std::pair but with much less baggage.
///

#pragma once

namespace HamJet::RTE::Collections
{
    template<typename T1, typename T2>
    struct Pair
    {
        constexpr Pair() = default;
        constexpr Pair( T1 item1, T2 item2 ) : Item1( item1 ), Item2( item2 ) {}

        T1 Item1;
        T2 Item2;

        constexpr bool operator==( const Pair<T1, T2>& other ) const
        {
            return ( this->Item1 == other.Item1 ) &&
                   ( this->Item2 == other.Item2 );
        }

        constexpr bool operator!=( const Pair<T1, T2>& other ) const
        {
            return !( *this == other );
        }
    };
}
