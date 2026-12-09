/// Test the AVX3 Transfer Rules
///
/// PENDING:(WLF:) THIS IS VERY, VERY BASIC SO FAR!!! Lots more can be added here...
/// 

// Includes
#include "gtest/gtest.h"

#include "TransferRules.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;


class TestTransferRules : public testing::Test
{
};


TEST_F( TestTransferRules, TestThrottleIsAligned )
{
    SignalBipolar target = SignalBipolar::FromConstant( 20 );
    SignalBipolar value = SignalBipolar::FromConstant( 10 );
    EXPECT_TRUE( TransferRules::ThrottleIsAligned( value, target ) );
    value = SignalBipolar::FromConstant( 40 );
    EXPECT_FALSE( TransferRules::ThrottleIsAligned( value, target ) );
}

TEST_F( TestTransferRules, TestThrottleIsAlignedSignal )
{
    Signal target = Signal::FromConstant( 20 );
    Signal value = Signal::FromConstant( 13 );
    EXPECT_TRUE( TransferRules::ThrottleIsAligned( value, target ) );
    value = Signal::FromConstant( 28 );
    EXPECT_FALSE( TransferRules::ThrottleIsAligned( value, target ) );
}

TEST_F( TestTransferRules, TestHeadingIsAligned )
{
    {
        auto target = AngleDegreesShortish::FromConstant( 178 );
        auto goodValueAbove = AngleDegrees::FromConstant( 182 );
        auto goodValueBelow = AngleDegrees::FromConstant( 176 );
        auto badValueAbove = AngleDegrees::FromConstant( 183.1f );
        auto badValueBelow = AngleDegrees::FromConstant( 170 );
        EXPECT_TRUE( TransferRules::HeadingIsAligned( goodValueAbove, target ) );
        EXPECT_TRUE( TransferRules::HeadingIsAligned( goodValueBelow, target ) );
        EXPECT_FALSE( TransferRules::HeadingIsAligned( badValueAbove, target ) );
        EXPECT_FALSE( TransferRules::HeadingIsAligned( badValueBelow, target ) );
    }
    {
        auto target = AngleDegreesShortish::FromConstant( 1 );
        auto goodValueAbove = AngleDegrees::FromConstant( 4 );
        auto goodValueBelow = AngleDegrees::FromConstant( 356 );
        auto badValueAbove = AngleDegrees::FromConstant( 6.1f );
        auto badValueBelow = AngleDegrees::FromConstant( 355.99f );
        EXPECT_TRUE( TransferRules::HeadingIsAligned( goodValueAbove, target ) );
        EXPECT_TRUE( TransferRules::HeadingIsAligned( goodValueBelow, target ) );
        EXPECT_FALSE( TransferRules::HeadingIsAligned( badValueAbove, target ) );
        EXPECT_FALSE( TransferRules::HeadingIsAligned( badValueBelow, target ) );
    }
}
