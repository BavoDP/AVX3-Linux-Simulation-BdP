/// Handle converting values or arrays of values into raw bytes in the native host endianness,
/// with provision to reverse or re-order the bytes before casting to another type, or accessing the Bytes directly.
/// This can be used instead of type-punning and can additionally handle data from outside sources with different endianness
/// (including strange conventions like making a 32 bit float out of 16 bit words in big-endian order, but with each word in a
/// little endian order) to the native host ordering.
///
/// Code that uses this to handle big-endian data must currently assume a little-endian host,
/// or it would need to check ARCHITECTURE_BYTE_ORDER itself.
/// However that *could* be wrapped up in this class as well, at the cost of adding a fair amount of complexity.
/// I don't think we're ever going to target a big-endian host so I think we'll be OK.
/// The NILOverUSARTDriver is already enforcing this assumption with a static_assert, so we'll do the same here.
///
/// Optimisation note: This class may look like it contains a lot of copies, but the compiler is really good at optimising them out.
/// If you're worried that this could be a performance bottleneck, please measure (or at least check the assembly) first.
///

#pragma once

#include <cstring>
#include <stdint.h>
#include "HamRTime/Architecture.h"
#include "HJDataUtilities/DataHelpers.h"

static_assert( ARCHITECTURE_BYTE_ORDER == BYTE_ORDER_LITTLE_ENDIAN, "Byte order must be little-endian" );

namespace HamJet::Data::Utilities
{
    // PENDING: These functions are marked as `constexpr` a little aspirationally, as
    // memcpy is not constexpr (despite being optimised out anyway).
    // We can switch to std::bit_cast in C++20 to make these actually work in a constexpr context.
    template<uint32_t N>
    struct ByteRepresentation
    {
        /// Default constructible with all bytes equal to zero
        ///
        constexpr ByteRepresentation() = default;

        /// Create the native byte representation of a given value.
        /// The deduction guide below means that if N is unspecified, it will automatically deduce the correct number of bytes.
        /// However if N is specified, it will also fail to compile unless it's correct.
        ///
        template<typename T>
        constexpr explicit ByteRepresentation( T value )
        {
            static_assert( sizeof( T ) == N );
            memcpy( Bytes, &value, N );
        }

        /// Create the native byte representation of a given array of values.
        /// The deduction guide below means that if N is unspecified, it will automatically deduce the correct number of bytes.
        /// However if N is specified, it will also fail to compile unless it's correct.
        ///
        template<typename T, uint32_t Count>
        constexpr explicit ByteRepresentation( const T( &values )[Count] )
        {
            static_assert( sizeof( T ) * Count == N );
            memcpy( Bytes, values, N );
        }

        /// Less convenient but involves one fewer copy if all you have is a pointer and a known (at compile time) count.
        /// Care should be taken to size correctly, noting that N must be sizeof(T) * count.
        /// There is deliberately no provision for a runtime count, as this cannot be statically checked,
        /// and if it is incorrect it will either result in truncation or zero-padding, both of which may
        /// render output from this class meaningless. So providing for a runtime count would only add the potential
        /// to mislead and allow for incorrect usage.
        ///
        /// Using this method therefore places all the burden on the user to statically verify the size.
        ///
        /// Not a constructor to avoid ambiguity with the statically sized array constructor.
        ///
        /// example usage:
        /// auto bytes = ByteRepresentation<2 * sizeof(uint16_t)>::FromRawPointer( ppointerToAtLeast2U16s );
        ///
        template<typename T>
        constexpr static ByteRepresentation FromRawPointer( const T* pvalues )
        {
            // While we can't verify the count, we can at least check for really dumb mistakes:
            static_assert( N >= sizeof( T ), "N is too small for even 1 value of type T" );
            static_assert( ( N % sizeof( T ) ) == 0, "N is not a multiple of sizeof(T)" );

            ByteRepresentation result{};
            memcpy( result.Bytes, pvalues, N );
            return result;
        }

        /// Interpret the raw Byte Representation as a value of type T.
        ///
        template<typename T>
        constexpr T Cast()
        {
            static_assert( sizeof( T ) == N );
            T result;
            memcpy( &result, Bytes, N );
            return result;
        }

        /// Treating the Bytes as an array of T, get the value at the given index.
        /// The index is in terms of an array of T, not the underlying bytes.
        /// The index is checked at compile time.
        /// Supports partial reads: if fewer than sizeof(T) bytes are available, the result is equivalent to
        /// calling `GetOrDefault` with a smaller type and then casting the result to T.
        /// Unset bytes in the result will be left at a value of zero.
        ///
        template<uint32_t I, typename T>
        constexpr T Get() const
        {
            static_assert( I * sizeof( T ) < N, "Starting byte index must be within bounds" );
            constexpr uint32_t byteIndex = I * sizeof( T );
            constexpr uint32_t count = Minimum( sizeof( T ), N - byteIndex );

            T result = 0;
            memcpy( &result, Bytes + byteIndex, count );
            return result;
        }

        /// Treating the Bytes as an array of T, get the value at the given index.
        /// The index is in terms of an array of T, not the underlying bytes.
        /// Returns a default constructed T if the starting index would exceed the bounds of the underlying bytes.
        /// Supports partial reads: if fewer than sizeof(T) bytes are available, the result is equivalent to
        /// calling `GetOrDefault` with a smaller *unsigned* type and then casting the result to T.
        /// Unset bytes in the result will be left at a value of zero.
        /// Even if the original type and destination types are signed, the values provided are "raw".
        /// The sign will not be extended in the case of a partial read.
        /// It is the responsibility of the caller to handle sign extension if required.
        /// e.g. ByteRepresentation{ int8_t{ -42 } } is { 0xD6 },
        ///      GetOrDefault<int16_t>( 0 ) will return 0x00D6 (214), not 0xFFD6 (-42).
        ///
        template<typename T>
        constexpr T GetOrDefault( uint32_t index ) const
        {
            const uint32_t byteIndex = index * sizeof( T );
            if ( byteIndex >= N )
            {
                return T{};
            }
            const uint32_t count = Minimum( sizeof( T ), N - byteIndex );

            T result = 0;
            memcpy( &result, Bytes + byteIndex, count );
            return result;
        }

        /// Treating the Bytes as an array of T, set the value at the given index.
        /// The index is in terms of an array of T, not the underlying bytes.
        /// The index is checked at compile time.
        ///
        template<uint32_t I, typename T>
        constexpr void Set( T value )
        {
            static_assert( I < ( N / sizeof( T ) ) );
            memcpy( Bytes + ( I * sizeof( T ) ), &value, sizeof(T) );
        }

        /// Treating the Bytes as an array of T, set the value at the given index.
        /// The index is in terms of an array of T, not the underlying bytes.
        /// Return false if the operation would exceed the bounds of the underlying bytes.
        ///
        template<typename T>
        constexpr bool TrySet( uint32_t index, T value )
        {
            if ( index >= ( N / sizeof( T ) ) )
            {
                return false;
            }
            memcpy( Bytes + ( index * sizeof( T ) ), &value, sizeof( T ) );
            return true;
        }

        /// Reverse the order of the bytes.
        /// For example (fake syntax),
        /// { 1, 2, 3, 4 }.Reverse() -> { 4, 3, 2, 1 } (equivalent to Reorder( { 3, 2, 1, 0 }))
        ///
        /// Returns a reference to itself to allow for easy chaining.
        ///
        ByteRepresentation& Reverse()
        {
            uint8_t copy[N];
            memcpy( copy, Bytes, N );

            uint_fast8_t i = N - 1;
            for ( auto byte : copy )
            {
                Bytes[i--] = byte;
            }
            return *this;
        }

        /// Reverse the order of the bytes, maintaining the order in localised chunks of sizeof T.
        /// For example (fake syntax),
        /// { 1, 2, 3, 4 }.ReverseAs<uint16_t>() -> { 3, 4, 1, 2 } (equivalent to Reorder( { 2, 3, 0, 1 }))
        ///                                          [^^^^][^^^^] <- uint16_t #0
        ///                                            ^- uint16_t #1
        ///
        /// Returns a reference to itself to allow for easy chaining.
        ///
        template<typename T>
        ByteRepresentation& ReverseAs()
        {
            static_assert( N % sizeof( T ) == 0, "T must fit into a whole number of N" );

            if constexpr ( N == sizeof( T ) )
            {
                // no-op
            }
            else
            {
                // There may be more clever, faster ways to do this but I checked the actual compiler output and it's far smarter than me.
                // Even at -O1 ARM GCC 11 will reduce:
                // float ReverseToFloat( uint16_t (&v)[2] ) { return ByteRepresentation{ v }.ReverseAs<uint16_t>().Cast<float>(); }
                // to this:
                //    sub     sp, sp, #8
                //    ldr     r3, [r0]  @ unaligned
                //    ubfx    r2, r3, #16, #16
                //    strh    r3, [sp, #6]    @ movhi
                //    strh    r2, [sp, #4]    @ movhi
                //    vldr.32 s0, [sp, #4]
                //    add     sp, sp, #8
                //    bx      lr
                //
                // Note the complete lack of memcpy, despite the code "as written" suggesting there should be 4 memcpys as well as a
                // manual reversing copy!
                // Instead, the compiler gets us as close as you can get to a bit-level cast.
                //
                constexpr uint32_t count = N / sizeof( T );
                T copy[count];
                memcpy( copy, Bytes, N );

                T reversed[count];
                uint_fast8_t i = count - 1;
                for ( auto value : copy )
                {
                    reversed[i--] = value;
                }

                memcpy( Bytes, reversed, N );
            }

            return *this;
        }

        /// Reorder the bytes in an arbitrary way by providing a new order.
        /// The new order is an array of indexes, such that the original byte with index 'i' is moved to the
        /// position where 'i' appears in the new order.
        /// If a value given in the new order is invalid (equal to or greater than N), a zero will be copied in that slot instead.
        /// If a value given in the new order appears more than once, the same value will be copied to more than one places.
        /// Not sure of any valid use case but it is not precluded by either the interface or the implementation.
        ///
        /// ByteRepresentation&
        ///
        /// For example (fake syntax),
        /// { 1, 2, 3, 4 }.Reorder( { 3, 2, 1, 0 } ) -> { 4, 3, 2, 1 } (equivalent to Reverse())
        ///
        /// { 1, 2, 3, 4 }.Reorder( { 1, 0, 4, 3 } ) -> { 2, 1, 4, 3 }
        ///
        /// { 1, 2, 3, 4 }.Reorder( { 3, 4, 1, 0 } ) -> { 4, 0, 2, 1 }
        ///                              ^-INVALID           ^-ZEROED OUT
        ///
        /// { 1, 2, 3, 4 }.Reorder( { 1, 1, 1, 1 } ) -> { 2, 2, 2, 2 }
        ///
        /// Returns a reference to itself to allow for easy chaining.
        ///
        ByteRepresentation& Reorder( const uint32_t( &newOrder )[N] )
        {
            uint8_t copy[N];
            memcpy( copy, Bytes, N );

            uint_fast8_t i = 0;
            for ( auto index : newOrder )
            {
                if ( index < N )
                {
                    Bytes[i++] = copy[index];
                }
                else
                {
                    // Shouldn't get here but prefer losing data to reading junk
                    Bytes[i++] = 0;
                }
            }

            return *this;
        }

        /// Create a new ByteRepresentation as a slice of the existing one, from the starting
        /// byte index.
        /// Care should be taken that the byte index is guaranteed to be at least NewSize off the end.
        /// If it is not, a completely empty Byte Representation will be provided.
        ///
        template<uint32_t NewSize>
        ByteRepresentation<NewSize> Slice( uint32_t index ) const
        {
            static_assert( NewSize > 0, "Cannot have a zero-sized byte array" );
            static_assert( NewSize <= Size, "Slice cannot be larger than the source" );

            if ( ( index + NewSize ) > Size )
            {
                // Programming error
                return ByteRepresentation<NewSize>{};
            }
            return ByteRepresentation<NewSize>::FromRawPointer( &( Bytes[index] ) );
        }

        static constexpr uint32_t Size = N;
        uint8_t Bytes[N] = {};
    };

    // Deduction guide to deduce N based on the type given on construction:
    template<class T>
    ByteRepresentation( T value )->ByteRepresentation<sizeof( T )>;

    // Deduction guide to deduce N based on the type and count given on construction:
    template<class T, uint32_t Count>
    ByteRepresentation( const T( &values )[Count] )->ByteRepresentation<sizeof( T )* Count>;
}
