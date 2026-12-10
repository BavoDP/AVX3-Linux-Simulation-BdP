/// Test the Controller Supervisor (JetAxisSupervisorSTM class).
///

// Includes
#include <gtest/gtest.h>
#include "JetAxisSupervisorSTM.h"

#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJHAL/HAL.h"
#include "HamRTime/Utilities/LinearInterpolater2D.h"

#include "HJHAL/Dummies/MockHAL.mock.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Drivers;


// Local data

// Mock the Ratio-metric Sensor
uint16_t _ratiometricSensorValue;


// Local Functions

// Set the sensor value to our local _ratiometricSensorValue value
void RatiometricSensor::Update()
{
    _value = (Ratio) _ratiometricSensorValue;
}

// Stub out the rest
RatiometricSensor::RatiometricSensor( HWMap::ADCChannel sensorChannel, HWMap::ADCChannel referenceChannel,
                                      HWMap::OutputPin power12VSelect /*= HWMap::ChannelNone*/,
                                      uint16_t sensorRHigh /*= 0*/, uint16_t sensorRLow /*= 1*/,
                                      uint16_t referenceRHigh /*= 0*/, uint16_t referenceRLow /*= 1*/ ) :
    ValueInversion( Discrete::Off ),
    _sensorChannel( sensorChannel ),
    _referenceChannel( referenceChannel ),
    _power12VSelect( power12VSelect ),
    _sensorField( 0 ),
    _referenceField( 0 ),
    _referenceInvalid( false )
{
    _hardwareInvalid = false;
}

void RatiometricSensor::Configure( uint16_t sensorRHigh, uint16_t sensorRLow, uint16_t referenceRHigh, uint16_t referenceRLow )
{

}

bool RatiometricSensor::UpdateFields()
{
    return true;
}

void RatiometricSensor::SelectPower12V( bool select12V )
{

}


// Types

class TestJetAxisSupervisor : public testing::Test
{
protected:

    const Ratio _LowPoint = Convert::FloatTo<Ratio>( 0.1f );
    const Ratio _MidPoint = Convert::FloatTo<Ratio>( 0.5f );
    const Ratio _HighPoint = Convert::FloatTo<Ratio>( 0.9f );

    // Accessors for the various timeouts used in the Axis Supervisor FSM
    uint_fast16_t RecoveryTime() { return JetAxisSupervisorSTM::_RecoveryTime; }
    uint_fast16_t SettlementTime() { return JetAxisSupervisorSTM::_SettlementTime; }
    uint_fast32_t SPGrace() { return JetAxisSupervisorSTM::_SPGrace; }
    uint_fast32_t ChangedThreshold() { return JetAxisSupervisorSTM::_ChangedThreshold; }
    Position MovedThreshold() { return JetAxisSupervisorSTM::_MovedThreshold; }

    // A linear lookup is good enough for our tests
    JetAxisSupervisorSTM::SensorLinearityLookup LinearLookup() const
    {
        JetAxisSupervisorSTM::SensorLinearityLookup::Point linear[]
        {
            { Ratio::FromConstant( 0.0 ), Position::FromConstant( 0.0 ) },
            { Ratio::FromConstant( 1.0 ), Position::FromConstant( 1.0 ) },
        };
        return JetAxisSupervisorSTM::SensorLinearityLookup{ linear };
    }

    bool AxisIsStuck( JetAxisSupervisorSTM& axis)
    {
        return axis._isStuck;
    }

    bool AxisGiveUpTimerIsRunning( JetAxisSupervisorSTM& axis )
    {
        return axis._giveUpTimer.IsRunning();
    }

    HamJet::Types::HJTypes::Position AtThreshold( JetAxisSupervisorSTM& axis )
    {
        return axis._atThreshold;
    }

    void UpdateSensorValue( JetAxisSupervisorSTM& axis )
    {
        axis.UpdateSensorValue();
    }

    void InitAxis( JetAxisSupervisorSTM& axis )
    {
        // Configure position range as 0.1 to 0.9 of full scale deflection
        axis.Low = _LowPoint;
        axis.High = _HighPoint;
        axis.SetSensorLookup( LinearLookup() );
        axis.Init( _Sensor );
    }

    void FromOffToReady( JetAxisSupervisorSTM& axis )
    {
        // FSM requires good demand and feedback values before it is ready to control the axis
        _ratiometricSensorValue = ( _MidPoint );

        // SetOperational(true) starts the FSM
        axis.SetOperational( true );

        axis.UpdateOutput( PercentageUnipolar::FromConstant( 0 ), false );

        // Note: our demand and feedback values should be equivalent
        // that is - the feedback is correct for the demanded position,
        // no movement of the axis is required.
    }

    void FromReadyToAchieved( JetAxisSupervisorSTM& axis )
    {
        // Demand changes - change to +100%
        axis.UpdateOutput( PercentageUnipolar::Maximum, false );

        // Step along the Supervisor to flush the demand change through the input interpolator
        // The interpolator has an up-sampling factor of 10
        // Note that we are not ticking the timers
        for ( uint32_t i = 0; i < (3 * Interpolator::Factor); i++ )
        {
            axis.Step();
            axis.UpdateOutput( PercentageUnipolar::Maximum, false );
        }

        // Feedback matches demand, should move to the Settling state
        _ratiometricSensorValue = ( axis.High );
        // Step the axis to fire the At() event
        axis.Step();

        // Run the FSM for a while with matched demand and feedback
        // so that we proceed to the Achieved state and turn off the Controller
        Ramp( axis, JetAxisSupervisorSTM::_SettlementTime, axis.AxisOutput, axis.AxisOutput, axis.SensorValue, axis.SensorValue );
    }

    // tick the timers
    void Age( JetAxisSupervisorSTM& axis, int ms, bool noStep = false )
    {
        for ( int i = 0; i < ms; i++ )
        {
            axis._timer.Tick();
            axis._giveUpTimer.Tick();
            axis._spTimer.Tick();
            // call Step() every 10ms
            if ( i % 10 == 0 )
            {
                if ( !noStep )
                {
                    axis.Step();
                }
            }
        }
    }

    // tick the timers and update demand and feedback
    void Ramp( JetAxisSupervisorSTM& axis, int ms,
               PercentageUnipolar demandstart,
               PercentageUnipolar demandend,
               Ratio feedbackstart,
               Ratio feedbackend )
    {
        int32_t dmdSign = ( demandend > demandstart ) ? 1 : -1;
        int32_t fbkSign = ( feedbackend > feedbackstart ) ? 1 : -1;

        uint32_t dmdspan = ( dmdSign > 0 ) ? demandend - demandstart : demandstart - demandend;
        uint32_t fbkspan = ( fbkSign > 0 ) ? feedbackend - feedbackstart : feedbackstart - feedbackend;

        for ( int i = 1; i <= ms; i++ )
        {
            // tick the timers
            axis._timer.Tick();
            axis._giveUpTimer.Tick();
            axis._spTimer.Tick();
            // Step() is called and feedback is normally updated every 10ms
            // but not necessarily in phase
            if ( i % 10 == 1 )
            {
                axis.Step();
            }
            if ( i % 10 == 0 )
            {
                if ( fbkSign > 0 )
                {
                    _ratiometricSensorValue = ( feedbackstart + ( fbkspan * i ) / ms );
                }
                else
                {
                    _ratiometricSensorValue = ( feedbackstart - ( fbkspan * i ) / ms );
                }
            }
            // demand is normally updated every 50ms
            if ( i % 50 == 0 )
            {
                // PENDING:(WLF:) Would be nice to be able to decide between 'isRamping' or not...
                axis.UpdateOutput( static_cast<PercentageUnipolar>( demandstart + dmdSign * ( dmdspan * i ) / ms ), false );
            }
        }
    }

    static const JetAxisSupervisorSTM::HALInterface _HAL;
    static const JetAxisSupervisorSTM::SensorInterface _Sensor;

};

const JetAxisSupervisorSTM::HALInterface TestJetAxisSupervisor::_HAL =
{
    (HamJet::Drivers::HWMap::ADCChannel)HamJet::Drivers::HWMap::ChannelNone,
    (HamJet::Drivers::HWMap::ADCChannel)HamJet::Drivers::HWMap::ChannelNone,
    (HamJet::Drivers::HWMap::OutputPin) HamJet::Drivers::HWMap::ChannelNone,
    (HamJet::Drivers::HWMap::ConstantCurrentChannel)0,
    (HamJet::Drivers::HWMap::ConstantCurrentChannel)1
};

const JetAxisSupervisorSTM::SensorInterface TestJetAxisSupervisor::_Sensor =
{
    // SensorRhigh
    10,
    // SensorRlow
    15,
    // ReferenceRhigh
    10,
    // ReferenceRlow
    15,
};

TEST_F( TestJetAxisSupervisor, TestStartUpToReady )
{
    // Ensure that the actual hydraulics are not operated until all startup conditions
    // are satisfied and we have a fresh change in demand
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );
    ASSERT_TRUE( !axis.InControlling() );
    ASSERT_TRUE( !axis.Controller.IsRunning() );

    // inputs come good, but we are not operational yet
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 50 ), false );
    _ratiometricSensorValue = ( _MidPoint );
    ASSERT_TRUE( !axis.InControlling() );
    ASSERT_TRUE( !axis.Controller.IsRunning() );

    // we become operational but we haven't seen a change in demand
    axis.SetOperational( true );
    ASSERT_TRUE( !axis.InControlling() );
    ASSERT_TRUE( !axis.Controller.IsRunning() );

    // inputs timeout - age the timers without calling Step (so PC won't update)
    Age( axis, SPGrace(), true );
    ASSERT_TRUE( !axis.InControlling() );
    ASSERT_TRUE( !axis.Controller.IsRunning() );

    // demand comes good (feedback still bad)
    axis.UpdateOutput( PercentageUnipolar::Maximum, false );
    ASSERT_TRUE( !axis.InControlling() );
    ASSERT_TRUE( !axis.Controller.IsRunning() );

    // feedback comes good
    _ratiometricSensorValue = ( _MidPoint );
    ASSERT_TRUE( !axis.InControlling() );
    ASSERT_TRUE( !axis.Controller.IsRunning() );

    // feedback goes to error value (different to timeout)
    _ratiometricSensorValue = ( Ratio::Error );
    ASSERT_TRUE( !axis.InControlling() );
    ASSERT_TRUE( !axis.Controller.IsRunning() );

    // feedback comes good, demand changes
    _ratiometricSensorValue = ( _MidPoint );
    UpdateSensorValue( axis );
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 50 ), false );

    // We should now be controlling
    ASSERT_TRUE( axis.InControlling() );
    // and actively trying to drive to position
    ASSERT_TRUE( axis.Controller.IsRunning() );
}

TEST_F( TestJetAxisSupervisor, TestBadGood )
{
    // Already tested inputs going bad during startup
    // Test inputs going bad whilst in the Controlling state
    // (We are not testing input timeouts, this is done elsewhere)
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );
    FromOffToReady( axis );
    ASSERT_TRUE( axis.GetState() == BaseJetAxisSupervisorSTM::State::Ready );
    ASSERT_TRUE( !axis.InControlling() );

    // change demand to get the FSM into the Controlling state
    axis.UpdateOutput( PercentageUnipolar::Maximum, false );
    ASSERT_TRUE( axis.InControlling() );
    // The supervisor should also have engaged the AxisController to achieve the demanded position
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // Demand goes bad
    axis.UpdateOutput( PercentageUnipolar::Error, false );
    // test that the supervisor has stopped the AxisController
    ASSERT_TRUE( !axis.Controller.IsRunning() );
    // and test that the supervisor is no longer controlling the axis
    ASSERT_TRUE( !axis.InControlling() );

    // Demand comes good.
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 0 ), false );
    // The supervisor should not move the axis as this could effectively be an un-commanded action.
    // Example: demand was lost 10 minutes ago due to a faulty cable, the cable fault comes
    // good but the last change in demand at the input device was minutes ago.  We do not want
    // the jet to suddenly change position.

    // test that the supervisor has not started the AxisController
    ASSERT_TRUE( !axis.Controller.IsRunning() );
    // and test that the supervisor is still not controlling the axis
    ASSERT_TRUE( !axis.InControlling() );

    // now change the demand by 1% of span to test that the supervisor starts controlling the axis
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 1 ), false );
    // test that the supervisor is now controlling the axis
    ASSERT_TRUE( axis.InControlling() );
    // test that the supervisor has started the AxisController
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // Feedback goes bad
    _ratiometricSensorValue = ( Ratio::Error );
    UpdateSensorValue( axis );
    // test that the supervisor has stopped the AxisController
    ASSERT_TRUE( !axis.Controller.IsRunning() );
    // and test that the supervisor is no longer controlling the axis
    ASSERT_TRUE( !axis.InControlling() );

    // Feedback comes good
    _ratiometricSensorValue = ( _MidPoint );
    UpdateSensorValue( axis );
    // The supervisor should not move the axis as this could effectively be an un-commanded action.
    // Example: feedback was lost 10 minutes ago due to a faulty cable, the cable fault comes
    // good but the last change in demand was minutes ago.  We do not want
    // the jet to suddenly change position.

    // test that the supervisor has not started the AxisController
    ASSERT_TRUE( !axis.Controller.IsRunning() );
    // and test that the supervisor is still not controlling the axis
    ASSERT_TRUE( !axis.InControlling() );

    // now change the demand by 1% of span to test that the supervisor starts controlling the axis
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 2 ), false );
    // test that the supervisor is now controlling the axis
    ASSERT_TRUE( axis.InControlling() );
    // test that the supervisor has started the AxisController
    ASSERT_TRUE( axis.Controller.IsRunning() );
}

TEST_F( TestJetAxisSupervisor, TestBadGoodAlwaysIntentional )
{
    // Already tested inputs going bad during startup
    // Test inputs going bad whilst in the Controlling state
    // (We are not testing input timeouts, this is done elsewhere)
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );
    FromOffToReady( axis );
    ASSERT_TRUE( axis.GetState() == BaseJetAxisSupervisorSTM::State::Ready );
    ASSERT_TRUE( !axis.InControlling() );

    // change demand to get the FSM into the Controlling state
    axis.UpdateOutput( PercentageUnipolar::Maximum, false );
    ASSERT_TRUE( axis.InControlling() );
    // The supervisor should also have engaged the AxisController to achieve the demanded position
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // Demand goes bad
    axis.UpdateOutput( PercentageUnipolar::Error, false );
    // test that the supervisor has stopped the AxisController
    ASSERT_TRUE( !axis.Controller.IsRunning() );
    // and test that the supervisor is no longer controlling the axis
    ASSERT_TRUE( !axis.InControlling() );

    // Demand comes good, and is of the type that it is always an intentional user action.
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 0 ), false, true );
    // The supervisor should now move the axis as we've guaranteed that it won't result in an un-commanded action.

    // test that the supervisor has started the AxisController
    ASSERT_TRUE( axis.Controller.IsRunning() );
    // and test that the supervisor is controlling the axis
    ASSERT_TRUE( axis.InControlling() );

    // Feedback goes bad
    _ratiometricSensorValue = ( Ratio::Error );
    UpdateSensorValue( axis );
    // test that the supervisor has stopped the AxisController
    ASSERT_TRUE( !axis.Controller.IsRunning() );
    // and test that the supervisor is no longer controlling the axis
    ASSERT_TRUE( !axis.InControlling() );

    // Feedback comes good
    _ratiometricSensorValue = ( _MidPoint );
    UpdateSensorValue( axis );
    // The supervisor should not move the axis as this could effectively be an un-commanded action.
    // Example: feedback was lost 10 minutes ago due to a faulty cable, the cable fault comes
    // good but the last change in demand was minutes ago.  We do not want
    // the jet to suddenly change position.

    // test that the supervisor has not started the AxisController
    ASSERT_TRUE( !axis.Controller.IsRunning() );
    // and test that the supervisor is still not controlling the axis
    ASSERT_TRUE( !axis.InControlling() );

    // now change the demand by 1% of span to test that the supervisor starts controlling the axis
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 2 ), false );
    // test that the supervisor is now controlling the axis
    ASSERT_TRUE( axis.InControlling() );
    // test that the supervisor has started the AxisController
    ASSERT_TRUE( axis.Controller.IsRunning() );
}

TEST_F( TestJetAxisSupervisor, TestInputTimeout )
{
    // Test input aging whilst controlling.
    // The supervisor must shut down the Controller if it does not have
    // recent demands and feedback.
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );
    FromOffToReady( axis );
    ASSERT_TRUE( !axis.InControlling() );

    // change demand to get the FSM into the Controlling state
    axis.UpdateOutput( PercentageUnipolar::Maximum, false );
    ASSERT_TRUE( axis.InControlling() );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // age SP (demand)
    for ( uint32_t i = 0; i < SPGrace() - 1; i++ )
    {
        _ratiometricSensorValue = ( Ratio::Span / 2 );
        Age( axis, 1 );
    }
    ASSERT_TRUE( axis.InControlling() );
    Age( axis, 1 );
    ASSERT_TRUE( !axis.InControlling() );

    // SP must change for us to start controlling again
    // Set SP to 1% of span
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 0 ), false );
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 1 ), false );
    ASSERT_TRUE( axis.InControlling() );

}

TEST_F( TestJetAxisSupervisor, TestMoving )
{
    // Test normal control sequence
    //  * change in demand starts axis Controller
    //  * (valid) changes in feedback do not result in a stuck fault
    //  * axis Controller is shutdown when position is achieved (and is stable)
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );
    axis.SetSolenoidPolarityInversion( Discrete::Off );
    FromOffToReady( axis );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Ready );

    // Demand changes - change to +100%
    axis.UpdateOutput( PercentageUnipolar::Maximum, false );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.InControlling() );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // Ramp the feedback from mid point to axis.High whilst stepping the Controller.
    // Ramp in 2 seconds with position updates every 10ms
    // We will have to keep updating the demand to stop it from expiring

    Ratio halfway = _MidPoint + ( axis.High - _MidPoint ) / 2;

    Ramp( axis, 1000, axis.AxisOutput, axis.AxisOutput, axis.SensorValue, halfway );
    // Half way through the ramp - check that we are 'Moving'
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // Complete the ramp
    Ramp( axis, 1000, axis.AxisOutput, axis.AxisOutput, halfway, axis.High );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Settling );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // Controller is allowed to continue to run for a time to allow for overshoot settling.
    // continue updating demand and feedback to prevent expiry
    Ramp( axis, SettlementTime() + 1, axis.AxisOutput, axis.AxisOutput, axis.High, axis.High );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Achieved );
    ASSERT_TRUE( !axis.Controller.IsRunning() );
}

TEST_F( TestJetAxisSupervisor, TestDemandChange )
{
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );
    FromOffToReady( axis );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Ready );

    // Demand changes to current Position
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 50 ), false );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.InControlling() );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // No changes to demand or feedback (flat ramp) for 2000ms
    Ramp( axis, 2000, axis.AxisOutput, axis.AxisOutput, axis.SensorValue, axis.SensorValue );
    // Achieved!
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Achieved );
    ASSERT_TRUE( !axis.Controller.IsRunning() );

    // Small changes (+/-) don't trigger an attempt to follow up
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 50.5 ), false );
    EXPECT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Achieved );
    EXPECT_TRUE( !axis.Controller.IsRunning() );
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 50.0 ), false );
    EXPECT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Achieved );
    EXPECT_TRUE( !axis.Controller.IsRunning() );
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 49.5 ), false );
    EXPECT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Achieved );
    EXPECT_TRUE( !axis.Controller.IsRunning() );

    // Large changes DO...
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 51.5 ), false );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.InControlling() );
    ASSERT_TRUE( axis.Controller.IsRunning() );
}

TEST_F( TestJetAxisSupervisor, TestStuck )
{
    // Become stuck if the hydraulics don't move
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );
    FromOffToReady( axis );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Ready );

    // Demand changes - change to +100%
    axis.UpdateOutput( PercentageUnipolar::Maximum, false );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.InControlling() );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // No changes to demand or feedback (flat ramp) for 2000ms
    Ramp( axis, 2000, axis.AxisOutput, axis.AxisOutput, axis.SensorValue, axis.SensorValue );

    // End up stuck
    ASSERT_TRUE( AxisIsStuck( axis ) );
    ASSERT_FALSE( AxisGiveUpTimerIsRunning( axis ) );

    // Stay stuck
    Ramp( axis, 2000, axis.AxisOutput, axis.AxisOutput, axis.SensorValue, axis.SensorValue );
    ASSERT_TRUE( AxisIsStuck( axis ) );

    // Demand changes back to original, try again, but remain stuck
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 50 ), false );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( AxisIsStuck( axis ) );

    // No changes to demand, or feedback (flat ramp) for 100ms
    Ramp( axis, 100, axis.AxisOutput, axis.AxisOutput, axis.SensorValue, axis.SensorValue );
    // Stay stuck (but in 'Settling')
    ASSERT_TRUE( AxisIsStuck( axis ) );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Settling );

    // Ramp demand outside the position to trigger a 'Not At'
    PercentageUnipolar outputDelta( PercentageUnipolar::Span * ( AtThreshold(axis) * 2 ) / Position::Scale );
    Ramp( axis, 1000, axis.AxisOutput, axis.AxisOutput + outputDelta, axis.SensorValue, axis.SensorValue );
    // Stay stuck
    ASSERT_TRUE( AxisIsStuck( axis ) );

    // Hydraulics move, state changes and clears stuck.
    // Move the feedback by at least the Movement Threshold (the
    // Position _MovedThreshold has already been scaled)
    Position feedbackDelta = MovedThreshold();
    _ratiometricSensorValue = ( axis.SensorValue + Convert::TypeTo<Ratio>( feedbackDelta ) );
    UpdateSensorValue( axis );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_FALSE( AxisIsStuck( axis ) );
}

TEST_F( TestJetAxisSupervisor, TestGiveUp )
{
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );
    FromOffToReady( axis );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Ready );

    // Demand changes - change to +100%
    axis.UpdateOutput( PercentageUnipolar::Maximum, false );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.InControlling() );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // No changes to demand or feedback (flat ramp) for 10000ms
    // Feedback has to change otherwise it will appear that the jet is stuck
    // so we simulate a slow jet by ramping to the mid position
    Ramp( axis, 10000, axis.AxisOutput, axis.AxisOutput, axis.Low, _MidPoint );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::GaveUp );
}

TEST_F( TestJetAxisSupervisor, TestDisturbed )
{
    // Test recovery from disturbance
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );

    FromOffToReady( axis );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Ready );

    FromReadyToAchieved( axis );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Achieved );
    ASSERT_TRUE( !axis.Controller.IsRunning() );

    // Disturbance - change the feedback
    _ratiometricSensorValue = ( _MidPoint );
    // Disturbance isn't picked up until the axis is stepped along
    axis.Step();
    // Should be trying to correct the disturbance
    ASSERT_TRUE( axis.InRecovery() );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // Run the FSM without feedback changing (i.e. cannot correct the disturbance)
    // for just less than the recovery time
    Ramp( axis, RecoveryTime() - 1, axis.AxisOutput, axis.AxisOutput, axis.SensorValue, axis.SensorValue );
    // Still silent
    ASSERT_TRUE( axis.InRecovery() );

    // Achieving position goes back to idle
    _ratiometricSensorValue = ( axis.High );
    // Step the axis to pick up the new Feedback
    axis.Step();
    // Tick 1 ms to complete recovery timeout
    Ramp( axis, 1, axis.AxisOutput, axis.AxisOutput, axis.SensorValue, axis.SensorValue );

    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Achieved );
}

TEST_F( TestJetAxisSupervisor, TestDisturbedGiveUp )
{
    // Disturbed gives up after a while as well
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );

    FromOffToReady( axis );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Ready );

    FromReadyToAchieved( axis );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Achieved );
    ASSERT_TRUE( !axis.Controller.IsRunning() );

    // Disturbance - change the feedback
    _ratiometricSensorValue = ( _MidPoint );
    // Disturbance isn't picked up until the axis is stepped along
    axis.Step();
    // Should be trying to correct the disturbance
    ASSERT_TRUE( axis.InRecovery() );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // Run the FSM without feedback changing (i.e. cannot correct the disturbance)
    // for the Recovery time
    Ramp( axis, RecoveryTime(), axis.AxisOutput, axis.AxisOutput, axis.SensorValue, axis.SensorValue );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Disturbed );
    ASSERT_TRUE( !axis.Controller.IsRunning() );
}

TEST_F( TestJetAxisSupervisor, TestToMoving )
{
    // Disturbed becomes move if the demand changes
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );

    // Get into the Disturbed state (as per TestDisturbedGiveUp())
    FromOffToReady( axis );
    FromReadyToAchieved( axis );
    // Disturbance - change the feedback
    _ratiometricSensorValue = ( _MidPoint );
    // Disturbance isn't picked up until the axis is stepped along
    axis.Step();
    // Run the FSM without feedback changing (i.e. cannot correct the disturbance)
    // for the Recovery time
    Ramp( axis, RecoveryTime(), axis.AxisOutput, axis.AxisOutput, axis.SensorValue, axis.SensorValue );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Disturbed );
    ASSERT_TRUE( !axis.Controller.IsRunning() );

    // Change the demand (was DemandBiPolarMaximum)
    axis.UpdateOutput( PercentageUnipolar::FromConstant( 0 ), false );
    // We should be running the Controller again...
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.Controller.IsRunning() );
}

TEST_F( TestJetAxisSupervisor, TestCalibration )
{
    JetAxisSupervisorSTM axis( _HAL, 10 );
    axis.Init( _Sensor );

    // NOTE that Feedback from SIU is in RATIO FORM
    // Maximum is fine
    axis.High = Ratio::Maximum;
    axis.Low = Ratio::Minimum;
    axis.SetSensorLookup( LinearLookup() );
    axis.ConfigurationUpdated();

    _ratiometricSensorValue = ( Ratio::Maximum );
    UpdateSensorValue( axis );
    // Axis Feedback should be at +100% (Signal)
    ASSERT_NEAR( axis.AxisFeedback, (int32_t)( 100 * Signal::Scale ), 1 );

    // One past is OOR
    _ratiometricSensorValue = ( Ratio::Maximum + 1 );
    UpdateSensorValue( axis );
    ASSERT_EQ( axis.AxisFeedback, Signal::Error );

    // Test against reasonable limits
    // NOTE that AxisFeedback will match Feedback as the Mid point is set to 50% of span
    // If Mid was eccentric then they would only match at Low and High
    axis.Low = _LowPoint;
    axis.High = _HighPoint;
    axis.ConfigurationUpdated();

    // Low gives low
    _ratiometricSensorValue = ( axis.Low );
    UpdateSensorValue( axis );
    ASSERT_EQ( axis.AxisFeedback, 0 );

    // High gives high
    _ratiometricSensorValue = ( axis.High );
    UpdateSensorValue( axis );
    ASSERT_EQ( axis.AxisFeedback, (uint16_t)( 100 * Signal::Scale ) );

    uint32_t step = ( axis.High - axis.Low ) / 200;
    // Just inside low (0.5% of span)
    _ratiometricSensorValue = ( axis.Low + step );
    UpdateSensorValue( axis );
    ASSERT_EQ( axis.AxisFeedback, (uint16_t)( 0.5 * Signal::Scale ) );

    // Just inside high
    _ratiometricSensorValue = ( axis.High - step );
    UpdateSensorValue( axis );
    ASSERT_EQ( axis.AxisFeedback, (uint16_t)( 99.5 * Signal::Scale ) );

    // Just below low (values below 0 are clamped to 0 by Linearisation)
    _ratiometricSensorValue = ( axis.Low - step );
    UpdateSensorValue( axis );
    ASSERT_EQ( axis.AxisFeedback, (uint16_t)( 0 * Signal::Scale ) );

    // Just above high (values above 1 are clamped to 1 by Linearisation)
    _ratiometricSensorValue = ( axis.High + step );
    UpdateSensorValue( axis );
    ASSERT_EQ( axis.AxisFeedback, (uint16_t)( 100 * Signal::Scale ) );

    // Well below (6% of span, step == 0.5% of span)
    _ratiometricSensorValue = ( axis.Low - 12 * step );
    UpdateSensorValue( axis );
    ASSERT_EQ( axis.AxisFeedback, Signal::OutOfRangeLow );

    // Well above
    _ratiometricSensorValue = ( axis.High + 12 * step );
    UpdateSensorValue( axis );
    ASSERT_EQ( axis.AxisFeedback, Signal::OutOfRangeHigh );
}

TEST_F( TestJetAxisSupervisor, TestInitAxisInversion )
{
    // Setting / getting all possible Inversion values from the Axis
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );

    // Default init
    ASSERT_EQ( axis.SolenoidPolarityInversion(), Discrete::Error );
    ASSERT_EQ( axis.PositionSensorValueInversion(), Discrete::Off );

    // On
    axis.SetSolenoidPolarityInversion( Discrete::On );
    axis.SetPositionSensorValueInversion( Discrete::On );
    ASSERT_EQ( axis.SolenoidPolarityInversion(), Discrete::On );
    ASSERT_EQ( axis.PositionSensorValueInversion(), Discrete::On );

    // Off
    axis.SetSolenoidPolarityInversion( Discrete::Off );
    axis.SetPositionSensorValueInversion( Discrete::Off );
    ASSERT_EQ( axis.SolenoidPolarityInversion(), Discrete::Off );
    ASSERT_EQ( axis.PositionSensorValueInversion(), Discrete::Off );

    // Not fitted
    axis.SetSolenoidPolarityInversion( Discrete::NotFitted );
    axis.SetPositionSensorValueInversion( Discrete::NotFitted );
    ASSERT_EQ( axis.SolenoidPolarityInversion(), Discrete::NotFitted );
    ASSERT_EQ( axis.PositionSensorValueInversion(), Discrete::NotFitted );
}


TEST_F( TestJetAxisSupervisor, TestSettling7799 )
{
    // More details: http://hamctl/trac/ticket/7799

    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );
    axis.SetSolenoidPolarityInversion( Discrete::Off );
    FromOffToReady( axis );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Ready );

    // WHEN1: Demand changes - change to +50%
    axis.UpdateOutput( PercentageUnipolar( ( PercentageUnipolar::Maximum / 4 ) * 3 ), false );
    // THEN1: We are moving...
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.InControlling() );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // WHEN2: Ramp the feedback from _MidPoint to somewhere close enough to the target position.
    Ratio atThreshold = ( axis.High - axis.Low ) * AtThreshold( axis ) / Position::Scale;
    Ratio targetPosition = _MidPoint + ( axis.High - _MidPoint ) / 2;

    // Get to roughly the middle of the undershoot error band.
    Ratio closeEnough = targetPosition - atThreshold + ( atThreshold / 2 );
    Ramp( axis, 500, axis.AxisOutput, axis.AxisOutput, _MidPoint, closeEnough );

    // THEN2: We start to settle...
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Settling );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // WHEN3: Axis move but still within the error OK band.
    _ratiometricSensorValue = axis.SensorValue + MovedThreshold();
    // THEN3: We detect the movement but stay in Settling.
    ASSERT_TRUE( axis.Step() );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Settling );

    // WHEN4: Axis move out of the error OK band.
    Ramp( axis, 50, axis.AxisOutput, axis.AxisOutput, axis.SensorValue, axis.SensorValue + atThreshold * 2 );
    // THEN4: We are back in to the Moving state - we probably overshoot too much.
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // WHEN4: Axis move back into the error OK band.
    Ramp( axis, 50, axis.AxisOutput, axis.AxisOutput, axis.SensorValue, axis.SensorValue - (atThreshold * 2) );
    // THEN4: We start to settle again...
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Settling );
    ASSERT_TRUE( axis.Controller.IsRunning() );

    // WHEN-LAST: Axis oscillates with a peak to peak value over the MovedThreshold but still within the AtThreshold.
    for ( uint_fast8_t i = 0; i < 10; i++ )
    {
        // Give it a bit more just to be sure
        auto moveThreshold = MovedThreshold() + 200;
        auto moveTo = ( i % 2 == 0 ) ? axis.SensorValue + moveThreshold : axis.SensorValue - moveThreshold;
        Ramp( axis, 100, axis.AxisOutput, axis.AxisOutput, axis.SensorValue, moveTo );

        if ( i == 9 )
        {
            // THEN-THIS-IS-LAST: Settlement timeout - position achieved
            ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Achieved );
        }
        else
        {
            // THEN-ALMOST-LAST: We stay in the Settling state because we are AT the target position.
            ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Settling );
        }
    }
}

TEST_F( TestJetAxisSupervisor, TestRamping7921 )
{
    // More details: http://hamctl/trac/ticket/7921
    // See also: http://hamctl/trac/ticket/8222
    //
    //  * Change in demand / ramp starts Axis Controller
    //  * Unchanging feedback results in a Stuck fault
    //  * Axis Controller stays Stuck until changes in demand or 'Ramp'
    //
    JetAxisSupervisorSTM axis( _HAL, 10 );
    InitAxis( axis );
    axis.SetSolenoidPolarityInversion( Discrete::Off );
    FromOffToReady( axis );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Ready );

    // Position the Feedback at 0%
    _ratiometricSensorValue = ( _LowPoint );
    UpdateSensorValue( axis );

    // Demand starts to 'Ramp'
    PercentageUnipolar demand = Convert::TypeTo<PercentageUnipolar>( axis.AxisFeedback );
    axis.UpdateOutput( demand, true );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.InControlling() );
    ASSERT_TRUE( axis.Controller.IsRunning() );
    for ( int time = 0; time <= 500; time +=100 )
    {
        Age( axis, 100 );
        if ( (0 < time) && (time < 500) )
        {
            EXPECT_TRUE( MockHAL::ConstantCurrents[0] > 0u );
            EXPECT_TRUE( MockHAL::ConstantCurrents[1] == 0u );
        }
        demand = HamJet::RTE::Math::Min( demand + PercentageUnipolar::FromConstant( 2 ), PercentageUnipolar( PercentageUnipolar::Maximum ) );
        axis.UpdateOutput( demand, true );
    }
    // Still trying to Move as Demand has been changing
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.InControlling() );
    ASSERT_TRUE( axis.Controller.IsRunning() );
    // Now the Demand "Hold"s (demand stays constant and Ramp turns OFF)
    for ( int time = 0; time <= 500; time +=100 )
    {
        Age( axis, 100 );
        if ( (0 < time) && (time < 500) )
        {
            EXPECT_TRUE( MockHAL::ConstantCurrents[0] > 0u );
            EXPECT_TRUE( MockHAL::ConstantCurrents[1] == 0u );
        }
        axis.UpdateOutput( demand, false );
    }
    // End up Stuck
    EXPECT_TRUE( AxisIsStuck( axis ) );
    EXPECT_FALSE( AxisGiveUpTimerIsRunning( axis ) );
    EXPECT_TRUE( MockHAL::ConstantCurrents[0] == 0u );
    EXPECT_TRUE( MockHAL::ConstantCurrents[1] == 0u );
    // Stay Stuck (doesn't kick "Something Changed")
    for ( int time = 0; time < 500; time +=100 )
    {
        Age( axis, 100 );
        axis.UpdateOutput( demand, false );

        ASSERT_TRUE( AxisIsStuck( axis ) );
        ASSERT_FALSE( AxisGiveUpTimerIsRunning( axis ) );
        EXPECT_TRUE( MockHAL::ConstantCurrents[0] == 0u );
        EXPECT_TRUE( MockHAL::ConstantCurrents[1] == 0u );
    }

    // Now the Ramp re-starts but the Demand doesn't move - this won't happen in real life but tests that the STM does what we expect...
    for ( int time = 0; time <= 500; time +=100 )
    {
        Age( axis, 100 );
        if ( (0 < time) && (time < 500) )
        {
            EXPECT_TRUE( MockHAL::ConstantCurrents[0] > 0u );
            EXPECT_TRUE( MockHAL::ConstantCurrents[1] == 0u );
        }
        axis.UpdateOutput( demand, true );
    }
    // End up Stuck
    EXPECT_TRUE( AxisIsStuck( axis ) );
    EXPECT_FALSE( AxisGiveUpTimerIsRunning( axis ) );
    EXPECT_TRUE( MockHAL::ConstantCurrents[0] == 0u );
    EXPECT_TRUE( MockHAL::ConstantCurrents[1] == 0u );
    // Stay Stuck (doesn't kick "Something Changed")
    for ( int time = 0; time < 500; time +=100 )
    {
        Age( axis, 100 );
        axis.UpdateOutput( demand, true );

        ASSERT_TRUE( AxisIsStuck( axis ) );
        ASSERT_FALSE( AxisGiveUpTimerIsRunning( axis ) );
        EXPECT_TRUE( MockHAL::ConstantCurrents[0] == 0u );
        EXPECT_TRUE( MockHAL::ConstantCurrents[1] == 0u );
    }

    // Now move the Demand - we should kick off and retry to match it
    demand = PercentageUnipolar::FromConstant( 50 );
    axis.UpdateOutput( demand, true );
    ASSERT_EQ( axis.GetState(), JetAxisSupervisorSTM::State::Moving );
    ASSERT_TRUE( axis.InControlling() );
    ASSERT_TRUE( axis.Controller.IsRunning() );
    for ( int time = 0; time <= 500; time +=100 )
    {
        Age( axis, 100 );
        if ( (0 < time) && (time < 500) )
        {
            EXPECT_TRUE( MockHAL::ConstantCurrents[0] > 0u );
            EXPECT_TRUE( MockHAL::ConstantCurrents[1] == 0u );
        }
        axis.UpdateOutput( demand, false );
    }
    // But we still end up Stuck
    EXPECT_TRUE( AxisIsStuck( axis ) );
    EXPECT_FALSE( AxisGiveUpTimerIsRunning( axis ) );
    EXPECT_TRUE( MockHAL::ConstantCurrents[0] == 0u );
    EXPECT_TRUE( MockHAL::ConstantCurrents[1] == 0u );
    // Stay Stuck (doesn't kick "Something Changed")
    for ( int time = 0; time < 500; time +=100 )
    {
        Age( axis, 100 );
        axis.UpdateOutput( demand, false );

        ASSERT_TRUE( AxisIsStuck( axis ) );
        ASSERT_FALSE( AxisGiveUpTimerIsRunning( axis ) );
        EXPECT_TRUE( MockHAL::ConstantCurrents[0] == 0u );
        EXPECT_TRUE( MockHAL::ConstantCurrents[1] == 0u );
    }
}