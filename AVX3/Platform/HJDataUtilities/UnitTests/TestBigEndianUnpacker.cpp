/// Tests the BigEndianUnpacker implementation.
///
/// @file   TestBigEndianUnpacker.cpp
/// @date   02/07/2018
///

// Includes
#include "HJDataUtilities/BigEndianUnpacker.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/DataHelpers.h"
#include <gtest/gtest.h>
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include <array>
#include <cstdint>
#include <utility>
#include "algorithm"

// Defines

// Types

// Local Functions

using HamJet::Data::Utilities::BigEndianUnpacker;

namespace
{
    // Generic N-bit fixed-point voltage type (0.1V per bit)
    template<uint32_t N>
    struct Voltage
    {
        static constexpr uint8_t Width = N;
        uint32_t _value = 0;

        constexpr Voltage() = default;
        constexpr explicit Voltage( uint32_t val ) :
            _value( val & HamJet::Data::Utilities::MaximumValueForWidth<uint32_t>( N ) )
        {}

        static constexpr Voltage FromConstant( float volts )
        {
            return Voltage( static_cast<uint32_t>( volts * 10.0f ) );
        }

        constexpr uint32_t Value() const { return _value; }
        constexpr float Volts() const { return static_cast<float>( _value ) / 10.0f; }
    };

    template<uint8_t N>
    struct Fill
    {
        static constexpr uint8_t Width = N;

        constexpr uint32_t Value() const
        {
            return HamJet::Data::Utilities::MaximumValueForWidth<uint32_t>( N );
        }
    };

    template<uint8_t N>
    struct Zero
    {
        static constexpr uint8_t Width = N;

        constexpr uint32_t Value() const
        {
            return 0;
        }
    };

    // Simple "Motorola" style CAN Frame bit packer.
    // Packs a bit at a time, which is slow but easy to follow and validate
    // as a reference implementation.
    class MotorolaPacker
    {
    public:
        MotorolaPacker() : _buffer{0}, _bitIndex( 0 ) {}

        // Add arbitrary value with specified bit width
        void Add( uint32_t value, uint8_t width )
        {
            for ( uint8_t i = 0; i < width; i++ )
            {
                // Take the MSB first:
                const uint8_t sourceBitIndex = ( width - 1 - i );
                if ( ( value >> sourceBitIndex ) & 1 )
                {
                    // But also put it into the MSB first.
                    // This doesn't swap the bit ordering, only the byte ordering when a field spans bytes,
                    // and the ordering of fields within a frame.
                    uint8_t targetBitIndex = 7 - ( _bitIndex % 8 );
                    _buffer[_bitIndex / 8] |= ( 1u << targetBitIndex );
                }

                _bitIndex++;
            }
        }

        // Add signal type with Value() and Width members
        template<typename T>
        void Add( const T& signal )
        {
            Add( signal.Value(), T::Width );
        }

        const auto& Data() const { return _buffer; }

        private:
        uint8_t _buffer[8];
        uint16_t _bitIndex;
    };

    // Helper to pack multiple fields into an array
    template<typename... Fields>
    std::array<uint8_t, 8> PackFrame( const Fields&... fields )
    {
        MotorolaPacker packer;
        ( packer.Add( fields ), ... );
        return std::to_array( packer.Data() );
    }
}

class TestBigEndianUnpacker : public testing::Test
{
};
HJ_CONTAINS_DEATH( TestBigEndianUnpacker );


TEST_F( TestBigEndianUnpacker, TestBasic )
{
    uint8_t data[] = { 1, 2, 3, 4, 5 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_EQ( 1, un.Get( 8 ) );
    ASSERT_EQ( 2, un.Get( 8 ) );
    ASSERT_EQ( 3, un.Get( 8 ) );
    ASSERT_EQ( 4, un.Get( 8 ) );
    ASSERT_EQ( 5, un.Get( 8 ) );
}

TEST_F( TestBigEndianUnpacker, TestOptimal )
{
    uint8_t data[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_EQ( 0x01, un.Get( 8 ) );
    ASSERT_EQ( 0x0203, un.Get( 16 ) );
    ASSERT_EQ( 0x040506, un.Get( 24 ) );
    ASSERT_EQ( 0x0708090A, un.Get( 32 ) );
}

TEST_F( TestBigEndianUnpacker, TestRewind )
{
    uint8_t data[] = { 1, 2, 3, 4, 5 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_EQ( 1, un.Get( 8 ) );
    ASSERT_EQ( 2, un.Get( 8 ) );
    ASSERT_EQ( 3, un.Get( 8 ) );

    un.Rewind();

    ASSERT_EQ( 1, un.Get( 8 ) );
    ASSERT_EQ( 2, un.Get( 8 ) );
    ASSERT_EQ( 3, un.Get( 8 ) );

    un.Rewind();

    ASSERT_EQ( 1, un.Get( 8 ) );
    ASSERT_EQ( 0x0203, un.Get( 16 ) );
    ASSERT_EQ( 0x0405, un.Get( 16 ) );
}

TEST_F( TestBigEndianUnpacker, TestUint )
{
    uint8_t data[] = { 1, 2, 3, 4, 5, 6, 7 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_EQ( 1, un.GetUInt8() );
    ASSERT_EQ( 0x0203, un.GetUInt16() );
    ASSERT_EQ( 0x04050607, un.GetUInt32() );

    un.Rewind();

    ASSERT_EQ( 0x0102, un.GetUInt16() );
    ASSERT_EQ( 0x03040506, un.GetUInt32() );
    ASSERT_EQ( 7, un.GetUInt8() );
}

TEST_F( TestBigEndianUnpacker, TestPeek )
{
    uint8_t data[] = { 0x12, 0x34, 0x56, 0x78 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_EQ( data, un.Peek() );

    un.Skip( 8 );
    ASSERT_EQ( data[1], *un.Peek() );

    un.Skip( 16 );
    ASSERT_EQ( data[3], *un.Peek() );
}

TEST_F( TestBigEndianUnpacker, TestRemaining )
{
    uint8_t data[] = { 0x12, 0x34, 0x56, 0x78 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_EQ( (uint32_t)(sizeof( data )), un.Remaining() );

    un.Skip( 8 );
    ASSERT_EQ( (uint32_t)(sizeof( data ) - 1), un.Remaining() );

    un.Skip( 16 );
    ASSERT_EQ( (uint32_t)(sizeof( data ) - 3), un.Remaining() );

    un.Skip( 8 );
    ASSERT_EQ( 0, un.Remaining() );
}

TEST_F( TestBigEndianUnpacker, TestLong64 )
{
    uint8_t data[] = { 0, 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0, 0 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_EQ( (uint32_t)(sizeof( data )), un.Remaining() );

    un.Skip( 8 );
    ASSERT_EQ( (uint32_t)(sizeof( data ) - 1), un.Remaining() );

    uint64_t value = un.GetULong( 64 );
    ASSERT_EQ( 0x123456789ABCDEF0uLL, value );

    un.Skip( 8 );
    ASSERT_EQ( 0, un.Remaining() );
}

TEST_F( TestBigEndianUnpacker, TestLongVarious )
{
    // Different path for shorter values
    uint8_t data[] = { 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    uint64_t value;

    value = un.GetULong( 48 );
    ASSERT_EQ( 0x123456789ABCuLL, value );
    un.Rewind();

    value = un.GetULong( 32 );
    ASSERT_EQ( 0x12345678uLL, value );
    value = un.GetULong( 24 );
    ASSERT_EQ( 0x9ABCDEuLL, value );
    un.Rewind();

    value = un.GetULong( 16 );
    ASSERT_EQ( 0x1234uLL, value );

    value = un.GetULong( 8 );
    ASSERT_EQ( 0x56uLL, value );

    ASSERT_EQ( 5, un.Remaining() );
}

TEST_F( TestBigEndianUnpacker, TestFloat )
{
    uint8_t data[] = { 0x41, 0x46, 0x00, 0x00, 0x40, 0x49, 0x0F, 0xDB };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_FLOAT_EQ( un.GetFloat(), 12.375f );
    ASSERT_FLOAT_EQ( un.GetFloat(), 3.1415927410f );
}

TEST_F( TestBigEndianUnpacker, TestDouble )
{
    uint8_t data[] = { 0x40, 0x09, 0x21, 0xFB, 0x54, 0x44, 0x2D, 0x18 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_DOUBLE_EQ( un.GetDouble(), 3.14159265358979323846 );
}

TEST_F( TestBigEndianUnpacker, TestMotorola16BitWord )
{
    constexpr auto voltage = Voltage<16>::FromConstant( 240.0f );
    const auto data = PackFrame( voltage );

    BigEndianUnpacker un( data.data(), data.size() );
    Voltage<16> result{ static_cast<uint16_t>( un.Get( 16 ) ) };

    ASSERT_EQ( voltage.Volts(), result.Volts() );
}

TEST_F( TestBigEndianUnpacker, TestMotorola10BitNoFill )
{
    constexpr auto voltage = Voltage<10>::FromConstant( 48.0f );
    const auto data = PackFrame( voltage );

    BigEndianUnpacker un( data.data(), data.size() );
    Voltage<10> result( static_cast<uint16_t>( un.Get( 10 ) ) );

    ASSERT_EQ( voltage.Volts(), result.Volts() );
}

TEST_F( TestBigEndianUnpacker, TestMotorola10BitWithFill )
{
    constexpr auto voltage = Voltage<10>::FromConstant( 48.0f );
    const auto data = PackFrame( Fill<4>{}, voltage );

    BigEndianUnpacker un( data.data(), data.size() );
    un.Skip( 4 );
    Voltage<10> result( static_cast<uint16_t>( un.Get( 10 ) ) );

    ASSERT_EQ( voltage.Volts(), result.Volts() );
}

TEST_F( TestBigEndianUnpacker, TestMotorola12BitSpansTwoBytes )
{
    constexpr auto voltage = Voltage<12>::FromConstant( 120.0f );
    const auto data = PackFrame( Fill<12>{}, voltage );

    BigEndianUnpacker un( data.data(), data.size() );
    un.Skip( 12 );
    Voltage<12> result( static_cast<uint16_t>( un.Get( 12 ) ) );

    ASSERT_EQ( voltage.Volts(), result.Volts() );
}

TEST_F( TestBigEndianUnpacker, TestMotorola8BitNonByteAligned )
{
    constexpr auto voltage = Voltage<8>::FromConstant( 24.0f );
    const auto data = PackFrame( Fill<3>{}, voltage );

    BigEndianUnpacker un( data.data(), data.size() );
    un.Skip( 3 );
    Voltage<8> result( static_cast<uint8_t>( un.Get( 8 ) ) );

    ASSERT_EQ( voltage.Volts(), result.Volts() );
}

TEST_F( TestBigEndianUnpacker, TestMotorolaMultipleConsecutiveSignals )
{
    constexpr auto voltageA = Voltage<4>::FromConstant( 1.0f );
    constexpr auto voltageB = Voltage<12>::FromConstant( 50.0f );
    constexpr auto voltageC = Voltage<8>::FromConstant( 13.0f );

    const auto data = PackFrame( Fill<4>{}, voltageA, voltageB, Fill<4>{}, voltageC );

    BigEndianUnpacker un( data.data(), data.size() );
    un.Skip( 4 );

    Voltage<4> resultA( static_cast<uint8_t>( un.Get( 4 ) ) );
    ASSERT_EQ( voltageA.Volts(), resultA.Volts() );

    Voltage<12> resultB( static_cast<uint16_t>( un.Get( 12 ) ) );
    ASSERT_EQ( voltageB.Volts(), resultB.Volts() );

    un.Skip( 4 );
    Voltage<8> resultC( static_cast<uint8_t>( un.Get( 8 ) ) );
    ASSERT_EQ( voltageC.Volts(), resultC.Volts() );
}

TEST_F( TestBigEndianUnpacker, TestMotorola14BitCrossingThreeBytes )
{
    constexpr auto voltage = Voltage<14>::FromConstant( 100.0f );
    const auto data = PackFrame( Fill<5>{}, voltage );

    BigEndianUnpacker un( data.data(), data.size() );
    un.Skip( 5 );
    Voltage<14> result( static_cast<uint16_t>( un.Get( 14 ) ) );

    ASSERT_EQ( voltage.Volts(), result.Volts() );
}

TEST_F( TestBigEndianUnpacker, TestMotorolaSingleBitAllPositions )
{
    static constexpr uint8_t data[8]{ 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

    for ( uint32_t bitPos = 0; bitPos < 64; ++bitPos )
    {
        BigEndianUnpacker un( data, sizeof( data ) );
        un.Skip( bitPos );
        uint32_t result = un.Get( 1 );
        ASSERT_EQ( 1u, result ) << "Bit position " << bitPos;
    }
}

TEST_F( TestBigEndianUnpacker, TestMotorolaBitOrderingWithinByte )
{
    static constexpr uint8_t data[8]{ 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
    BigEndianUnpacker un( data, sizeof( data ) );

    ASSERT_EQ( 1u, un.Get( 1 ) );
    ASSERT_EQ( 0u, un.Get( 1 ) );
    ASSERT_EQ( 0u, un.Get( 1 ) );
    ASSERT_EQ( 0u, un.Get( 1 ) );
    ASSERT_EQ( 0u, un.Get( 1 ) );
    ASSERT_EQ( 0u, un.Get( 1 ) );
    ASSERT_EQ( 0u, un.Get( 1 ) );
    ASSERT_EQ( 1u, un.Get( 1 ) );
}


TEST_F( TestBigEndianUnpacker, TestMotorolaSignalsWithGaps )
{
    constexpr auto voltageA = Voltage<5>::FromConstant( 2.5f );
    constexpr auto voltageB = Voltage<10>::FromConstant( 65.0f );

    const auto data = PackFrame( Fill<3>{}, voltageA, Fill<6>{}, voltageB );

    BigEndianUnpacker un( data.data(), data.size() );
    un.Skip( 3 );

    Voltage<5> resultA( static_cast<uint8_t>( un.Get( 5 ) ) );
    ASSERT_EQ( voltageA.Volts(), resultA.Volts() );

    un.Rewind();
    un.Skip( 14 );
    Voltage<10> resultB( static_cast<uint16_t>( un.Get( 10 ) ) );
    ASSERT_EQ( voltageB.Volts(), resultB.Volts() );
}

TEST_F( TestBigEndianUnpacker, TestMotorola32BitSignal )
{
    constexpr auto voltage = Voltage<32>::FromConstant( 500.0f );
    const auto data = PackFrame( Fill<8>{}, voltage );

    BigEndianUnpacker un( data.data(), data.size() );
    un.Skip( 8 );
    Voltage<32> result( un.Get( 32 ) );

    ASSERT_EQ( voltage.Volts(), result.Volts() );
}

TEST_F( TestBigEndianUnpacker, TestMotorolaAlternating1BitSignals )
{
    // Resulting byte: 0b10101010 = 0xAA (not 0x55 due to Motorola field ordering!)
    // Technically the bits aren't reversed, the fields (which happen to be bits) are.
    const auto data = PackFrame(
        Fill<1>{},
        Zero<1>{},
        Fill<1>{},
        Zero<1>{},
        Fill<1>{},
        Zero<1>{},
        Fill<1>{},
        Zero<1>{} );

    {
        BigEndianUnpacker un( data.data(), data.size() );

        ASSERT_EQ( 0xAA, un.Get( 8 ) );
    }

    {
        BigEndianUnpacker un( data.data(), data.size() );

        ASSERT_EQ( 1u, un.Get( 1 ) );
        ASSERT_EQ( 0u, un.Get( 1 ) );
        ASSERT_EQ( 1u, un.Get( 1 ) );
        ASSERT_EQ( 0u, un.Get( 1 ) );
        ASSERT_EQ( 1u, un.Get( 1 ) );
        ASSERT_EQ( 0u, un.Get( 1 ) );
        ASSERT_EQ( 1u, un.Get( 1 ) );
        ASSERT_EQ( 0u, un.Get( 1 ) );
    }
}

TEST_F( TestBigEndianUnpacker, TestMotorolaBigVsLittleEndian )
{
    constexpr auto voltage = Voltage<16>::FromConstant( 100.0f );
    const auto data = PackFrame( voltage );

    BigEndianUnpacker unBig( data.data(), data.size() );
    HamJet::Data::Utilities::Unpacker unLittle( data.data(), data.size() );

    uint32_t bigResult = unBig.Get( 16 );
    uint32_t littleResult = unLittle.Get( 16 );

    ASSERT_EQ( voltage.Value(), bigResult );
    ASSERT_NE( bigResult, littleResult );

    BigEndianUnpacker unBig2( data.data(), data.size() );
    HamJet::Data::Utilities::Unpacker unLittle2( data.data(), data.size() );

    unBig2.Skip( 4 );
    unLittle2.Skip( 4 );

    uint32_t bigResult2 = unBig2.Get( 16 );
    uint32_t littleResult2 = unLittle2.Get( 16 );

    ASSERT_NE( bigResult2, littleResult2 );
}


// PENDING:(WLF:) DOESN'T WORK FOR RELEASE BUILD!!! AND NO-ONE SEEMS TO KNOW WHY NOT!!!
//    Works fine under 'Debug' Build.

#ifdef _DEBUG

HJ_DEATH_TEST_F( TestBigEndianUnpacker, TestBadGet )
{
    uint8_t data[] = { 0x55, 0xAA, 0xBB, 0x00 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_EQ( 0x55, un.Get( 8 ) );
    ASSERT_HJ_TRACE_ASSERTS( un.Get( 36 ) );
}

HJ_DEATH_TEST_F( TestBigEndianUnpacker, TestBadGetULong )
{
    uint8_t data[] = { 0x55, 0xAA, 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0x00 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_EQ( 0x55, un.Get( 8 ) );
    ASSERT_HJ_TRACE_ASSERTS( un.GetULong( 68 ) );
}

#endif // _DEBUG

TEST_F( TestBigEndianUnpacker, TestGoodSkip )
{
    uint8_t data[] = { 0x55, 0xAA, 0xBB, 0x00 };
    BigEndianUnpacker un = BigEndianUnpacker( data, sizeof( data ) );

    ASSERT_EQ( 0x55, un.Get( 8 ) );
    un.Skip( 5 );
    un.SkipToBoundary();
    ASSERT_EQ( 0xBB, un.GetUInt8() );
    ASSERT_EQ( 1, un.Remaining() );
}

