/// Test the Propulsion Control utility classes
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "InternalCombustionPowertrain.h"
#include "Dummies/MockPropulsionControlParameters.h"
#include "Dummies/MockJetModelManager.mock.h"
#include "EngineStateManager.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;
using namespace AVX3::PropulsionControl;
using namespace AVX3;

// PENDING: Break this up once it all shakes out
namespace
{
    void SetUpMocks()
    {
        // Throttle Lookup from real values from Aria:
        MockJetModelManager::InitialiseThrottleLookup(
            {
                Point2D{ 790.0f, 0.0f },
                Point2D{ 823.0f, 10.0f },
                Point2D{ 861.0f, 20.0f },
                Point2D{ 946.0f, 30.0f },
                Point2D{ 1041.0f, 40.0f },
                Point2D{ 1148.0f, 50.0f },
                Point2D{ 1235.0f, 60.0f },
                Point2D{ 1325.0f, 70.0f },
                Point2D{ 1621.0f, 82.0f },
                Point2D{ 1820.0f, 87.0f },
                Point2D{ 2545.0f, 100.0f }
            } );

        MockParameters::GearboxDriveRatioParam = Convert::ConstantTo<RatioHigh>( 0.884 );
        MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 790 );
        MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 2545 );
        MockParameters::MaximumDieselOnlyRPMParam = Convert::ConstantTo<RPM>( 2100 );
    }

    // For test diagnostic purposes:
    class ActualPercent
    {
    public:
        PercentageUnipolar Value;
    };

    std::ostream& operator<<( std::ostream& os, ActualPercent pc )
    {
        os << "Actual: " << std::setprecision( 6 ) << Convert::ToFloat( pc.Value ) << '%';
        return os;
    }
}

class TestInternalCombustionPowertrain : public testing::Test
{
public:
    static constexpr float IdleJetShaftRPM = 790;
    static constexpr float MaximumJetShaftRPM = 3000;

    TestInternalCombustionPowertrain()
    {
        SetUpMocks();
    }

    void Configure( InternalCombustionPowertrain& powertrain, float maximum, float kp, float ki, float kaw, bool engineIsRunning = true )
    {
        powertrain.Configure( Convert::FloatTo<RPM>( maximum ),
                              _Timestep,
                              Convert::FloatTo<GainLow>( kp ),
                              Convert::FloatTo<GainLow>( ki ),
                              Convert::FloatTo<Gain>( kaw ) );

        // Set up the EngineStateManager to return the desired engine running state
        MockParameters::EngineStateInputIsFittedParam = true;
        MockParameters::EngineSpeedInputIsFittedParam = false;
        MockParameters::JetShaftSpeedThresholdParam = Convert::IntegerTo<HamJet::Types::HJTypes::RPM>( 400 );
        MockParameters::JetHydraulicOilPressureThresholdParam = Convert::IntegerTo<HamJet::Types::HJTypes::PressureShort>( 5000 );
        MockParameters::CheckEngineStateDelayParam = Convert::IntegerTo<HamJet::Types::HJTypes::TimeInterval>( 3 );
        MockParameters::InternalCombustionIdleRPMDeadbandParam = Convert::ConstantTo<RPM>( 10 );

        EngineStateManager::Init( _mockedEngineRunningInput, _mockedEngineRPMSensor, _mockedEngineInLocalInput );

        MockHAL::InputPins[_EngineRunningInputPin] = engineIsRunning;
        EngineStateManager::UpdateECUBasedEngineState();
    }

    static JetShaftRPM Demand( float rpm )
    {
        return JetShaftRPM{ Convert::FloatTo<RPM>( rpm ) };
    }

    static EngineRPM Feedback( float rpm )
    {
        return EngineRPM{ Convert::FloatTo<RPM>( rpm ) };
    }

    static PercentageUnipolar Output( float percent )
    {
        return Convert::FloatTo<PercentageUnipolar>( percent );
    }


private:
    static constexpr auto _Timestep = Convert::ConstantTo<TimeInterval>( 0.01 );

    const int _EngineRunningInputPin = 0;
    const int _EngineStartEnableOutputPin = 0;
    const int _EngineRPMSensorChannel = 0;
    const int _EngineInLocalInputPin = 2;
    const int _InterlocksOverrideInputPin = 1;

    HamJet::Drivers::HWMap::InputPin _mockedEngineRunningInput = HamJet::Drivers::HWMap::InputPin( _EngineRunningInputPin );
    HamJet::Drivers::HWMap::OutputPin _mockedEngineStartEnable = HamJet::Drivers::HWMap::OutputPin( _EngineStartEnableOutputPin );
    HamJet::Drivers::HWMap::CaptureChannel _mockedEngineRPMSensor = HamJet::Drivers::HWMap::CaptureChannel( _EngineRPMSensorChannel );
    HamJet::Drivers::HWMap::InputPin _mockedEngineInLocalInput = HamJet::Drivers::HWMap::InputPin( _EngineInLocalInputPin );
    HamJet::Drivers::HWMap::InputPin _mockedInterlocksOverrideInput = HamJet::Drivers::HWMap::InputPin( _InterlocksOverrideInputPin );
};

TEST_F( TestInternalCombustionPowertrain, TestOpenLoopControl )
{
    InternalCombustionPowertrain _powertrain;
    Configure( _powertrain, 0.0f, 0.0f, 0.0f, 0.0f );
    _powertrain.Set( Demand( 1500.0f ), Feedback( 700.0f ), false, GearboxState::Drive );

    ASSERT_EQ( Output( 77.095f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
}

TEST_F( TestInternalCombustionPowertrain, TestClosedLoopControl )
{
    InternalCombustionPowertrain _powertrain;
    Configure( _powertrain, 200.0f, 0.5f, 0.0f, 0.0f );
    _powertrain.Set( Demand( 1500.0f ), Feedback( 700.0f ), false, GearboxState::Drive );

    ASSERT_EQ( Output( 84.64f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
}

TEST_F( TestInternalCombustionPowertrain, TestFullRPM )
{
    InternalCombustionPowertrain _powertrain;
    Configure( _powertrain, 200.0f, 0.5f, 0.0f, 0.0f );
    _powertrain.Set( Demand( 2545.0f ), Feedback( 700.0f ), false, GearboxState::Drive );

    ASSERT_EQ( Output( 100.0f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
}

TEST_F( TestInternalCombustionPowertrain, TestLimitToDieselOnly )
{
    InternalCombustionPowertrain _powertrain;
    Configure( _powertrain, 200.0f, 0.5f, 0.0f, 0.0f );
    _powertrain.Set( Demand( 2545.0f ), Feedback( 700.0f ), true, GearboxState::Drive );

    ASSERT_EQ( Output( 92.02f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
}

TEST_F( TestInternalCombustionPowertrain, TestLimitToDieselOnlyEngineStopped )
{
    InternalCombustionPowertrain _powertrain;
    Configure( _powertrain, 200.0f, 0.5f, 0.0f, 0.0f, false );
    _powertrain.Set( Demand( 2545.0f ), Feedback( 700.0f ), true, GearboxState::Drive );

    ASSERT_FALSE( EngineStateManager::EngineIsRunning() );
    ASSERT_EQ( Output( 92.02f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
}

TEST_F( TestInternalCombustionPowertrain, TestZeroAtIdle )
{
    InternalCombustionPowertrain _powertrain;
    Configure( _powertrain, 200.0f, 0.5f, 0.0f, 0.0f );
    // Even if the controller *would* add some here, it should not.
    _powertrain.Set( Demand( 790.0f ), Feedback( 500.0f ), false, GearboxState::Drive );

    ASSERT_EQ( Output( 0.0f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
}

TEST_F( TestInternalCombustionPowertrain, TestDemandBelowIdleOpenLoop )
{
    // Demands below Idle should be treated as Idle. This can happen when using the Electric Mode Shaft RPM during Transitions.
    InternalCombustionPowertrain _powertrain;
    Configure( _powertrain, 0.0f, 0.0f, 0.0f, 0.0f );
    _powertrain.Set( Demand( 200.0f ), Feedback( 700.0f ), false, GearboxState::Drive );

    ASSERT_EQ( Output( 0.0f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
}

TEST_F( TestInternalCombustionPowertrain, TestDemandBelowIdleClosedLoop )
{
    // Demands below Idle should be treated as Idle. This can happen when using the Electric Mode Shaft RPM during Transitions.
    InternalCombustionPowertrain _powertrain;
    Configure( _powertrain, 200.0f, 0.5f, 0.0f, 0.0f );
    _powertrain.Set( Demand( 200.0f ), Feedback( 700.0f ), false, GearboxState::Drive );

    ASSERT_EQ( Output( 0.0f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
}

TEST_F( TestInternalCombustionPowertrain, TestClosedLoopIntegralControl )
{
    InternalCombustionPowertrain _powertrain;
    // Very high gains to see an obvious result
    Configure( _powertrain, 500.0f, 0.0f, 4.0f, 0.0f );

    const auto demand = Demand( 1500 );
    // Note that 1500 RPM on the Jet Shaft corresponds to 1326 on the Engine
    _powertrain.Set( demand, Feedback( 700 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 77.705f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    _powertrain.Set( demand, Feedback( 700 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 78.84f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    _powertrain.Set( demand, Feedback( 700 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 79.975f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    _powertrain.Set( demand, Feedback( 700 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 81.15f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    // Increasing even as the error decreases:
    _powertrain.Set( demand, Feedback( 950 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 82.025f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    _powertrain.Set( demand, Feedback( 1200 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 82.3f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    // Stable:
    _powertrain.Set( demand, Feedback( 1326 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 82.375f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    _powertrain.Set( demand, Feedback( 1326 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 82.375f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    _powertrain.Set( demand, Feedback( 1326 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 82.375f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    _powertrain.Set( demand, Feedback( 1326 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 82.375f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
}

TEST_F( TestInternalCombustionPowertrain, TestClosedLoopIntegralControlHitsLimit )
{
    InternalCombustionPowertrain _powertrain;
    // Very high gains to see an obvious result
    Configure( _powertrain, 100.0f, 0.0f, 4.0f, 0.0f );

    const auto demand = Demand( 1500 );
    // Note that 1500 RPM on the Jet Shaft corresponds to 1326 on the Engine
    _powertrain.Set( demand, Feedback( 700 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 77.705f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    _powertrain.Set( demand, Feedback( 700 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 78.84f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    _powertrain.Set( demand, Feedback( 700 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 79.975f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    _powertrain.Set( demand, Feedback( 700 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 81.15f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };

    // Hits the limit:
    _powertrain.Set( demand, Feedback( 950 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 81.675f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 100 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, Feedback( 1200 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 81.675f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 100 ), _powertrain.IntegralTerm() );

    // Stable:
    _powertrain.Set( demand, Feedback( 1326 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 81.675f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 100 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, Feedback( 1326 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 81.675f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 100 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, Feedback( 1326 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 81.675f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 100 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, Feedback( 1326 ), false, GearboxState::Drive );
    EXPECT_EQ( Output( 81.675f ), _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 100 ), _powertrain.IntegralTerm() );
}

TEST_F( TestInternalCombustionPowertrain, TestClosedLoopIntegralControlWindup )
{
    InternalCombustionPowertrain _powertrain;
    // Very high gains to see an obvious result
    Configure( _powertrain, 200.0f, 0.0f, 4.0f, 0.0f );

    // Windup will occur whenever we demand full RPM and don't achieve it, even though we'll already be at 100% throttle.
    // It can also theoretically occur at idle, however we disable the controller in that case.
    // This is not a "good" feature of the controller, but it establishes the baseline that the anti-windup term aims to address.
    const auto demand = Demand( 2545.0f );
    const auto output = Output( 100.0f );
    // Note that 2545 RPM on the Jet Shaft corresponds to 2250 on the Engine, so this will be close but not quite
    const auto feedback = Feedback( 2100.0f );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 4 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 10 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 16 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 22 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 28 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 34 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 40 ), _powertrain.IntegralTerm() );
}

TEST_F( TestInternalCombustionPowertrain, TestClosedLoopIntegralControlAntiWindup )
{
    InternalCombustionPowertrain _powertrain;
    // The exact same test as the Windup test, however with Anti-Windup term added which should result in a slower wind-up
    // Very high gains to see an obvious result
    Configure( _powertrain, 200.0f, 0.0f, 4.0f, 65.5f );

    const auto demand = Demand( 2545.0f );
    const auto output = Output( 100.0f );
    // Note that 2545 RPM on the Jet Shaft corresponds to 2250 on the Engine, so this will be close but not quite
    const auto feedback = Feedback( 2100.0f );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 4 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 8 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 10 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 10 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 10 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 10 ), _powertrain.IntegralTerm() );

    _powertrain.Set( demand, feedback, false, GearboxState::Drive );
    EXPECT_EQ( output, _powertrain.EnginePhysicalThrottle.Value ) << ActualPercent{ _powertrain.EnginePhysicalThrottle.Value };
    EXPECT_EQ( Convert::ConstantTo<RPMBipolarCoarse>( 8 ), _powertrain.IntegralTerm() );
}
