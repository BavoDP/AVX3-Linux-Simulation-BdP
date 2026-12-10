/// Tests the Unpacker implementation.
///
/// @file   TestUnpacker.cpp
/// @date   11/12/2017
///

// Includes
#include "HJDataUtilities/Unpacker.h"
#include <gtest/gtest.h>
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"


// Defines

// Types

// Local Functions

using HamJet::Data::Utilities::Unpacker;

class TestUnpacker : public testing::Test
{
};
HJ_CONTAINS_DEATH( TestUnpacker );


TEST_F(TestUnpacker, TestBasic)
{
    uint8_t data[] = { 1, 2, 3, 4, 5 };
    Unpacker un = Unpacker(data, sizeof(data));

    ASSERT_EQ(1, un.Get(8));
    ASSERT_EQ(2, un.Get(8));
    ASSERT_EQ(3, un.Get(8));
    ASSERT_EQ(4, un.Get(8));
    ASSERT_EQ(5, un.Get(8));
}

TEST_F(TestUnpacker, TestOdd)
{
    uint8_t data[] = { 1, 2, 3, 4, 5, 0, 7 };
    Unpacker un = Unpacker(data, sizeof(data));

    ASSERT_EQ(1, un.Get(3));
    ASSERT_EQ(0, un.Get(5));
    ASSERT_EQ(770, un.Get(11));
    ASSERT_EQ(128, un.Get(8));
    ASSERT_EQ(0, un.Get(4));
    ASSERT_EQ(10, un.Get(15));
    ASSERT_EQ(28, un.Get(10));
}

TEST_F(TestUnpacker, TestOptimal)
{
    uint8_t data[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    Unpacker un = Unpacker(data, sizeof(data));

    ASSERT_EQ(0x01, un.Get(8));
    ASSERT_EQ(0x0302, un.Get(16));
    ASSERT_EQ(0x060504, un.Get(24));
    ASSERT_EQ(0x0A090807, un.Get(32));
}

TEST_F(TestUnpacker, TestRewind)
{
    uint8_t data[] = { 1, 2, 3, 4, 5 };
    Unpacker un = Unpacker(data, sizeof(data));

    ASSERT_EQ(1, un.Get(8));
    ASSERT_EQ(2, un.Get(8));
    ASSERT_EQ(3, un.Get(8));

    un.Rewind();

    ASSERT_EQ(1, un.Get(8));
    ASSERT_EQ(2, un.Get(8));
    ASSERT_EQ(3, un.Get(8));

    un.Rewind();

    ASSERT_EQ(1, un.Get(8));
    ASSERT_EQ(0x0302, un.Get(16));
    ASSERT_EQ(0x0504, un.Get(16));
}

TEST_F(TestUnpacker, TestUint16)
{
    uint8_t data[] = { 1, 2, 3, 4, 5 };
    Unpacker un = Unpacker(data, sizeof(data));

    ASSERT_EQ(1, un.Get(8));
    ASSERT_EQ(0x0302, un.Get(16));
    ASSERT_EQ(0x0504, un.Get(16));

    un.Rewind();

    ASSERT_EQ(0x0201, un.Get(16));
    ASSERT_EQ(3, un.Get(8));
    ASSERT_EQ(0x0504, un.Get(16));
}

TEST_F( TestUnpacker, TestRange )
{
    uint8_t data[] = { 'B', 'u', 'g', 'g', 'e', 'r', '!', '\0' };
    Unpacker un = Unpacker( data, sizeof( data ) );

    char string[20];
    ASSERT_EQ( un.GetRange( string, 8 ), 8 );

    ASSERT_STREQ( string, "Bugger!" );
}

TEST_F(TestUnpacker, TestShifted)
{
    uint8_t data[] = { 0x12, 0x34, 0x56, 0x78 };
    Unpacker un = Unpacker(data, sizeof(data));

    ASSERT_EQ(0x2, un.Get(4));
    ASSERT_EQ(0x1, un.Get(4));
    ASSERT_EQ(0x4, un.Get(4));
    ASSERT_EQ(0x63, un.Get(8));
    ASSERT_EQ(0x85, un.Get(8));

    un.Rewind();

    ASSERT_EQ(0x2, un.Get(4));
    ASSERT_EQ(0x6341, un.Get(16));
}

TEST_F( TestUnpacker, TestSkipToBoundary )
{
    uint8_t data[] = { 0xF8, 0x00, 0xFE };
    Unpacker un = Unpacker( data, sizeof( data ) );

    ASSERT_EQ( 0, un.Get( 3 ) );
    un.SkipToBoundary();
    ASSERT_EQ( 0, un.Get( 8 ) );
    // Don't move if already aligned
    un.SkipToBoundary();
    ASSERT_EQ( 0xFE, un.Get( 8 ) );
}


TEST_F(TestUnpacker, TestPeek)
{
    uint8_t data[] = { 0x12, 0x34, 0x56, 0x78 };
    Unpacker un = Unpacker(data, sizeof(data));

    ASSERT_EQ(data, un.Peek());

    un.Skip(8);
    ASSERT_EQ(data[1], *un.Peek());

    un.Skip(16);
    ASSERT_EQ(data[3], *un.Peek());
}

TEST_F(TestUnpacker, TestRemaining)
{
    uint8_t data[] = { 0x12, 0x34, 0x56, 0x78 };
    Unpacker un = Unpacker(data, sizeof(data));

    ASSERT_EQ( (uint32_t)(sizeof( data )), un.Remaining() );
    ASSERT_EQ( (uint32_t)(sizeof( data )) * 8, un.RemainingBits() );

    un.Skip(8);
    ASSERT_EQ( (uint32_t)(sizeof( data ) - 1), un.Remaining() );
    ASSERT_EQ( (uint32_t)(sizeof( data ) - 1) * 8, un.RemainingBits() );

    un.Skip(16);
    ASSERT_EQ( (uint32_t)(sizeof( data ) - 3), un.Remaining() );
    ASSERT_EQ( (uint32_t)(sizeof( data ) - 3) * 8, un.RemainingBits() );

    un.Skip( 3 );
    ASSERT_EQ( 1, un.Remaining() );
    ASSERT_EQ( 5, un.RemainingBits() );
    un.Skip( 4 );
    ASSERT_EQ( 1, un.Remaining() );
    ASSERT_EQ( 1, un.RemainingBits() );
    un.Skip( 1 );
    ASSERT_EQ( 0, un.Remaining() );
    ASSERT_EQ( 0, un.RemainingBits() );
}

TEST_F(TestUnpacker, TestLong64)
{
    uint8_t data[] = { 0, 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0, 0 };
    Unpacker un = Unpacker(data, sizeof(data));

    ASSERT_EQ((uint32_t )(sizeof(data)), un.Remaining());

    un.Skip(8);
    ASSERT_EQ((uint32_t )(sizeof(data) - 1), un.Remaining());

    uint64_t value = un.GetULong(64);
    ASSERT_EQ(17356517385562371090uLL, value);

    un.Skip( 4 );
    ASSERT_EQ( 1, un.Remaining() );
    ASSERT_EQ( 4, un.RemainingBits() );
    un.Skip( 4 );
    ASSERT_EQ( 0, un.Remaining());
    ASSERT_EQ( 0, un.RemainingBits() );
}

TEST_F(TestUnpacker, TestLongVarious)
{
    // Different path for shorter values
    uint8_t data[] = { 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0 };
    Unpacker un = Unpacker(data, sizeof(data));

    uint64_t value;

    value = un.GetULong(48);
    ASSERT_EQ(0xBC9A78563412uLL, value);
    un.Rewind();

    value = un.GetULong(32);
    ASSERT_EQ(0x78563412uLL, value);
    un.Rewind();

    value = un.GetULong(24);
    ASSERT_EQ(0x563412uLL, value);

    value = un.GetULong(16);
    ASSERT_EQ(0x9A78uLL, value);

    value = un.GetULong(8);
    ASSERT_EQ(0xBCuLL, value);

    ASSERT_EQ( 2, un.Remaining() );
    ASSERT_EQ( 16, un.RemainingBits() );
}

TEST_F(TestUnpacker, TestLongComplicated)
{
    uint8_t data[] = { 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0 };
    Unpacker un = Unpacker(data, sizeof(data));

    uint64_t value;

    value = un.GetULong(47);
    ASSERT_EQ(0x3C9A78563412uLL, value);

    un.Rewind();
    un.Skip(3);

    value = un.GetULong(11);
    ASSERT_EQ(1666uLL, value);

    value = un.GetULong(39);
    ASSERT_EQ(528053035352uLL, value);
}

TEST_F( TestUnpacker, TestFloat )
{
    uint8_t data[] = { 0x00, 0x00, 0x46, 0x41, 0xDB, 0x0F, 0x49, 0x40 };
    Unpacker un = Unpacker( data, sizeof( data ) );

    ASSERT_FLOAT_EQ( un.GetFloat(), 12.375f );
    ASSERT_FLOAT_EQ( un.GetFloat(), 3.1415927410f );
}

TEST_F( TestUnpacker, TestDouble )
{
    uint8_t data[] = { 0x18, 0x2D, 0x44, 0x54, 0xFB, 0x21, 0x09, 0x40 };
    Unpacker un = Unpacker( data, sizeof( data ) );

    ASSERT_DOUBLE_EQ( un.GetDouble(), 3.14159265358979323846 );
}

HJ_DEATH_TEST_F( TestUnpacker, TestBadGet )
{
    uint8_t data[] = { 0x55, 0xAA, 0x00 };
    Unpacker un = Unpacker( data, sizeof( data ) );

    ASSERT_EQ( 0x55, un.Get( 8 ) );

    // nbits needs to be not greater than 32!
    ASSERT_HJ_TRACE_ASSERTS( un.Get( 36 ) );
}

HJ_DEATH_TEST_F( TestUnpacker, TestBadGetOutOfBound )
{
    uint8_t data[] = { 0x55, 0xAA, 0x00 };
    Unpacker un = Unpacker( data, sizeof( data ) );

    ASSERT_EQ( 0x55, un.Get( 8 ) );

    // only 16 bits left, now try to ask more than that
    ASSERT_HJ_DEBUG_ASSERTS( un.Get( 17 ) );
}

HJ_DEATH_TEST_F( TestUnpacker, TestBadGetULong )
{
    uint8_t data[] = { 0x55, 0xAA, 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0x00 };
    Unpacker un = Unpacker( data, sizeof( data ) );

    ASSERT_EQ( 0x55, un.Get( 8 ) );
    ASSERT_HJ_TRACE_ASSERTS( un.GetULong( 68 ) );
}

HJ_DEATH_TEST_F( TestUnpacker, TestBadGetRange )
{
    uint8_t data[] = { 0x55, 0xAA, 0x00 };
    Unpacker un = Unpacker( data, sizeof( data ) );

    ASSERT_EQ( 0x55, un.Get( 8 ) );
    un.Skip( 5 );
    char testData[15];
    ASSERT_HJ_TRACE_ASSERTS( un.GetRange( testData, 15 ) );
}

HJ_DEATH_TEST_F( TestUnpacker, TestBadGetRangeData )
{
    uint8_t data[] = { 0x55, 0xAA, 0x00 };
    Unpacker un = Unpacker( data, sizeof( data ) );

    ASSERT_EQ( 0x55, un.Get( 8 ) );
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, un.GetRange( nullptr, 1 ) );
}

HJ_DEATH_TEST_F( TestUnpacker, TestNullData )
{
    uint8_t* data = nullptr;
    Unpacker un( data, 1 );
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, un.Get( 1 ) );
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, un.GetULong( 1 ) );
}