/// Test the Engine State Manager
/// PENDING: TODO - build the system model so this class can be fully tested.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJHAL/HAL.h"

#include "Dummies/MockPropulsionControlParameters.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

#include "EngineStateManager.h"
#include "PropulsionControlParameters.h"
#include "PropulsionOutputController.h"
#include "InterlockOverrideMonitor.h"
#include "ShaftBrakeManager.h"
#include "DIO.h"
#include "Utilities.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace AVX3;

bool AVX3::PropulsionOutputController::EngineThrottleIsIdle()
{
    return true;
}

bool AVX3::ShaftBrakeManager::IsShaftBrakeEngaged()
{
    return false;
}

class TestEngineStateManager : public testing::Test
{
public:

    void SetUp() override
    {
        MockParameters::EngineStateInputIsFittedParam = false;
        MockParameters::EngineSpeedInputIsFittedParam = false;
        MockParameters::JetShaftSpeedThresholdParam = Convert::IntegerTo<HamJet::Types::HJTypes::RPM>( 400 );
        MockParameters::JetHydraulicOilPressureThresholdParam = Convert::IntegerTo<HamJet::Types::HJTypes::PressureShort>( 5000 );
        MockParameters::CheckEngineStateDelayParam = Convert::IntegerTo<HamJet::Types::HJTypes::TimeInterval>( 3 );

        EngineStateManager::Init( _mockedEngineRunningInput, _mockedEngineRPMSensor, _mockedEngineInLocalInput );
        InterlockOverrideMonitor::Init( _mockedInterlocksOverrideInput );

        // PENDING: To run this test in Parallel with the GearboxManager Test won't work, as it also configures DIO.
        // We don't currently run tests in Parallel so we're OK for now.
        DIO::Configure( HamJet::RTE::Collections::Span<const DIO::InputConfiguration*>{ nullptr, nullptr },
                        HamJet::RTE::Collections::FixedSizeArray<DIO::OutputConfiguration, 1>
                        {
                            DIO::OutputConfiguration
                            {
                                _mockedEngineStartEnable,
                                false,
                                OutputFunction::EngineStartInterlock,
                                // The pre-existing defined behaviour is that Open=Inhibit, Closed=Not Inhibited
                                // So the Interlock is Active when the switch is Open.
                                SwitchState::Open,
                                TimeIntervalVeryHigh::NotFitted
                            }
                        },
                        HamJet::RTE::Collections::Span<const DIO::RemoteIOConfiguration*>{ nullptr, nullptr } );
    }

    void TearDown() override
    {
        // Make sure we don't leave the Engine in local as this affects other tests!
        MockHAL::InputPins[_EngineInLocalInputPin] = false;
        EngineStateManager::Tick();
    }

    void SetCriteria( bool gearboxIsFitted, bool gearboxDemandingNeutral, bool gearboxFeedbackNeutral,
                      bool demandingIdleThrottle, bool controlInputAtZeroSpeedPosition, bool interlocksOverridden )
    {
        MockParameters::GearboxInterfaceIsFittedParam = gearboxIsFitted;

        EngineStateManager::_gearboxDemandingNeutral = gearboxDemandingNeutral;
        EngineStateManager::_gearboxFeedbackNeutral = gearboxFeedbackNeutral;
        EngineStateManager::_idleThrottle = demandingIdleThrottle;
        EngineStateManager::_demandOrControlInputAtZero = controlInputAtZeroSpeedPosition;

        MockHAL::InputPins[_InterlocksOverrideInputPin] = interlocksOverridden;
    }

    void UpdateEngineStartEnable()
    {
        EngineStateManager::UpdateEngineStartEnable();
        DIO::Flush();
    }

protected:
    bool InterlocksOverriddenState = false;

    //// mock the GPIO Pins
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

TEST_F( TestEngineStateManager, TestInitialState )
{
    //  WHEN1: Engine State Manager is initialised.
    //  THEN1: EngineStartInhibitedFaultIsPresent is false
    //         ENG_START_EN is inactive

    EXPECT_EQ( EngineStateManager::EngineStartInhibitedFaultIsPresent(), false );
    EXPECT_EQ( MockHAL::OutputPins[_EngineStartEnableOutputPin], false );
}

TEST_F( TestEngineStateManager, TestEngineStartEnableOutput )
{
    //  WHEN1: Conditions for safe engine start are met [ [ Gearbox is NOT fitted ] OR [ Gearbox is fitted AND Demanding neutral AND Feedback is in neutral ] ] AND
    //                                                  [ Control input at Zero speed position ] AND
    //                                                  [ Demanding Idle Throttle ]
    //  THEN1: ENG_START_EN is active
    //  WHENX: One of the condition is now false
    //  THENX: ENG_START_EN is inactive

    //WHEN1
    SetCriteria(true, true, true, true, true, true );
    //THEN1
    UpdateEngineStartEnable();
    EXPECT_EQ( MockHAL::OutputPins[_EngineStartEnableOutputPin], true );

    //WHEN1 (gearbox not fitted)
    SetCriteria( false, false, false, true, true, false );
    //THEN1 (gearbox not fitted)
    UpdateEngineStartEnable();
    EXPECT_EQ( MockHAL::OutputPins[_EngineStartEnableOutputPin], true );

    //WHENX (gearbox is fitted but demand is not neutral)
    SetCriteria( true, false, true, true, true, false );
    //THENX (gearbox is fitted but demand is not neutral)
    UpdateEngineStartEnable();
    EXPECT_EQ( MockHAL::OutputPins[_EngineStartEnableOutputPin], false );

    //WHENX (gearbox is fitted but feedback is not neutral)
    SetCriteria( true, true, false, true, true, false );
    //THENX (gearbox is fitted but feedback is not neutral)
    UpdateEngineStartEnable();
    EXPECT_EQ( MockHAL::OutputPins[_EngineStartEnableOutputPin], false );

    //WHENX (Control input NOT at Zero speed position)
    SetCriteria( true, true, true, false, true, false);
    //THENX (Control input NOT at Zero speed position)
    UpdateEngineStartEnable();
    EXPECT_EQ( MockHAL::OutputPins[_EngineStartEnableOutputPin], false );

    //WHENX (throttle demand is not idle)
    SetCriteria( true, false, true, true, true, false );
    //THENX (throttle demand is not idle)
    UpdateEngineStartEnable();
    EXPECT_EQ( MockHAL::OutputPins[_EngineStartEnableOutputPin], false );

    // Tests with Interlocks Overridden
    //  WHEN1: Conditions for safe engine start are met [ Interlocks are Overridden ]
    //  THEN1: ENG_START_EN is active
    //  WHENX: One of the condition is now false
    //  THENX: ENG_START_EN is active

    //WHENX (gearbox is fitted but demand is not neutral but Interlocks Overridden)
    SetCriteria( true, false, true, true, true, true );
    //THENX (gearbox is fitted but demand is not neutral but Interlocks Overridden)
    UpdateEngineStartEnable();
    EXPECT_EQ( MockHAL::OutputPins[_EngineStartEnableOutputPin], true );

    //WHENX (gearbox is fitted but feedback is not neutral but Interlocks Overridden)
    SetCriteria( true, true, false, true, true, true );
    //THENX (gearbox is fitted but feedback is not neutral but Interlocks Overridden)
    UpdateEngineStartEnable();
    EXPECT_EQ( MockHAL::OutputPins[_EngineStartEnableOutputPin], true );

    //WHENX (not demanding zero speed or reverse not fitted but Interlocks Overridden)
    SetCriteria( true, true, true, false, true, true );
    //THENX (not demanding zero speed or reverse not fitted but Interlocks Overridden)
    UpdateEngineStartEnable();
    EXPECT_EQ( MockHAL::OutputPins[_EngineStartEnableOutputPin], true );

    //WHENX (throttle demand is not idle but Interlocks Overridden)
    SetCriteria( true, false, true, true, true, true );
    //THENX (throttle demand is not idle but Interlocks Overridden)
    UpdateEngineStartEnable();
    EXPECT_EQ( MockHAL::OutputPins[_EngineStartEnableOutputPin], true );
}

TEST_F( TestEngineStateManager, TestEngineInLocal )
{
    //  WHEN1: Engine In Local input goes active.
    //  THEN1: EngineInLocal returns true

    MockHAL::InputPins[_EngineInLocalInputPin] = true;
    EngineStateManager::Tick();
    EXPECT_EQ( EngineStateManager::EngineInLocal(), true );
}