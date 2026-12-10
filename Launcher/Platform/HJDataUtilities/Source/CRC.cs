using System;

namespace HamJet.Data.Utilities
{
    // ========== NOTE: Ported directly from the C++!!! ==========

    namespace Internal
    {
        // Generated lookup table: Do not use directly (hence Internal namespace).
        // Intended for use inside a (32-bit) CRC implementation only.
        //
        // NOTE: Currently only implemented for UInt32.
        // PENDING: Adding UInt16 and 'byte'-sized support is left as an exercise for when we need it.
        //          C# Generics ain't the same as C++ Templates - and we don't have .NET 7 / C#11 yet so can't do "Generic math".
        //
        public class CRCLookupTable
        {
            private const int _Width = sizeof( UInt32 ) * 8;

            private readonly UInt32[] _table = new UInt32[256];
            private readonly bool _reflectInput;

            public CRCLookupTable( UInt32 polynomial, bool reflectInput )
            {
                _reflectInput = reflectInput;
                if ( reflectInput )
                {
                    polynomial = ReverseBits( polynomial );
                }
                for ( UInt32 index = 0; index < _table.Length; index++ )
                {
                    UInt32 value = reflectInput ? index : ( index << ( _Width - 8 ) );
                    for ( uint i = 0; i < 8; i++ )
                    {
                        if ( reflectInput )
                        {
                            // Second operand is equivalent to lsb_is_set( value ) ? polynomial : 0
                            value = ( value >> 1 ) ^ ( ( value & 1 ) * polynomial );
                        }
                        else
                        {
                            // Second operand is equivalent to msb_is_set( value ) ? polynomial : 0
                            value = ( value << 1 ) ^ ( ( ( value >> ( _Width - 1 ) ) & 1 ) * polynomial );
                        }
                    }
                    _table[index] = value;
                }
            }

            public UInt32 UpdateHash( UInt32 currentHash, UInt32 value )
            {
                // PENDING: For when we need 'byte'-sized support...
                //if ( _Width == 8 )
                //{
                //    return _table[( currentHash ^ value )];
                //} else
                if ( _reflectInput )
                {
                    byte index = (byte)( ( currentHash ^ value ) & 0xFFu );
                    return _table[index] ^ ( currentHash >> 8 );
                }
                else
                {
                    byte index = (byte)( ( ( currentHash >> ( _Width - 8 ) ) ^ value ) & 0xFFu );
                    return _table[index] ^ ( currentHash << 8 );
                }
            }

            // In C++-land this lives in HamJet.RTE.Math ('HamRTime/Math/Binary.h').
            // There is probably a much better place than here - but currently this is the only user of it...
            public static UInt32 ReverseBits( UInt32 input )
            {
                int bitCount = sizeof( UInt32 ) * 8;
                UInt32 result = 0;
                for ( int i = 0; i < bitCount; i++ )
                {
                    result = ( result << 1 ) | ( input & 1 );
                    input >>= 1;
                }
                return result;
            }

        }

    }
    // namespace Internal

}
