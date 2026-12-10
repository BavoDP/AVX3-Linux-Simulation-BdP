/// Tests the CRC-32 implementation.
///
/// This was copied from the TestCRC32STM unit test, with the values changed to match the original CRC32
/// implementation, which was the unoptimised reference implementation. 
/// Then CRC32 was optimised to use the table with these unit tests in place.
///
/// @file   TestCRCSTM.cpp
/// @date   07/08/2017
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/CRC32.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Utilities;

class TestCRC32 : public testing::Test
{
};

TEST_F( TestCRC32, TestBasic )
{
    CRC32 crc;
    uint8_t c = 1;

    ASSERT_EQ( CRC32::Seed, crc.Hash() );

    crc.ComputeHash( &c, sizeof( c ) );
    ASSERT_TRUE( crc.Hash() != CRC32::Seed );

    uint32_t last = crc.Hash();

    crc.ComputeHash( &c, sizeof( c ) );
    ASSERT_TRUE( crc.Hash() != CRC32::Seed );
    ASSERT_TRUE( crc.Hash() != last );
}

TEST_F( TestCRC32, TestGood )
{
    CRC32 crc;

    uint8_t data[] = {
        0x01, 0xC0, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x01, 0xFE, 0x60, 0xAC,
        0x00, 0x00, 0x00, 0x08,
        0x00, 0x00, 0x00, 0x04,
        0x00, 0x00, 0x00, 0x09,
        0x25, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00
    };

    crc.ComputeHash( data, sizeof( data ) );

    ASSERT_EQ( crc.Hash(), 0x37685E99 );
}

TEST_F( TestCRC32, TestViaConstructor )
{
    uint8_t data[] = { 1, 2, 3, 4, 5, 6 };

    CRC32 crc( data, sizeof( data ) );
    CRC32 crc2;

    crc2.ComputeHash( data, sizeof( data ) );

    ASSERT_EQ( crc2.Hash(), crc.Hash() );
}

TEST_F( TestCRC32, TestClear )
{
    uint8_t data[] = { 0xF0, 0xF1 };

    CRC32 crc( data, sizeof( data ) );

    ASSERT_TRUE( crc.Hash() != CRC32::Seed );

    crc.Clear();
    ASSERT_EQ( crc.Hash(), CRC32::Seed );
}

TEST_F( TestCRC32, TestAgainstReference )
{
    CRC32 crc;

    uint8_t data1[] = { 0x01, 0x23, 0x45, 0x67 };
    uint8_t data2[] = { 0x80, 0x00, 0x00, 0x01 };
    uint32_t data3 = 0;

    crc.ComputeHash( data1, sizeof( data1 ) );
    ASSERT_EQ( crc.Hash(), 0x02D4F084 );

    crc.Clear();
    crc.ComputeHash( data2, sizeof( data2 ) );
    ASSERT_EQ( crc.Hash(), 0x44E5A64E );

    crc.Clear();
    crc.ComputeHash( &data3, sizeof( data3 ) );
    ASSERT_EQ( crc.Hash(), 0xDEBB20E3 );
}

TEST_F( TestCRC32, TestAdd32 )
{
    uint8_t data[] = { 69, 0, 0, 0 };

    CRC32 crc;
    CRC32 crc2;

    crc.Add( (uint32_t)data[0] );

    crc2.ComputeHash( &data, 1 );
    ASSERT_NE( crc.Hash(), crc2.Hash() );

    crc2.ComputeHash( data, 4, 1 );
    ASSERT_EQ( crc.Hash(), crc2.Hash() );

    ASSERT_EQ( crc.Hash(), 0x727188EC );
}

TEST_F( TestCRC32, TestAdd64 )
{
    uint8_t data[] = { 69, 42, 7, 7, 0, 0, 0, 0 };

    CRC32 crc;
    CRC32 crc2;

    crc.Add( ( uint64_t )*(uint32_t *)data );

    crc2.ComputeHash( &data, 4 );
    ASSERT_NE( crc.Hash(), crc2.Hash() );

    crc2.ComputeHash( data, 8, 4 );
    ASSERT_EQ( crc.Hash(), crc2.Hash() );

    ASSERT_EQ( crc.Hash(), 0x3F486665 );
}
