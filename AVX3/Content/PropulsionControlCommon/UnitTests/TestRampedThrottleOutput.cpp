/// Test the Slew Rate Limited template with the Throttle (Percentage Unipolar) instantiation, ie the RampedThrottleOutput.
///

// Includes


#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "RampedOutput.h"
#include <ostream>

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace AVX3;

using AVX3::PropulsionControl::RampedThrottleOutput;

namespace
{
    struct TestData
    {
        // A straightforward test where we expect it to simply "pass through" the demand without modification
        // Not explicit, to save typing for the test
        constexpr TestData( double demand ) :
            Demand( LinearThrottle{ PercentageUnipolar::FromConstant( demand ) },
                    LinearThrottle{ PercentageUnipolar::NotFitted } ),
            ApplyRamp( false ),
            Expected( Demand.Ideal ),
            ExpectRamp( false )
        {}

        // When a Ramp is applied, or has been applied previously, the expected output may differ from the demand
        constexpr TestData( double demand, bool applyRamp, double expected, bool expectRamp ) :
            Demand( LinearThrottle{ PercentageUnipolar::FromConstant( demand ) },
                    LinearThrottle{ PercentageUnipolar::NotFitted } ),
            ApplyRamp( applyRamp ),
            Expected( LinearThrottle{ PercentageUnipolar::FromConstant( expected ) } ),
            ExpectRamp( expectRamp )
        {}

        constexpr TestData( double demand, double limit, bool applyRamp, double expected, bool expectRamp ) :
            Demand( LinearThrottle{ PercentageUnipolar::FromConstant( demand ) },
                    LinearThrottle{ PercentageUnipolar::FromConstant( limit ) } ),
            ApplyRamp( applyRamp ),
            Expected( LinearThrottle{ PercentageUnipolar::FromConstant( expected ) } ),
            ExpectRamp( expectRamp )
        {}

        Protected<LinearThrottle> Demand;
        bool ApplyRamp;
        LinearThrottle Expected;
        bool ExpectRamp;
    };
}

class TestRampedThrottleOutput : public testing::Test
{
    public:

    // A ramp time of 2s, combined with an update period of 100ms, means that the slew should be at 5% per tick
    static constexpr auto UpdatePeriod = TimeInterval::FromConstant( 0.1 );
    static constexpr auto MaximumRampTime = TimeInterval::FromConstant( 2 );

    static constexpr TestData LowToHighSlew[] =
    {
        { 5.0, false, 5.0, false },
        { 95.0, true, 10.0, true },
        { 95.0, false, 15.0, true },
        { 95.0, false, 20.0, true },
        { 95.0, false, 25.0, true },
        { 95.0, false, 30.0, true },
        { 95.0, false, 35.0, true },
        { 95.0, false, 40.0, true },
        { 95.0, false, 45.0, true },
        { 95.0, false, 50.0, true },
        { 95.0, false, 55.0, true },
        { 95.0, false, 60.0, true },
        { 95.0, false, 65.0, true },
        { 95.0, false, 70.0, true },
        { 95.0, false, 75.0, true },
        { 95.0, false, 80.0, true },
        { 95.0, false, 85.0, true },
        { 95.0, false, 90.0, true },
        { 95.0, false, 95.0, false },
    };

    static constexpr TestData HighToLowSlew[] =
    {
        { 95.0, false, 95.0, false },
        { 5.0, true, 90.0, true },
        { 5.0, false, 85.0, true },
        { 5.0, false, 80.0, true },
        { 5.0, false, 75.0, true },
        { 5.0, false, 70.0, true },
        { 5.0, false, 65.0, true },
        { 5.0, false, 60.0, true },
        { 5.0, false, 55.0, true },
        { 5.0, false, 50.0, true },
        { 5.0, false, 45.0, true },
        { 5.0, false, 40.0, true },
        { 5.0, false, 35.0, true },
        { 5.0, false, 30.0, true },
        { 5.0, false, 25.0, true },
        { 5.0, false, 20.0, true },
        { 5.0, false, 15.0, true },
        { 5.0, false, 10.0, true },
        { 5.0, false, 5.0, false },
    };
};

TEST_F( TestRampedThrottleOutput, TestInitial )
{
    RampedThrottleOutput throttle;
    EXPECT_EQ( throttle.Value().Ideal, LinearThrottle{ PercentageUnipolar::Minimum } );
    EXPECT_FALSE( throttle.IsRamping() );
}

TEST_F( TestRampedThrottleOutput, TestNoSlewLimitParameter )
{
    RampedThrottleOutput throttle;

    // Negative Test: Expect a straight passthrough of the Limited demand, and no ramping, rather than the normal result
    for ( const auto [demand, _ignored, _ignored2, _ignored3] : LowToHighSlew )
    {
        const auto result = throttle.UpdateAndGetRampedValue( demand, true );
        EXPECT_EQ( demand.Limited(), result );
        EXPECT_EQ( false, throttle.IsRamping() );
    }
}

TEST_F( TestRampedThrottleOutput, TestOutOfRangeSlewLimitParameter )
{
    RampedThrottleOutput throttle;
    throttle.SetMaxRampTime( TimeInterval::NotFitted, UpdatePeriod );

    // Negative Test: Expect a straight passthrough of the Limited demand, and no ramping, rather than the normal result
    for ( const auto [demand, _ignored, _ignored2, _ignored3] : LowToHighSlew )
    {
        const auto result = throttle.UpdateAndGetRampedValue( demand, true );
        EXPECT_EQ( demand.Limited(), result );
        EXPECT_EQ( false, throttle.IsRamping() );
    }
}

TEST_F( TestRampedThrottleOutput, TestLowToHighSlew )
{
    RampedThrottleOutput throttle;
    throttle.SetMaxRampTime( MaximumRampTime, UpdatePeriod );

    for ( const auto [demand, applyRamp, expected, expectRamp] : LowToHighSlew )
    {
        const auto result = throttle.UpdateAndGetRampedValue( demand, applyRamp );
        EXPECT_EQ( expected, result );
        EXPECT_EQ( expectRamp, throttle.IsRamping() );
    }
}

TEST_F( TestRampedThrottleOutput, TestHighToLowSlew )
{
    RampedThrottleOutput throttle;
    throttle.SetMaxRampTime( MaximumRampTime, UpdatePeriod );

    for ( const auto [demand, applyRamp, expected, expectRamp] : HighToLowSlew )
    {
        const auto result = throttle.UpdateAndGetRampedValue( demand, applyRamp );
        EXPECT_EQ( expected, result );
        EXPECT_EQ( expectRamp, throttle.IsRamping() );
    }
}

TEST_F( TestRampedThrottleOutput, TestLowToHighSlewCancelOnDemandChange )
{
    RampedThrottleOutput throttle;
    throttle.SetMaxRampTime( MaximumRampTime, UpdatePeriod );

    static constexpr TestData LowToHighSlewInterrupted[] =
    {
        { 5.0, false, 5.0, false },
        { 95.0, true, 10.0, true },
        { 95.0, false, 15.0, true  },
        { 95.0, false, 20.0, true  },
        { 95.0, false, 25.0, true  },
        { 95.0, false, 30.0, true  },
        { 95.0, false, 35.0, true  },
        { 95.0, false, 40.0, true  },
        { 95.0, false, 45.0, true  },
        // Demand changes by more than 5%, will follow the slew for this update but will cancel it for the next one
        { 89.9, false, 50.0, false },
        // It now follows along immediately:
        { 10.0 },
        { 32.0 },
        { 51.0 },
        { 100.0 },
        { 77.0 },
        { 10.0 },
        { 0.0 },
        { 100.0 },
        { 0.0 },
        { 42.0 },
        { 0.0 },
    };

    for ( const auto [demand, applyRamp, expected, expectRamp] : LowToHighSlewInterrupted )
    {
        const auto result = throttle.UpdateAndGetRampedValue( demand, applyRamp );
        EXPECT_EQ( expected, result );
        EXPECT_EQ( expectRamp, throttle.IsRamping() );
    }
}

TEST_F( TestRampedThrottleOutput, TestHighToLowSlewCancelOnDemandChange )
{
    RampedThrottleOutput throttle;
    throttle.SetMaxRampTime( MaximumRampTime, UpdatePeriod );

    static constexpr TestData LowToHighSlewInterrupted[] =
    {
        { 95.0, false, 95.0, false },
        { 5.0, true, 90.0, true },
        { 5.0, false, 85.0, true  },
        { 5.0, false, 80.0, true  },
        { 5.0, false, 75.0, true  },
        { 5.0, false, 70.0, true  },
        { 5.0, false, 65.0, true  },
        { 5.0, false, 60.0, true  },
        { 5.0, false, 55.0, true  },
        // Demand changes by more than 5%, will follow the slew for this update but will cancel it for the next one
        { 10.1, false, 50.0, false },
        // It now follows along immediately:
        { 10.0 },
        { 32.0 },
        { 51.0 },
        { 100.0 },
        { 77.0 },
        { 10.0 },
        { 0.0 },
        { 100.0 },
        { 0.0 },
        { 42.0 },
        { 0.0 },
    };

    for ( const auto [demand, applyRamp, expected, expectRamp] : LowToHighSlewInterrupted )
    {
        const auto result = throttle.UpdateAndGetRampedValue( demand, applyRamp );
        EXPECT_EQ( expected, result );
        EXPECT_EQ( expectRamp, throttle.IsRamping() );
    }
}

TEST_F( TestRampedThrottleOutput, TestLowToHighSlewObeysLimitAndContinues )
{
    RampedThrottleOutput throttle;
    throttle.SetMaxRampTime( MaximumRampTime, UpdatePeriod );

    // The Limit introduced, relaxed and then removed effectively lengthens the duration of a Low to High slew due to a few details:
    // 1) The Limit must be obeyed
    // 2) The Limit does not cancel the slew
    // 3) The output continues from the Limit rather than jumping back up when the Limit is relaxed, and then removed
    // This does mean that a slew that is interruped by a limit repeatedly *may* take a very long time to complete.
    // The trade-off is that once a slew starts, there will *never* be a jump due to a limit change.
    // An alternative would be to introduce a time-limit (either the MaxRampTime, some derivative (eg 2x), or a new Parameter),
    // which would allow a slew to expire however would jump on the removal of a limit.
    // Another alternative would be to slew upward changes in Limits?
    static constexpr TestData LowToHighSlewWithLimitInterference[] =
    {
        { 5.0, false, 5.0, false },
        { 95.0, true, 10.0, true },
        { 95.0, false, 15.0, true },
        { 95.0, false, 20.0, true },
        { 95.0, false, 25.0, true },
        { 95.0, false, 30.0, true },
        { 95.0, 25.0, false, 25.0, true },
        { 95.0, 25.0, false, 25.0, true },
        { 95.0, 50.0, false, 30.0, true },
        { 95.0, 60.0, false, 35.0, true },
        { 95.0, false, 40.0, true },
        { 95.0, false, 45.0, true },
        { 95.0, false, 50.0, true },
        { 95.0, false, 55.0, true },
        { 95.0, false, 60.0, true },
        { 95.0, false, 65.0, true },
        { 95.0, false, 70.0, true },
        { 95.0, false, 75.0, true },
        { 95.0, false, 80.0, true },
        { 95.0, false, 85.0, true },
        { 95.0, false, 90.0, true },
        { 95.0, false, 95.0, false },
    };

    for ( const auto [demand, applyRamp, expected, expectRamp] : LowToHighSlewWithLimitInterference )
    {
        const auto result = throttle.UpdateAndGetRampedValue( demand, applyRamp );
        EXPECT_EQ( expected, result );
        EXPECT_EQ( expectRamp, throttle.IsRamping() );
    }
}

TEST_F( TestRampedThrottleOutput, TestHighToLowSlewObeysLimitAndContinues )
{
    RampedThrottleOutput throttle;
    throttle.SetMaxRampTime( MaximumRampTime, UpdatePeriod );

    // The Limit introduced, relaxed and then removed effectively shortens the duration of a High to Low slew due to a few details:
    // 1) The Limit must be obeyed
    // 2) The Limit does not cancel the slew
    // 3) The output continues from the Limit rather than jumping back up when the Limit is relaxed, and then removed
    static constexpr TestData HighToLowSlewWithLimitInterference[] =
    {
        { 95.0, false, 95.0, false },
        { 5.0, true, 90.0, true },
        { 5.0, false, 85.0, true },
        { 5.0, false, 80.0, true },
        { 5.0, false, 75.0, true },
        { 5.0, false, 70.0, true },
        { 5.0, 40.0, false, 40.0, true },
        { 5.0, 40.0, false, 35.0, true },
        { 5.0, 50.0, false, 30.0, true },
        { 5.0, 60.0, false, 25.0, true },
        { 5.0, false, 20.0, true },
        { 5.0, false, 15.0, true },
        { 5.0, false, 10.0, true },
        { 5.0, false, 5.0, false },
    };

    for ( const auto [demand, applyRamp, expected, expectRamp] : HighToLowSlewWithLimitInterference )
    {
        const auto result = throttle.UpdateAndGetRampedValue( demand, applyRamp );
        EXPECT_EQ( expected, result );
        EXPECT_EQ( expectRamp, throttle.IsRamping() );
    }
}

TEST_F( TestRampedThrottleOutput, TestStartRampFalseToTrueDoesRestart )
{
    RampedThrottleOutput throttle;
    throttle.SetMaxRampTime( MaximumRampTime, UpdatePeriod );

    static constexpr TestData HighToLowSlewWithRampRestart[] =
    {
        { 95.0, false, 95.0, false },
        { 5.0, true, 90.0, true },
        { 5.0, false, 85.0, true  },
        { 5.0, false, 80.0, true  },
        { 5.0, false, 75.0, true  },
        // Restart the ramp, but as it's a slew rate rather than a fixed time ramp the actual output doesn't change
        { 5.0, true, 70.0, true  },
        { 5.0, false, 65.0, true  },
        { 5.0, false, 60.0, true  },
        { 5.0, false, 55.0, true  },
        { 5.0, false, 50.0, true  },
        { 5.0, false, 45.0, true  },
        { 5.0, false, 40.0, true  },
        { 5.0, false, 35.0, true  },
        { 5.0, false, 30.0, true  },
        { 5.0, false, 25.0, true  },
        { 5.0, false, 20.0, true  },
        { 5.0, false, 15.0, true  },
        { 5.0, false, 10.0, true  },
        { 5.0, false, 5.0, false  },
    };

    for ( const auto [demand, applyRamp, expected, expectRamp] : HighToLowSlewWithRampRestart )
    {
        const auto result = throttle.UpdateAndGetRampedValue( demand, applyRamp );
        EXPECT_EQ( expected, result );
        EXPECT_EQ( expectRamp, throttle.IsRamping() );
    }
}

TEST_F( TestRampedThrottleOutput, TestStartRampRemainingTrueDoesNotRestart )
{
    RampedThrottleOutput throttle;
    throttle.SetMaxRampTime( MaximumRampTime, UpdatePeriod );

    static constexpr TestData HighToLowSlewInterruptedWithStartRampRemainingTrue[] =
    {
        { 95.0, false, 95.0, false },
        { 5.0, true, 90.0, true },
        { 5.0, true, 85.0, true  },
        { 5.0, true, 80.0, true  },
        { 5.0, true, 75.0, true  },
        { 5.0, true, 70.0, true  },
        { 5.0, true, 65.0, true  },
        { 5.0, true, 60.0, true  },
        { 5.0, true, 55.0, true  },
        // Demand changes by more than 5%, will follow the slew for this update but will cancel it for the next one
        { 10.1, true, 50.0, false },
        // It now follows along immediately:
        { 10.0, true, 10.0, false },
        { 32.0, true, 32.0, false },
        { 51.0, true, 51.0, false },
        { 100.0, true, 100.0, false },
        { 77.0, true, 77.0, false },
        { 10.0, true, 10.0, false },
        { 0.0 , true, 0.0, false },
        { 100.0 , true, 100.0, false },
        { 0.0, true, 0.0, false },
        { 42.0, true, 42.0, false },
        { 0.0, true, 0.0, false },
    };

    for ( const auto [demand, applyRamp, expected, expectRamp] : HighToLowSlewInterruptedWithStartRampRemainingTrue )
    {
        const auto result = throttle.UpdateAndGetRampedValue( demand, applyRamp );
        EXPECT_EQ( expected, result );
        EXPECT_EQ( expectRamp, throttle.IsRamping() );
    }
}


TEST_F( TestRampedThrottleOutput, TestStartRampFalseToTrueDoesRestartAfterInterruption )
{
    RampedThrottleOutput throttle;
    throttle.SetMaxRampTime( MaximumRampTime, UpdatePeriod );

    static constexpr TestData HighToLowSlewInterruptedWithRampRestart[] =
    {
        { 95.0, false, 95.0, false },
        { 5.0, true, 90.0, true },
        { 5.0, false, 85.0, true  },
        { 5.0, false, 80.0, true  },
        { 5.0, false, 75.0, true  },
        { 5.0, false, 70.0, true  },
        { 5.0, false, 65.0, true  },
        { 5.0, false, 60.0, true  },
        { 5.0, false, 55.0, true  },
        // Demand changes by more than 5%, will follow the slew for this update but will cancel it for the next one
        { 10.1, false, 50.0, false },
        // It now follows along immediately:
        { 10.0, false, 10.0, false },
        { 100.0, false, 100.0, false },
        { 42.0, false, 42.0, false },
        // Now start ramping again
        { 95.0, false, 95.0, false },
        { 5.0, true, 90.0, true },
        { 5.0, false, 85.0, true  },
        { 5.0, false, 80.0, true  },
        { 5.0, false, 75.0, true  },
        { 5.0, false, 70.0, true  },
        { 5.0, false, 65.0, true  },
        { 5.0, false, 60.0, true  },
        { 5.0, false, 55.0, true  },
        // the rest of the ramp is well covered by other tests...
    };

    for ( const auto [demand, applyRamp, expected, expectRamp] : HighToLowSlewInterruptedWithRampRestart )
    {
        const auto result = throttle.UpdateAndGetRampedValue( demand, applyRamp );
        EXPECT_EQ( expected, result );
        EXPECT_EQ( expectRamp, throttle.IsRamping() );
    }
}
