/// Generic CRC implemented with compile time generated Lookup tables.
/// May have an instance stored for repeated hashing, or may be used in a one-shot manner with the static Hash function.
/// Each instantiation with a different Polynomial and ReflectInput configuration will incur a cost of a 256 * sizeof( T )
/// lookup table in .rodata, but the same table will be shared across different ReflectOutput and XOROutput configurations.
///

#pragma once

#include <stdint.h>
#include "HamRTime/Math/Binary.h"
#include "HamRTime/Collections/Span.h"

namespace HamJet::RTE::Utilities
{
    namespace Internal
    {
        // Compile time generated lookup table: Do not use directly (hence Internal namespace).
        // Instead, use the variable templates specified below.
        template<typename T, bool ReflectInput>
        struct CRCLookupTable
        {
            // Non-byte aligned widths are not currently supported
            static constexpr uint32_t Width = sizeof( T ) * 8;

            constexpr explicit CRCLookupTable( T polynomial ) : _table{}
            {
                if ( ReflectInput )
                {
                    polynomial = HamJet::RTE::Math::ReverseBits( polynomial );
                }

                uint8_t index = 0;
                for ( auto& value : _table )
                {
                    value = ( ReflectInput ) ? index : index << ( Width - 8 );
                    for ( uint8_t i = 0; i < 8; i++ )
                    {
                        if ( ReflectInput )
                        {
                            // Second operand is equivalent to lsb_is_set( value ) ? polynomial : 0
                            value = ( value >> 1 ) ^ ( ( value & 1 ) * polynomial );
                        }
                        else
                        {
                            // Second operand is equivalent to msb_is_set( value ) ? polynomial : 0
                            value = ( value << 1 ) ^ ( ( ( value >> ( Width - 1 ) ) & 1 ) * polynomial );
                        }
                    }
                    ++index;
                }
            }

            // This function will be generated once for each Width and ReflectInput combination,
            // but will be shared across different Polynomials with the same configuration (if not inlined).
            // Note that this does not branch on config, if constexpr guarantees the optimisation.
            // In RACW Release builds (at time of writing) calls to UpdateHash generated equivalent assembly to
            // what was already written by hand.
            T UpdateHash( T currentHash, T value ) const
            {
                if constexpr ( Width == 8 )
                {
                    return _table[( currentHash ^ value )];
                }
                else if constexpr ( ReflectInput )
                {
                    const uint8_t index = ( currentHash ^ value ) & 0xFFu;
                    return _table[index] ^ ( currentHash >> 8 );
                }
                else
                {
                    const uint8_t index = ( ( currentHash >> ( Width - 8 ) ) ^ value ) & 0xFFu;
                    return _table[index] ^ ( currentHash << 8 );
                }
            }

        private:
            T _table[256];
        };
    }

    /// Variable templates for the above lookup.
    /// CRC implementations can use this directly and the right lookup will be automatically instantiated.
    /// Note that Lookups of the same type, polynomial and reflect input configuration should be shared,
    /// even if the other parameters are different (the lookup table is the same).
    /// There will be an instantiation in each TU that uses it, but the linker should roll them all into one spot in .rodata.
    /// Instantiating your own Internal::CRCLookupTable table in your own TU will likely not be subject to the same optimisation,
    /// as even though the data will be identical, the name in the object files will not be.
    ///
    template<typename T, T Polynomial, bool ReflectInput>
    static constexpr Internal::CRCLookupTable<T, ReflectInput> CRCLookupTable{ Polynomial };

    template<typename T, T Polynomial, bool ReflectInput, bool ReflectOutput, T XOROutput>
    class CRC
    {
    public:
        // One-shot convenience function:
        static T Hash( T seed, HamJet::RTE::Collections::Span<const uint8_t*> data )
        {
            CRC crc( seed );
            crc.Add( data );
            return crc.Hash();
        }

        /// Construct with a seed of 0
        ///
        CRC() = default;

        /// Construct with the given seed.
        /// Will reflect the seed if configured with ReflectInput=true
        ///
        explicit CRC( T seed ) :
            _hash( ReflectInput ? HamJet::RTE::Math::ReverseBits( seed ) : seed )
        {}

        /// Add a byte to the CRC
        ///
        void Add( uint8_t value )
        {
            _hash = CRCLookupTable<T, Polynomial, ReflectInput>.UpdateHash( _hash, value );
        }

        /// Add a span of bytes to the CRC
        ///
        void Add( HamJet::RTE::Collections::Span<const uint8_t*> data )
        {
            for ( const auto byte : data )
            {
                _hash = CRCLookupTable<T, Polynomial, ReflectInput>.UpdateHash( _hash, byte );
            }
        }

        /// Applies the reflection and final XOR given on construction, but does not modify the internal hash,
        /// in the case where the CRC will be re-used for several consecutive hashes.
        ///
        T Hash() const
        {
            // Reflect the final hash if ReflectOutput XOR ReflectInput
            if constexpr ( ReflectOutput && ( ReflectInput != ReflectOutput ) )
            {
                return  HamJet::RTE::Math::ReverseBits( _hash ) ^ XOROutput;
            }
            else
            {
                return _hash ^ XOROutput;
            }
        }

    private:
        T _hash = {};
    };

}
