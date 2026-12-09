/// Test the Propulsion Control utility classes
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "ZeroThrustElectricStop.h"

using namespace AVX3;

class TestZeroThrustElectricStop : public testing::Test
{
public:
    static constexpr auto Delay = HamJet::Types::HJTypes::TimeInterval::FromConstant( 5 );
    static constexpr auto Grace = HamJet::Types::HJTypes::TimeInterval::FromConstant( 3 );
    static constexpr auto ALongTime = HamJet::Types::HJTypes::TimeInterval::FromConstant( 60 );
    static constexpr auto OneMillisecond = HamJet::Types::HJTypes::TimeInterval::FromConstant( 0.001 );
    // TimeInterval is measured in seconds but has a scale of 1/1000, so we can use these both in ztes.Update
    // as well as MockSystemTick::Spin, as long as this static_assert passes.
    static_assert( OneMillisecond == 1 );

    struct Result
    {
        bool IsActive;
        bool HasBeenActive;
    };

    Result UpdateAndGetResult( ZeroThrustElectricStop& ztes, ZeroThrustElectricStop::AtZeroThrust atZeroThrust )
    {
        ztes.Update( atZeroThrust, Delay, Grace );
        return { ztes.IsActive(), ztes.HasBeenActiveRecently() };
    }

    Result UpdateAndSpinThenGetResult( ZeroThrustElectricStop& ztes, ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                                       HamJet::Types::HJTypes::TimeInterval delay )
    {
        ztes.Update( atZeroThrust, Delay, Grace );
        HamJet::RTE::Timing::MockSystemTick::Spin( delay );
        ztes.Update( atZeroThrust, Delay, Grace );
        return { ztes.IsActive(), ztes.HasBeenActiveRecently() };
    }
};

TEST_F( TestZeroThrustElectricStop, TestInitialState )
{
    ZeroThrustElectricStop ztes;
    EXPECT_FALSE( ztes.IsActive() );
    EXPECT_FALSE( ztes.HasBeenActiveRecently() );
}

TEST_F( TestZeroThrustElectricStop, TestNotApplicable )
{
    ZeroThrustElectricStop ztes;

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::NotApplicable );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }

    // Check after spinning to make sure:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::NotApplicable,
                                                                           ALongTime );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }
}

TEST_F( TestZeroThrustElectricStop, TestNotAtZeroThrust )
{
    ZeroThrustElectricStop ztes;

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::No );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }

    // Check after spinning to make sure:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::No,
                                                                           ALongTime );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }
}

TEST_F( TestZeroThrustElectricStop, TestOutputOnlyAtZeroThrust )
{
    ZeroThrustElectricStop ztes;

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::OutputOnly );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }

    // Check after spinning to make sure:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::OutputOnly,
                                                                           ALongTime );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }
}

TEST_F( TestZeroThrustElectricStop, TestFeedbackOnlyAtZeroThrust )
{
    ZeroThrustElectricStop ztes;

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::FeedbackOnly );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }

    // Check after spinning to make sure:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::FeedbackOnly,
                                                                           ALongTime );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }
}

TEST_F( TestZeroThrustElectricStop, TestAtZeroThrust )
{
    ZeroThrustElectricStop ztes;

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }

    // Spin to just before the end of the delay:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                           Delay - OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }

    // Then push it over the edge
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                           OneMillisecond );
        EXPECT_TRUE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }
}

TEST_F( TestZeroThrustElectricStop, TestCancelZeroThrustAtTheLastMoment )
{
    ZeroThrustElectricStop ztes;

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }

    // Spin to just before the end of the delay:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                           Delay - OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }

    // Oh no you don't!
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::No,
                                                                           OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }
}

TEST_F( TestZeroThrustElectricStop, TestAtZeroThrustForALongTime )
{
    ZeroThrustElectricStop ztes;

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }

    // Spin to the delay:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                           Delay );
        EXPECT_TRUE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Spin for a long time to make sure it stays in:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                           ALongTime );
        EXPECT_TRUE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }
}

// Building on the previous tests, test the restart grace timer
class TestZeroThrustElectricRestart : public TestZeroThrustElectricStop
{
public:
    static constexpr auto ShortDelay = HamJet::Types::HJTypes::TimeInterval::FromConstant( 2 );
    static_assert( ShortDelay < Grace );

    void GetIntoElectricStop( ZeroThrustElectricStop& ztes )
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                           Delay );
        EXPECT_TRUE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    Result UpdateWithShorterDelayAndSpinThenGetResult( ZeroThrustElectricStop& ztes, ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                                                       HamJet::Types::HJTypes::TimeInterval delay )
    {
        ztes.Update( atZeroThrust, ShortDelay, Grace );
        HamJet::RTE::Timing::MockSystemTick::Spin( delay );
        ztes.Update( atZeroThrust, ShortDelay, Grace );
        return { ztes.IsActive(), ztes.HasBeenActiveRecently() };
    }
};

TEST_F( TestZeroThrustElectricRestart, TestNotApplicable )
{
    ZeroThrustElectricStop ztes;
    GetIntoElectricStop( ztes );

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::NotApplicable );
        EXPECT_FALSE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Spin to just before the end of the delay:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::NotApplicable,
                                                                           Grace - OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Then push it over the edge
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::NotApplicable,
                                                                           OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }
}

TEST_F( TestZeroThrustElectricRestart, TestNotAtZeroThrust )
{
    ZeroThrustElectricStop ztes;
    GetIntoElectricStop( ztes );

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::No );
        EXPECT_FALSE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Spin to just before the end of the delay:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::No,
                                                                           Grace - OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Then push it over the edge
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::No,
                                                                           OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }
}

TEST_F( TestZeroThrustElectricRestart, TestOutputOnlyAtZeroThrust )
{
    ZeroThrustElectricStop ztes;
    GetIntoElectricStop( ztes );

    // First update: It won't drop out if the Output is still at Zero Thrust, even if the Feedback has been disturbed
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::OutputOnly );
        EXPECT_TRUE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Spin to make sure
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::OutputOnly,
                                                                           ALongTime );
        EXPECT_TRUE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }
}

TEST_F( TestZeroThrustElectricRestart, TestFeedbackOnlyAtZeroThrust )
{
    ZeroThrustElectricStop ztes;
    GetIntoElectricStop( ztes );

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::FeedbackOnly );
        EXPECT_FALSE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Spin to just before the end of the delay:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::FeedbackOnly,
                                                                           Grace - OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Then push it over the edge
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::FeedbackOnly,
                                                                           OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }
}

TEST_F( TestZeroThrustElectricRestart, TestBackAtZeroSpeedDuringRestart )
{
    ZeroThrustElectricStop ztes;
    GetIntoElectricStop( ztes );

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::FeedbackOnly );
        EXPECT_FALSE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Spin to just before the end of the grace:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                           Grace - OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Then push it over the edge
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                           OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }

    // Now, continue spinning to just before the end of the delay:
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                           Delay - Grace - OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_FALSE( hasBeenActive );
    }

    // Then push it over the edge
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                           OneMillisecond );
        EXPECT_TRUE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }
}

TEST_F( TestZeroThrustElectricRestart, TestBackAtZeroSpeedDuringRestartWithShorterDelay )
{
    ZeroThrustElectricStop ztes;
    GetIntoElectricStop( ztes );

    // First update:
    {
        const auto [isActive, hasBeenActive] = UpdateAndGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::FeedbackOnly );
        EXPECT_FALSE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Spin to just before the end of the delay (the Short Delay is shorter that the grace period so we should be there the whole time):
    {
        const auto [isActive, hasBeenActive] = UpdateWithShorterDelayAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                                           ShortDelay - OneMillisecond );
        EXPECT_FALSE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }

    // Then push it over the edge, back into Active
    {
        const auto [isActive, hasBeenActive] = UpdateAndSpinThenGetResult( ztes, ZeroThrustElectricStop::AtZeroThrust::Yes,
                                                                           OneMillisecond );
        EXPECT_TRUE( isActive );
        EXPECT_TRUE( hasBeenActive );
    }
}
