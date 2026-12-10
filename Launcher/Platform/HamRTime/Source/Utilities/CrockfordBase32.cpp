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

#include "HamRTime/Utilities/CrockfordBase32.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Utilities;

// Anonymous namespace for private implementation functions and variables:
namespace
{
    // 32 values (hence base 32) mapping directly to a set of 5 bits (between 0 and 31)
    constexpr uint_fast8_t _EncodingTableSize = 32;
    constexpr char _Encoding[_EncodingTableSize]
    {
        // First 16 are standard Hex characters:
        '0', '1', '2', '3', '4', '5', '6', '7',
        '8', '9', 'A', 'B', 'C', 'D', 'E', 'F',
        // No I, L, O (because of confusion with other characters)
        'G', 'H', 'J', 'K', 'M', 'N', 'P', 'Q',
        // No U (because SMUT etc... use your imagination)
        'R', 'S', 'T', 'V', 'W', 'X', 'Y', 'Z'
    };

    // Modulo is first prime greater than 32:
    constexpr uint32_t _CheckSymbolModulo = 37;
    // An extra 5 characters to account for the extra possible values above the normal encoding:
    constexpr char _ExtraCheckSymbols[_CheckSymbolModulo - _EncodingTableSize]
    {
        // First 0-31 are as per _Encoding, with these extra for 32, 33, 34, 35, 36
        '*', '~', '$', '=', 'U'
    };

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

    constexpr uint32_t _ChunkWidth = 5;
    constexpr uint32_t _ChunkMask = 0x1F;
    constexpr uint32_t _DataWidth = 32;
    // The final symbol (at least for 32 bits) will not fill a whole chunk.
    // So we need to shift it the other way to pad with 0s on Chunk and remove padding on UnChunk.
    constexpr uint32_t _FinalShift = _ChunkWidth - ( _DataWidth % _ChunkWidth );

    /// The value to shift by to get each chunk where it belongs for Chunking and UnChunking
    /// It is taken for granted that the value of index is less than the last symbol index.
    /// 27, 22, 17, 12, 7, 2
    ///
    constexpr uint32_t Shift( uint_fast8_t index )
    {
        return _DataWidth - ( _ChunkWidth * ( index + 1 ) );
    }

    uint_fast8_t Chunk( uint32_t input, uint_fast8_t index )
    {
        constexpr uint_fast8_t finalSymbolIndex = 6;
        static_assert( CrockfordBase32::SymbolCount == 1 + finalSymbolIndex,
                       "Chunk logic needs fixing" );

        if ( index < finalSymbolIndex )
        {
            return ( input >> Shift( index ) ) & _ChunkMask;
        }
        else if ( index == finalSymbolIndex )
        {
            // The last is only 2 bits.
            // but we need to add trailing (not leading) 0s
            // ie if the last 2 bits are 0b10 (2), we need to create
            // 0b10000 (16)
            return ( input << _FinalShift ) & _ChunkMask;
        }
        else
        {
            // Bad Index! Assuming correct iteration over the SymbolCount, we should
            // be protected by the static_assert and never hit this...
            _DEBUG_ASSERT_( false );
            return 0;
        }
    }

    uint32_t UnChunk( uint_fast8_t chunk, uint_fast8_t index )
    {
        // No need to mask as we can expect our chunk to have already been
        // checked for a valid decoding (so will be from 0-31 already).
        constexpr uint_fast8_t finalSymbolIndex = 6;
        static_assert( CrockfordBase32::SymbolCount == 1 + finalSymbolIndex,
                       "UnChunk logic needs fixing" );
        if ( index < finalSymbolIndex )
        {
            return ( chunk << Shift( index ) );
        }
        else if ( index == finalSymbolIndex )
        {
            // The last is actually only 2 bits, so we need to remove the trailing (not leading) 0s
            // ie if the chunk is 0b10000 (16) the last 2 bits are 0b10 (2)
            return ( chunk >> _FinalShift );
        }
        else
        {
            // Bad Index! Assuming correct iteration over the SymbolCount, we should
            // be protected by the static_assert and never hit this...
            _DEBUG_ASSERT_( false );
            return 0;
        }
    }

    bool DecodeSymbol( char input, uint_fast8_t& value )
    {
        // Coerce the input to take into account valid substitutions
        // (ie be strict on Encode, liberal on Decode)
        input = StringHelper::ToUpper( input );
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

        // Could implement a faster lookup here if decoding performance needs improving.
        // But I doubt it...
        for ( uint_fast8_t i = 0; i < _EncodingTableSize; i++ )
        {
            if ( input == _Encoding[i] )
            {
                value = i;
                return true;
            }
        }

        // Failed to decode
        return false;
    }

    char CalculateCheckSymbol( uint32_t input )
    {
        uint_fast8_t checkValue = input % _CheckSymbolModulo;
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

// Public Implementation:
void CrockfordBase32::Encode( uint32_t input, Buffer& output )
{
    for ( uint_fast8_t i = 0; i < SymbolCount; i++ )
    {
        output[i] = _Encoding[Chunk( input, i )];
    }
    output[SymbolCount] = CalculateCheckSymbol( input );
    output[BufferSize - 1] = '\0';
}

bool CrockfordBase32::Decode( const Buffer& input, uint32_t& output )
{
    output = 0;
    // We're going to be protected by both our function signature forcing a correctly sized buffer,
    // and the fact that '\0' is not a decodable symbol (so we'll bung out if we hit it early).
    // However, we can check for the null terminator to ensure that the user is informed that the decoding
    // is incomplete (as the final character they passed in and may have expected us to decode was ignored).
    if ( input[BufferSize - 1] != '\0' )
    {
        // Invalid Buffer! Bung Out!
        return false;
    }

    uint32_t result = 0;
    for ( uint_fast8_t i = 0; i < SymbolCount; i++ )
    {
        uint_fast8_t value = 0;
        if ( DecodeSymbol( input[i], value ) )
        {
            result += UnChunk( value, i );
        }
        else
        {
            // Undecodable symbol! Bung Out!
            return false;
        }
    }

    if ( CalculateCheckSymbol( result ) == StringHelper::ToUpper( input[SymbolCount] ) )
    {
        output = result;
        return true;
    }
    else
    {
        // Invalid checksum
        return false;
    }
}
