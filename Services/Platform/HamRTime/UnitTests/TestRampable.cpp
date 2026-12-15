/// Test the Rampable class.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "HamRTime/Patterns/Rampable.h"
#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Timing/SystemTick.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Timing;


// Local Functions

class TestRampable : public testing::Test
{
protected:
    template<typename T>
    class Ramped : public HamJet::RTE::Patterns::Rampable<T>
    {
    public:
        Ramped( T minimum, T maximum ) : Rampable<T>( minimum, maximum ) {}

        T Update( T current, T target, bool withRamp )
        {
            return Rampable<T>::Update( current, target, withRamp );
        }
    };

    using RampedInt32 = Ramped<int32_t>;
    using RampedUInt32 = Ramped<uint32_t>;
    using RampedInt16 = Ramped<int16_t>;
    using RampedUInt16 = Ramped<uint16_t>;
};

TEST_F( TestRampable, TestDefault )
{
    // Ensure a Rampable just passes values through by default since we haven't specified a ramp time
    RampedInt32 ramper( 0, 10000 );
    int32_t target;
    int32_t value;

    target = -5000;
    value = ramper.Update( 0, target, true );
    ASSERT_EQ( value, target );

    target = 0;
    value = ramper.Update( 0, target, true );
    ASSERT_EQ( value, target );

    target = 5000;
    value = ramper.Update( 0, target, true );
    ASSERT_EQ( value, target );
}

TEST_F( TestRampable, TestRampUp )
{
    RampedInt32 ramper( 0, 10000 );
    int32_t initial;
    int32_t target;
    int32_t value;

    initial = 2500;
    target = 7500;

    // The maxTime argument is the time to ramp the whole span, but we are only ramping half
    // So should hit target after 1000 ticks
    ramper.SetMaxRampTime( 2000 );

    // Start a ramp UP
    // First Update() should pick up the target but give value as initial
    value = ramper.Update( initial, target, true );
    ASSERT_EQ( value, initial );
    // Not actually ramping... yet...
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, ( ( target - initial ) * 20 / 100 ) + initial );
    // NOW we're ramping...
    EXPECT_TRUE( ramper.IsRamping() );

    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, ( ( target - initial ) * 70 / 100 ) + initial );

    MockSystemTick::Wait( 40 );
    value = ramper.Value();
    ASSERT_EQ( value, ( ( target - initial ) * 74 / 100 ) + initial );

    MockSystemTick::Wait( 260 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, target );
    // And we STAY ramping until we SAY we're done...
    EXPECT_TRUE( ramper.IsRamping() );

    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, target );
    EXPECT_TRUE( ramper.IsRamping() );

    MockSystemTick::Wait( 300 );
    ASSERT_EQ( ramper.Value(), target );
    EXPECT_TRUE( ramper.IsRamping() );

    value = ramper.Update( value, target, false );
    ASSERT_EQ( value, target );
    EXPECT_FALSE( ramper.IsRamping() );

}

TEST_F( TestRampable, TestRampDown )
{
    RampedInt32 ramper( 0, 10000 );
    int32_t initial = 6000;
    int32_t target = 4000;
    int32_t value;

    // Set ramp time
    ramper.SetMaxRampTime( 2000 );

    // Start a ramp DOWN
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( initial, target, true );
    ASSERT_EQ( value, initial );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp down in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, 5000 );

    MockSystemTick::Wait( 100 );
    value = ramper.Value();
    ASSERT_EQ( value, 4500 );

    MockSystemTick::Wait( 100 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, target );
    EXPECT_TRUE( ramper.IsRamping() );

    MockSystemTick::Wait( 260 );
    ASSERT_EQ( ramper.Value(), target );
}

TEST_F( TestRampable, TestOldError )
{
    RampedInt32 ramper( 0, 10000 );
    int32_t error = 10001;
    int32_t target = 2500;
    int32_t value;

    ramper.SetMaxRampTime( 2000 );

    // If initial position was in error when started, ramp should
    // pass original value through unchanged
    target = 2500;
    value = ramper.Update( error, target, true );
    ASSERT_EQ( value, 2500 );

    // Calling update now with 'value' will start a new ramp starting with 'value'
    MockSystemTick::Wait( 250 );
    target = 5000;
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, 2500 );

    // Next update should ramp
    MockSystemTick::Wait( 250 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, 3750 );
}

TEST_F( TestRampable, TestTargetError )
{

    RampedInt32 ramper( 0, 10000 );
    int32_t error = 10001;
    int32_t initial = 2500;
    int32_t target;
    int32_t value;

    ramper.SetMaxRampTime( 2000 );

    value = ramper.Update( initial, error, true );
    ASSERT_EQ( value, error );

    // If target position was in error when started, ramp should
    // pass value through unchanged
    target = 2500;
    value = ramper.Update( error, target, true );
    ASSERT_EQ( value, 2500 );

    // Check that a new ramp can be started by giving valid initial and target points
    MockSystemTick::Wait( 250 );
    target = 5000;
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, 2500 );

    MockSystemTick::Wait( 250 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, 3750 );
}

TEST_F( TestRampable, TestDemandError )
{
    // Same as RampUp, but a target error half way through the ramp should do NOTHING
    RampedInt32 ramper( 0, 10000 );
    int32_t error = 10001;
    int32_t initial = 2500;
    int32_t target = 7500;
    int32_t value;

    ramper.SetMaxRampTime( 2000 );

    value = ramper.Update( initial, target, true );
    ASSERT_EQ( value, initial );

    // Should ramp up in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, 3500 );

    MockSystemTick::Wait( 500 );
    // Inject an error - Ramp continues unabated
    value = ramper.Update( value, error, true );
    ASSERT_EQ( value, 6000 );
    MockSystemTick::Wait( 40 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, 6200 );
    MockSystemTick::Wait( 260 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, target );
    // Inject an error - Error now passed through
    value = ramper.Update( value, error, true );
    ASSERT_EQ( value, error );
}

TEST_F( TestRampable, TestRampTimes )
{
    // Different ramp times make ramp work quicker or more slower
    RampedInt32 ramper( 0, 10000 );
    int32_t initial = 2500;
    int32_t target = 7500;
    int32_t value;

    // Quick ramp time
    ramper.SetMaxRampTime( 200 );
    value = ramper.Update( initial, target, true );
    ASSERT_EQ( value, initial );
    EXPECT_FALSE( ramper.IsRamping() );
    MockSystemTick::Wait( 50 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, 5000 );
    EXPECT_TRUE( ramper.IsRamping() );
    MockSystemTick::Wait( 50 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, target );
    EXPECT_TRUE( ramper.IsRamping() );

    // Slow ramp time
    ramper.SetMaxRampTime( 20000 );
    value = ramper.Update( initial, target, true );
    ASSERT_EQ( value, initial );
    EXPECT_FALSE( ramper.IsRamping() );
    MockSystemTick::Wait( 5000 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, 5000 );
    EXPECT_TRUE( ramper.IsRamping() );

    // Zero ramp time, value should go straight there
    ramper.SetMaxRampTime( 0 );
    value = ramper.Update( initial, target, true );
    ASSERT_EQ( value, target );
    EXPECT_FALSE( ramper.IsRamping() );
}

TEST_F( TestRampable, TestReallyShort )
{
    // Start a ramp that will be shorter than 1 Tick and check that it still goes from 'initial' to 'target' and all
    // the state gets set right...
    RampedInt32 ramper( 0, 10000 );
    int32_t initial = 2498;
    int32_t target = 2500;
    int32_t value;
    // Quick ramp time
    ramper.SetMaxRampTime( 200 );

    // Value should go straight there after 1 Tick
    value = ramper.Update( initial, target, true );
    ASSERT_EQ( value, initial );
    EXPECT_FALSE( ramper.IsRamping() );
    MockSystemTick::Wait( 1 );
    value = ramper.Update( value, target, true );
    ASSERT_EQ( value, target );
    EXPECT_TRUE( ramper.IsRamping() );
}

TEST_F( TestRampable, TestBipolar )
{
    RampedInt32 ramper( -20000, 20000 );
    int32_t lowpoint = -10000;
    int32_t highpoint = 10000;
    int32_t value;

    // The maxTime argument is the time to ramp the whole span, but we are only ramping half
    // So should hit target after 1000 ticks
    ramper.SetMaxRampTime( 2000 );

    // Start a ramp UP
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 20 / 100 ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 70 / 100 ) + lowpoint );
    MockSystemTick::Wait( 40 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 74 / 100 ) + lowpoint );
    MockSystemTick::Wait( 260 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_TRUE( ramper.IsRamping() );

    // Start a ramp DOWN
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( highpoint, lowpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp down in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( lowpoint - highpoint ) * 20 / 100 ) + highpoint );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( lowpoint - highpoint ) * 70 / 100 ) + highpoint );
    EXPECT_TRUE( ramper.IsRamping() );
}

TEST_F( TestRampable, TestBIGBipolar )
{
    RampedInt32 ramper( -2'000'000'000, 2'000'000'000 );
    int32_t lowpoint = -2'000'000'000;
    int32_t highpoint = 2'000'000'000;
    int32_t value;

    // The maxTime argument is the time to ramp the whole span
    ramper.SetMaxRampTime( 2000 );

    // Start a ramp UP
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( (int64_t)highpoint - lowpoint ) * 200 / 2000 ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( (int64_t)highpoint - lowpoint ) * 700 / 2000 ) + lowpoint );
    MockSystemTick::Wait( 40 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( (int64_t)highpoint - lowpoint ) * 740 / 2000 ) + lowpoint );
    MockSystemTick::Wait( 260 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, 0 );
    MockSystemTick::Wait( 1000 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_TRUE( ramper.IsRamping() );

    // Start a ramp DOWN
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( highpoint, lowpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp down in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( (int64_t)lowpoint - highpoint ) * 200 / 2000 ) + highpoint );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( (int64_t)lowpoint - highpoint ) * 700 / 2000 ) + highpoint );
    EXPECT_TRUE( ramper.IsRamping() );
}

TEST_F( TestRampable, TestBipolar16Bit )
{
    RampedInt16 ramper( -20000, 20000 );
    int16_t lowpoint = -20000;
    int16_t highpoint = 20000;
    int16_t value;

    // The maxTime argument is the time to ramp the whole span
    ramper.SetMaxRampTime( 2000 );

    // Start a ramp UP
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 200 / 2000 ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 700 / 2000 ) + lowpoint );
    MockSystemTick::Wait( 40 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 740 / 2000 ) + lowpoint );
    MockSystemTick::Wait( 1260 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_TRUE( ramper.IsRamping() );

    // Start a ramp DOWN
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( highpoint, lowpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp down in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( lowpoint - highpoint ) * 200 / 2000 ) + highpoint );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( lowpoint - highpoint ) * 700 / 2000 ) + highpoint );
    EXPECT_TRUE( ramper.IsRamping() );
}

TEST_F( TestRampable, TestUnsigned16Bit )
{
    RampedUInt16 ramper( 0u, 60000u );
    uint16_t lowpoint = 20000u;
    uint16_t highpoint = 50000u;
    uint16_t value;

    // The maxTime argument is the time to ramp the whole span, but we are only ramping half
    // So should hit target after 1000 ticks
    ramper.SetMaxRampTime( 2000 );

    // Start a ramp UP
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 200 / 1000 ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 700 / 1000 ) + lowpoint );
    MockSystemTick::Wait( 40 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 740 / 1000 ) + lowpoint );
    MockSystemTick::Wait( 260 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_TRUE( ramper.IsRamping() );

    // Start a ramp DOWN
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( highpoint, lowpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp down in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( lowpoint - highpoint ) * 200 / 1000 ) + highpoint );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( lowpoint - highpoint ) * 700 / 1000 ) + highpoint );
    MockSystemTick::Wait( 40 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( lowpoint - highpoint ) * 740 / 1000 ) + highpoint );
    MockSystemTick::Wait( 260 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
}

TEST_F( TestRampable, TestUnsigned32Bit )
{
    RampedUInt32 ramper( 0, 4'200'000'000uL );
    uint32_t lowpoint = 3'580'000'000;
    uint32_t highpoint = 4'000'000'000;
    uint32_t value;

    // The maxTime argument is the time to ramp the whole span, but we are only ramping 1/10
    // So should hit target after 1000 ticks
    ramper.SetMaxRampTime( 10000 );

    // Start a ramp UP
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( (int64_t)highpoint - lowpoint ) * 200 / 1000 ) + lowpoint );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( (int64_t)highpoint - lowpoint ) * 700 / 1000 ) + lowpoint );
    MockSystemTick::Wait( 40 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( (int64_t)highpoint - lowpoint ) * 740 / 1000 ) + lowpoint );
    MockSystemTick::Wait( 260 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_TRUE( ramper.IsRamping() );

    // Start a ramp DOWN
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( highpoint, lowpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp down in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( (int64_t)lowpoint - highpoint ) * 200 / 1000 ) + highpoint );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( (int64_t)lowpoint - highpoint ) * 700 / 1000 ) + highpoint );
    MockSystemTick::Wait( 40 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, ( ( (int64_t)lowpoint - highpoint ) * 740 / 1000 ) + highpoint );
    MockSystemTick::Wait( 260 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
}

TEST_F( TestRampable, TestFollowUpPVNormal )
{
    // Test that a Ramp with a PV Follow-Up Threshold behaves exactly as one without when the PV follows up immediately

    RampedUInt16 ramper( 0u, 60'000u );
    uint16_t lowpoint = 20'000u;
    uint16_t highpoint = 50'000u;
    uint32_t totalTime = ( highpoint - lowpoint ) * 2000uL / 60'000u;
    uint16_t value;

    // The maxTime argument is the time to ramp the whole span, but we are only ramping half
    // So should hit target after 1000 ticks
    ramper.SetMaxRampTime( 2000uL );
    ramper.SetPVFollowUpChangeThreshold( 10uL );

    // Start a ramp UP
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 200 / totalTime ) + lowpoint );
    // This is still FALSE as we are currently on "Hold"...
    EXPECT_FALSE( ramper.IsRamping() );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 700 / totalTime ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
    MockSystemTick::Wait( 40 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 740 / totalTime ) + lowpoint );
    MockSystemTick::Wait( 260 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_TRUE( ramper.IsRamping() );

    // Start a ramp DOWN
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( highpoint, lowpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp down in proportion to (fake) time
    MockSystemTick::Wait( 200 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( highpoint -  lowpoint ) * 200 / totalTime );
    MockSystemTick::Wait( 500 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( highpoint -  lowpoint ) * 700 / totalTime );
    MockSystemTick::Wait( 40 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( highpoint -  lowpoint ) * 740 / totalTime );
    MockSystemTick::Wait( 260 );
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
}

TEST_F( TestRampable, TestFollowUpPVHold )
{
    // Test that a Ramp "Holds" at the correct Update() point until the PV is detected as moving ("following-up")

    RampedUInt16 ramper( 0u, 50'000u );
    uint16_t lowpoint = 5'000u;
    uint16_t highpoint = 45'000u;
    uint32_t totalTime = ( highpoint - lowpoint ) * 5000uL / 50'000u;
    uint16_t value;

    ramper.SetMaxRampTime( 5000uL );
    ramper.SetPVFollowUpChangeThreshold( 100uL );

    // Start a ramp UP
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time
    MockSystemTick::Wait( 100 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 100 / totalTime ) + lowpoint );
    // This is still FALSE as we are currently on "Hold"...
    EXPECT_FALSE( ramper.IsRamping() );

    // Current PV does not move - Ramp should return same value as before
    MockSystemTick::Wait( 100 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 100 / totalTime ) + lowpoint );

    // And again...
    MockSystemTick::Wait( 100 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 100 / totalTime ) + lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // And again...
    MockSystemTick::Wait( 100 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 100 / totalTime ) + lowpoint );

    // And again...
    MockSystemTick::Wait( 100 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 100 / totalTime ) + lowpoint );

    // NOW the PV moves, Ramp should continue unabated (even if the PV stops moving again OR goes bung)
    MockSystemTick::Wait( 100 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 200 / totalTime ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
    MockSystemTick::Wait( 100 );
    auto previousValue = value;
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 300 / totalTime ) + lowpoint );
    MockSystemTick::Wait( 100 );
    value = ramper.Update( previousValue, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 400 / totalTime ) + lowpoint );
    MockSystemTick::Wait( 100 );
    value = ramper.Update( 65'535u, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 500 / totalTime ) + lowpoint );
    previousValue = value;

    // Now Re-start a new ramp DOWN
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( value, lowpoint, true );
    ASSERT_EQ( value, previousValue );
    EXPECT_FALSE( ramper.IsRamping() );
    totalTime = ( previousValue - lowpoint ) * 5000uL / 50'000u;

    // Should ramp down in proportion to (fake) time
    MockSystemTick::Wait( 100 );
    value = ramper.Update( previousValue, lowpoint, true );
    ASSERT_EQ( value, previousValue - ( ( previousValue - lowpoint ) * 100 / totalTime ) );
    // This is still FALSE as we are currently on "Hold"...
    EXPECT_FALSE( ramper.IsRamping() );

    // Current PV does not move - Ramp should return same value as before
    MockSystemTick::Wait( 100 );
    value = ramper.Update( previousValue, lowpoint, true );
    ASSERT_EQ( value, previousValue - ( ( previousValue - lowpoint ) * 100 / totalTime ) );
    // And again...
    MockSystemTick::Wait( 100 );
    value = ramper.Update( previousValue, lowpoint, true );
    ASSERT_EQ( value, previousValue - ( ( previousValue - lowpoint ) * 100 / totalTime ) );
    EXPECT_FALSE( ramper.IsRamping() );

    // NOW the PV moves, Ramp should continue unabated
    MockSystemTick::Wait( 100 );
    value = ramper.Update( previousValue - 100, lowpoint, true );
    ASSERT_EQ( value, previousValue - ( ( previousValue - lowpoint ) * 200 / totalTime ) );
    EXPECT_TRUE( ramper.IsRamping() );
}

TEST_F( TestRampable, TestFollowUpPVDelayedHold )
{
    // Test that a Ramp "holds" at the first Update() point THAT CROSSES THE 'Hold' Boundary until the PV is detected as moving ("following-up")

    RampedUInt16 ramper( 0u, 50'000u );
    uint16_t lowpoint = 5'000u;
    uint16_t highpoint = 10'000u;
    uint32_t totalTime = ( highpoint - lowpoint ) * 5000uL / 50'000u;
    uint16_t value;

    ramper.SetMaxRampTime( 5000uL );
    ramper.SetPVFollowUpChangeThreshold( 1000uL );

    // Start a ramp UP
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time
    MockSystemTick::Wait( 25 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 25 / totalTime ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );

    // Current PV does not move - Ramp should continue to go UP until we reach > THRICE the PV Follow-Up Threshold...
    MockSystemTick::Wait( 25 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 50 / totalTime ) + lowpoint );
    // And again...
    MockSystemTick::Wait( 25 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 75 / totalTime ) + lowpoint );
    // And again - We are now EQUAL to the PV Follow-Up Threshold, but we need to go PAST THRICE...
    MockSystemTick::Wait( 25 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 100 / totalTime ) + lowpoint );
    MockSystemTick::Wait( 200 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 300 / totalTime ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
    // Last one...
    MockSystemTick::Wait( 25 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 325 / totalTime ) + lowpoint );
    // Now our ramped value "Holds"...
    EXPECT_FALSE( ramper.IsRamping() );

    MockSystemTick::Wait( 25 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 325 / totalTime ) + lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );
    MockSystemTick::Wait( 25 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 325 / totalTime ) + lowpoint );
    MockSystemTick::Wait( 25 );
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 325 / totalTime ) + lowpoint );

    // NOW the PV moves - but not enough
    MockSystemTick::Wait( 50 );
    value = ramper.Update( lowpoint + 500, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 325 / totalTime ) + lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );
    MockSystemTick::Wait( 50 );
    value = ramper.Update( lowpoint + 500, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 325 / totalTime ) + lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // NOW it goes all the way and we're OFF and RACING!
    MockSystemTick::Wait( 50 );
    value = ramper.Update( lowpoint + 1000, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 375 / totalTime ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
    MockSystemTick::Wait( 50 );
    value = ramper.Update( lowpoint + 1000, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 425 / totalTime ) + lowpoint );
}

TEST_F( TestRampable, TestFollowUpPVHoldsWithBungInput )
{
    // Test that a Ramp "Holds" at the first Update() point even with the PV bung

    RampedUInt16 ramper( 0u, 50'000u );
    uint16_t lowpoint = 5'000u;
    uint16_t highpoint = 45'000u;
    uint32_t totalTime = ( highpoint - lowpoint ) * 5000uL / 50'000u;
    uint16_t value;

    ramper.SetMaxRampTime( 5000uL );
    ramper.SetPVFollowUpChangeThreshold( 100uL );

    // Start a ramp UP
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( lowpoint, highpoint, true );
    ASSERT_EQ( value, lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time - even with bung input!
    MockSystemTick::Wait( 100 );
    value = ramper.Update( 65'535u, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 100 / totalTime ) + lowpoint );
    // This is still FALSE as we are currently on "Hold"...
    EXPECT_FALSE( ramper.IsRamping() );

    // Current PV does not move - Ramp should return same value as before - even with bung input!
    MockSystemTick::Wait( 100 );
    value = ramper.Update( 65'535u, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 100 / totalTime ) + lowpoint );

    // And again...
    MockSystemTick::Wait( 100 );
    value = ramper.Update( 65'535u, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 100 / totalTime ) + lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // NOW the PV comes valid and moves, Ramp should continue unabated
    MockSystemTick::Wait( 100 );
    value = ramper.Update( lowpoint + 100, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 200 / totalTime ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
    MockSystemTick::Wait( 100 );
    value = ramper.Update( value, highpoint, true );
    ASSERT_EQ( value, ( ( highpoint - lowpoint ) * 300 / totalTime ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );
}

TEST_F( TestRampable, TestFollowUpPVHoldsCorrectDirection )
{
    // Test that a Ramp "holds" at the first Update() point THAT CROSSES THE 'Hold' Boundary until the PV is detected as moving ("following-up")
    // IN THE CORRECT DIRECTION - movement in the other direction is ignored...

    RampedUInt16 ramper( 0u, 50'000u );
    uint16_t highpoint = 40'000u;
    uint16_t lowpoint = 20'000u;
    uint32_t totalTime = ( highpoint - lowpoint ) * 5000uL / 50'000u;
    uint16_t value;

    ramper.SetMaxRampTime( 5000uL );
    ramper.SetPVFollowUpChangeThreshold( 1000uL );

    // Start a ramp DOWN
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( highpoint, lowpoint, true );
    ASSERT_EQ( value, highpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time
    MockSystemTick::Wait( 25 );
    value = ramper.Update( highpoint + 100, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 25 / totalTime ) );
    EXPECT_TRUE( ramper.IsRamping() );

    // Current PV does not move - Ramp should continue to go DOWN until we reach the 'Hold' Point...
    // EVEN as the PV goes further UP and BEYOND the Threshold in the wrong direction
    MockSystemTick::Wait( 25 );
    value = ramper.Update( highpoint + 500, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 50 / totalTime ) );
    // And again...
    MockSystemTick::Wait( 25 );
    value = ramper.Update( highpoint + 1000, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 75 / totalTime ) );
    // And again - We are now EQUAL to THRICE the PV Follow-Up Threshold, but we need to go PAST that...
    MockSystemTick::Wait( 225 );
    value = ramper.Update( highpoint + 1500, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 300 / totalTime ) );
    EXPECT_TRUE( ramper.IsRamping() );
    // Last one...
    MockSystemTick::Wait( 25 );
    value = ramper.Update( highpoint + 1500, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 325 / totalTime ) );
    // Now our ramped value "Holds"...
    EXPECT_FALSE( ramper.IsRamping() );

    MockSystemTick::Wait( 25 );
    value = ramper.Update( highpoint + 1500, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 325 / totalTime ) );
    EXPECT_FALSE( ramper.IsRamping() );
    MockSystemTick::Wait( 25 );
    value = ramper.Update( highpoint + 1500, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 325 / totalTime ) );
    MockSystemTick::Wait( 25 );
    value = ramper.Update( highpoint + 1500, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 325 / totalTime ) );

    // NOW the PV moves down - but not enough
    MockSystemTick::Wait( 50 );
    value = ramper.Update( highpoint - 500, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 325 / totalTime ) );
    MockSystemTick::Wait( 50 );
    value = ramper.Update( highpoint - 999, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 325 / totalTime ) );

    // NOW it goes all the way and we're OFF and RACING!
    MockSystemTick::Wait( 50 );
    value = ramper.Update( highpoint - 1000, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 375 / totalTime ) );
    EXPECT_TRUE( ramper.IsRamping() );
    MockSystemTick::Wait( 50 );
    value = ramper.Update( highpoint - 1010, lowpoint, true );
    ASSERT_EQ( value, highpoint - ( ( highpoint - lowpoint ) * 425 / totalTime ) );
    EXPECT_TRUE( ramper.IsRamping() );
}

TEST_F( TestRampable, TestFollowUpPVWithTinyRamp )
{
    // Test that a Ramp of less than the 'Hold' Point still works like a Ramp

    RampedUInt16 ramper( 0u, 50'000u );
    uint16_t lowpoint = 40'000u;
    uint16_t highpoint = 40'500u;
    uint32_t totalTime = ( highpoint - lowpoint ) * 5000uL / 50'000u;
    uint16_t value;

    ramper.SetMaxRampTime( 5000uL );
    ramper.SetPVFollowUpChangeThreshold( 1000uL );

    // Start a ramp UP
    // First Update() should pick up the target but leave value unchanged
    value = ramper.Update( lowpoint, highpoint, true );
    EXPECT_EQ( value, lowpoint );
    EXPECT_FALSE( ramper.IsRamping() );

    // Should ramp up in proportion to (fake) time - even without moving, and even with small changes in target
    MockSystemTick::Wait( 10 );
    value = ramper.Update( lowpoint, highpoint - 10, true );
    EXPECT_EQ( value, ( ( highpoint - lowpoint ) * 10 / totalTime ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );

    MockSystemTick::Wait( 30 );
    value = ramper.Update( lowpoint, highpoint + 10, true );
    EXPECT_EQ( value, ( ( highpoint - lowpoint ) * 40 / totalTime ) + lowpoint );
    EXPECT_TRUE( ramper.IsRamping() );

    // Ramp completes - follow-up is assumed
    MockSystemTick::Wait( 10 );
    value = ramper.Update( lowpoint, highpoint + 10, true );
    EXPECT_EQ( value, highpoint );
    EXPECT_TRUE( ramper.IsRamping() );
    // So from now, small changes in target are passed through as the Ramp has completed
    MockSystemTick::Wait( 10 );
    value = ramper.Update( lowpoint, highpoint + 10, true );
    EXPECT_EQ( value, highpoint + 10 );
    EXPECT_TRUE( ramper.IsRamping() );
    MockSystemTick::Wait( 10 );
    value = ramper.Update( lowpoint, highpoint - 10, true );
    EXPECT_EQ( value, highpoint - 10 );
    EXPECT_TRUE( ramper.IsRamping() );
}
