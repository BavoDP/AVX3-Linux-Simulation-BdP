/// Test the ADC-based Rate-Of-Change Axis class
///

// Includes

#include "gtest/gtest.h"

#include "RateOfChangeAxis.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace AVX3;



class TestRateOfChangeAxis : public testing::Test
{
public:
    static constexpr int OneFullRatePeriodOfUpdates = RateOfChangeAxis::_OneFullRatePeriodOfUpdates;

protected:
    static Axis _rootAxis;
};

Axis TestRateOfChangeAxis::_rootAxis;


TEST_F( TestRateOfChangeAxis, TestDefaultDoesntWork )
{
    RateOfChangeAxis axis;

    EXPECT_EQ( axis.Value, SignalBipolar::Values::NotFitted );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, false );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );

    axis.Update();

    EXPECT_EQ( axis.Value, SignalBipolar::Values::NotFitted );
    EXPECT_EQ( axis.Fault, true );
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );
}

TEST_F( TestRateOfChangeAxis, TestBasicNoMovement )
{
    RateOfChangeAxis axis( _rootAxis );
    _rootAxis.Field = FieldValue::FromConstant( FieldValue::Maximum / 2 );

    EXPECT_EQ( axis.Value, SignalBipolar::Values::NotFitted );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, false );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );

    axis.Update();

    EXPECT_EQ( axis.Value, 0 );
    EXPECT_EQ( axis.Fault, false );
    // First valid Update is a 'Change'
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );

    for ( int i = 0; i < OneFullRatePeriodOfUpdates; i++ )
    {
        axis.Update();
    }

    EXPECT_EQ( axis.Value, 0 );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, true );

    axis.AcknowledgeChanged();

    EXPECT_EQ( axis.Value, 0 );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, false );

    axis.Update();

    EXPECT_EQ( axis.Value, 0 );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, false );
}

TEST_F( TestRateOfChangeAxis, TestBasicMovement )
{
    RateOfChangeAxis axis( _rootAxis );
    _rootAxis.Field = FieldValue::FromConstant( FieldValue::Maximum / 2 );

    // Counts as the first reading - which is also a Change...
    axis.Update();
    // Artificially clear this just to make sure the rest works OK...
    axis.Changed = false;

    // Go up 5% of Span in one Tick - this equates to +50% over the Rate Period in Signal Bipolar terms
    _rootAxis.Field = _rootAxis.Field + FieldValue::FromConstant( FieldValue::Maximum * 5L / 100L );
    axis.Update();

    // Allow a bit for the integer maths...
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( 50 ), 3 );
    EXPECT_EQ( axis.Fault, false );
    // Not a full 'Rate Period' yet, so we don't mark it as Changed
    EXPECT_EQ( axis.Changed, false );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );

    // Stay in the same place for another Tick...
    axis.Update();
    // Now becomes half that change...
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( 25 ), 3 );
    // Not a full 'Rate Period' yet, so we don't mark it as Changed
    EXPECT_EQ( axis.Changed, false );

    // Stay in the same place for a full 'Rate Period' worth of Ticks...
    for ( int i = 0; i < ( OneFullRatePeriodOfUpdates - 2 ); i++ )
    {
        axis.Update();
    }
    // Now equates to a +5% change
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( 5 ), 3 );
    EXPECT_EQ( axis.Changed, true );

    axis.AcknowledgeChanged();
    EXPECT_EQ( axis.Value, 0 );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, false );

    // Go down 1% in 10 Ticks - which equates to -10% change
    _rootAxis.Field = _rootAxis.Field - FieldValue::FromConstant( FieldValue::Maximum * 1L / 100L );
    axis.Update();
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( -10 ), 3 );
    // Not a full 'Rate Period' yet since last reported, so we don't mark it as Changed
    EXPECT_EQ( axis.Changed, false );

    for ( int i = 0; i < ( OneFullRatePeriodOfUpdates - 1 ); i++ )
    {
        _rootAxis.Field = _rootAxis.Field - FieldValue::FromConstant( FieldValue::Maximum * 1L / 100L );
        axis.Update();
    }
    // Now equates to a -10% change
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( -10 ), 3 );
    EXPECT_EQ( axis.Changed, true );

    axis.AcknowledgeChanged();
    EXPECT_EQ( axis.Value, 0 );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, false );
}

TEST_F( TestRateOfChangeAxis, TestSporadicRootAxisErrors )
{
    RateOfChangeAxis axis( _rootAxis );
    _rootAxis.Field = FieldValue::FromConstant( FieldValue::Maximum / 2 );

    // Counts as the first reading - which is also a Change...
    axis.Update();
    axis.AcknowledgeChanged();

    // Go down 1% in 10 Ticks - which equates to -10% change - but with sporadic ADC Failures
    _rootAxis.Field = _rootAxis.Field - FieldValue::FromConstant( FieldValue::Maximum * 1L / 100L );
    axis.Update();
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( -10 ), 3 );
    // Not a full 'Rate Period' yet since last reported, so we don't mark it as Changed
    EXPECT_EQ( axis.Changed, false );

    for ( int i = 0; i < ( OneFullRatePeriodOfUpdates - 1 ); i++ )
    {
        _rootAxis.Field = _rootAxis.Field - FieldValue::FromConstant( FieldValue::Maximum * 1L / 100L );
        // Make the odd 'i's fail... we need the last one to succeed to get the full -10%
        _rootAxis.Fault = ( (i % 2) != 0 );
        axis.Update();
    }
    // Now equates to a -10% change
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( -10 ), 3 );
    EXPECT_EQ( axis.Changed, true );
    // Not considered Faulty
    EXPECT_EQ( axis.Fault, false );

    axis.AcknowledgeChanged();
    EXPECT_EQ( axis.Value, 0 );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, false );
}

TEST_F( TestRateOfChangeAxis, TestCompleteRootAxisFailure )
{
    RateOfChangeAxis axis( _rootAxis );
    _rootAxis.Field = FieldValue::FromConstant( FieldValue::Maximum / 2 );

    // Counts as the first reading - which is also a Change...
    axis.Update();
    axis.AcknowledgeChanged();

    // Go up 20% over 10 Ticks
    _rootAxis.Field = _rootAxis.Field + FieldValue::FromConstant( FieldValue::Maximum * 20L / 100L );
    for ( int i = 0; i < ( OneFullRatePeriodOfUpdates - 1 ); i++ )
    {
        axis.Update();
    }
    _rootAxis.Fault = true;
    axis.Update();
    // Equates to a +20% change
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( 20 ), 3 );
    // Not a full 'Rate Period' yet since last reported, so we don't mark it as Changed
    EXPECT_EQ( axis.Changed, false );
    // No Fault yet
    EXPECT_EQ( axis.Fault, false );

    for ( int i = 0; i < ( OneFullRatePeriodOfUpdates - 1 ); i++ )
    {
        axis.Update();
        EXPECT_EQ( axis.Fault, false );
        EXPECT_TRUE( IsInRange( axis.Value ) );
    }
    // This one's the charm!
    axis.Update();
    EXPECT_EQ( axis.Fault, true );
    EXPECT_EQ( axis.Value, SignalBipolar::Error );

    axis.AcknowledgeChanged();
    // Still Faulty - until we get a good reading...
    EXPECT_EQ( axis.Value, SignalBipolar::Error );
    EXPECT_EQ( axis.Fault, true );
    EXPECT_EQ( axis.Changed, false );

    _rootAxis.Fault = false;
    axis.Update();
    EXPECT_EQ( axis.Fault, false );
    // Clearing the Fault counts as 'Changed'
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.Value, SignalBipolar::FromConstant( 0 ) );
}

TEST_F( TestRateOfChangeAxis, TestLongSlowMovement )
{
    RateOfChangeAxis axis( _rootAxis );
    _rootAxis.Field = FieldValue::FromConstant( FieldValue::Maximum / 2 );

    // Counts as the first reading - which is also a Change...
    axis.Update();
    axis.AcknowledgeChanged();

    // Go up just under 0.01% of Span (thanks to integer maths) every Tick for 1 second - total of circa 0.9%.
    // Not enough to trigger 'Changed', but is it still tracked correctly?
    const auto delta = FieldValue::Maximum / 10000L;

    for ( int i = 0; i < ( 1000 / RateOfChangeAxis::UpdatePeriod ); i++ )
    {
        _rootAxis.Field = _rootAxis.Field + delta;
        axis.Update();
        EXPECT_EQ( axis.Fault, false );
        EXPECT_EQ( axis.Changed, false );
        EXPECT_TRUE( IsInRange( axis.Value ) );
    }
    // 0.01% every 10 ms = 0.1% every 100 ms
    // Allow a bit for the integer maths...
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( 0.1 ), 2 );

    axis.AcknowledgeChanged();
    EXPECT_EQ( axis.Value, 0 );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, false );
}

TEST_F( TestRateOfChangeAxis, TestThresholdRateOfChange )
{
    RateOfChangeAxis axis( _rootAxis );
    _rootAxis.Field = FieldValue::FromConstant( FieldValue::Maximum / 2 );

    // Counts as the first reading - which is also a Change...
    axis.Update();
    axis.AcknowledgeChanged();

    // 0.1% per tick ( 10ms ) over 100ms = 1% over 100ms = 1% rate of change
    // Add a bit more thanks to integer maths.
    const auto pointOnePercentdelta = ( FieldValue::Maximum / 1000L ) + 1;
    for ( int i = 0; i < ( OneFullRatePeriodOfUpdates - 1 ); i++ )
    {
        _rootAxis.Field = _rootAxis.Field + pointOnePercentdelta;
        axis.Update();
        EXPECT_EQ( axis.Fault, false );
        EXPECT_EQ( axis.Changed, false );
        EXPECT_TRUE( IsInRange( axis.Value ) );
    }

    _rootAxis.Field = _rootAxis.Field + pointOnePercentdelta;
    axis.Update();
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( 1 ), 1 );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, true );
}