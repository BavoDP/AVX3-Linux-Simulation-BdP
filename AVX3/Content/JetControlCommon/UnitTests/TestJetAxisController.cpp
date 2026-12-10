/// Test the JetAxisController class. Imported from bA2
///
/// @file   TestJetAxisController.cpp
/// @date   27/05/2016
///

// Includes
#include <gtest/gtest.h>

#include "JetAxisController.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


// Types

class TestJetAxisController : public testing::Test
{
protected:
    void Init( JetAxisController& controller )
    {
        controller.SetSolenoidPolarityInversion( Discrete::Off );

        // Kp set such that an error of 1.0 yields 10Amps of demanded current
        controller.Kp = 10 * Gain::Scale;
        // Set Kd to 0 to eliminate the derivative term
        controller.Kd = 0;
        // Set Imax to 2Amps
        controller.Imax = 2 * Current::Scale;
        // Setup 0Amp dead-band for the valves
        controller.Ithreshold = 0;
        controller.PlusIdeadband = 0;
        controller.MinusIdeadband = 0;
        // Enable the controller

        controller.Start();
    }

    void CheckDrive( const JetAxisController &controller, const Current drive, bool isPlus, const uint8_t delta = 1 )
    {
        if ( isPlus )
        {
            ASSERT_NEAR( MockHAL::ConstantCurrents[_CurrentPlusChannel], drive, delta );
            ASSERT_NEAR( MockHAL::ConstantCurrents[_CurrentMinusChannel], 0, 1 );
        }
        else
        {
            ASSERT_NEAR( MockHAL::ConstantCurrents[_CurrentPlusChannel], 0, 1 );
            ASSERT_NEAR( MockHAL::ConstantCurrents[_CurrentMinusChannel], drive, delta );
        }
    }

    static constexpr HamJet::Drivers::HWMap::ConstantCurrentChannel _CurrentPlusChannel { 0 };
    static constexpr HamJet::Drivers::HWMap::ConstantCurrentChannel _CurrentMinusChannel { 1 };
};


// Local Functions

TEST_F( TestJetAxisController, TestPID )
{
    JetAxisController controller( 10, _CurrentPlusChannel, _CurrentMinusChannel );
    Position SP = (int32_t)( 0.5 * Position::Scale );
    Position PV;

    // Initialise controller at mid position
    Init( controller );
    // Set Imax to 10Amps
    controller.Imax = 10 * Current::Scale;

    // Set up a 10% error and see that we get the right drive
    PV = SP - (int32_t)( 0.1 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, Current::Scale, true, 1 );

    // PV to the other side
    PV = SP + (int32_t)( 0.1 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, Current::Scale, false, 1 );

    // Set SP to lowest value and PV to highest (5% beyond nominal maximum)
    SP = 0;
    PV = (int32_t)( 1.05 * Position::Scale );

    // 105%  difference, SP lower than PV.  Drive should be -10.5 A.
    // Clips at -10.
    controller.Step( SP, PV );
    CheckDrive( controller, 10 * Current::Scale, false, 1 );

    controller.Imax = 20 * Current::Scale;
    // drive should now not be clamped
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( 10.5 * Current::Scale ), false, 1 );

    // Develop 0 A with a 0% difference
    PV = SP;
    controller.Step( SP, PV );
    CheckDrive( controller, 0, true, 1 );

    // Bring Kp down and try some other points
    controller.Kp = 5 * Gain::Scale;
    SP = (uint32_t)( 0.2 * Position::Scale );
    PV = (uint32_t)( SP + 0.6 * Position::Scale );
    controller.Step( SP, PV );
    // -60% error with Kp giving 5Amps @ 100% error
    // we should have 0.6*5Amps drive
    CheckDrive( controller, 3 * Current::Scale, false, 1 );

    PV = SP + (uint32_t)( 0.01 * Position::Scale );
    controller.Step( SP, PV );
    // -1% error, should give us -50mA drive
    CheckDrive( controller, ( Current::BaseT )( 0.05*Current::Scale ), false, 1 );
}

TEST_F( TestJetAxisController, TestArithmeticOverflow )
{
    // ensure that settings and parameter values at their limits
    // do not cause arithmetic overflow and yield strange results

    JetAxisController controller( 10, _CurrentPlusChannel, _CurrentMinusChannel );

    // Initialise controller at mid position
    Init( controller );

    // Kp set to maximum
    controller.Kp = Gain::Maximum;
    // kd Set to maximum
    controller.Kd = Gain::Maximum;
    // Set Imax to 20Amps
    controller.Imax = 20 * Current::Scale;

    // Settle the controller at the 0 position
    for ( uint_fast8_t i = 0; i < 20; i++ )
    {
        controller.Step( 0, 0, true );
    }

    // step change in SP, with a maximum disturbance of PV
    controller.Step( Position::Scale, -10000, false );
    ASSERT_LE( MockHAL::ConstantCurrents[_CurrentPlusChannel], controller.Imax );
    ASSERT_LE( MockHAL::ConstantCurrents[_CurrentMinusChannel], controller.Imax );

    // step along a bit more so that the derivative filter has chance to react
    // we should see +ve drive up to Imax
    // we should never see -ve drive
    int32_t maxSPIplus = 0;
    int32_t maxSPIminus = 0;
    for ( uint_fast8_t i = 0; i < 20; i++ )
    {
        controller.Step( Position::Scale, -10000, false );
        if ( maxSPIplus < MockHAL::ConstantCurrents[_CurrentPlusChannel] )
        {
            maxSPIplus = MockHAL::ConstantCurrents[_CurrentPlusChannel];
        }
        if ( maxSPIminus < MockHAL::ConstantCurrents[_CurrentMinusChannel] )
        {
            maxSPIminus = MockHAL::ConstantCurrents[_CurrentMinusChannel];
        }
    }
    // should have achieved maximum drive and not exceeded it
    ASSERT_EQ( maxSPIplus, controller.Imax );
    // should never have seen -ve drive
    // PENDING:(NE) - This *does* happen. Every few cycles we get drive=-6999.
    // This value comes up a lot because the derivative term gets clamped to Imax,
    // and the proportional terms is always the same (for this setup).
    // I've double checked all the arithmetic with python (infinite width integers)
    // and get the same result - it's a feature of the PID algorithm and derivative filter.
    ASSERT_EQ( maxSPIminus, 0 );
}

TEST_F( TestJetAxisController, TestImax )
{
    // Test that Imax limits the maximum current
    JetAxisController controller( 10, _CurrentPlusChannel, _CurrentMinusChannel );
    Position SP = (int32_t)( 0.5 * Position::Scale );
    Position PV = SP;

    // Initialise controller Kp(10Amps), Kd(0Amps), Imax(2Amps)
    Init( controller );
    controller.Step( SP, PV );

    // Gain is 10 Amps on 100% error
    // Kd is set to 0 so does not have an effect
    // We should develop 2 A on a 20% error

    /// Check less than 20% +ve error (19%)
    PV = SP - (int32_t)( 0.19 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( 1.9*Current::Scale ), true, 1 );

    /// Check exactly 20% +ve error
    PV = SP - (int32_t)( 0.20 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( 2.0*Current::Scale ), true, 1 );

    /// Check more than 20% +ve error (21%), current should clamp to Imax
    PV = SP - (int32_t)( 0.21 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( 2.0*Current::Scale ), true, 1 );

    /// Check less than 20% -ve error (-19%)
    PV = SP + (int32_t)( 0.19 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( 1.9*Current::Scale ), false, 1 );

    /// Check exactly 20% -ve error (-20%)
    PV = SP + (int32_t)( 0.20 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( 2.0*Current::Scale ), false, 1 );

    /// Check more than 20% -ve error (-21%), current should clamp to Imax
    PV = SP + (int32_t)( 0.21 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( 2.0*Current::Scale ), false, 1 );
}

TEST_F( TestJetAxisController, TestDeadbandEliminator )
{
    JetAxisController controller( 10, _CurrentPlusChannel, _CurrentMinusChannel );
    Position SP = (int32_t)( 0.5 * Position::Scale );
    Position PV = SP;

    // Initialise controller Kp(10Amps), Kd(0Amps), Imax(2Amps)
    Init( controller );

    // Set up dead-bands of 0.2 Amps with no threshold
    controller.PlusIdeadband = ( Current::BaseT )( 0.2 * Current::Scale );
    controller.MinusIdeadband = ( Current::BaseT )( 0.2 * Current::Scale );

    // Right on gives zero drive
    controller.Step( SP, PV );
    CheckDrive( controller, 0, true, 1 );

    // +1% error gives 0.1Amps (from Kp) + 0.2Amps dead-band elimination
    PV = SP - (uint32_t)( 0.01 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( ( +0.1 + 0.2 )*Current::Scale ), true, 1 );

    // -1% error gives the same current but in the opposite direction
    PV = SP + (uint32_t)( 0.01 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( ( 0.1 + 0.2 )*Current::Scale ), false, 1 );
}

TEST_F( TestJetAxisController, TestDeadbandEliminatorWithThreshold )
{
    JetAxisController controller( 10, _CurrentPlusChannel, _CurrentMinusChannel );
    Position SP = (int32_t)( 0.5 * Position::Scale );
    Position PV = SP;

    // Initialise controller Kp(10Amps), Kd(0Amps), Imax(2Amps)
    Init( controller );

    // Set up dead-bands of 0.3 Amps with 0.2 A Threshold
    controller.PlusIdeadband = ( Current::BaseT )( 0.3 * Current::Scale );
    controller.MinusIdeadband = ( Current::BaseT )( 0.3 * Current::Scale );
    controller.Ithreshold = ( Current::BaseT )( 0.2 * Current::Scale );

    // Right on gives zero drive
    controller.Step( SP, PV );
    CheckDrive( controller, 0, true, 1 );

    // +1% error gives 0.1Amps (from Kp) => 0 Amps (within Threshold)
    PV = SP - (uint32_t)( 0.01 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( 0 ), true, 1 );

    // +2% error gives 0.2Amps (from Kp) => 0 Amps (within Threshold)
    PV = SP - (uint32_t)( 0.02 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( 0 ), true, 1 );

    // +3% error gives 0.3Amps (from Kp) => 0.1 + 0.3Amps dead-band elimination
    PV = SP - (uint32_t)( 0.03 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( ( +0.1 + 0.3 )*Current::Scale ), true, 1 );

    // -3% error gives the same current but in the opposite direction
    PV = SP + (uint32_t)( 0.03 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( ( 0.1 + 0.3 )*Current::Scale ), false, 1 );
}

TEST_F( TestJetAxisController, TestNegativePV )
{
    // The PV can go negative if the limits have changed or the axis overshoots
    JetAxisController controller( 10, _CurrentPlusChannel, _CurrentMinusChannel );
    Position SP;
    Position PV;

    // Initialise controller Kp(10Amps), Kd(0Amps), Imax(2Amps)
    Init( controller );

    // PV 10% out of range below the minimum SP (still valid as far as the controller is concerned)
    SP = 0;
    PV = SP - (int32_t)( 0.1 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( 1.0*Current::Scale ), true, 1 );

    // PV 20% out of range below the minimum SP (still valid as far as the controller is concerned)
    SP = 0;
    PV = SP - (int32_t)( 0.2 * Position::Scale );
    controller.Step( SP, PV );
    CheckDrive( controller, ( Current::BaseT )( 2.0*Current::Scale ), true, 1 );
}

TEST_F( TestJetAxisController, TestSlewRateLimiter )
{
    // Test that Islewlimit limits the maximum change of current
    JetAxisController controller( 10, _CurrentPlusChannel, _CurrentMinusChannel );
    Position SP = (int32_t)( 0.5 * Position::Scale );
    Position PV = SP;

    // Initialise controller Kp(10Amps), Kd(0Amps), Imax(2Amps)
    Init( controller );
    controller.Step( SP, PV );

    // Gain is 10 Amps on 100% error - We should develop 2 A on a 20% error
    // Limit to 0.2 A per Step
    controller.IslewLimit = (Current::BaseT)( 0.2 * Current::Scale );
    // With dead-bands of 1.0 A and 1.1 A
    controller.PlusIdeadband = (Current::BaseT)( 1.0 * Current::Scale );
    controller.MinusIdeadband = (Current::BaseT)( 1.1 * Current::Scale );

    // Induce 20% +ve error
    PV = SP - (int32_t)( 0.20 * Position::Scale );
    controller.Step( SP, PV );
    // Should jump to eliminate dead-band
    CheckDrive( controller, (Current::BaseT)( 1.0 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // Should jump up by Slew Limit
    CheckDrive( controller, (Current::BaseT)( 1.2 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // And again...
    CheckDrive( controller, (Current::BaseT)( 1.4 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // And again...
    CheckDrive( controller, (Current::BaseT)( 1.6*Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // And again...
    CheckDrive( controller, (Current::BaseT)( 1.8 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // And once more...
    CheckDrive( controller, (Current::BaseT)( 2.0 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // And should cap at Imax...
    CheckDrive( controller, (Current::BaseT)( 2.0 * Current::Scale ), true, 1 );

    // Switch to 20% -ve error
    PV = SP - (int32_t)( -0.20 * Position::Scale );
    controller.Step( SP, PV );
    // Should incur first decrement
    CheckDrive( controller, (Current::BaseT)( 1.8 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // Should jump down by Slew Limit
    CheckDrive( controller, (Current::BaseT)( 1.6 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // And again...
    CheckDrive( controller, (Current::BaseT)( 1.4 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // And again...
    CheckDrive( controller, (Current::BaseT)( 1.2 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // And again...
    CheckDrive( controller, (Current::BaseT)( 1.0 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // And once more...
    CheckDrive( controller, (Current::BaseT)( 0.8 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // Should switch to opposite dead-band
    CheckDrive( controller, (Current::BaseT)( 1.1 * Current::Scale ), false, 1 );
    controller.Step( SP, PV );
    // Should jump by Slew Limit
    CheckDrive( controller, (Current::BaseT)( 1.3 * Current::Scale ), false, 1 );

    // Switch back to 20% +ve error
    PV = SP - (int32_t)( 0.20 * Position::Scale );
    controller.Step( SP, PV );
    // Should incur a decrement from where we were
    CheckDrive( controller, (Current::BaseT)( 1.1 * Current::Scale ), false, 1 );
}


TEST_F( TestJetAxisController, TestOverride )
{
    // Test that we can override the current AND Islewlimit will still limit the maximum change of current
    JetAxisController controller( 10, _CurrentPlusChannel, _CurrentMinusChannel );
    Position SP = (int32_t)( 0.5 * Position::Scale );
    Position PV = SP;

    // Initialise controller Kp(10Amps), Kd(0Amps), Imax(2Amps)
    Init( controller );
    controller.Step( SP, PV );

    // Set Imax to 10Amps
    controller.Imax = 10 * Current::Scale;
    // Limit to 0.2 A per Step
    controller.IslewLimit = (Current::BaseT)( 0.2 * Current::Scale );
    // With dead-bands of 1.0 A and 1.1 A
    controller.PlusIdeadband = (Current::BaseT)( 1.0 * Current::Scale );
    controller.MinusIdeadband = (Current::BaseT)( 1.1 * Current::Scale );

    // Override to 1.9 A (10% of 1.0 - 10.0)
    controller.Override( Convert::ConstantTo<PercentageShortBipolar>( 10 ) );
    controller.Step( SP, PV );
    // Should jump to eliminate dead-band
    CheckDrive( controller, (Current::BaseT)( 1.0 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    // Should jump up by Slew Limit
    CheckDrive( controller, (Current::BaseT)( 1.2 * Current::Scale ), true, 1 );
    // Should eventually get to 1.9 A (10% of 1.0 - 10.0)
    for ( int i = 0; i < 5; i++ )
    {
        controller.Step( SP, PV );
    }
    CheckDrive( controller, (Current::BaseT)( 1.9 * Current::Scale ), true, 1 );

    // Induce 50% +ve error
    PV = SP - (int32_t)( 0.50 * Position::Scale );
    controller.Step( SP, PV );
    // Should have no effect
    CheckDrive( controller, (Current::BaseT)( 1.9 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    CheckDrive( controller, (Current::BaseT)( 1.9 * Current::Scale ), true, 1 );

    // Override back to 0 A
    controller.Override( Convert::ConstantTo<PercentageShortBipolar>( 0 ) );
    controller.Step( SP, PV );
    // Should jump down by Slew Limit
    CheckDrive( controller, (Current::BaseT)( 1.7 * Current::Scale ), true, 1 );
    // Should eventually get to 0 A - REGARDLESS of 50% +ve error
    for ( int i = 0; i < 6; i++ )
    {
        controller.Step( SP, PV );
    }
    CheckDrive( controller, (Current::BaseT)( 0 ), true, 1 );

    // Override to -5.55 A (50% of 1.1 - 10.0)
    controller.Override( Convert::ConstantTo<PercentageShortBipolar>( -50 ) );
    controller.Step( SP, PV );
    // Should jump to eliminate dead-band
    CheckDrive( controller, (Current::BaseT)( 1.1 * Current::Scale ), false, 1 );
    controller.Step( SP, PV );
    // Should jump up by Slew Limit
    CheckDrive( controller, (Current::BaseT)( 1.3 * Current::Scale ), false, 1 );
    // Should eventually get to -5.55 A (50% of 1.1 - 10.0)
    for ( int i = 0; i < 30; i++ )
    {
        controller.Step( SP, PV );
    }
    CheckDrive( controller, (Current::BaseT)( 5.55 * Current::Scale ), false, 1 );

    // Now shut it off...
    controller.Override( PercentageShortBipolar::NotFitted );
    controller.Step( SP, PV );
    // Given we still have a +50% position error, we should start slewing the current towards +6.0 A (0.5 A + 1.0 A Deadband)...
    CheckDrive( controller, (Current::BaseT)( 5.35 * Current::Scale ), false, 1 );
    controller.Step( SP, PV );
    CheckDrive( controller, (Current::BaseT)( 5.15 * Current::Scale ), false, 1 );
    controller.Step( SP, PV );
    CheckDrive( controller, (Current::BaseT)( 4.95 * Current::Scale ), false, 1 );
    for ( int i = 0; i < 100; i++ )
    {
        controller.Step( SP, PV );
    }
    CheckDrive( controller, (Current::BaseT)( 6.0 * Current::Scale ), true, 1 );
}

TEST_F( TestJetAxisController, TestOverrideAbsolute )
{
    // Test that we can override the current to whatever the hell we want WITHOUT Islewlimit interfering
    JetAxisController controller( 10, _CurrentPlusChannel, _CurrentMinusChannel );
    Position SP = (int32_t)( 0.5 * Position::Scale );
    Position PV = SP;

    // Initialise controller Kp(10Amps), Kd(0Amps), Imax(2Amps)
    Init( controller );
    controller.Step( SP, PV );

    // Set Imax to 10Amps
    controller.Imax = 10 * Current::Scale;
    // Limit to 0.2 A per Step
    controller.IslewLimit = (Current::BaseT)( 0.2 * Current::Scale );
    // With dead-bands of 1.0 A and 1.1 A
    controller.PlusIdeadband = (Current::BaseT)( 1.0 * Current::Scale );
    controller.MinusIdeadband = (Current::BaseT)( 1.1 * Current::Scale );
    // And Ithreshold of 0.4 A
    controller.Ithreshold = (Current::BaseT)( 0.4 * Current::Scale );

    // Override to 1.9 A
    controller.Override( Convert::ConstantTo<CurrentBipolar>( 1.9 ), false );
    controller.Step( SP, PV );
    // Should jump straight there - RFN!
    CheckDrive( controller, (Current::BaseT)( 1.9 * Current::Scale ), true, 1 );

    // Override to -1.0 A (within MinusIdeadband)
    controller.Override( Convert::ConstantTo<CurrentBipolar>( -1.0 ), false );
    controller.Step( SP, PV );
    // Should jump straight there - RFN!
    CheckDrive( controller, (Current::BaseT)( 1.0 * Current::Scale ), false, 1 );

    // Override to 0.3 A (within Ithreshold)
    controller.Override( Convert::ConstantTo<CurrentBipolar>( 0.3 ), false );
    controller.Step( SP, PV );
    // Should jump straight there - RFN!
    CheckDrive( controller, (Current::BaseT)( 0.3 * Current::Scale ), true, 1 );

    // Induce 50% +ve error
    PV = SP - (int32_t)( 0.50 * Position::Scale );
    controller.Step( SP, PV );
    // Should have no effect
    CheckDrive( controller, (Current::BaseT)( 0.3 * Current::Scale ), true, 1 );
    controller.Step( SP, PV );
    CheckDrive( controller, (Current::BaseT)( 0.3 * Current::Scale ), true, 1 );

    // Now remove the error and shut it off...
    PV = SP;
    controller.Override( CurrentBipolar::NotFitted, false );
    controller.Step( SP, PV );
    // Should jump straight to 0 A given we are inside the Dead-band
    CheckDrive( controller, (Current::BaseT)( 0 ), false, 1 );
}