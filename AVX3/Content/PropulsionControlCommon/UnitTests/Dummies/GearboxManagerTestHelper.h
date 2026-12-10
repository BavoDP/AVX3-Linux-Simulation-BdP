#pragma once

#include "HJHAL/HAL.h"
#include "HJHAL/Dummies/MockHAL.mock.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "Generated/BaseGearboxSTM.h"
#include "HamRTime/Patterns/Functor.h"

class GearboxManagerTestHelper
{
public:
    GearboxManagerTestHelper();

    HamJet::Types::HJTypes::PercentageUnipolar Throttle;

public:

    //// mock the GPIO Pins
    static const int InputGB_DRV_FB = 0;
    static const int InputGB_BACK_FB = 1;
    static const int InputGB_NEUT_FB = 2;
    static const int InputSHIFT_INHIBIT1 = 3;
    static const int InputSHIFT_INHIBIT2 = 4;
    static const int InputOVERRIDE = 5;

    static const int InputGB_FB_1 = 6;
    static const int InputGB_FB_2 = 7;

    static const int OutputGB_DRV_OUT = 0;
    static const int OutputGB_BACK_OUT = 1;
    static const int OutputGB_NEUT_OUT = 2;

    static const int ADCGB_DRIVE_VSENSE = 0;
    static const int ADCGB_NEUTRAL_VSENSE = 1;
    static const int ADCGB_BACKFLUSH_VSENSE = 2;

    static constexpr auto SolenoidEngagedCurrent = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Current>( 0.2 );
    static constexpr auto SolenoidAlmostEngagedCurrent = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Current>( 0.19 );
    static constexpr auto SolenoidDisengagedCurrent = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Current>( 0 );
    // Set the threshold to exactly the engaged current:
    static constexpr auto OutputFaultThreshold = SolenoidEngagedCurrent;
    static constexpr auto OutputMonitorRShunt = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::ResistanceSuperLow>( 0.022 );

    bool OutputIsDrive();
    bool OutputIsNeutral();
    bool OutputIsBackflush();
    bool OutputIsNothing();

    void SetFeedback( HamJet::Types::HJTypes::GearboxState state );

    void SetOutputCurrents( HamJet::Types::HJTypes::Current drive,
                            HamJet::Types::HJTypes::Current neutral,
                            HamJet::Types::HJTypes::Current backflush );

    void RecordState( AVX3::BaseGearboxSTM::State current )
    {
        _state = current;
    }


    void ResetTest( HamJet::Types::HJTypes::GearboxOutputType outputType,
                    HamJet::Types::HJTypes::GearboxFeedbackType feedbackType );

    void SetState( HamJet::Types::HJTypes::GearboxState state );


    HamJet::Types::HJTypes::RPM EngineRPM() { return _engineRPM; }
    void SetEngineRPM( HamJet::Types::HJTypes::RPM rpm ) { _engineRPM = rpm; }
    void SetEngineRPM( HamJet::Types::HJTypes::RPM shaftRPM, HamJet::Types::HJTypes::RatioHigh ratio )
    {
        _engineRPM = HamJet::Data::Utilities::Convert::MultiplyByRatio( shaftRPM, ratio );
    }


    /// Tick our test forward the specified number of milliseconds
    ///
    void Wait( uint32_t ms );

protected:

    /// Tick our test forward
    ///
    /// We must call TimerManager::TickAll(), because GearboxSTM uses a HamJet::RTE::Timing::Timer (which does a callback on expiry)
    ///
    void Tick();

private:
    AVX3::BaseGearboxSTM::State _state = AVX3::BaseGearboxSTM::State::Invalid;

    HamJet::Drivers::HWMap::InputPin _mockedGearboxDriveFeedbackInput = HamJet::Drivers::HWMap::InputPin( InputGB_DRV_FB );
    HamJet::Drivers::HWMap::InputPin _mockedGearboxBackFlushFeedbackInput = HamJet::Drivers::HWMap::InputPin( InputGB_BACK_FB );
    HamJet::Drivers::HWMap::InputPin _mockedGearboxNeutralFeedbackInput = HamJet::Drivers::HWMap::InputPin( InputGB_NEUT_FB );

    HamJet::Drivers::HWMap::InputPin _mockedGearboxFeedback1Input = HamJet::Drivers::HWMap::InputPin( InputGB_FB_1 );
    HamJet::Drivers::HWMap::InputPin _mockedGearboxFeedback2Input = HamJet::Drivers::HWMap::InputPin( InputGB_FB_2 );

    HamJet::Drivers::HWMap::InputPin _mockedGearboxShiftInhibit1Input = HamJet::Drivers::HWMap::InputPin( InputSHIFT_INHIBIT1 );
    HamJet::Drivers::HWMap::InputPin _mockedGearboxShiftInhibit2Input = HamJet::Drivers::HWMap::InputPin( InputSHIFT_INHIBIT2 );
    HamJet::Drivers::HWMap::InputPin _mockedInterlocksOverrideInput = HamJet::Drivers::HWMap::InputPin( InputOVERRIDE );

    HamJet::Drivers::HWMap::OutputPin _mockedGearboxgearboxSelectDrive = HamJet::Drivers::HWMap::OutputPin( OutputGB_DRV_OUT );
    HamJet::Drivers::HWMap::OutputPin _mockedGearboxgearboxSelectBackflush = HamJet::Drivers::HWMap::OutputPin( OutputGB_BACK_OUT );
    HamJet::Drivers::HWMap::OutputPin _mockedGearboxgearboxSelectNeutral = HamJet::Drivers::HWMap::OutputPin( OutputGB_NEUT_OUT );

    HamJet::Drivers::HWMap::ADCChannel _mockedGearboxDriveOutputMonitor = HamJet::Drivers::HWMap::ADCChannel( ADCGB_DRIVE_VSENSE );
    HamJet::Types::HJTypes::ResistanceSuperLow _mockedGBDRIVERShunt = OutputMonitorRShunt;
    HamJet::Drivers::HWMap::ADCChannel _mockedGearboxNeutralOutputMonitor = HamJet::Drivers::HWMap::ADCChannel( ADCGB_NEUTRAL_VSENSE );
    HamJet::Types::HJTypes::ResistanceSuperLow _mockedGBNEUTRALRShunt = OutputMonitorRShunt;
    HamJet::Drivers::HWMap::ADCChannel _mockedGearboxBackflushOutputMonitor = HamJet::Drivers::HWMap::ADCChannel( ADCGB_BACKFLUSH_VSENSE );
    HamJet::Types::HJTypes::ResistanceSuperLow _mockedGBBACKFLUSHRShunt = OutputMonitorRShunt;

    HamJet::Types::HJTypes::RPM _engineRPM = HamJet::Types::HJTypes::RPM::NotFitted;

    HamJet::RTE::Patterns::Functor<GearboxManagerTestHelper, HamJet::Types::HJTypes::RPM> _engineRPMFunctor;

};
