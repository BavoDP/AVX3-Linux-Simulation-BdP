using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Data.Utilities
{
    // Helper functions for bit arithmetic. These functions are similar to the C++
    // macros and functions in BitArithmetic.h
    //
    // PENDING:(NE) - The method names here are ALL_CAPS as they are inspired by C++ macros.
    //                Really they should follow the coding style and be PascalCase as they
    //                are just regular functions and there's no advantage in having the names line
    //                up exactly between C# and C++. UNFORTUNATELY we've already released AVX3NodeRecord
    //                dlls which use the SHOUTY_CASE names, so we'd have to re-branch ALL versions of
    //                AVX3NodeRecords
    public class BitArithmetic
    {
        /// Extend the sign bit at n in the unsigned integer x to the full 32 bit width
        /// This can be used to recover the sign after packing to shorter than full width.
        ///
        static public int SignExtendUInt32(uint x, ushort n)
        {
            return (((int)(x) << (sizeof(int) * 8 - (n))) >> (sizeof(int) * 8 - (n)));
        }

        // PENDING: Deprecate SHOUTY_CASE version
        static public int SIGN_EXTEND_UINT32( uint x, ushort n ) => SignExtendUInt32( x, n );

        /// Extend the sign bit at n in the unsigned integer x to the full 64 bit width
        /// This can be used to recover the sign after after packing to shorter than full width.
        ///
        static public long SignExtendUInt64( ulong x, ushort n )
        {
            return ( ( (long)( x ) << ( sizeof( long ) * 8 - ( n ) ) ) >> ( sizeof( long ) * 8 - ( n ) ) );
        }

        /// Convert a signed integer into its unsigned representation.
        /// In C++ this is accomplished by a static_cast<uint32_t>, which is the same here except we need to
        /// use unchecked to turn off the runtime overflow check.
        /// This can be used to pack a signed integer as a uint. The sign will be recovered with SIGN_EXTEND_UINT32.
        ///

        static public uint TwosComplementUInt32( int x )
        {
            return unchecked((uint)x);
        }

        // PENDING: Deprecate SHOUTY_CASE version
        static public uint TWOS_COMPLEMENT_UINT32( int x ) => TwosComplementUInt32( x );

        /// Convert a signed integer into its unsigned representation.
        /// In C++ this is accomplished by a static_cast<uint64_t>, which is the same here except we need to
        /// use unchecked to turn off the runtime overflow check.
        /// This can be used to pack a signed integer as a ulong. The sign will be recovered with SIGN_EXTEND_UINT64.
        ///
        static public ulong TwosComplementUInt64( long x )
        {
            return unchecked((ulong)x);
        }

        // Find the position of the FIRST set bit, or -1 if not bits are set
        static public int BIT_POSN(int n)
        {
            if (n == 0)
            {
                return -1;
            }

            int posn = 0;
            while ( (n & 0x1) == 0)
            {
                n = n >> 1;
                posn++;
            }
            return posn;
        }

        static public int CountSetBits(ulong value)
        {
            int count = 0;
            while(value != 0)
            {
                count++;
                // Sets the least significant set bit to 0
                value &= value - 1;
            }
            return count;
        }

        /// Convert a count of bits into the count of whole bytes required to hold those bits,
        /// rounding up so that partial bytes are still counted
        static public int BitCountToByteCount( int bitCount )
        {
            Debug.Assert( bitCount >= 0 );
            return ( bitCount + 7 ) / 8;
        }

        // Iterating through bits for a little endian bit-stream is simply a ++ operation.
        // For a big endian bit-stream it's a bit more complex:
        // The index starts at the first bit of the last byte address,
        // then continues forward normally until the next byte boundary, or the end of the width,
        // at which point it jumps back to the first bit of the prior byte.
        // Example sequences:
        // 5 bit width:
        // 0, 1, 2, 3, 4, 5
        // 8 bit width:
        // 0, 1, 2, 3, 4, 5, 6, 7, 8
        // 14 bit width:
        // 8, 9, 10, 11, 12, 13 | 0, 1, 2, 3, 4, 5, 6, 7
        // 34 bit width:
        // 32, 33 |
        // 24, 25, 26, 27, 28, 29, 30, 31 |
        // 16, 17, 18, 19, 20, 21, 22, 23 |
        // 8, 9, 10, 11, 12, 13, 14, 15 |
        // 0, 1, 2, 3, 4, 5, 6, 7
        public static int FirstBigEndianBitIndex( int width )
        {
            Debug.Assert( width > 0 );
            var first = 8 * ( width / 8 );
            // Width is on a byte boundary (so no effect from rounding down), so subtract a whole byte.
            if ( first == width )
            {
                first -= 8;
            }
            return first;
        }

        public static int NextBigEndianBitIndex( int current, int width )
        {
            Debug.Assert( current >= 0 && current < width );
            var next = current + 1;
            if ( next % 8 == 0 || next == width )
            {
                // Round down, then subtract a whole byte
                next = ( 8 * ( current / 8 ) ) - 8;
            }
            Debug.Assert( next < width );
            return next;
        }
    }
}
