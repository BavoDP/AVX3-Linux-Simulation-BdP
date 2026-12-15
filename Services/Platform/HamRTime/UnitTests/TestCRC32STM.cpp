/// Tests the CRC-32 (ST) implementation.
///
/// Note that this IS NOT the CRC-32 used in PPP, but the one used in
/// the STM32 built-in CRC calculation unit, which is claimed to use
/// the CRC-32 (Ethernet) polynomial: 0x04C11DB7.
///
/// @file   TestCRC32STM.cpp
/// @date   08/06/2009
///

// Includes
#include "gtest/gtest.h"
#include <HamRTime/Utilities/CRC32STM.h>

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

class TestCRC32STM : public testing::Test
{
};

TEST_F( TestCRC32STM, TestBasic )
{
    CRC32STM crc;
    uint8_t c = 1;

    ASSERT_EQ( CRC32STM::Seed, crc.Hash() );

    crc.ComputeHash( &c, sizeof( c ) );
    ASSERT_TRUE( crc.Hash() != CRC32STM::Seed );

    uint32_t last = crc.Hash();

    crc.ComputeHash( &c, sizeof( c ) );
    ASSERT_TRUE( crc.Hash() != CRC32STM::Seed );
    ASSERT_TRUE( crc.Hash() != last );
}

TEST_F( TestCRC32STM, TestGood )
{
    CRC32STM crc;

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

    ASSERT_EQ( crc.Hash(), 0xADFDC534 );
}

TEST_F( TestCRC32STM, TestViaConstructor )
{
    uint8_t data[] = { 1, 2, 3, 4, 5, 6 };

    CRC32STM crc( data, sizeof( data ) );
    CRC32STM crc2;

    crc2.ComputeHash( data, sizeof( data ) );

    ASSERT_EQ( crc2.Hash(), crc.Hash() );
}

TEST_F( TestCRC32STM, TestClear )
{
    uint8_t data[] = { 0xF0, 0xF1 };

    CRC32STM crc( data, sizeof( data ) );

    ASSERT_TRUE( crc.Hash() != CRC32STM::Seed );

    crc.Clear();
    ASSERT_EQ( crc.Hash(), CRC32STM::Seed );
}

TEST_F( TestCRC32STM, TestAgainstReference )
{
    CRC32STM crc;
    // These are the sequences I used on the actual STM32 during development
    uint8_t data1[] = { 0x01, 0x23, 0x45, 0x67 };
    uint8_t data2[] = { 0x80, 0x00, 0x00, 0x01 };
    uint32_t data3 = 0;

    crc.ComputeHash( data1, sizeof( data1 ) );
    ASSERT_EQ( crc.Hash(), 0x468C380E );

    crc.Clear();
    crc.ComputeHash( data2, sizeof( data2 ) );
    ASSERT_EQ( crc.Hash(), 0x6523FDD1 );

    crc.Clear();
    crc.ComputeHash( &data3, sizeof( data3 ) );
    ASSERT_EQ( crc.Hash(), 0xC704DD7B );
}

TEST_F( TestCRC32STM, TestAdd32 )
{
    uint8_t data[] = { 69, 0, 0, 0 };

    CRC32STM crc;
    CRC32STM crc2;

    crc.Add( (uint32_t)data[0] );

    crc2.ComputeHash( &data, 1 );
    ASSERT_NE( crc.Hash(), crc2.Hash() );

    crc2.ComputeHash( data, 4, 1 );
    ASSERT_EQ( crc.Hash(), crc2.Hash() );

    ASSERT_EQ( crc.Hash(), 0xB68F9B9C );
}

TEST_F( TestCRC32STM, TestAdd64 )
{
    uint8_t data[] = { 69, 42, 7, 7, 0, 0, 0, 0 };

    CRC32STM crc;
    CRC32STM crc2;

    crc.Add( ( uint64_t )*(uint32_t *)data );

    crc2.ComputeHash( &data, 4 );
    ASSERT_NE( crc.Hash(), crc2.Hash() );

    crc2.ComputeHash( data, 8, 4 );
    ASSERT_EQ( crc.Hash(), crc2.Hash() );

    ASSERT_EQ( crc.Hash(), 0x798BFDD9 );
}
