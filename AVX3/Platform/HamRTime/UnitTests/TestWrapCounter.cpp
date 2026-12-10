/// Test the Wrap Counter class.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/WrapCounter.h"

using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE;


class TestWrapCounter : public testing::Test
{
protected:
    using BasicCounter = HamJet::RTE::Utilities::WrapCounter<uint8_t>;
    using SignedCounter = HamJet::RTE::Utilities::WrapCounter<int8_t>;
};

TEST_F( TestWrapCounter, TestBasicFunctionality )
{
    const uint8_t Maximum = 10;
    BasicCounter counter( Maximum );

    for ( uint32_t i = 0; i < Maximum; i++ )
    {
        ASSERT_EQ( i, counter.Value() );
        counter.Increment();
    }
    ASSERT_EQ( Maximum, counter.Value() );
    // And now the wrap:
    counter.Increment();
    ASSERT_EQ( 0, counter.Value() );
    // Make sure it keeps going too...
    counter.Increment();
    ASSERT_EQ( 1, counter.Value() );
    counter.Increment();
    ASSERT_EQ( 2, counter.Value() );
    counter.Increment();
    ASSERT_EQ( 3, counter.Value() );
    counter.Increment();
}

TEST_F( TestWrapCounter, TestNumericalLimit )
{
    const uint8_t Maximum = UINT8_MAX;
    BasicCounter counter( Maximum );

    for ( uint32_t i = 0; i < Maximum; i++ )
    {
        ASSERT_EQ( i, counter.Value() );
        counter.Increment();
    }
    ASSERT_EQ( Maximum, counter.Value() );
    // And now the wrap:
    counter.Increment();
    ASSERT_EQ( 0, counter.Value() );
    // Make sure it keeps going too...
    counter.Increment();
    ASSERT_EQ( 1, counter.Value() );
    counter.Increment();
    ASSERT_EQ( 2, counter.Value() );
    counter.Increment();
    ASSERT_EQ( 3, counter.Value() );
    counter.Increment();
}

TEST_F( TestWrapCounter, TestSet )
{
    const uint8_t Maximum = 10;
    BasicCounter counter( Maximum );

    // Set to any value, as long as it doesn't exceed Maximum
    for ( uint32_t i = 0; i <= Maximum; i++ )
    {
        counter.Set( i );
        ASSERT_EQ( i, counter.Value() ) << "Set (valid) failed with i=" << i;
    }

    // For values greater than Maximum, it should act as a set to 0
    for ( uint32_t i = ( Maximum + 1 ); i < UINT8_MAX; i++ )
    {
        counter.Set( i );
        ASSERT_EQ( 0, counter.Value() ) << "Set (invalid) failed with i=" << i;
    }
}

TEST_F( TestWrapCounter, TestDecrement )
{
    const uint8_t Maximum = 10;
    BasicCounter counter( Maximum );

    counter.Increment();
    counter.Increment();
    ASSERT_EQ( 2, counter.Value() );
    counter.Decrement();
    ASSERT_EQ( 1, counter.Value() );
    counter.Decrement();
    ASSERT_EQ( 0, counter.Value() );
    counter.Decrement();
    // Thou shalt go no further!
    ASSERT_EQ( 0, counter.Value() );

    SignedCounter icounter( Maximum );
    icounter.Increment();
    icounter.Increment();
    ASSERT_EQ( 2, icounter.Value() );
    icounter.Decrement();
    ASSERT_EQ( 1, icounter.Value() );
    icounter.Decrement();
    ASSERT_EQ( 0, icounter.Value() );
    icounter.Decrement();
    ASSERT_EQ( -1, icounter.Value() );
    icounter.Decrement();
    ASSERT_EQ( -2, icounter.Value() );

    icounter.Set( -127 );
    icounter.Decrement();
    ASSERT_EQ( -128, icounter.Value() );
    icounter.Decrement();
    // Thou shalt go no further!
    ASSERT_EQ( -128, icounter.Value() );
}