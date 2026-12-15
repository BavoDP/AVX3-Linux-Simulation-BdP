/// Tests the Change Detection implementation.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/ChangeDetection.h"

using namespace HamJet::RTE::Utilities;


// Types

class TestChangeDetection : public testing::Test
{ };


// Local Functions

TEST_F( TestChangeDetection, TestDetectChange )
{
    uint32_t value = 0uL;
    bool changed = false;

    DetectChange<uint32_t>( changed, value, 0uL );
    EXPECT_FALSE( changed );
    EXPECT_EQ( value, 0uL );

    changed = false;
    DetectChange<uint32_t>( changed, value, 1uL );
    EXPECT_TRUE( changed );
    EXPECT_EQ( value, 1uL );

    changed = false;
    DetectChange<uint32_t>( changed, value, 1uL );
    EXPECT_FALSE( changed );
    EXPECT_EQ( value, 1uL );

    changed = false;
    DetectChange<uint32_t>( changed, value, 1uL );
    DetectChange<uint32_t>( changed, value, 2uL );
    DetectChange<uint32_t>( changed, value, 2uL );
    EXPECT_TRUE( changed );
    EXPECT_EQ( value, 2uL );

    changed = false;
    DetectChange<uint32_t>( changed, value, 2uL );
    DetectChange<uint32_t>( changed, value, 3uL );
    DetectChange<uint32_t>( changed, value, 4uL );
    EXPECT_TRUE( changed );
    EXPECT_EQ( value, 4uL );
}

TEST_F( TestChangeDetection, TestChangeDetector )
{
    bool changed = false;
    {
        ChangeDetector<int> value;

        value.DetectChange( changed, 0 );
        EXPECT_FALSE( changed );
        EXPECT_EQ( value, 0 );

        changed = false;
        value.DetectChange( changed, 0 );
        EXPECT_FALSE( changed );
        EXPECT_EQ( value, 0 );
    }
    changed = false;
    {
        ChangeDetector<int> value;

        value.DetectChange( changed, 7 );
        EXPECT_TRUE( changed );
        EXPECT_EQ( value, 7 );

        changed = false;
        value.DetectChange( changed, 7 );
        EXPECT_FALSE( changed );
        EXPECT_EQ( value, 7 );
    }
    changed = false;
    {
        ChangeDetector<int> value( 7 );
        EXPECT_EQ( value, 7 );

        value.DetectChange( changed, 7 );
        EXPECT_FALSE( changed );
        EXPECT_EQ( value, 7 );

        changed = false;
        value.DetectChange( changed, 7 );
        EXPECT_FALSE( changed );
        EXPECT_EQ( value, 7 );
    }
    changed = false;
    {
        ChangeDetector<int> value( 7 );
        EXPECT_EQ( value, 7 );

        value.DetectChange( changed, 8 );
        EXPECT_TRUE( changed );
        EXPECT_EQ( value, 8 );

        changed = false;
        value.DetectChange( changed, 8 );
        EXPECT_FALSE( changed );
        EXPECT_EQ( value, 8 );
    }
}

TEST_F( TestChangeDetection, TestChangeOrFirstSetDetector )
{
    bool changed = false;
    {
        ChangeOrFirstSetDetector<int> value;

        value.DetectChange( changed, 0 );
        EXPECT_TRUE( changed );
        EXPECT_EQ( value, 0 );

        changed = false;
        value.DetectChange( changed, 0 );
        EXPECT_FALSE( changed );
        EXPECT_EQ( value, 0 );
    }
    changed = false;
    {
        ChangeOrFirstSetDetector<int> value;

        value.DetectChange( changed, 7 );
        EXPECT_TRUE( changed );
        EXPECT_EQ( value, 7 );

        changed = false;
        value.DetectChange( changed, 7 );
        EXPECT_FALSE( changed );
        EXPECT_EQ( value, 7 );
    }
    changed = false;
    {
        ChangeOrFirstSetDetector<int> value( 7 );
        EXPECT_EQ( value, 7 );

        value.DetectChange( changed, 7 );
        EXPECT_TRUE( changed );
        EXPECT_EQ( value, 7 );

        changed = false;
        value.DetectChange( changed, 7 );
        EXPECT_FALSE( changed );
        EXPECT_EQ( value, 7 );
    }
    changed = false;
    {
        ChangeOrFirstSetDetector<int> value( 7 );
        EXPECT_EQ( value, 7 );

        value.DetectChange( changed, 8 );
        EXPECT_TRUE( changed );
        EXPECT_EQ( value, 8 );

        changed = false;
        value.DetectChange( changed, 8 );
        EXPECT_FALSE( changed );
        EXPECT_EQ( value, 8 );
    }
}
