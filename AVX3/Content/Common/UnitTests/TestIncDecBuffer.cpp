/// Test the IncDecBuffer class
///
/// @file   TestIncDecBuffer.cpp
/// @date   18/12/2018
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "IncDecBuffer.h"

using namespace HamJet::Types::HJTypes;
using namespace AVX3;


class TestIncDecBuffer : public testing::Test
{
protected:
    IncDec Send( IncDecBuffer& buffer )
    {
        IncDec sentValue = buffer.Value();
        buffer.RegisterSent();
        return sentValue;
    }
};


TEST_F( TestIncDecBuffer, TestInitialValue )
{
    IncDecBuffer buffer;
    EXPECT_EQ( buffer.Value(), IncDec::None );
    EXPECT_EQ( buffer.HasChangeToSend(), false );
}

TEST_F( TestIncDecBuffer, TestIncrement )
{
    IncDecBuffer buffer;
    buffer.SetValue( IncDec::Increment );
    EXPECT_EQ( buffer.Value(), IncDec::Increment );
    EXPECT_EQ( buffer.HasChangeToSend(), true );
}

TEST_F( TestIncDecBuffer, TestDecrement )
{
    IncDecBuffer buffer;
    buffer.SetValue( IncDec::Decrement );
    EXPECT_EQ( buffer.Value(), IncDec::Decrement );
    EXPECT_EQ( buffer.HasChangeToSend(), true );
}

TEST_F( TestIncDecBuffer, TestNone )
{
    IncDecBuffer buffer;
    buffer.SetValue( IncDec::None );
    EXPECT_EQ( buffer.Value(), IncDec::None );
    EXPECT_EQ( buffer.HasChangeToSend(), false );
}

TEST_F( TestIncDecBuffer, TestInvalid )
{
    IncDecBuffer buffer;
    buffer.SetValue( IncDec::Invalid );
    EXPECT_EQ( buffer.Value(), IncDec::None );
    EXPECT_EQ( buffer.HasChangeToSend(), false );
}

TEST_F( TestIncDecBuffer, TestSendOneIncrement )
{
    IncDecBuffer buffer;
    buffer.SetValue( IncDec::Increment );
    // 1
    EXPECT_EQ( buffer.HasChangeToSend(), true );
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2, we're done
    EXPECT_EQ( buffer.HasChangeToSend(), true );
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    EXPECT_EQ( buffer.Value(), IncDec::None );
    EXPECT_EQ( buffer.HasChangeToSend(), false );
}

TEST_F( TestIncDecBuffer, TestSendTwoIncrements )
{
    IncDecBuffer buffer;
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::None );
    buffer.SetValue( IncDec::Increment );
    // 1 on first
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on first, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // 1 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );
    // 2 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );

    // 1 on second
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on second, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // No more calls to Add, so no more values
    constexpr uint8_t ArbitraryNumberToCheck = 20;
    for ( uint8_t i = 0; i < ArbitraryNumberToCheck; i++ )
    {
        EXPECT_EQ( buffer.HasChangeToSend(), false );
        EXPECT_EQ( Send( buffer ), IncDec::None );
    }
}

TEST_F( TestIncDecBuffer, TestSendThreeIncrements )
{
    // This is the most that can be handled with a value buffer of 5
    IncDecBuffer buffer;
    // Inc, None
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::None );
    // Inc, None
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::None );
    // Inc
    buffer.SetValue( IncDec::Increment );

    // 1 on first
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on first, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // 1 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );
    // 2 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );

    // 1 on second
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on second, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // 1 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );
    // 2 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );

    // 1 on third
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on third, we're done with the third
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // No more calls to Add, so no more values
    constexpr uint8_t ArbitraryNumberToCheck = 20;
    for ( uint8_t i = 0; i < ArbitraryNumberToCheck; i++ )
    {
        EXPECT_EQ( buffer.HasChangeToSend(), false );
        EXPECT_EQ( Send( buffer ), IncDec::None );
    }
}

TEST_F( TestIncDecBuffer, TestSendFourIncrements )
{
    // Four cannot be handled.
    // It should act the same as 3
    IncDecBuffer buffer;
    // Inc, None
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::None );
    // Inc, None
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::None );
    // Inc, None, Inc
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::None );
    buffer.SetValue( IncDec::Increment );

    // 1 on first
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on first, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // 1 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );
    // 2 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );

    // 1 on second
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on second, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // 1 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );
    // 2 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );

    // 1 on third
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on third, we're done with the third
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // No more calls to Add, so no more values
    constexpr uint8_t ArbitraryNumberToCheck = 20;
    for ( uint8_t i = 0; i < ArbitraryNumberToCheck; i++ )
    {
        EXPECT_EQ( buffer.HasChangeToSend(), false );
        EXPECT_EQ( Send( buffer ), IncDec::None );
    }
}

TEST_F( TestIncDecBuffer, TestAddDuplicateIncrements )
{
    // Duplicates without None between are discarded.
    // It should act the same as 1
    IncDecBuffer buffer;
    // Inc, Inc, Inc
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::Increment );

    // 1 on first
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on first, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // No more calls to Add, so no more values
    constexpr uint8_t ArbitraryNumberToCheck = 20;
    for ( uint8_t i = 0; i < ArbitraryNumberToCheck; i++ )
    {
        EXPECT_EQ( buffer.HasChangeToSend(), false );
        EXPECT_EQ( Send( buffer ), IncDec::None );
    }
}

TEST_F( TestIncDecBuffer, TestSendOneDecrement )
{
    IncDecBuffer buffer;
    buffer.SetValue( IncDec::Decrement );
    // 1
    EXPECT_EQ( buffer.HasChangeToSend(), true );
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2, we're done
    EXPECT_EQ( buffer.HasChangeToSend(), true );
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    EXPECT_EQ( buffer.Value(), IncDec::None );
    EXPECT_EQ( buffer.HasChangeToSend(), false );
}

TEST_F( TestIncDecBuffer, TestSendTwoDecrements )
{
    IncDecBuffer buffer;
    // Dec, None, Dec
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::None );
    buffer.SetValue( IncDec::Decrement );

    // 1 on first
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on first, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // 1 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );
    // 2 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );

    // 1 on second
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on second, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // No more calls to Add, so no more values
    constexpr uint8_t ArbitraryNumberToCheck = 20;
    for ( uint8_t i = 0; i < ArbitraryNumberToCheck; i++ )
    {
        EXPECT_EQ( buffer.HasChangeToSend(), false );
        EXPECT_EQ( Send( buffer ), IncDec::None );
    }
}

TEST_F( TestIncDecBuffer, TestSendThreeDecrements )
{
    // This is the most that can be handled with a value buffer of 5
    IncDecBuffer buffer;
    // Dec, None
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::None );
    // Dec, None
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::None );
    // Dec
    buffer.SetValue( IncDec::Decrement );

    // 1 on first
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on first, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // 1 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );
    // 2 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );

    // 1 on second
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on second, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // 1 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );
    // 2 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );

    // 1 on third
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on third, we're done with the third
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // No more calls to Add, so no more values
    constexpr uint8_t ArbitraryNumberToCheck = 20;
    for ( uint8_t i = 0; i < ArbitraryNumberToCheck; i++ )
    {
        EXPECT_EQ( buffer.HasChangeToSend(), false );
        EXPECT_EQ( Send( buffer ), IncDec::None );
    }
}

TEST_F( TestIncDecBuffer, TestSendFourDecrements )
{
    // Four cannot be handled.
    // It should act the same as 3
    IncDecBuffer buffer;
    // Dec, None
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::None );
    // Dec, None
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::None );
    // Dec, None, Dec
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::None );
    buffer.SetValue( IncDec::Decrement );

    // 1 on first
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on first, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // 1 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );
    // 2 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );

    // 1 on second
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on second, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // 1 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );
    // 2 on None
    EXPECT_EQ( Send( buffer ), IncDec::None );

    // 1 on third
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on third, we're done with the third
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // No more calls to Add, so no more values
    constexpr uint8_t ArbitraryNumberToCheck = 20;
    for ( uint8_t i = 0; i < ArbitraryNumberToCheck; i++ )
    {
        EXPECT_EQ( buffer.HasChangeToSend(), false );
        EXPECT_EQ( Send( buffer ), IncDec::None );
    }
}

TEST_F( TestIncDecBuffer, TestAddDuplicateDecrements )
{
    // Duplicates without None between are discarded.
    // It should act the same as 1
    IncDecBuffer buffer;
    // Dec, Dec, Dec
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::Decrement );

    // 1 on first
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on first, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // No more calls to Add, so no more values
    constexpr uint8_t ArbitraryNumberToCheck = 20;
    for ( uint8_t i = 0; i < ArbitraryNumberToCheck; i++ )
    {
        EXPECT_EQ( buffer.HasChangeToSend(), false );
        EXPECT_EQ( Send( buffer ), IncDec::None );
    }
}

TEST_F( TestIncDecBuffer, TestAlternating )
{
    IncDecBuffer buffer;
    // The size 5 buffer should be able to handle 5 alternating values
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::Increment );

    // 1 on first inc
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on first inc, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // 1 on first dec
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on first inc, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // 1 on second inc
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on second inc, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // 1 on second dec
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on second dec, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // 1 on third inc
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on third inc, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // No more calls to Add, so no more values
    constexpr uint8_t ArbitraryNumberToCheck = 20;
    for ( uint8_t i = 0; i < ArbitraryNumberToCheck; i++ )
    {
        EXPECT_EQ( buffer.HasChangeToSend(), false );
        EXPECT_EQ( Send( buffer ), IncDec::None );
    }
}

TEST_F( TestIncDecBuffer, TestNoneElisionOptimisation )
{
    IncDecBuffer buffer;
    // The size 5 buffer should be able to handle 5 alternating values
    // even with None interleaved as it will optimise it away
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::None );
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::None );
    buffer.SetValue( IncDec::Increment );
    buffer.SetValue( IncDec::None );
    buffer.SetValue( IncDec::Decrement );
    buffer.SetValue( IncDec::None );
    buffer.SetValue( IncDec::Increment );

    // 1 on first inc
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on first inc, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // 1 on first dec
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on first inc, we're done with the first
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // 1 on second inc
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on second inc, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // 1 on second dec
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );
    // 2 on second dec, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Decrement );

    // 1 on third inc
    EXPECT_EQ( Send( buffer ), IncDec::Increment );
    // 2 on third inc, we're done with the second
    EXPECT_EQ( Send( buffer ), IncDec::Increment );

    // No more calls to Add, so no more values
    constexpr uint8_t ArbitraryNumberToCheck = 20;
    for ( uint8_t i = 0; i < ArbitraryNumberToCheck; i++ )
    {
        EXPECT_EQ( buffer.HasChangeToSend(), false );
        EXPECT_EQ( Send( buffer ), IncDec::None );
    }
}
