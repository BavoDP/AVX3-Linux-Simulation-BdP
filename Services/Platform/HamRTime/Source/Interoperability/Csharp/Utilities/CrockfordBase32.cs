using System;
using System.Collections.ObjectModel;
using System.Linq.Expressions;

namespace HamJet.RTE.Utilities
{
    /// A Base32 codec implemented using the Crockford standard.
    /// https://www.crockford.com/base32.html
    ///
    /// Base 32 is a textual 32-symbol notation for expressing numbers in a form that can be conveniently and accurately transmitted between
    /// humans and computer systems. It can be used for out of band communication of public keys.
    /// The encoding scheme is required to
    /// Be human readable and machine readable.
    /// Be compact. Humans have difficulty in manipulating long strings of arbitrary symbols.
    /// Be error resistant. Entering the symbols must not require keyboarding gymnastics.
    /// Be pronounceable. Humans should be able to accurately transmit the symbols to other humans using a telephone.
    ///
    /// We chose this standard instead of rfc4648 as this may be customer facing and avoids the possibility of certain obscenities
    /// containing the letter 'U' from appearing.
    /// It also contains provisions for a check character which is convenient.
    ///
    /// Note: Duplicated with the .cpp implementation (with a slightly more C#-like interface).
    /// I tried to SWIG it but it didn't work so well...
    public static class CrockfordBase32
    {
        /// A 32 bit number in base 32 encoding requires 7 symbols (5 bits per symbol).
        public const int SymbolCount = 7;
        /// +1 for the check symbol, and +1 for the null terminator
        public const int BufferSize = SymbolCount + 2;
        private const uint _LastSymbolIndex = 6;

        public static string Encode( uint input )
        {
            char[] output = new char[BufferSize];
            for ( uint i = 0; i < SymbolCount; i++ )
            {
                output[i] = _Encoding[(int)Chunk( input, i )];
            }
            output[SymbolCount] = CalculateCheckSymbol( input );
            output[BufferSize - 1] = '\0';

            return new string( output );
        }

        public static uint? Decode( string input )
        {
            if ( input.Length != BufferSize )
            {
                // Invalid Buffer! Bung Out!
                return null;
            }

            uint result = 0;
            for ( int i = 0; i < SymbolCount; i++ )
            {
                if ( DecodeSymbol( input[i], out uint chunk ) )
                {
                    result += UnChunk( chunk, i );
                }
                else
                {
                    // Undecodable symbol! Bung Out!
                    return null;
                }
            }

            if ( CalculateCheckSymbol( result ) == char.ToUpper( input[SymbolCount] ) )
            {
                return result;
            }
            else
            {
                // Invalid checksum
                return null;
            }


        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////

        // 32 values (hence base 32) mapping directly to a set of 5 bits (between 0 and 31)
        private const int _EncodingTableSize = 32;
        private static readonly ReadOnlyCollection<char> _Encoding = new ReadOnlyCollection<char>( new char[]
        {
            // First 16 are standard Hex characters:
            '0', '1', '2', '3', '4', '5', '6', '7',
            '8', '9', 'A', 'B', 'C', 'D', 'E', 'F',
            // No I, L, O (because of confusion with other characters)
            'G', 'H', 'J', 'K', 'M', 'N', 'P', 'Q',
            // No U (because SMUT etc... use your imagination)
            'R', 'S', 'T', 'V', 'W', 'X', 'Y', 'Z'
        } );

        // Modulo is first prime greater than 32:
        private const uint _CheckSymbolModulo = 37;
        // An extra 5 characters to account for the extra possible values above the normal encoding:
        private static readonly ReadOnlyCollection<char> _ExtraCheckSymbols = new ReadOnlyCollection<char>( new char[]
        {
            // First 0-31 are as per _Encoding, with these extra for 32, 33, 34, 35, 36
            '*', '~', '$', '=', 'U'
        } );

        // From RFC4648, on which Crockford is based:
        //                  1          2          3
        //    01234567 89012345 67890123 45678901 23456789
        //    + -------- + -------- + -------- + -------- + -------- +
        //    | < 1 >< 2 | >< 3 >< | .4 >< 5. | >< 6 ><. | 7 >< 8 > |
        //    +-------- + -------- + -------- + -------- + -------- +
        //                                                     <===> 8th character
        //                                             <====> 7th character
        //                                       <===> 6th character
        //                               <====> 5th character
        //                       <====> 4th character
        //                  <===> 3rd character
        //            <====> 2nd character
        //    <===> 1st character

        private const uint _ChunkWidth = 5;
        private const uint _ChunkMask = 0x1F;
        private const uint _DataWidth = 32;

        private static uint Chunk( uint input, uint index )
        {
            if ( index < _LastSymbolIndex )
            {
                // 27, 22, 17, 12, 7, 2
                int shift = (int)( _DataWidth - ( _ChunkWidth * ( index + 1 ) ) );
                return ( input >> shift ) & _ChunkMask;
            }
            else if ( index == _LastSymbolIndex )
            {
                // The last is only 2 bits.
                // but we need to add trailing (not leading) 0s
                // ie if the last 2 bits are 0b10 (2), we need to create
                // 0b10000 (16)
                return ( input << 3 ) & _ChunkMask;
            }
            else
            {
                // Bad Index! Assuming correct iteration over the SymbolCount, we should never hit this...
                return 0;
            }
        }

        private static uint UnChunk( uint chunk, int index )
        {
            // No need to mask as we can expect our chunk to have already been
            // checked for a valid decoding (so will be from 0-31 already).
            if ( index < _LastSymbolIndex )
            {
                // 27, 22, 17, 12, 7, 2
                int shift = (int)( _DataWidth - ( _ChunkWidth * ( index + 1 ) ) );
                return ( chunk << shift );
            }
            else if ( index == _LastSymbolIndex )
            {
                // The last is actually only 2 bits, so we need to remove the trailing (not leading) 0s
                // ie if the chunk is 0b10000 (16) the last 2 bits are 0b10 (2)
                return ( chunk >> 3 );
            }
            else
            {
                // Bad Index! Assuming correct iteration over the SymbolCount, we should never hit this...
                return 0;
            }
        }

        private static bool DecodeSymbol( char input, out uint chunk )
        {
            // Coerce the input to take into account valid substitutions
            // (ie be strict on Encode, liberal on Decode)
            input = char.ToUpper( input );
            if ( input == 'I' ||
                 input == 'L' )
            {
                input = '1';
            }
            else if ( input == 'O' )
            {
                input = '0';
            }
            else
            {
                // Input is already good
            }

            int index = _Encoding.IndexOf( input );
            if ( index >= 0 )
            {
                chunk = (uint)index;
                return true;
            }
            else
            {
                // Failed to decode
                chunk = 0;
                return false;
            }
        }

        private static char CalculateCheckSymbol( uint input )
        {
            int checkValue = (int)( input % _CheckSymbolModulo );
            if ( checkValue < _EncodingTableSize )
            {
                return _Encoding[checkValue];
            }
            else
            {
                // Guaranteed safe as the extra symbol array is sized correctly for this usage
                return _ExtraCheckSymbols[checkValue - _EncodingTableSize];
            }
        }
    }


}