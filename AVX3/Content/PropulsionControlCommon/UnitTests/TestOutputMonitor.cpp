/// Test the Output Monitor class
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Dummies/MockHAL.mock.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "OutputMonitor.h"
#include "DIO.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Math;
using namespace AVX3;

class TestOutputMonitor : public testing::Test
{
public:
    void SetUp() override
    {
        MockHAL::ResetADC();

        FixedSizeVector<DIO::InputConfiguration, 1> input;
        FixedSizeVector<DIO::OutputConfiguration, 1> output;

        output.Add( { _EnablingPin, false, OutputFunction::DriveGearboxSolenoid, SwitchState::Closed, TimeIntervalVeryHigh::NotFitted } );

        DIO::Configure( input, output, HamJet::RTE::Collections::Span<const DIO::RemoteIOConfiguration*>{ nullptr, nullptr } );
    }

protected:
    void EngageSolenoid()
    {
        // 0.5A through a 22mOhm resistor gives 11mV
        // The ISL28023 reading is in microVolts, therefore:
        MockHAL::ADCChannelReadings[0] = 11000;
        MockHAL::ADCChannelReadSuccess[0] = true;
    }

    void DisengageSolenoid()
    {
        // 0.499A through a 22mOhm resistor gives 10.978mV
        // The ISL28023 reading is in microVolts, therefore
        MockHAL::ADCChannelReadings[0] = 10978;
        MockHAL::ADCChannelReadSuccess[0] = true;
    }

    void DeviceError()
    {
        MockHAL::ADCChannelReadSuccess[0] = false;
    }

    static constexpr auto _EngagedCurrent = Convert::ConstantTo<Current>( 0.5 );
    // Set just below the Engaged Current, which has 1mA resolution:
    static constexpr auto _DisengagedCurrent = Convert::ConstantTo<Current>( 0.499 );

    static constexpr auto _Channel = HWMap::ADCChannel( 0 );
    // PCU 117020A1 has this resistor so treat it as typical for the case of this test:
    static constexpr auto _RShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    // Set the threshold to exactly the engaged current:
    static constexpr auto _Threshold = _EngagedCurrent;

    static constexpr HWMap::OutputPin _EnablingPin{ 0 };

};

TEST_F( TestOutputMonitor, TestGoodInitialise )
{
    // Faulty until it is all initialised correctly::
    OutputMonitor monitor;
    EXPECT_TRUE( monitor.HasFault() );
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    EXPECT_TRUE( monitor.HasFault() );
    monitor.SetThreshold( _Threshold );
    EXPECT_FALSE( monitor.HasFault() );
}

TEST_F( TestOutputMonitor, TestBadChannelInitialise )
{
    // No channel is a fault (even with valid Threshold):
    OutputMonitor monitor;
    monitor.SetThreshold( _Threshold );
    EXPECT_TRUE( monitor.HasFault() );

    monitor.SetHardware( HWMap::ADCChannel(HWMap::ChannelNone), _RShunt, _EnablingPin );
    EXPECT_TRUE( monitor.HasFault() );
}

TEST_F( TestOutputMonitor, TestBadShuntInitialise )
{
    // Bad or no shunt is a fault (even with valid Threshold):
    OutputMonitor monitor;
    monitor.SetThreshold( _Threshold );
    EXPECT_TRUE( monitor.HasFault() );

    monitor.SetHardware( _Channel, ResistanceSuperLow::Error, _EnablingPin );
    EXPECT_TRUE( monitor.HasFault() );
    monitor.SetHardware( _Channel, ResistanceSuperLow::NotFitted, _EnablingPin );
    EXPECT_TRUE( monitor.HasFault() );
}

TEST_F( TestOutputMonitor, TestBadEnablingPinInitialise )
{
    // No enabling pin is a fault (even with valid Threshold):
    OutputMonitor monitor;
    monitor.SetThreshold( _Threshold );
    EXPECT_TRUE( monitor.HasFault() );

    monitor.SetHardware( _Channel, _RShunt, HWMap::OutputPin(HWMap::ChannelNone) );
    EXPECT_TRUE( monitor.HasFault() );
}

TEST_F( TestOutputMonitor, TestBadThreshold )
{
    // No or bad threshold is a fault (even with valid Hardware):
    OutputMonitor monitor;
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    EXPECT_TRUE( monitor.HasFault() );

    monitor.SetThreshold( Current::Error );
    EXPECT_TRUE( monitor.HasFault() );
}

TEST_F( TestOutputMonitor, TestNotFittedThreshold )
{
    // Faulty until it is all initialised correctly::
    OutputMonitor monitor;
    EXPECT_TRUE( monitor.HasFault() );
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    EXPECT_TRUE( monitor.HasFault() );
    monitor.SetThreshold( Current::NotFitted );
    EXPECT_FALSE( monitor.HasFault() );

    // NotFitted threshold means it never faults:
    DisengageSolenoid();
    monitor.CheckOutput();
    EXPECT_FALSE( monitor.HasFault() );

    // Engage the solenoid without changing the output pin
    // Normally we'd expect to see a fault here, but we shouldn't
    // with a NotFitted threshold
    EngageSolenoid();
    monitor.CheckOutput();
    EXPECT_FALSE( monitor.HasFault() );
}

TEST_F( TestOutputMonitor, TestEngagedCorrectly )
{
    OutputMonitor monitor;
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    monitor.SetThreshold( _Threshold );
    monitor.SetPaused( false );

    (void)DIO::WriteOutputImmediately( OutputFunction::DriveGearboxSolenoid, true );
    EngageSolenoid();
    monitor.CheckOutput();
    EXPECT_FALSE( monitor.HasFault() );
}

TEST_F( TestOutputMonitor, TestDisengagedCorrectly )
{
    OutputMonitor monitor;
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    monitor.SetThreshold( _Threshold );
    monitor.SetPaused( false );

    (void) DIO::WriteOutputImmediately( OutputFunction::DriveGearboxSolenoid, false );
    DisengageSolenoid();
    monitor.CheckOutput();
    EXPECT_FALSE( monitor.HasFault() );
}

TEST_F( TestOutputMonitor, TestEngagedIncorrectly )
{
    OutputMonitor monitor;
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    monitor.SetThreshold( _Threshold );
    monitor.SetPaused( false );

    // Set the output pin to true but make sure the solenoid is disengaged
    (void) DIO::WriteOutputImmediately( OutputFunction::DriveGearboxSolenoid, true );
    DisengageSolenoid();

    // Leaky bucket means it will only fault on the 3rd time:
    for ( int i = 0; i < 2; i++ )
    {
        monitor.CheckOutput();
        EXPECT_FALSE( monitor.HasFault() );
    }

    monitor.CheckOutput();
    EXPECT_TRUE( monitor.HasFault() );
}

TEST_F( TestOutputMonitor, TestDisengagedIncorrectly )
{
    OutputMonitor monitor;
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    monitor.SetThreshold( _Threshold );
    monitor.SetPaused( false );

    // Set the output pin to false but make sure the solenoid is engaged
    (void) DIO::WriteOutputImmediately( OutputFunction::DriveGearboxSolenoid, false );
    EngageSolenoid();
    // Leaky bucket means it will only fault on the 3rd time:
    for ( int i = 0; i < 2; i++ )
    {
        monitor.CheckOutput();
        EXPECT_FALSE( monitor.HasFault() );
    }
    monitor.CheckOutput();
    EXPECT_TRUE( monitor.HasFault() );
}

TEST_F( TestOutputMonitor, TestEngagedDiagnostic )
{
    OutputMonitor monitor;
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    monitor.SetThreshold( _Threshold );
    monitor.SetPaused( false );

    EngageSolenoid();
    monitor.CheckOutput();

    EXPECT_EQ( _EngagedCurrent, monitor.CurrentDiagnostic().CurrentValue() );
}

TEST_F( TestOutputMonitor, TestDisengagedDiagnostic )
{
    OutputMonitor monitor;
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    monitor.SetThreshold( _Threshold );
    monitor.SetPaused( false );

    DisengageSolenoid();
    monitor.CheckOutput();

    EXPECT_EQ( _DisengagedCurrent, monitor.CurrentDiagnostic().CurrentValue() );
}

TEST_F( TestOutputMonitor, TestErrorTolerance )
{
    OutputMonitor monitor;
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    monitor.SetThreshold( _Threshold );
    monitor.SetPaused( false );

    // Ignore the first device error
    DeviceError();
    monitor.CheckOutput();
    EXPECT_FALSE( monitor.HasFault() );

    // Set the Fault on the FIFTH occurrence
    monitor.CheckOutput();
    EXPECT_FALSE( monitor.HasFault() );
    monitor.CheckOutput();
    EXPECT_FALSE( monitor.HasFault() );
    monitor.CheckOutput();
    EXPECT_FALSE( monitor.HasFault() );
    monitor.CheckOutput();
    EXPECT_TRUE( monitor.HasFault() );

    // Heal immediately
    (void) DIO::WriteOutputImmediately( OutputFunction::DriveGearboxSolenoid, true );
    EngageSolenoid();
    monitor.CheckOutput();
    EXPECT_FALSE( monitor.HasFault() );
}

TEST_F( TestOutputMonitor, TestPause )
{
    OutputMonitor monitor;
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    monitor.SetThreshold( _Threshold );
    monitor.SetPaused( false );

    // Disengage
    (void) DIO::WriteOutputImmediately( OutputFunction::DriveGearboxSolenoid, false );
    DisengageSolenoid();

    monitor.CheckOutput();
    EXPECT_FALSE( monitor.HasFault() );
    EXPECT_EQ( _DisengagedCurrent, monitor.CurrentDiagnostic().CurrentValue() );

    // Now pause and engage unexpectedly
    monitor.SetPaused( true );
    EngageSolenoid();
    // No faults even after multiple calls to fill the bucket
    for ( int i = 0; i < 5; i++ )
    {
        monitor.CheckOutput();
        EXPECT_FALSE( monitor.HasFault() );
    }
    // The diagnostic still returns the value from before we paused!
    // This is a little surprising, but its what the code is designed to do
    EXPECT_EQ( _DisengagedCurrent, monitor.CurrentDiagnostic().CurrentValue() );

    // Now unpause - we expect to see a fault after the leaky bucket has filled,
    // and the diagnostic to change
    monitor.SetPaused( false );
    // Leaky bucket means it will only fault on the 3rd time:
    for ( int i = 0; i < 2; i++ )
    {
        monitor.CheckOutput();
        EXPECT_FALSE( monitor.HasFault() );
    }

    monitor.CheckOutput();
    EXPECT_TRUE( monitor.HasFault() );
    EXPECT_EQ( _EngagedCurrent, monitor.CurrentDiagnostic().CurrentValue() );

    // Now pause again. We expect the fault to latch, even if the condition clears
    monitor.SetPaused( true );
    DisengageSolenoid();
    for ( int i = 0; i < 5; i++ )
    {
        monitor.CheckOutput();
        EXPECT_TRUE( monitor.HasFault() );
    }
}

TEST_F( TestOutputMonitor, TestReset )
{
    OutputMonitor monitor;
    monitor.SetHardware( _Channel, _RShunt, _EnablingPin );
    monitor.SetThreshold( _Threshold );
    monitor.SetPaused( false );

    // Engage the solenoid unexpectedly, fill the bucket and check the fault is set
    (void) DIO::WriteOutputImmediately( OutputFunction::DriveGearboxSolenoid, false );
    EngageSolenoid();
    for ( int i = 0; i < 3; i++ )
    {
        monitor.CheckOutput();
    }
    EXPECT_TRUE( monitor.HasFault() );
    EXPECT_EQ( _EngagedCurrent, monitor.CurrentDiagnostic().CurrentValue() );

    // Now Reset: should clear the fault and return NotFitted for the current diagnostic
    monitor.Reset();
    EXPECT_FALSE( monitor.HasFault() );
    EXPECT_EQ( HamJet::Types::HJTypes::CurrentBipolar::NotFitted, monitor.CurrentDiagnostic().CurrentValue() );

    // A subsequent call to CheckOutput resets the current value and faults once the bucket is full
    for ( int i = 0; i < 2; i++ )
    {
        monitor.CheckOutput();
        EXPECT_FALSE( monitor.HasFault() );
        EXPECT_EQ( _EngagedCurrent, monitor.CurrentDiagnostic().CurrentValue() );
    }
    monitor.CheckOutput();
    EXPECT_TRUE( monitor.HasFault() );
}

