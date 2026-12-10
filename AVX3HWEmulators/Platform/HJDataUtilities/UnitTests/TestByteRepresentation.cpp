#include "gtest/gtest.h"

#include "Dummies/MockTypes.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/ByteRepresentation.h"

using namespace HamJet::Data::Utilities;

class TestByteRepresentation : public testing::Test
{};

TEST_F( TestByteRepresentation, TestFromByte )
{
    ByteRepresentation result{ uint8_t{ 0xab } };
    static_assert( decltype( result )::Size == 1 );

    EXPECT_EQ( 0xab, result.Bytes[0] );

}

TEST_F( TestByteRepresentation, TestFromSingleByteArray )
{
    const uint8_t bytes[] = { 0xab };
    ByteRepresentation result{ bytes };
    static_assert( decltype( result )::Size == 1 );

    EXPECT_EQ( 0xab, result.Bytes[0] );
}

TEST_F( TestByteRepresentation, TestFromU16 )
{
    ByteRepresentation result{ uint16_t{ 0xabcd } };
    static_assert( decltype( result )::Size == 2 );

    EXPECT_EQ( 0xcd, result.Bytes[0] );
    EXPECT_EQ( 0xab, result.Bytes[1] );
}

TEST_F( TestByteRepresentation, TestFromTwoByteArray )
{
    const uint8_t bytes[] = { 0xab, 0xcd };
    ByteRepresentation result{ bytes };
    static_assert( decltype( result )::Size == 2 );

    EXPECT_EQ( 0xab, result.Bytes[0] );
    EXPECT_EQ( 0xcd, result.Bytes[1] );
}

TEST_F( TestByteRepresentation, TestFromU32 )
{
    ByteRepresentation result{ uint32_t{ 0x42280000 } };
    static_assert( decltype( result )::Size == 4 );

    EXPECT_EQ( 0x00, result.Bytes[0] );
    EXPECT_EQ( 0x00, result.Bytes[1] );
    EXPECT_EQ( 0x28, result.Bytes[2] );
    EXPECT_EQ( 0x42, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestFromFloat )
{
    ByteRepresentation result{ 42.0f };
    static_assert( decltype(result)::Size == 4 );

    EXPECT_EQ( 0x00, result.Bytes[0] );
    EXPECT_EQ( 0x00, result.Bytes[1] );
    EXPECT_EQ( 0x28, result.Bytes[2] );
    EXPECT_EQ( 0x42, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestFromU16Array )
{
    const uint16_t words[] = { 0x0000, 0x4228 };
    ByteRepresentation result{ words};
    static_assert( decltype( result )::Size == 4 );

    EXPECT_EQ( 0x00, result.Bytes[0] );
    EXPECT_EQ( 0x00, result.Bytes[1] );
    EXPECT_EQ( 0x28, result.Bytes[2] );
    EXPECT_EQ( 0x42, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestFloatFromU16Array )
{
    const uint16_t words[] = { 0x0000, 0x4228 };
    ByteRepresentation result{ words };
    static_assert( decltype( result )::Size == 4 );
    EXPECT_EQ( 42.0f, result.Cast<float>() );
}

TEST_F( TestByteRepresentation, TestReverse )
{
    const uint16_t words[] = { 0x0000, 0x4228 };
    ByteRepresentation result{ words };
    static_assert( decltype( result )::Size == 4 );

    result.Reverse();

    EXPECT_EQ( 0x00, result.Bytes[3] );
    EXPECT_EQ( 0x00, result.Bytes[2] );
    EXPECT_EQ( 0x28, result.Bytes[1] );
    EXPECT_EQ( 0x42, result.Bytes[0] );
}

TEST_F( TestByteRepresentation, TestReorderReverse )
{
    const uint16_t words[] = { 0x0000, 0x4228 };
    ByteRepresentation result{ words };
    static_assert( decltype( result )::Size == 4 );

    result.Reorder( { 3, 2, 1, 0 } );

    EXPECT_EQ( 0x00, result.Bytes[3] );
    EXPECT_EQ( 0x00, result.Bytes[2] );
    EXPECT_EQ( 0x28, result.Bytes[1] );
    EXPECT_EQ( 0x42, result.Bytes[0] );
}

TEST_F( TestByteRepresentation, TestReorderFlipU16 )
{
    const uint16_t words[] = { 0x0000, 0x4228 };
    ByteRepresentation result{ words };
    static_assert( decltype( result )::Size == 4 );

    result.Reorder( { 1, 0, 3, 2 } );

    EXPECT_EQ( 0x00, result.Bytes[1] );
    EXPECT_EQ( 0x00, result.Bytes[0] );
    EXPECT_EQ( 0x28, result.Bytes[3] );
    EXPECT_EQ( 0x42, result.Bytes[2] );
}

TEST_F( TestByteRepresentation, TestReorderOverwrite )
{
    // Not sure why you'd want to do this but it should work
    const uint16_t words[] = { 0x0000, 0x4228 };
    ByteRepresentation result{ words };
    static_assert( decltype( result )::Size == 4 );

    result.Reorder( { 2, 2, 2, 2 } );

    EXPECT_EQ( 0x28, result.Bytes[0] );
    EXPECT_EQ( 0x28, result.Bytes[1] );
    EXPECT_EQ( 0x28, result.Bytes[2] );
    EXPECT_EQ( 0x28, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestReverseChunks )
{
    const uint16_t words[] = { 0x0000, 0x4228 };
    ByteRepresentation result{ words };
    static_assert( decltype( result )::Size == 4 );

    result.ReverseAs<uint16_t>();

    EXPECT_EQ( 0x00, result.Bytes[2] );
    EXPECT_EQ( 0x00, result.Bytes[3] );
    EXPECT_EQ( 0x28, result.Bytes[0] );
    EXPECT_EQ( 0x42, result.Bytes[1] );
}

TEST_F( TestByteRepresentation, TestFloatFromModbusU16Array )
{
    const uint16_t words[] = { 0x23f0, 0x4974 };
    ByteRepresentation result{ words };
    static_assert( decltype( result )::Size == 4 );

    EXPECT_EQ( 0xf0, result.Bytes[0] );
    EXPECT_EQ( 0x23, result.Bytes[1] );
    EXPECT_EQ( 0x74, result.Bytes[2] );
    EXPECT_EQ( 0x49, result.Bytes[3] );

    result.Reorder( {0, 1, 2, 3} );

    EXPECT_EQ( 999999.0, result.Cast<float>() );
}

TEST_F( TestByteRepresentation, TestSlice2 )
{
    constexpr uint32_t value = 0xBADC0DE5;
    {
        auto result = ByteRepresentation( value ).Slice<2>( 0 );
        static_assert( decltype( result )::Size == 2 );
        EXPECT_EQ( 0xE5, result.Bytes[0] );
        EXPECT_EQ( 0x0D, result.Bytes[1] );
    }
    {
        auto result = ByteRepresentation( value ).Slice<2>( 1 );
        static_assert( decltype( result )::Size == 2 );
        EXPECT_EQ( 0x0D, result.Bytes[0] );
        EXPECT_EQ( 0xDC, result.Bytes[1] );
    }
    {
        auto result = ByteRepresentation( value ).Slice<2>( 2 );
        static_assert( decltype( result )::Size == 2 );
        EXPECT_EQ( 0xDC, result.Bytes[0] );
        EXPECT_EQ( 0xBA, result.Bytes[1] );
    }
    {
        // Bad slice!
        auto result = ByteRepresentation( value ).Slice<2>( 3 );
        static_assert( decltype( result )::Size == 2 );
        EXPECT_EQ( 0x00, result.Bytes[0] );
        EXPECT_EQ( 0x00, result.Bytes[1] );
    }
    {
        // Really bad slice!
        auto result = ByteRepresentation( value ).Slice<2>( 4 );
        static_assert( decltype( result )::Size == 2 );
        EXPECT_EQ( 0x00, result.Bytes[0] );
        EXPECT_EQ( 0x00, result.Bytes[1] );
    }
}

TEST_F( TestByteRepresentation, TestSlice3 )
{
    constexpr uint32_t value = 0xBADC0DE5;
    {
        auto result = ByteRepresentation( value ).Slice<3>( 0 );
        static_assert( decltype( result )::Size == 3 );
        EXPECT_EQ( 0xE5, result.Bytes[0] );
        EXPECT_EQ( 0x0D, result.Bytes[1] );
        EXPECT_EQ( 0xDC, result.Bytes[2] );
    }
    {
        auto result = ByteRepresentation( value ).Slice<3>( 1 );
        static_assert( decltype( result )::Size == 3 );
        EXPECT_EQ( 0x0D, result.Bytes[0] );
        EXPECT_EQ( 0xDC, result.Bytes[1] );
        EXPECT_EQ( 0xBA, result.Bytes[2] );
    }
    {
        // Bad slice!
        auto result = ByteRepresentation( value ).Slice<3>( 2 );
        static_assert( decltype( result )::Size == 3 );
        EXPECT_EQ( 0x00, result.Bytes[0] );
        EXPECT_EQ( 0x00, result.Bytes[1] );
        EXPECT_EQ( 0x00, result.Bytes[2] );
    }
    {
        // Really bad slice!
        auto result = ByteRepresentation( value ).Slice<3>( 3 );
        static_assert( decltype( result )::Size == 3 );
        EXPECT_EQ( 0x00, result.Bytes[0] );
        EXPECT_EQ( 0x00, result.Bytes[1] );
        EXPECT_EQ( 0x00, result.Bytes[2] );
    }
    {
        // Really, really bad slice!
        auto result = ByteRepresentation( value ).Slice<3>( 4 );
        static_assert( decltype( result )::Size == 3 );
        EXPECT_EQ( 0x00, result.Bytes[0] );
        EXPECT_EQ( 0x00, result.Bytes[1] );
        EXPECT_EQ( 0x00, result.Bytes[2] );
    }
}

TEST_F( TestByteRepresentation, TestSlice4 )
{
    constexpr uint32_t value = 0xBADC0DE5;
    {
        // The only valid index is 0, and this is basically a copy.
        // It is allowed as there is a use case for generic code.
        auto result = ByteRepresentation( value ).Slice<4>( 0 );
        static_assert( decltype( result )::Size == 4 );
        EXPECT_EQ( 0xE5, result.Bytes[0] );
        EXPECT_EQ( 0x0D, result.Bytes[1] );
        EXPECT_EQ( 0xDC, result.Bytes[2] );
        EXPECT_EQ( 0xBA, result.Bytes[3] );
    }
    {
        // Bad slice!
        auto result = ByteRepresentation( value ).Slice<4>( 1 );
        static_assert( decltype( result )::Size == 4 );
        EXPECT_EQ( 0x00, result.Bytes[0] );
        EXPECT_EQ( 0x00, result.Bytes[1] );
        EXPECT_EQ( 0x00, result.Bytes[2] );
        EXPECT_EQ( 0x00, result.Bytes[3] );
    }
    {
        // Bad slice!
        auto result = ByteRepresentation( value ).Slice<4>( 2 );
        static_assert( decltype( result )::Size == 4 );
        EXPECT_EQ( 0x00, result.Bytes[0] );
        EXPECT_EQ( 0x00, result.Bytes[1] );
        EXPECT_EQ( 0x00, result.Bytes[2] );
        EXPECT_EQ( 0x00, result.Bytes[3] );
    }
    {
        // Really bad slice!
        auto result = ByteRepresentation( value ).Slice<4>( 3 );
        static_assert( decltype( result )::Size == 4 );
        EXPECT_EQ( 0x00, result.Bytes[0] );
        EXPECT_EQ( 0x00, result.Bytes[1] );
        EXPECT_EQ( 0x00, result.Bytes[2] );
        EXPECT_EQ( 0x00, result.Bytes[3] );
    }
    {
        // Really, really bad slice!
        auto result = ByteRepresentation( value ).Slice<4>( 4 );
        static_assert( decltype( result )::Size == 4 );
        EXPECT_EQ( 0x00, result.Bytes[0] );
        EXPECT_EQ( 0x00, result.Bytes[1] );
        EXPECT_EQ( 0x00, result.Bytes[2] );
        EXPECT_EQ( 0x00, result.Bytes[3] );
    }
}

TEST_F( TestByteRepresentation, TestSliceReversedU16OutOfOtherTs )
{
    // This is the "old" method from ModbusComms DataItem::LocationValue, for comparison and as a regression test for that change.
    auto oldMethod = []( auto value, uint32_t index ) -> uint16_t
    {
        constexpr auto locationCount = sizeof( value ) / sizeof( uint16_t );
        return ( static_cast< uint64_t >( value ) >> ( ( locationCount - index - 1 ) * 16 ) ) & 0xFFFF;
    };

    // This "new" method is the replacement and handles floats as well as integer values
    auto newMethod = []( auto value, uint32_t index ) -> uint16_t
    {
        // Select the relevant word from the full Byte Representation based on the index, then cast to uint16_t
        constexpr auto bytesPerWord = sizeof( uint16_t ) / sizeof( uint8_t );
        return ByteRepresentation( value ).
                ReverseAs<uint16_t>().
                Slice<bytesPerWord>( bytesPerWord * index ).
                Cast<uint16_t>();
    };

    {
        // Note the old method didn't handle floats
        const float value = 42.0f;
        EXPECT_EQ( 16936, newMethod( value, 0 ) );
        EXPECT_EQ( 0, newMethod( value, 1 ) );
    }

    {
        const uint16_t value = 42;
        EXPECT_EQ( oldMethod( value, 0 ), newMethod( value, 0 ) );
    }

    {
        const uint32_t value = 42;
        EXPECT_EQ( oldMethod( value, 0 ), newMethod( value, 0 ) );
        EXPECT_EQ( oldMethod( value, 1 ), newMethod( value, 1 ) );
    }

    {
        const uint64_t value = 42;
        EXPECT_EQ( oldMethod( value, 0 ), newMethod( value, 0 ) );
        EXPECT_EQ( oldMethod( value, 1 ), newMethod( value, 1 ) );
        EXPECT_EQ( oldMethod( value, 2 ), newMethod( value, 2 ) );
        EXPECT_EQ( oldMethod( value, 3 ), newMethod( value, 3 ) );
    }
}

TEST_F( TestByteRepresentation, TestGetUInt8 )
{
    const uint8_t bytes[] = { 0xAB, 0xCD, 0xEF, 0x01 };
    ByteRepresentation result{ bytes };
    static_assert( decltype( result )::Size == 4 );

    EXPECT_EQ( 0xAB, ( result.Get<0, uint8_t>() ) );
    EXPECT_EQ( 0xCD, ( result.Get<1, uint8_t>() ) );
    EXPECT_EQ( 0xEF, ( result.Get<2, uint8_t>() ) );
    EXPECT_EQ( 0x01, ( result.Get<3, uint8_t>() ) );

    // Index 4 would fail to compile:
    // EXPECT_EQ( 0x00, ( result.Get<4, uint8_t>() ) );
}

TEST_F( TestByteRepresentation, TestGetUInt16FromUInt8 )
{
    const uint8_t value = 0xAB;
    ByteRepresentation result{ value };
    static_assert( decltype( result )::Size == 1 );

    EXPECT_EQ( 0xAB, ( result.Get<0, uint16_t>() ) );
    // Index 1 would fail to compile:
    // EXPECT_EQ( 0x0000, ( result.Get<1, uint16_t>() ) );
}

TEST_F( TestByteRepresentation, TestGetUInt16 )
{
    const uint32_t value = 0xBADC0DE5;
    ByteRepresentation result{ value };
    static_assert( decltype( result )::Size == 4 );

    // Little endian: { 0xE5, 0x0D, 0xDC, 0xBA }
    EXPECT_EQ( 0x0DE5, ( result.Get<0, uint16_t>() ) );
    EXPECT_EQ( 0xBADC, ( result.Get<1, uint16_t>() ) );

    // Index 2 would fail to compile:
    // EXPECT_EQ( 0x0000, ( result.Get<2, uint16_t>() ) );
}

TEST_F( TestByteRepresentation, TestGetUInt32 )
{
    const uint32_t value = 0xBADC0DE5;
    ByteRepresentation result{ value };
    static_assert( decltype( result )::Size == 4 );

    EXPECT_EQ( 0xBADC0DE5, ( result.Get<0, uint32_t>() ) );

    // Index 1 would fail to compile:
    // EXPECT_EQ( 0x00000000, ( result.Get<1, uint32_t>() ) );
}

TEST_F( TestByteRepresentation, TestGetFloat )
{
    const uint16_t words[] = { 0x0000, 0x4228 };
    ByteRepresentation result{ words };
    static_assert( decltype( result )::Size == 4 );

    EXPECT_EQ( 42.0f, ( result.Get<0, float>() ) );
}

TEST_F( TestByteRepresentation, TestSetUInt8 )
{
    ByteRepresentation<4> result{};

    result.Set<0, uint8_t>( 0xAB );
    result.Set<1, uint8_t>( 0xCD );
    result.Set<2, uint8_t>( 0xEF );
    result.Set<3, uint8_t>( 0x01 );

    EXPECT_EQ( 0xAB, result.Bytes[0] );
    EXPECT_EQ( 0xCD, result.Bytes[1] );
    EXPECT_EQ( 0xEF, result.Bytes[2] );
    EXPECT_EQ( 0x01, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestSetUInt16 )
{
    ByteRepresentation<4> result{};

    result.Set<0, uint16_t>( 0x0DE5 );
    result.Set<1, uint16_t>( 0xBADC );

    // Little endian: { 0xE5, 0x0D, 0xDC, 0xBA }
    EXPECT_EQ( 0xE5, result.Bytes[0] );
    EXPECT_EQ( 0x0D, result.Bytes[1] );
    EXPECT_EQ( 0xDC, result.Bytes[2] );
    EXPECT_EQ( 0xBA, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestSetUInt32 )
{
    ByteRepresentation<4> result{};

    result.Set<0, uint32_t>( 0xBADC0DE5 );

    EXPECT_EQ( 0xE5, result.Bytes[0] );
    EXPECT_EQ( 0x0D, result.Bytes[1] );
    EXPECT_EQ( 0xDC, result.Bytes[2] );
    EXPECT_EQ( 0xBA, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestSetFloat )
{
    ByteRepresentation<4> result{};

    result.Set<0, float>( 42.0f );

    EXPECT_EQ( 0x00, result.Bytes[0] );
    EXPECT_EQ( 0x00, result.Bytes[1] );
    EXPECT_EQ( 0x28, result.Bytes[2] );
    EXPECT_EQ( 0x42, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestSetOverwritesPreviousValue )
{
    ByteRepresentation<4> result{};

    result.Set<0, uint32_t>( 0xFFFFFFFF );
    EXPECT_EQ( 0xFF, result.Bytes[0] );
    EXPECT_EQ( 0xFF, result.Bytes[1] );

    result.Set<0, uint16_t>( 0x0000 );
    EXPECT_EQ( 0x00, result.Bytes[0] );
    EXPECT_EQ( 0x00, result.Bytes[1] );
    EXPECT_EQ( 0xFF, result.Bytes[2] );
    EXPECT_EQ( 0xFF, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestGetOrDefaultUInt16Valid )
{
    const uint32_t value = 0xBADC0DE5;
    ByteRepresentation result{ value };
    static_assert( decltype( result )::Size == 4 );

    auto value0 = result.GetOrDefault<uint16_t>( 0 );
    auto value1 = result.GetOrDefault<uint16_t>( 1 );

    EXPECT_EQ( 0x0DE5, value0 );
    EXPECT_EQ( 0xBADC, value1 );
}

TEST_F( TestByteRepresentation, TestGetOrDefaultUInt16Invalid )
{
    const uint32_t value = 0xBADC0DE5;
    ByteRepresentation result{ value };
    static_assert( decltype( result )::Size == 4 );

    // Out of bounds access should return default-constructed T
    auto value2 = result.GetOrDefault<uint16_t>( 2 );
    auto value100 = result.GetOrDefault<uint16_t>( 100 );

    EXPECT_EQ( 0x0000, value2 );
    EXPECT_EQ( 0x0000, value100 );
}

TEST_F( TestByteRepresentation, TestGetOrDefaultUInt8 )
{
    const uint8_t bytes[] = { 0xAB, 0xCD, 0xEF, 0x01 };
    ByteRepresentation result{ bytes };
    static_assert( decltype( result )::Size == 4 );

    EXPECT_EQ( 0xAB, result.GetOrDefault<uint8_t>( 0 ) );
    EXPECT_EQ( 0xCD, result.GetOrDefault<uint8_t>( 1 ) );
    EXPECT_EQ( 0xEF, result.GetOrDefault<uint8_t>( 2 ) );
    EXPECT_EQ( 0x01, result.GetOrDefault<uint8_t>( 3 ) );
    EXPECT_EQ( 0x00, result.GetOrDefault<uint8_t>( 4 ) );
}

TEST_F( TestByteRepresentation, TestGetOrDefaultUInt16FromUInt8 )
{
    const uint8_t value = 0xAB;
    ByteRepresentation result{ value };
    static_assert( decltype( result )::Size == 1 );

    EXPECT_EQ( 0xAB, result.GetOrDefault<uint16_t>( 0 ) );
}

TEST_F( TestByteRepresentation, TestGetOrDefaultInt16FromInt8 )
{
    const int8_t value = -42;
    ByteRepresentation result{ value };
    static_assert( decltype( result )::Size == 1 );

    EXPECT_EQ( -42, result.GetOrDefault<int8_t>( 0 ) );
    // Get does not do sign extension on "under-sized" source types, so the raw result is 214 decimal.
    EXPECT_EQ( 214, result.GetOrDefault<int16_t>( 0 ) );
    // The sign can be recovered using the usual BitArithmetic method.
    int32_t signExtended = SIGN_EXTEND_INT32( result.GetOrDefault<int16_t>( 0 ), 8 );
    EXPECT_EQ( -42, signExtended );
}

TEST_F( TestByteRepresentation, TestGetOrDefaultInt8FromInt16 )
{
    const int16_t value = -42;
    ByteRepresentation result{ value };
    static_assert( decltype( result )::Size == 2 );

    EXPECT_EQ( -42, result.GetOrDefault<int8_t>( 0 ) );
    EXPECT_EQ( -1, result.GetOrDefault<int8_t>( 1 ) );
}

TEST_F( TestByteRepresentation, TestTrySetUInt16Valid )
{
    ByteRepresentation<4> result{};

    EXPECT_TRUE( result.TrySet<uint16_t>( 0, 0x0DE5 ) );
    EXPECT_TRUE( result.TrySet<uint16_t>( 1, 0xBADC ) );

    EXPECT_EQ( 0xE5, result.Bytes[0] );
    EXPECT_EQ( 0x0D, result.Bytes[1] );
    EXPECT_EQ( 0xDC, result.Bytes[2] );
    EXPECT_EQ( 0xBA, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestTrySetUInt16Invalid )
{
    ByteRepresentation<4> result{};

    result.Set<0, uint32_t>( 0xFFFFFFFF );

    EXPECT_FALSE( result.TrySet<uint16_t>( 2, 0x0000 ) );
    EXPECT_FALSE( result.TrySet<uint16_t>( 100, 0x0000 ) );

    // Bytes should be unchanged
    EXPECT_EQ( 0xFF, result.Bytes[0] );
    EXPECT_EQ( 0xFF, result.Bytes[1] );
    EXPECT_EQ( 0xFF, result.Bytes[2] );
    EXPECT_EQ( 0xFF, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestTrySetUInt8 )
{
    ByteRepresentation<4> result{};

    EXPECT_TRUE( result.TrySet<uint8_t>( 0, 0xAB ) );
    EXPECT_TRUE( result.TrySet<uint8_t>( 1, 0xCD ) );
    EXPECT_TRUE( result.TrySet<uint8_t>( 2, 0xEF ) );
    EXPECT_TRUE( result.TrySet<uint8_t>( 3, 0x01 ) );
    EXPECT_FALSE( result.TrySet<uint8_t>( 4, 0x99 ) );

    EXPECT_EQ( 0xAB, result.Bytes[0] );
    EXPECT_EQ( 0xCD, result.Bytes[1] );
    EXPECT_EQ( 0xEF, result.Bytes[2] );
    EXPECT_EQ( 0x01, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestTrySetUInt32 )
{
    ByteRepresentation<4> result{};

    EXPECT_TRUE( result.TrySet<uint32_t>( 0, 0xBADC0DE5 ) );
    EXPECT_FALSE( result.TrySet<uint32_t>( 1, 0x12345678 ) );

    EXPECT_EQ( 0xE5, result.Bytes[0] );
    EXPECT_EQ( 0x0D, result.Bytes[1] );
    EXPECT_EQ( 0xDC, result.Bytes[2] );
    EXPECT_EQ( 0xBA, result.Bytes[3] );
}

TEST_F( TestByteRepresentation, TestGetSetRoundTrip )
{
    ByteRepresentation<8> result{};

    result.Set<0, uint16_t>( 0x1234 );
    result.Set<1, uint16_t>( 0x5678 );
    result.Set<2, uint16_t>( 0xABCD );
    result.Set<3, uint16_t>( 0xEF01 );

    EXPECT_EQ( 0x1234, ( result.Get<0, uint16_t>() ) );
    EXPECT_EQ( 0x5678, ( result.Get<1, uint16_t>() ) );
    EXPECT_EQ( 0xABCD, ( result.Get<2, uint16_t>() ) );
    EXPECT_EQ( 0xEF01, ( result.Get<3, uint16_t>() ) );
}

TEST_F( TestByteRepresentation, TestGetOrDefaultTrySetRoundTrip )
{
    ByteRepresentation<8> result{};

    EXPECT_TRUE( result.TrySet<uint32_t>( 0, 0x12345678 ) );
    EXPECT_TRUE( result.TrySet<uint32_t>( 1, 0xABCDEF01 ) );

    EXPECT_EQ( 0x12345678, result.GetOrDefault<uint32_t>( 0 ) );
    EXPECT_EQ( 0xABCDEF01, result.GetOrDefault<uint32_t>( 1 ) );
}
