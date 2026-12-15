/// Test the ChangeFilter

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/ChangeFilter.h"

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

class TestChangeFilter : public testing::Test
{};

TEST_F( TestChangeFilter, TestBasic )
{
    ChangeFilter<uint32_t> signal( 100, 2 );
    EXPECT_EQ( 100, signal );

    // Within tolerance.
    signal.Update( 99 );
    EXPECT_EQ( 100, signal );

    // Out of tolerance.
    signal.Update( 98 );
    EXPECT_EQ( 98, signal );

    // Within tolerance.
    signal.Update( 99 );
    EXPECT_EQ( 98, signal );

    // Out of tolerance.
    signal.Update( 100 );
    EXPECT_EQ( 100, signal );

    // Force set
    signal = 99;
    EXPECT_EQ( 99, signal );
}

TEST_F( TestChangeFilter, TestUnderflow)
{
    ChangeFilter<uint32_t> signal( 0, 2 );
    EXPECT_EQ( 0, signal );

    // A naive implementation may underflow (0-2 = UINT32_MAX - 1),
    // resulting in an update when it really shouldn't.
    signal.Update( 1 );
    EXPECT_EQ( 0, signal );
}

TEST_F( TestChangeFilter, TestOverflow )
{
    ChangeFilter<uint32_t> signal( UINT32_MAX, 2 );
    EXPECT_EQ( UINT32_MAX, signal );

    // A naive implementation may overflow (UINT32_MAX + 2 = 1),
    // resulting in an update when it really shouldn't.
    signal.Update( UINT32_MAX - 1 );
    EXPECT_EQ( UINT32_MAX, signal );
}
