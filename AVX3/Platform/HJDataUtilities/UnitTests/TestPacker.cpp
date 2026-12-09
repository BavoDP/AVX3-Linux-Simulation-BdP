/// Tests the Packer implementation.
///
/// @file   TestPacker.cpp
/// @date   11/12/2017
///

// Includes
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"
#include <gtest/gtest.h>
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include <cstring>


// Defines

// Types

// Local Functions

using HamJet::Data::Utilities::Packer;
using HamJet::Data::Utilities::Unpacker;

class TestPacker : public testing::Test
{
public:

    void SetUp() override
    {
        _ppacker = new Packer(_buf, sizeof(_buf));
        _ppacker->Rewind();
        memset(_buf, 0xCC, sizeof(_buf));
    }

    void TearDown() override
    {
        delete _ppacker;
    }

protected:

    Packer* _ppacker;
    uint8_t _buf[20];
};
HJ_CONTAINS_DEATH( TestPacker );


TEST_F ( TestPacker, TestAdd )
{
    _ppacker->Add(0x55, 8);

    ASSERT_EQ(0x55, _buf[0]);
    ASSERT_EQ(0xCC, _buf[1]);
}

TEST_F(TestPacker, TestAddUint16)
{
    _ppacker->Add(0x55AA, 16);

    ASSERT_EQ(0xAA, _buf[0]);
    ASSERT_EQ(0x55, _buf[1]);
    ASSERT_EQ(0xCC, _buf[2]);

    _ppacker->AddUInt8( 0x33 );
    _ppacker->AddUInt16( 0xABBA );
    ASSERT_EQ( 0x33, _buf[2] );
    ASSERT_EQ( 0xBA, _buf[3] );
    ASSERT_EQ( 0xAB, _buf[4] );
    ASSERT_EQ( 0xCC, _buf[5] );
}

TEST_F(TestPacker, TestAddUint32)
{
    _ppacker->Add(0x55AA1234, 32);

    ASSERT_EQ(0x34, _buf[0]);
    ASSERT_EQ(0x12, _buf[1]);
    ASSERT_EQ(0xAA, _buf[2]);
    ASSERT_EQ(0x55, _buf[3]);
    ASSERT_EQ(0xCC, _buf[4]);

    _ppacker->AddUInt8( 0x33 );
    _ppacker->AddUInt32( 0xDEADF00D );
    ASSERT_EQ( 0x33, _buf[4] );
    ASSERT_EQ( 0x0D, _buf[5] );
    ASSERT_EQ( 0xF0, _buf[6] );
    ASSERT_EQ( 0xAD, _buf[7] );
    ASSERT_EQ( 0xDE, _buf[8] );
    ASSERT_EQ( 0xCC, _buf[9] );
}

TEST_F(TestPacker, TestAddRange)
{
    const char data[] = "Bugger!";

    _ppacker->AddRange(data, 8);

    ASSERT_EQ('B', _buf[0]);
    ASSERT_EQ('u', _buf[1]);
    ASSERT_EQ('g', _buf[2]);
    ASSERT_EQ('g', _buf[3]);
    ASSERT_EQ('e', _buf[4]);
    ASSERT_EQ('r', _buf[5]);
    ASSERT_EQ('!', _buf[6]);
    ASSERT_EQ('\0', _buf[7]);
    ASSERT_EQ(0xCC, _buf[8]);
}

TEST_F(TestPacker, TestAddNibble)
{
    memset(_buf, 0x00, sizeof(_buf));

    _ppacker->Add(0x1234, 16);
    _ppacker->Add(0xF7, 4);

    ASSERT_EQ(0x34, _buf[0]);
    ASSERT_EQ(0x12, _buf[1]);
    ASSERT_EQ(0x07, _buf[2]);

    _ppacker->Add(0xF3, 4);
    ASSERT_EQ(0x37, _buf[2]);
}

TEST_F(TestPacker, TestAddLong)
{
    // Two different paths depending on the size
    _ppacker->AddULong(0x55AA1234, 24);

    ASSERT_EQ(3, _ppacker->Size());
    ASSERT_EQ(0x34, _buf[0]);
    ASSERT_EQ(0x12, _buf[1]);
    ASSERT_EQ(0xAA, _buf[2]);

    _ppacker->AddULong(0x567890ABCDEF01ULL, 32 + 24);
    ASSERT_EQ(10, _ppacker->Size());

    ASSERT_EQ(0x01, _buf[3]);
    ASSERT_EQ(0xEF, _buf[4]);
    ASSERT_EQ(0xCD, _buf[5]);
    ASSERT_EQ(0xAB, _buf[6]);
    ASSERT_EQ(0x90, _buf[7]);
    ASSERT_EQ(0x78, _buf[8]);
    ASSERT_EQ(0x56, _buf[9]);
}

TEST_F( TestPacker, TestAddFloat )
{
    _ppacker->AddFloat( 12.375f );

    ASSERT_EQ( 0x00, _buf[0] );
    ASSERT_EQ( 0x00, _buf[1] );
    ASSERT_EQ( 0x46, _buf[2] );
    ASSERT_EQ( 0x41, _buf[3] );
    ASSERT_EQ( 0xCC, _buf[4] );

    _ppacker->AddFloat( 3.1415927410f );
    ASSERT_EQ( 0xDB, _buf[4] );
    ASSERT_EQ( 0x0F, _buf[5] );
    ASSERT_EQ( 0x49, _buf[6] );
    ASSERT_EQ( 0x40, _buf[7] );
    ASSERT_EQ( 0xCC, _buf[8] );

}

TEST_F( TestPacker, TestAddDouble )
{
    _ppacker->AddDouble( 3.14159265358979323846 );

    ASSERT_EQ( 0x18, _buf[0] );
    ASSERT_EQ( 0x2D, _buf[1] );
    ASSERT_EQ( 0x44, _buf[2] );
    ASSERT_EQ( 0x54, _buf[3] );
    ASSERT_EQ( 0xFB, _buf[4] );
    ASSERT_EQ( 0x21, _buf[5] );
    ASSERT_EQ( 0x09, _buf[6] );
    ASSERT_EQ( 0x40, _buf[7] );
    ASSERT_EQ( 0xCC, _buf[8] );
}

TEST_F( TestPacker, TestAddBigEndian )
{
    _ppacker->AddBigEndian( 0x55, 8 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xCC, _buf[1] );
}

TEST_F( TestPacker, TestAddUint16BigEndian )
{
    _ppacker->AddBigEndian( 0x55AA, 16 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xAA, _buf[1] );
    ASSERT_EQ( 0xCC, _buf[2] );

    _ppacker->AddUInt8( 0x33 );
    _ppacker->AddUInt16BigEndian( 0xABBA );
    ASSERT_EQ( 0x33, _buf[2] );
    ASSERT_EQ( 0xAB, _buf[3] );
    ASSERT_EQ( 0xBA, _buf[4] );
    ASSERT_EQ( 0xCC, _buf[5] );
}

TEST_F( TestPacker, TestAddUint32BigEndian )
{
    _ppacker->AddBigEndian( 0x55AA1234, 32 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xAA, _buf[1] );
    ASSERT_EQ( 0x12, _buf[2] );
    ASSERT_EQ( 0x34, _buf[3] );
    ASSERT_EQ( 0xCC, _buf[4] );

    _ppacker->AddUInt8( 0x33 );
    _ppacker->AddUInt32BigEndian( 0xDEADF00D );
    ASSERT_EQ( 0x33, _buf[4] );
    ASSERT_EQ( 0xDE, _buf[5] );
    ASSERT_EQ( 0xAD, _buf[6] );
    ASSERT_EQ( 0xF0, _buf[7] );
    ASSERT_EQ( 0x0D, _buf[8] );
    ASSERT_EQ( 0xCC, _buf[9] );
}

TEST_F( TestPacker, TestAddNibbleBigEndian )
{
    memset( _buf, 0x00, sizeof( _buf ) );

    _ppacker->AddBigEndian( 0x4321, 16 );
    _ppacker->AddBigEndian( 0xFA, 4 );

    ASSERT_EQ( 0x43, _buf[0] );
    ASSERT_EQ( 0x21, _buf[1] );
    ASSERT_EQ( 0xA0, _buf[2] );

    _ppacker->AddBigEndian( 0x8765, 16 );
    ASSERT_EQ( 0xA8, _buf[2] );
    ASSERT_EQ( 0x76, _buf[3] );
    ASSERT_EQ( 0x50, _buf[4] );
}

TEST_F( TestPacker, TestAddUnalignedBigEndian )
{
    memset( _buf, 0x00, sizeof( _buf ) );

    // Test Motorola format with round-trip verification
    // Add values and verify we can unpack them correctly

    Unpacker unpacker( _buf, sizeof(_buf) );
    // Add 0x4321 (16 bits) - byte aligned
    _ppacker->AddBigEndian( 0x4321, 16 );
    // Add 0x1 (1 bit) - now unaligned by 1 bit
    _ppacker->AddBigEndian( 0x1, 1 );
    // Add 0x8765 (16 bits) - unaligned by 1 bit
    _ppacker->AddBigEndian( 0x8765, 16 );
    // Add 0x1 (1 bit) - now unaligned by 2 bits
    _ppacker->AddBigEndian( 0x1, 1 );
    // Add 0xCBA9 (16 bits) - unaligned by 2 bits
    _ppacker->AddBigEndian( 0xCBA9, 16 );
    // Add 0xD (4 bits) - now unaligned by 6 bits
    _ppacker->AddBigEndian( 0xD, 4 );
    // Add 0x10FE (16 bits) - unaligned by 6 bits
    _ppacker->AddBigEndian( 0x10FE, 16 );
    // Add 0x1 (1 bit) - now unaligned by 7 bits
    _ppacker->AddBigEndian( 0x1, 1 );
    // Add 0x5432 (16 bits) - unaligned by 7 bits
    _ppacker->AddBigEndian( 0x5432, 16 );

    ASSERT_EQ( 0x43, _buf[0] );
    ASSERT_EQ( 0x21, _buf[1] );
    ASSERT_EQ( 0xC3, _buf[2] );
    ASSERT_EQ( 0xB2, _buf[3] );
    ASSERT_EQ( 0xF2, _buf[4] );
    ASSERT_EQ( 0xEA, _buf[5] );
    ASSERT_EQ( 0x74, _buf[6] );
    ASSERT_EQ( 0x43, _buf[7] );
    ASSERT_EQ( 0xFA, _buf[8] );
    ASSERT_EQ( 0xA8, _buf[9] );
    ASSERT_EQ( 0x64, _buf[10] );

    ASSERT_EQ( 0x4321, unpacker.GetBigEndian( 16 ) );
    ASSERT_EQ( 0x1, unpacker.GetBigEndian( 1 ) );
    ASSERT_EQ( 0x8765, unpacker.GetBigEndian( 16 ) );
    ASSERT_EQ( 0x1, unpacker.GetBigEndian( 1 ) );
    ASSERT_EQ( 0xCBA9, unpacker.GetBigEndian( 16 ) );
    ASSERT_EQ( 0xD, unpacker.GetBigEndian( 4 ) );
    ASSERT_EQ( 0x10FE, unpacker.GetBigEndian( 16 ) );
    ASSERT_EQ( 0x1, unpacker.GetBigEndian( 1 ) );
    ASSERT_EQ( 0x5432, unpacker.GetBigEndian( 16 ) );
}

TEST_F( TestPacker, TestAddLongBigEndian )
{
    // Two different paths depending on the size
    _ppacker->AddULongBigEndian( 0x55AA1234, 24 );

    ASSERT_EQ( 3, _ppacker->Size() );
    ASSERT_EQ( 0xAA, _buf[0] );
    ASSERT_EQ( 0x12, _buf[1] );
    ASSERT_EQ( 0x34, _buf[2] );

    _ppacker->AddULongBigEndian( 0x567890ABCDEF01ULL, 32 + 24 );
    ASSERT_EQ( 10, _ppacker->Size() );

    ASSERT_EQ( 0x56, _buf[3] );
    ASSERT_EQ( 0x78, _buf[4] );
    ASSERT_EQ( 0x90, _buf[5] );
    ASSERT_EQ( 0xAB, _buf[6] );
    ASSERT_EQ( 0xCD, _buf[7] );
    ASSERT_EQ( 0xEF, _buf[8] );
    ASSERT_EQ( 0x01, _buf[9] );
}

TEST_F( TestPacker, TestAddFloatBigEndian )
{
    _ppacker->AddFloatBigEndian( 12.375f );

    ASSERT_EQ( 0x41, _buf[0] );
    ASSERT_EQ( 0x46, _buf[1] );
    ASSERT_EQ( 0x00, _buf[2] );
    ASSERT_EQ( 0x00, _buf[3] );
    ASSERT_EQ( 0xCC, _buf[4] );

    _ppacker->AddFloatBigEndian( 3.1415927410f );
    ASSERT_EQ( 0x40, _buf[4] );
    ASSERT_EQ( 0x49, _buf[5] );
    ASSERT_EQ( 0x0F, _buf[6] );
    ASSERT_EQ( 0xDB, _buf[7] );
    ASSERT_EQ( 0xCC, _buf[8] );

}

TEST_F( TestPacker, TestAddDoubleBigEndian )
{
    _ppacker->AddDoubleBigEndian( 3.14159265358979323846 );

    ASSERT_EQ( 0x40, _buf[0] );
    ASSERT_EQ( 0x09, _buf[1] );
    ASSERT_EQ( 0x21, _buf[2] );
    ASSERT_EQ( 0xFB, _buf[3] );
    ASSERT_EQ( 0x54, _buf[4] );
    ASSERT_EQ( 0x44, _buf[5] );
    ASSERT_EQ( 0x2D, _buf[6] );
    ASSERT_EQ( 0x18, _buf[7] );
    ASSERT_EQ( 0xCC, _buf[8] );
}


/// Check data that spans bytes
TEST_F(TestPacker, TestSpan)
{
    _ppacker->Add(0xF7, 4);
    ASSERT_EQ(0x07, _buf[0]);

    _ppacker->Add(0x1234, 16);

    ASSERT_EQ(0x47, _buf[0]);
    ASSERT_EQ(0x23, _buf[1]);
    ASSERT_EQ(0x01, _buf[2]);
}

TEST_F(TestPacker, TestSkip)
{
    _ppacker->Add( 0x12, 4 );
    _ppacker->Skip( 8 );
    _ppacker->Add( 0x37, 4 );

    ASSERT_EQ( 0xF2, _buf[0] );
    ASSERT_EQ( 0x7F, _buf[1] );
    ASSERT_EQ( 0xCC, _buf[2] );

    _ppacker->Add( 0x2A, 4 );
    _ppacker->Skip( 40 );
    _ppacker->Add( 0x2B, 4 );
    ASSERT_EQ( 0xF2, _buf[0] );
    ASSERT_EQ( 0x7F, _buf[1] );
    ASSERT_EQ( 0xFA, _buf[2] );
    ASSERT_EQ( 0xFF, _buf[3] );
    ASSERT_EQ( 0xFF, _buf[4] );
    ASSERT_EQ( 0xFF, _buf[5] );
    ASSERT_EQ( 0xFF, _buf[6] );
    ASSERT_EQ( 0xBF, _buf[7] );
    ASSERT_EQ( 0xCC, _buf[8] );
}

TEST_F(TestPacker, TestSize)
{
    ASSERT_EQ(0, _ppacker->Size());
    _ppacker->Skip(1);
    // Rounds up to a byte
    ASSERT_EQ(1, _ppacker->Size());
    _ppacker->Skip(7);
    // Only eight bits so still in a byte
    ASSERT_EQ(1, _ppacker->Size());

    // Move into the next byte
    _ppacker->Skip(1);
    ASSERT_EQ(2, _ppacker->Size());
}

TEST_F(TestPacker, TestSkipToBoundary)
{
    _ppacker->Add(0, 3);
    _ppacker->SkipToBoundary();
    _ppacker->Add(0, 9);
    _ppacker->SkipToBoundary();

    ASSERT_EQ(3, _ppacker->Size());
    ASSERT_EQ(0xF8, _buf[0]);
    ASSERT_EQ(0x00, _buf[1]);
    ASSERT_EQ(0xFE, _buf[2]);
}

TEST_F(TestPacker, TestSkipToBoundary2)
{
    // Don't move if already aligned
    _ppacker->Add(0x55, 8);
    _ppacker->SkipToBoundary();
    _ppacker->Add(0xAA, 8);
    _ppacker->SkipToBoundary();

    ASSERT_EQ(2, _ppacker->Size());
    ASSERT_EQ(0x55, _buf[0]);
    ASSERT_EQ(0xAA, _buf[1]);
}

HJ_DEATH_TEST_F( TestPacker, TestBadAdd )
{
    _ppacker->Add( 0x55, 8 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xCC, _buf[1] );

    ASSERT_HJ_TRACE_ASSERTS( _ppacker->Add( 0x12345678, 36 ) );
}

HJ_DEATH_TEST_F( TestPacker, TestBadAddLong )
{
    _ppacker->Add( 0x55, 8 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xCC, _buf[1] );

    ASSERT_HJ_TRACE_ASSERTS( _ppacker->AddULong( 0x123456789ABCDEF0uLL, 68 ) );
}

HJ_DEATH_TEST_F( TestPacker, TestBadAddRange )
{
    _ppacker->Add( 0x55, 8 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xCC, _buf[1] );

    ASSERT_EQ( _ppacker->Size(), 1 );
    _ppacker->Skip( 5 );

    const char* testData = "This is a Test";
    ASSERT_HJ_TRACE_ASSERTS( _ppacker->AddRange( testData, 15 ) );
}

HJ_DEATH_TEST_F( TestPacker, TestBadAddRangeData )
{
    _ppacker->Add( 0x55, 8 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xCC, _buf[1] );

    ASSERT_HJ_DEBUG_ASSERTS( _ppacker->AddRange( nullptr, 1 ) );
}
