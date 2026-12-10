#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Timing/TimerManager.h"
#include "HamRTime/Collections/Vector.h"
#include "HJDataUtilities/Convert.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

#include "PropulsionOutputController.h"
#include "MuxManager.h"
#include "GearboxManager.h"
#include "OutputMonitorManager.h"
#include "GearboxManagerTestHelper.h"
#include "GearboxSTM.h"
#include "InterlockOverrideMonitor.h"
#include "DIO.h"

#include "MockPropulsionControlParameters.h"
#include "MockHybridOutputController.h"

using namespace HamJet::Data::Utilities;

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Models;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Collections;
using namespace AVX3;


namespace
{
    GearboxManagerTestHelper* pThis = nullptr;
}

namespace AVX3
{
    // Stubs for MuxManager
    bool MuxManager::HaveMux()
    {
        return true;
    }

    // Stubs for ThrottleManager
    PhysicalThrottle ThrottleManager::ThrottleOutput()
    {
        // Don't check for nullptr - if pThis is nullptr you haven't set the test
        // up properly and that's easier to catch if the test crashes rather
        // than returning PercentageUnipolar::Error which will likely cause the
        // tests to fail but be harder to debug
        return PhysicalThrottle{ pThis->Throttle };
    }
}


GearboxManagerTestHelper::GearboxManagerTestHelper() :
    _engineRPMFunctor( this, &GearboxManagerTestHelper::EngineRPM )
{
    pThis = this;

    MockParameters::GearboxInterfaceIsFittedParam = true;
    MockParameters::GearboxSimulatedFeedbackDelayParam = Convert::IntegerTo<TimeInterval>( 1 );
    MockParameters::ThrottleOutputEngageLimitParam = Convert::IntegerTo<PercentageUnipolar>( 20 );
    MockParameters::ThrottleOutputDisengageLimitParam = Convert::IntegerTo<PercentageUnipolar>( 30 );
    MockParameters::GearboxDriveEngagedThresholdParam = OutputFaultThreshold;
    MockParameters::GearboxNeutralEngagedThresholdParam = OutputFaultThreshold;
    MockParameters::GearboxBackflushEngagedThresholdParam = OutputFaultThreshold;
    MockParameters::GearboxDriveRatioParam = Convert::ConstantTo<RatioHigh>( 0.75 );
}

bool GearboxManagerTestHelper::OutputIsDrive() { return MockHAL::OutputPins[OutputGB_DRV_OUT] && !MockHAL::OutputPins[OutputGB_BACK_OUT] && !MockHAL::OutputPins[InputGB_NEUT_FB]; }
bool GearboxManagerTestHelper::OutputIsNeutral() { return !MockHAL::OutputPins[OutputGB_DRV_OUT] && !MockHAL::OutputPins[OutputGB_BACK_OUT] && MockHAL::OutputPins[InputGB_NEUT_FB]; }
bool GearboxManagerTestHelper::OutputIsBackflush() { return !MockHAL::OutputPins[OutputGB_DRV_OUT] && MockHAL::OutputPins[OutputGB_BACK_OUT] && !MockHAL::OutputPins[InputGB_NEUT_FB]; }
bool GearboxManagerTestHelper::OutputIsNothing() { return !MockHAL::OutputPins[OutputGB_DRV_OUT] && !MockHAL::OutputPins[OutputGB_BACK_OUT] && !MockHAL::OutputPins[InputGB_NEUT_FB]; }

void GearboxManagerTestHelper::SetFeedback( GearboxState state )
{
    MockHAL::InputPins[InputGB_DRV_FB] = ( state == GearboxState::Drive );
    MockHAL::InputPins[InputGB_BACK_FB] = ( state == GearboxState::Backflush );
    MockHAL::InputPins[InputGB_NEUT_FB] = ( state == GearboxState::Neutral );
}

void GearboxManagerTestHelper::SetOutputCurrents( Current drive, Current neutral, Current backflush )
{

    auto adcReading = []( Current current ) -> int32_t
    {
        // The ISL28023 reading is in microVolts
        float voltage = Convert::ToFloat( current) * Convert::ToFloat( OutputMonitorRShunt );
        return (int32_t)( voltage * 1'000'000 );
    };

    MockHAL::ADCChannelReadings[_mockedGearboxDriveOutputMonitor] = adcReading( drive );
    MockHAL::ADCChannelReadSuccess[_mockedGearboxDriveOutputMonitor] = true;
    MockHAL::ADCChannelReadings[_mockedGearboxNeutralOutputMonitor] = adcReading( neutral );
    MockHAL::ADCChannelReadSuccess[_mockedGearboxNeutralOutputMonitor] = true;
    MockHAL::ADCChannelReadings[_mockedGearboxBackflushOutputMonitor] = adcReading( backflush );
    MockHAL::ADCChannelReadSuccess[_mockedGearboxBackflushOutputMonitor] = true;
}

void GearboxManagerTestHelper::ResetTest( GearboxOutputType outputType, GearboxFeedbackType feedbackType )
{
    // The Gearbox Manager depends on DIO's config to figure out what it can drive.
    // This means we need to Flush DIO manually every time we Update the Hardware, to give the test the same "immediate write"
    // behaviour that it was originally written with. This doesn't simulate the actual application, where it can't depend on the timing
    // of DIO::Flush, but this is a Unit Test to test internal logic, not an application-wide integration test.

    // PENDING: To run this test in Parallel with the GearboxManager Test won't work, as it also configures DIO.
    // We don't currently run tests in Parallel so we're OK for now.
    FixedSizeVector<DIO::InputConfiguration, 2> input;
    FixedSizeVector<DIO::OutputConfiguration, 3> output;

    switch ( outputType )
    {
        case GearboxOutputType::OneSolenoid:
        {
            output.Add( { HWMap::OutputPin{ OutputGB_DRV_OUT }, false, OutputFunction::DriveGearboxSolenoid, SwitchState::Closed, TimeIntervalVeryHigh::NotFitted } );
            break;
        }
        case GearboxOutputType::TwoSolenoid:
        {
            output.Add( { HWMap::OutputPin{ OutputGB_DRV_OUT }, false, OutputFunction::DriveGearboxSolenoid, SwitchState::Closed, TimeIntervalVeryHigh::NotFitted } );
            output.Add( { HWMap::OutputPin{ OutputGB_BACK_OUT }, false, OutputFunction::BackflushGearboxSolenoid, SwitchState::Closed, TimeIntervalVeryHigh::NotFitted } );
            break;
        }
        case GearboxOutputType::ThreeSolenoid:
        {
            output.Add( { HWMap::OutputPin{ OutputGB_DRV_OUT }, false, OutputFunction::DriveGearboxSolenoid, SwitchState::Closed, TimeIntervalVeryHigh::NotFitted } );
            output.Add( { HWMap::OutputPin{ OutputGB_NEUT_OUT }, false, OutputFunction::NeutralGearboxSolenoid, SwitchState::Closed, TimeIntervalVeryHigh::NotFitted } );
            output.Add( { HWMap::OutputPin{ OutputGB_BACK_OUT }, false, OutputFunction::BackflushGearboxSolenoid, SwitchState::Closed, TimeIntervalVeryHigh::NotFitted } );
            break;
        }
        case GearboxOutputType::NotFitted:
        default:
        {
            break;
        }
    }

    switch ( feedbackType )
    {
        case GearboxFeedbackType::OneSignal:
        {
            input.Add( { HWMap::InputPin{ InputGB_NEUT_FB }, false, InputFunction::NeutralGearboxFeedback, SwitchState::Closed } );
            break;
        }
        case GearboxFeedbackType::TwoSignal:
        {
            input.Add( { HWMap::InputPin{ InputGB_DRV_FB }, false, InputFunction::DriveGearboxFeedback, SwitchState::Closed } );
            input.Add( { HWMap::InputPin{ InputGB_BACK_FB }, false, InputFunction::BackflushGearboxFeedback, SwitchState::Closed } );
            break;
        }
        case GearboxFeedbackType::Simulated:
        case GearboxFeedbackType::NotFitted:
        default:
        {
            break;
        }
    }

    DIO::Configure( input, output, Span<const DIO::RemoteIOConfiguration*>{ nullptr, nullptr } );

    Throttle = PercentageUnipolar::Minimum;
    SetFeedback( GearboxState::Neutral );
    _state = BaseGearboxSTM::State::Invalid;

    InterlockOverrideMonitor::Init( _mockedInterlocksOverrideInput );
    MockHAL::InputPins[InputOVERRIDE] = false;
    MockHAL::OutputPins[OutputGB_DRV_OUT] = false;
    MockHAL::OutputPins[InputGB_NEUT_FB] = false;
    MockHAL::OutputPins[OutputGB_BACK_OUT] = false;

    static Function<Discrete, bool> neverCheckMockedOutput
    {
        []( bool isFullyInGear )
        {
            (void)isFullyInGear;
            return Discrete::NotFitted;
        }
    };
    GearboxManager::Init( _engineRPMFunctor );

    OutputMonitorManager::Init( _mockedGearboxDriveOutputMonitor,
                                _mockedGBDRIVERShunt,
                                HWMap::OutputPin( OutputGB_DRV_OUT ),
                                _mockedGearboxNeutralOutputMonitor,
                                _mockedGBNEUTRALRShunt,
                                HWMap::OutputPin( OutputGB_NEUT_OUT ),
                                _mockedGearboxBackflushOutputMonitor,
                                _mockedGBBACKFLUSHRShunt,
                                HWMap::OutputPin( OutputGB_BACK_OUT ) );

    MockHybridOutputController::AllowGearShiftAtSpeed = false;

    OutputMonitorManager::HandleNewParametersLoaded();
    GearboxManager::HandleDIOConfigurationUpdated();
}


void GearboxManagerTestHelper::SetState( GearboxState state )
{
    // Emulates the source update that would occur when a gearbox demand arrives in a PGN
    SystemModels::AVX3::SourceEvents eventFlags;
    SystemModels::AVX3::PropulsionLine parentPropulsionLine;
    SystemModels::AVX3::PropulsionOutputController propulsionOutputController;
    constexpr uint32_t heapSize = SystemModels::AVX3::PropulsionOutputController::SizeOfPowertrainOutputSources;
    uint8_t sourceHeapMemory[heapSize];
    HamJet::RTE::Memory::Heap sourceHeap( sourceHeapMemory, heapSize );
    propulsionOutputController.AddPowertrainOutputSources( sourceHeap );
    // Set this up so the Parent Propulsion-Line Bound Location matches the mocked Context
    parentPropulsionLine.SetBoundLocation( PropulsionLineLocation::Unknown );
    propulsionOutputController.SetParent( parentPropulsionLine );

    // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
    auto& autoSource = static_cast<SystemModels::AVX3::GroupedAutoSource<GearboxState>&>( propulsionOutputController.PhysicalGearboxOutput() );

    autoSource.Update( state, 0, eventFlags );
    // ... and do it
    GearboxManager::HandlePowertrainOutputUpdated( propulsionOutputController, eventFlags );

    // And make sure the HW is updated
    GearboxManager::UpdateHardware();
    DIO::Flush();
}


/// Tick our test forward the specified number of milliseconds
///
void GearboxManagerTestHelper::Wait( uint32_t ms )
{
    for ( uint32_t i = 0; i < ms; i++ )
    {
        Tick();
    }
}

/// Tick our test forward
///
/// We must call TimerManager::TickAll(), because GearboxSTM uses a HamJet::RTE::Timing::Timer (which does a callback on expiry)
///
void GearboxManagerTestHelper::Tick()
{
    MockSystemTick::Tick();
    TimerManager::TickAll();

    if ( SystemTick::GetTickCount() % 100 == 0 )
    {
        // These are ticked every 100 System Ticks
        OutputMonitorManager::Tick();
        GearboxManager::UpdateHardware();
        DIO::Flush();

        // Check for valid state after each write ... so that we can ensure that the two steps of writing X and Y do not create an invalid output glitch
        switch ( _state )
        {
        case BaseGearboxSTM::State::EngagingDrive:
        case BaseGearboxSTM::State::Drive:
        case BaseGearboxSTM::State::DisengagingDrive:
            EXPECT_FALSE( OutputIsBackflush() );
            break;
        case BaseGearboxSTM::State::EngagingBackflush:
        case BaseGearboxSTM::State::Backflush:
        case BaseGearboxSTM::State::DisengagingBackflush:
            EXPECT_FALSE( OutputIsDrive() );
            break;
        case BaseGearboxSTM::State::Invalid:
        case BaseGearboxSTM::State::Neutral:
        case BaseGearboxSTM::State::Unknown:
        case BaseGearboxSTM::State::CancellingDriveEngagement:
        case BaseGearboxSTM::State::CancellingBackflushEngagement:
            break;
        }
    }
    if ( SystemTick::GetTickCount() % 500 == 0 )
    {
        // Gearbox manager is ticked every 500 System Ticks
        GearboxManager::Tick();
    }
}

// Trigger stubs for GearboxSTM
namespace AVX3
{
    void GearboxSTM::StateChanged(const GearboxSTM* pgearbox, BaseGearboxSTM::State previous, BaseGearboxSTM::State current)
    {
        pThis->RecordState( current );
        GearboxManager::HandleStateChanged( previous, current );
    }
    void GearboxSTM::SignalEmitted( const GearboxSTM* pgearbox, Signal signal ) {}
}

