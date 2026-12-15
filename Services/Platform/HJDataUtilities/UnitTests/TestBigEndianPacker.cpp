/// Tests the BigEndianPacker implementation.
///

// Includes
#include "HJDataUtilities/BigEndianPacker.h"
#include "HJDataUtilities/BigEndianUnpacker.h"
#include <gtest/gtest.h>
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include <cstring>


// Defines

// Types

// Local Functions

using HamJet::Data::Utilities::BigEndianPacker;

class TestBigEndianPacker : public testing::Test
{
public:

    void SetUp() override
    {
        _ppacker = new BigEndianPacker( _buf, sizeof(_buf) );
        memset( _buf, 0xCC, sizeof( _buf ) );
    }

    void TearDown() override
    {
        delete _ppacker;
    }

protected:

    BigEndianPacker* _ppacker;
    uint8_t _buf[20];
};
HJ_CONTAINS_DEATH( TestBigEndianPacker );


TEST_F( TestBigEndianPacker, TestAdd )
{
    _ppacker->Add( 0x55, 8 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xCC, _buf[1] );
}

TEST_F( TestBigEndianPacker, TestAddUint16 )
{
    _ppacker->Add( 0x55AA, 16 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xAA, _buf[1] );
    ASSERT_EQ( 0xCC, _buf[2] );
}

TEST_F( TestBigEndianPacker, TestAddUint24 )
{
    _ppacker->Add( 0x55AA12, 24 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xAA, _buf[1] );
    ASSERT_EQ( 0x12, _buf[2] );
    ASSERT_EQ( 0xCC, _buf[3] );
}

TEST_F( TestBigEndianPacker, TestAddUint32 )
{
    _ppacker->Add( 0x55AA1234, 32 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xAA, _buf[1] );
    ASSERT_EQ( 0x12, _buf[2] );
    ASSERT_EQ( 0x34, _buf[3] );
    ASSERT_EQ( 0xCC, _buf[4] );
}

TEST_F( TestBigEndianPacker, TestAddRange )
{
    const char data[] = "Bugger!";

    _ppacker->AddRange( data, 8 );

    ASSERT_EQ( 'B', _buf[0] );
    ASSERT_EQ( 'u', _buf[1] );
    ASSERT_EQ( 'g', _buf[2] );
    ASSERT_EQ( 'g', _buf[3] );
    ASSERT_EQ( 'e', _buf[4] );
    ASSERT_EQ( 'r', _buf[5] );
    ASSERT_EQ( '!', _buf[6] );
    ASSERT_EQ( '\0', _buf[7] );
    ASSERT_EQ( 0xCC, _buf[8] );
}

TEST_F( TestBigEndianPacker, TestAddLong )
{
    // Two different paths depending on the size
    _ppacker->AddULong( 0x55AA1234, 24 );

    ASSERT_EQ( 3, _ppacker->Size() );
    ASSERT_EQ( 0xAA, _buf[0] );
    ASSERT_EQ( 0x12, _buf[1] );
    ASSERT_EQ( 0x34, _buf[2] );

    _ppacker->AddULong( 0x567890ABCDEF01ULL, 32 + 24 );
    ASSERT_EQ( 10, _ppacker->Size() );

    ASSERT_EQ( 0x56, _buf[3] );
    ASSERT_EQ( 0x78, _buf[4] );
    ASSERT_EQ( 0x90, _buf[5] );
    ASSERT_EQ( 0xAB, _buf[6] );
    ASSERT_EQ( 0xCD, _buf[7] );
    ASSERT_EQ( 0xEF, _buf[8] );
    ASSERT_EQ( 0x01, _buf[9] );
}

TEST_F( TestBigEndianPacker, TestAddFloat )
{
    _ppacker->AddFloat( 12.375f );

    ASSERT_EQ( 0x41, _buf[0] );
    ASSERT_EQ( 0x46, _buf[1] );
    ASSERT_EQ( 0x00, _buf[2] );
    ASSERT_EQ( 0x00, _buf[3] );
    ASSERT_EQ( 0xCC, _buf[4] );

    _ppacker->AddFloat( 3.1415927410f );
    ASSERT_EQ( 0x40, _buf[4] );
    ASSERT_EQ( 0x49, _buf[5] );
    ASSERT_EQ( 0x0F, _buf[6] );
    ASSERT_EQ( 0xDB, _buf[7] );
    ASSERT_EQ( 0xCC, _buf[8] );

}

TEST_F( TestBigEndianPacker, TestAddDouble )
{
    _ppacker->AddDouble( 3.14159265358979323846 );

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


// PENDING:(WLF:) DOESN'T WORK FOR RELEASE BUILD!!! AND NO-ONE SEEMS TO KNOW WHY NOT!!!
//    Works fine under 'Debug' Build.

#ifdef _DEBUG

HJ_DEATH_TEST_F( TestBigEndianPacker, TestBadAdd )
{
    _ppacker->Add( 0x55, 8 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xCC, _buf[1] );

    ASSERT_HJ_TRACE_ASSERTS( _ppacker->Add( 0x12345678, 36 ) );
}

HJ_DEATH_TEST_F( TestBigEndianPacker, TestBadAddLong )
{
    _ppacker->Add( 0x55, 8 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xCC, _buf[1] );

    ASSERT_HJ_TRACE_ASSERTS( _ppacker->AddULong( 0x123456789ABCDEF0uLL, 68 ) );
}

#endif // _DEBUG


TEST_F( TestBigEndianPacker, TestGoodSkip )
{
    _ppacker->Add( 0x55, 8 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xCC, _buf[1] );

    _ppacker->Skip( 8 );
    _ppacker->SkipToBoundary();
    _ppacker->Add( 0xAA, 8 );

    ASSERT_EQ( 0x55, _buf[0] );
    ASSERT_EQ( 0xFF, _buf[1] );
    ASSERT_EQ( 0xAA, _buf[2] );
    ASSERT_EQ( 0xCC, _buf[3] );
    ASSERT_EQ( _ppacker->Size(), 3 );
}

//
// Round-trip tests: Pack with BigEndianPacker, unpack with BigEndianUnpacker, verify correctness
//

using HamJet::Data::Utilities::BigEndianUnpacker;

TEST_F( TestBigEndianPacker, RoundTripUnalignedFillAndVoltage )
{
    // Test the specific case from the review: 4-bit fill + 10-bit voltage
    // This tests non-byte-aligned writes where Motorola bit addressing matters
    const uint32_t fillValue = 0xF;
    const uint32_t voltageValue = 0x2A5; // 10 bits

    _ppacker->Add( fillValue, 4 );
    _ppacker->Add( voltageValue, 10 );

    // Verify the packed data matches expected Motorola format
    BigEndianUnpacker unpacker( _buf, sizeof(_buf) );
    uint32_t readFill = unpacker.Get( 4 );
    uint32_t readVoltage = unpacker.Get( 10 );

    ASSERT_EQ( fillValue, readFill );
    ASSERT_EQ( voltageValue, readVoltage );
}

TEST_F( TestBigEndianPacker, RoundTripMultipleConsecutiveSignals )
{
    // Pack multiple signals of various sizes consecutively
    const uint32_t val4 = 0xA;     // 4 bits
    const uint32_t val10 = 0x1F3;  // 10 bits
    const uint32_t val6 = 0x2D;    // 6 bits
    const uint32_t val12 = 0x8B7;  // 12 bits

    _ppacker->Add( val4, 4 );
    _ppacker->Add( val10, 10 );
    _ppacker->Add( val6, 6 );
    _ppacker->Add( val12, 12 );

    BigEndianUnpacker unpacker( _buf, sizeof(_buf) );
    ASSERT_EQ( val4, unpacker.Get( 4 ) );
    ASSERT_EQ( val10, unpacker.Get( 10 ) );
    ASSERT_EQ( val6, unpacker.Get( 6 ) );
    ASSERT_EQ( val12, unpacker.Get( 12 ) );
}

TEST_F( TestBigEndianPacker, RoundTripSignalSpanningMultipleBytes )
{
    // Test a 14-bit signal that spans three bytes
    _ppacker->Add( 0x5, 3 );  // Start at bit 3, so next signal crosses byte boundaries

    const uint32_t val14 = 0x2F8A;  // 14 bits
    _ppacker->Add( val14, 14 );

    BigEndianUnpacker unpacker( _buf, sizeof(_buf) );
    unpacker.Skip( 3 );
    uint32_t readVal = unpacker.Get( 14 );

    ASSERT_EQ( val14, readVal );
}

TEST_F( TestBigEndianPacker, RoundTrip32BitSignal )
{
    // Test a full 32-bit value
    const uint32_t val32 = 0x12345678;

    _ppacker->Add( val32, 32 );

    BigEndianUnpacker unpacker( _buf, sizeof(_buf) );
    uint32_t readVal = unpacker.Get( 32 );

    ASSERT_EQ( val32, readVal );
}

TEST_F( TestBigEndianPacker, RoundTrip32BitSignalUnaligned )
{
    // Test a 32-bit value that doesn't start on a byte boundary
    _ppacker->Add( 0x7, 3 );  // Start with 3 bits

    const uint32_t val32 = 0x87654321;
    _ppacker->Add( val32, 32 );

    BigEndianUnpacker unpacker( _buf, sizeof(_buf) );
    unpacker.Skip( 3 );
    uint32_t readVal = unpacker.Get( 32 );

    ASSERT_EQ( val32, readVal );
}

TEST_F( TestBigEndianPacker, RoundTripSignalsWithGaps )
{
    // Test signals with gaps (skipped bits) between them
    const uint32_t val8 = 0xA5;
    const uint32_t val12 = 0xBCD;
    const uint32_t val16 = 0x1234;

    _ppacker->Add( val8, 8 );
    _ppacker->Skip( 4, true );  // 4-bit gap
    _ppacker->Add( val12, 12 );
    _ppacker->Skip( 6, true );  // 6-bit gap
    _ppacker->Add( val16, 16 );

    BigEndianUnpacker unpacker( _buf, sizeof(_buf) );
    ASSERT_EQ( val8, unpacker.Get( 8 ) );
    unpacker.Skip( 4 );
    ASSERT_EQ( val12, unpacker.Get( 12 ) );
    unpacker.Skip( 6 );
    ASSERT_EQ( val16, unpacker.Get( 16 ) );
}

TEST_F( TestBigEndianPacker, RoundTripSingleBitAllPositions )
{
    // Test single-bit signals at various positions within a byte
    // This ensures bit-level Motorola addressing is correct
    const uint8_t pattern[8] = { 1, 0, 1, 1, 0, 0, 1, 0 };

    for ( int i = 0; i < 8; i++ )
    {
        _ppacker->Add( pattern[i], 1 );
    }

    BigEndianUnpacker unpacker( _buf, sizeof(_buf) );
    for ( int i = 0; i < 8; i++ )
    {
        ASSERT_EQ( pattern[i], unpacker.Get( 1 ) ) << "Bit position " << i;
    }
}

TEST_F( TestBigEndianPacker, RoundTripMixedSizeSignals )
{
    // Test a realistic CAN message with mixed signal sizes
    const uint32_t status = 0x3;      // 2 bits
    const uint32_t counter = 0x5;     // 3 bits
    const uint32_t voltage = 0x3FF;   // 10 bits (max value)
    const uint32_t current = 0x7FFF;  // 15 bits (max value)
    const uint32_t temp = 0xFF;       // 8 bits
    const uint32_t flags = 0x1F;      // 5 bits

    _ppacker->Add( status, 2 );
    _ppacker->Add( counter, 3 );
    _ppacker->Add( voltage, 10 );
    _ppacker->Add( current, 15 );
    _ppacker->Add( temp, 8 );
    _ppacker->Add( flags, 5 );

    BigEndianUnpacker unpacker( _buf, sizeof(_buf) );
    ASSERT_EQ( status, unpacker.Get( 2 ) );
    ASSERT_EQ( counter, unpacker.Get( 3 ) );
    ASSERT_EQ( voltage, unpacker.Get( 10 ) );
    ASSERT_EQ( current, unpacker.Get( 15 ) );
    ASSERT_EQ( temp, unpacker.Get( 8 ) );
    ASSERT_EQ( flags, unpacker.Get( 5 ) );
}

TEST_F( TestBigEndianPacker, RoundTripAlternating1BitSignals )
{
    // Test alternating 1-bit signals (stress test for bit addressing)
    for ( int i = 0; i < 16; i++ )
    {
        _ppacker->Add( i % 2, 1 );
    }

    BigEndianUnpacker unpacker( _buf, sizeof(_buf) );
    for ( int i = 0; i < 16; i++ )
    {
        ASSERT_EQ( i % 2, unpacker.Get( 1 ) ) << "Bit " << i;
    }
}

TEST_F( TestBigEndianPacker, RoundTripBitOrderingWithinByte )
{
    // Verify that Motorola bit ordering is correct within a byte
    // Pack: 4 bits = 0b1010, then 4 bits = 0b0101
    // Expected byte: 0b10100101 = 0xA5
    _ppacker->Add( 0xA, 4 );  // 0b1010
    _ppacker->Add( 0x5, 4 );  // 0b0101

    ASSERT_EQ( 0xA5, _buf[0] );

    BigEndianUnpacker unpacker( _buf, sizeof(_buf) );
    ASSERT_EQ( 0xA, unpacker.Get( 4 ) );
    ASSERT_EQ( 0x5, unpacker.Get( 4 ) );
}
