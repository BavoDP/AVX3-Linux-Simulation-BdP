/// Test the BitConverter class.
///
/// @file   TestBitConverter.cpp
/// @date   5/1/2009
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Utilities/BitConverter.h"
#include "HamRTime/Diagnostics/Debug.h"
#include <stdio.h>
#include <cstring>

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestBitConverter : public testing::Test
{
protected:
    /// Return true if len bytes at buffer are equal to the len bytes at control and
    /// the rest of the (total) bytes at buffer are 0xFF, false otherwise.
    ///
    bool MemEquals( const uint8_t * buffer, const uint8_t * control, uint32_t  len, uint32_t  total )
    {
        uint32_t  i;
        for ( i = 0; i < len; i++ )
        {
            if ( buffer[i] != control[i] )
            {
                return false;
            }
        }
        for ( ; i < total; i++ )
        {
            if ( buffer[i] != 0xFF )
            {
                return false;
            }
        }
        return true;
    }

    /// Return true if the three words at given words array are equals to word0, word1, and word2.
    bool WordsEquals( const uint32_t * words, uint32_t word0, uint32_t word1, uint32_t word2 )
    {
        return words[0] == word0 && words[1] == word1 && words[2] == word2;
    }

};

HJ_CONTAINS_DEATH( TestBitConverter );

TEST_F( TestBitConverter, TestSet )
{
    uint8_t u8;
    uint16_t u16;
    uint32_t u32;

    BitConverter::SetVariant( &u8, sizeof( u8 ), 0x12345678 );
    ASSERT_EQ( 0x78, u8 );

    BitConverter::SetVariant( &u16, sizeof( u16 ), 0x12345678 );
    ASSERT_EQ( 0x5678, u16 );

    BitConverter::SetVariant( &u32, sizeof( u32 ), 0x12345678 );
    ASSERT_EQ( 0x12345678, u32 );
}

TEST_F( TestBitConverter, TestSetSigned )
{
    int16_t i16;

    BitConverter::SetVariant( &i16, sizeof( i16 ), (uint32_t)-30567 );
    ASSERT_EQ( -30567, i16 );

    BitConverter::SetVariant( &i16, sizeof( i16 ), 30567 );
    ASSERT_EQ( 30567, i16 );
}

HJ_DEATH_TEST_F( TestBitConverter, TestSetBad )
{
    uint8_t u8 = 123;

    // Value doesn't change with bad sizes
    ASSERT_HJ_DEBUG_ASSERTS( BitConverter::SetVariant( &u8, 3, 0x12345678 ) );
    ASSERT_EQ( u8, 123 );

    ASSERT_HJ_DEBUG_ASSERTS( BitConverter::SetVariant( &u8, 5, 0x12345678 ) );
    ASSERT_EQ( u8, 123 );
}

TEST_F( TestBitConverter, TestGet )
{
    uint8_t u8 = 123;
    uint16_t u16 = 4567;
    uint32_t u32 = 98765432;

    // Values less than sign bit
    ASSERT_EQ( u8, BitConverter::GetVariant( &u8, sizeof( u8 ) ) );
    ASSERT_EQ( u16, BitConverter::GetVariant( &u16, sizeof( u16 ) ) );
    ASSERT_EQ( u32, BitConverter::GetVariant( &u32, sizeof( u32 ) ) );

    // Values greater than sign bit
    u8 = 242;
    u16 = 42000;
    u32 = 4200000000uL;
    ASSERT_EQ( u8, BitConverter::GetVariant( &u8, sizeof( u8 ) ) );
    ASSERT_EQ( u16, BitConverter::GetVariant( &u16, sizeof( u16 ) ) );
    ASSERT_EQ( u32, BitConverter::GetVariant( &u32, sizeof( u32 ) ) );
}

TEST_F( TestBitConverter, TestGetSigned )
{
    int8_t i8 = -123;
    int16_t i16 = -4567;
    int32_t i32 = -98765432;

    // Negative values
    ASSERT_EQ( i8, BitConverter::GetSignedVariant( &i8, sizeof( i8 ) ) );
    ASSERT_EQ( i16, BitConverter::GetSignedVariant( &i16, sizeof( i16 ) ) );
    ASSERT_EQ( i32, BitConverter::GetSignedVariant( &i32, sizeof( i32 ) ) );

    // Positive values
    i8 = 69;
    i16 = 22000;
    i32 = 1234567;
    ASSERT_EQ( i8, BitConverter::GetSignedVariant( &i8, sizeof( i8 ) ) );
    ASSERT_EQ( i16, BitConverter::GetSignedVariant( &i16, sizeof( i16 ) ) );
    ASSERT_EQ( i32, BitConverter::GetSignedVariant( &i32, sizeof( i32 ) ) );
}

HJ_DEATH_TEST_F( TestBitConverter, TestGetBad )
{
    uint8_t u8 = 123;

    // Returns zero on a bad size
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, BitConverter::GetVariant( &u8, 0 ) );
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, BitConverter::GetVariant( &u8, 3 ) );
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, BitConverter::GetVariant( &u8, 5 ) );

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, BitConverter::GetSignedVariant( &u8, 0 ) );
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, BitConverter::GetSignedVariant( &u8, 3 ) );
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, BitConverter::GetSignedVariant( &u8, 5 ) );
}

TEST_F( TestBitConverter, TestCopy )
{
    uint8_t u8 = 123;
    uint16_t u16 = 4567;
    uint32_t u32 = 7654321;
    uint8_t du8 = 1;
    uint16_t du16 = 2;
    uint32_t du32 = 3;

    // Values less than sign bit
    BitConverter::SetVariant( &du8, sizeof( du8 ), &u8 );
    ASSERT_EQ( u8, du8 );
    BitConverter::SetVariant( &du16, sizeof( du16 ), &u16 );
    ASSERT_EQ( u16, du16 );
    BitConverter::SetVariant( &du32, sizeof( du32 ), &u32 );
    ASSERT_EQ( u32, du32 );

    // Values greater than sign bit
    u8 = 242;
    u16 = 42000;
    u32 = 4200000000uL;
    BitConverter::SetVariant( &du8, sizeof( du8 ), &u8 );
    ASSERT_EQ( u8, du8 );
    BitConverter::SetVariant( &du16, sizeof( du16 ), &u16 );
    ASSERT_EQ( u16, du16 );
    BitConverter::SetVariant( &du32, sizeof( du32 ), &u32 );
    ASSERT_EQ( u32, du32 );
}

TEST_F( TestBitConverter, TestCopySigned )
{
    int8_t i8 = -123;
    int16_t i16 = -4567;
    int32_t i32 = -7654321;
    int8_t di8 = 1;
    int16_t di16 = 2;
    int32_t di32 = 3;

    // Negative values
    BitConverter::SetVariant( &di8, sizeof( di8 ), &i8 );
    ASSERT_EQ( i8, di8 );
    BitConverter::SetVariant( &di16, sizeof( di16 ), &i16 );
    ASSERT_EQ( i16, di16 );
    BitConverter::SetVariant( &di32, sizeof( di32 ), &i32 );
    ASSERT_EQ( i32, di32 );

    // Positive values
    i8 = 69;
    i16 = 22000;
    i32 = 1234567;
    BitConverter::SetVariant( &di8, sizeof( di8 ), &i8 );
    ASSERT_EQ( i8, di8 );
    BitConverter::SetVariant( &di16, sizeof( di16 ), &i16 );
    ASSERT_EQ( i16, di16 );
    BitConverter::SetVariant( &di32, sizeof( di32 ), &i32 );
    ASSERT_EQ( i32, di32 );
}

HJ_DEATH_TEST_F( TestBitConverter, TestCopyBad )
{
    uint32_t u32 = 7654321;
    uint32_t du32 = 3;

    // Bad sizes are ingnored
    ASSERT_HJ_DEBUG_ASSERTS( BitConverter::SetVariant( &du32, 0, &u32 ) );
    ASSERT_EQ( du32, 3 );
    ASSERT_EQ( u32, 7654321 );

    ASSERT_HJ_DEBUG_ASSERTS( BitConverter::SetVariant( &du32, 3, &u32 ) );
    ASSERT_EQ( du32, 3 );
    ASSERT_EQ( u32, 7654321 );

    ASSERT_HJ_DEBUG_ASSERTS( BitConverter::SetVariant( &du32, 5, &u32 ) );
    ASSERT_EQ( du32, 3 );
    ASSERT_EQ( u32, 7654321 );
}

TEST_F( TestBitConverter, TestToAndFromUInt16 )
{
    uint8_t bytes[2] = { 0x34, 0x12 };
    uint8_t into[2];
    uint16_t value;

    value = BitConverter::ToUInt16( bytes );
    ASSERT_EQ( value, 0x1234 );

    BitConverter::FromUInt16( into, value );
    ASSERT_EQ( into[0], bytes[0] );
    ASSERT_EQ( into[1], bytes[1] );
}

TEST_F( TestBitConverter, TestToAndFromUInt32 )
{
    uint8_t bytes[4] = { 0x78, 0x56, 0x34, 0x12 };
    uint8_t into[4];
    uint32_t value;

    value = BitConverter::ToUInt32( bytes );
    ASSERT_EQ( value, 0x12345678UL );

    BitConverter::FromUInt32( into, value );
    ASSERT_EQ( into[0], bytes[0] );
    ASSERT_EQ( into[1], bytes[1] );
    ASSERT_EQ( into[2], bytes[2] );
    ASSERT_EQ( into[3], bytes[3] );
}

TEST_F( TestBitConverter, TestToAndFromUInt64 )
{
    uint8_t bytes[8] = { 0x01, 0xEF, 0xCD, 0xAB, 0x78, 0x56, 0x34, 0x12 };
    uint8_t into[8];
    uint64_t value;

    value = BitConverter::ToUInt64( bytes );
    ASSERT_EQ( value, 0x12345678ABCDEF01ULL );

    BitConverter::FromUInt64( into, value );
    ASSERT_EQ( into[0], bytes[0] );
    ASSERT_EQ( into[1], bytes[1] );
    ASSERT_EQ( into[2], bytes[2] );
    ASSERT_EQ( into[3], bytes[3] );
    ASSERT_EQ( into[4], bytes[4] );
    ASSERT_EQ( into[5], bytes[5] );
    ASSERT_EQ( into[6], bytes[6] );
    ASSERT_EQ( into[7], bytes[7] );
}

TEST_F( TestBitConverter, TestReadUInt32s )
{
    uint32_t words[3] = { 0x33221100, 0x77665544, 0xBBAA9988 };
    uint8_t control[12] = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB };
    uint8_t buffer[12];

    // Reading 0 bytes should do nothing
    memset( buffer, 0xFF, sizeof( buffer ) );
    BitConverter::ReadUInt32s( words, 0, buffer, 0 );
    ASSERT_TRUE( MemEquals( buffer, control, 0, sizeof( buffer ) ) );

    // Vary the length of bytes to read
    for ( uint32_t i = 0; i < 12; i++ )
    {
        memset( buffer, 0xFF, sizeof( buffer ) );
        BitConverter::ReadUInt32s( words, 0, buffer, i );
        ASSERT_TRUE( MemEquals( buffer, control, i, sizeof( buffer ) ) );
    }

    // Vary the offset to start at
    for ( uint32_t i = 0; i < 12; i++ )
    {
        memset( buffer, 0xFF, sizeof( buffer ) );
        BitConverter::ReadUInt32s( words, i, buffer, sizeof( buffer ) - i );
        ASSERT_TRUE( MemEquals( buffer, control + i, sizeof( buffer ) - i, sizeof( buffer ) ) );
    }

    // Vary the offset but end in the middle of a 32-bit word
    for ( uint32_t i = 1; i < 6; i++ )
    {
        memset( buffer, 0xFF, sizeof( buffer ) );
        BitConverter::ReadUInt32s( words, i, buffer, 6 - i );
        ASSERT_TRUE( MemEquals( buffer, control + i, 6 - i, sizeof( buffer ) ) );
    }
}

TEST_F( TestBitConverter, TestWriteUInt32s )
{
    uint8_t buffer[12] = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB };
    uint32_t words[3];

    // Writing 0 bytes should do nothing
    words[0] = words[1] = words[2] = 0xFFFFFFFF;
    BitConverter::WriteUInt32s( words, 0, buffer, 0 );
    ASSERT_TRUE( WordsEquals( words, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF ) );

    // Writing 1-4 bytes with offset 0
    words[0] = words[1] = words[2] = 0xFFFFFFFF;
    BitConverter::WriteUInt32s( words, 0, buffer, 1 );
    ASSERT_TRUE( WordsEquals( words, 0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFFFF ) );
    words[0] = words[1] = words[2] = 0xFFFFFFFF;
    BitConverter::WriteUInt32s( words, 0, buffer, 2 );
    ASSERT_TRUE( WordsEquals( words, 0xFFFF1100, 0xFFFFFFFF, 0xFFFFFFFF ) );
    words[0] = words[1] = words[2] = 0xFFFFFFFF;
    BitConverter::WriteUInt32s( words, 0, buffer, 3 );
    ASSERT_TRUE( WordsEquals( words, 0xFF221100, 0xFFFFFFFF, 0xFFFFFFFF ) );
    words[0] = words[1] = words[2] = 0xFFFFFFFF;
    BitConverter::WriteUInt32s( words, 0, buffer, 4 );
    ASSERT_TRUE( WordsEquals( words, 0x33221100, 0xFFFFFFFF, 0xFFFFFFFF ) );

    // Writing 12 bytes should write all 3 words
    words[0] = words[1] = words[2] = 0xFFFFFFFF;
    BitConverter::WriteUInt32s( words, 0, buffer, 12 );
    ASSERT_TRUE( WordsEquals( words, 0x33221100, 0x77665544, 0xBBAA9988 ) );

    // Writing 6 bytes starting at offset 3
    words[0] = words[1] = words[2] = 0xFFFFFFFF;
    BitConverter::WriteUInt32s( words, 3, buffer, 6 );
    ASSERT_TRUE( WordsEquals( words, 0x00FFFFFF, 0x44332211, 0xFFFFFF55 ) );

    // Writing 6 bytes starting at offset 1
    words[0] = words[1] = words[2] = 0xFFFFFFFF;
    BitConverter::WriteUInt32s( words, 1, buffer, 6 );
    ASSERT_TRUE( WordsEquals( words, 0x221100FF, 0xFF554433, 0xFFFFFFFF ) );

    // Writing 4 bytes starting at offset 4
    words[0] = words[1] = words[2] = 0xFFFFFFFF;
    BitConverter::WriteUInt32s( words, 4, buffer, 4 );
    ASSERT_TRUE( WordsEquals( words, 0xFFFFFFFF, 0x33221100, 0xFFFFFFFF ) );
}

TEST_F( TestBitConverter, TestReverseUInt8 )
{
    for ( uint32_t ix = 0; ix < 256; ix++ )
    {
        uint8_t val = (uint8_t)ix;
        uint8_t rev;

        rev = BitConverter::ReverseUInt8( val );

        for ( uint32_t valix = 0; valix < 8; valix++ )
        {
            uint32_t  revix = 7 - valix;
            bool valbit = ( val & ( 1 << valix ) ) ? 1 : 0;
            bool revbit = ( rev & ( 1 << revix ) ) ? 1 : 0;

            ASSERT_EQ( valbit, revbit );
        }
    }
}

TEST_F( TestBitConverter, TestMSBIndexUint8 )
{
    ASSERT_EQ( BitConverter::MSBIndexUInt8( 0 ), -1 );

    for ( uint32_t ix = 1; ix < 256; ix++ )
    {
        uint8_t val = (uint8_t)ix;
        int32_t  msb;

        msb = BitConverter::MSBIndexUInt8( val );
        ASSERT_GE( val, ( 1 << msb ) );
        ASSERT_LT( val, ( 1 << ( msb + 1 ) ) );
    }
}
