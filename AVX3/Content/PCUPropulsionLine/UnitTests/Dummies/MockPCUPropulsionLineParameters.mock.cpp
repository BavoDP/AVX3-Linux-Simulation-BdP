/// Mock the PCUPropulsionLineParameters for Unit Tests.
///
///

// Includes
#include "MockPCUPropulsionLineParameters.mock.h"
#include "PCUPropulsionLineParameters.h"
#include "HJDataUtilities/Convert.h"

bool MockParameters::GearboxInterfaceIsFittedParam = false;
bool MockParameters::EngineStartInhibitOutputIsFittedParam = false;
bool MockParameters::EngineStateInputIsFittedParam = false;
bool MockParameters::EngineSpeedInputIsFittedParam = false;
HamJet::Types::HJTypes::Gain MockParameters::EngineFrequencyToRPMGainParam = 0;
HamJet::Types::HJTypes::RPMBipolar MockParameters::EngineRPMOffsetParam = HamJet::Types::HJTypes::RPMBipolar::NotFitted;

bool MockParameters::RolloverStateInputIsFittedParam = false;
bool MockParameters::EngineDisengageInputIsFittedParam = false;

HamJet::Types::HJTypes::RPM MockParameters::JetShaftSpeedThresholdParam = 0;
HamJet::Types::HJTypes::PressureShort MockParameters::JetHydraulicOilPressureThresholdParam = 0;
HamJet::Types::HJTypes::TimeInterval MockParameters::CheckEngineStateDelayParam = 0;

bool MockParameters::GearboxDriveOutputIsFittedParam = false;
bool MockParameters::GearboxBackflushOutputIsFittedParam = false;
bool MockParameters::GearboxNeutralOutputIsFittedParam = false;
bool MockParameters::GearboxDriveFeedbackIsFittedParam = false;
bool MockParameters::GearboxBackflushFeedbackIsFittedParam = false;
bool MockParameters::GearboxNeutralFeedbackIsFittedParam = false;
HamJet::Types::HJTypes::GearboxFeedbackSource MockParameters::gearboxFeedback1Param = HamJet::Types::HJTypes::GearboxFeedbackSource::NotFitted;
HamJet::Types::HJTypes::GearboxFeedbackSource MockParameters::gearboxFeedback2Param = HamJet::Types::HJTypes::GearboxFeedbackSource::NotFitted;

HamJet::Types::HJTypes::TimeInterval MockParameters::GearboxSimulatedFeedbackDelayParam = 0;

bool MockParameters::GearboxShiftInhibit1InputIsInvertedParam = false;
bool MockParameters::GearboxShiftInhibit2InputIsInvertedParam = false;
bool MockParameters::GearboxFeedbackIsInvertedParam = false;
HamJet::Types::HJTypes::PercentageUnipolar MockParameters::ThrottleOutputEngageLimitParam = 0;
HamJet::Types::HJTypes::PercentageUnipolar MockParameters::ThrottleOutputDisengageLimitParam = 0;

HamJet::Types::HJTypes::Current MockParameters::GearboxDriveEngagedThresholdParam = HamJet::Types::HJTypes::Current::NotFitted;
HamJet::Types::HJTypes::Current MockParameters::GearboxNeutralEngagedThresholdParam = HamJet::Types::HJTypes::Current::NotFitted;
HamJet::Types::HJTypes::Current MockParameters::GearboxBackflushEngagedThresholdParam = HamJet::Types::HJTypes::Current::NotFitted;
bool MockParameters::RemoteGearboxControlAvailableWhileEngineInLocalParam = true;
bool MockParameters::BackupGearboxControlAvailableWhileEngineInLocalParam = true;
bool MockParameters::LocalGearboxControlAvailableWhileEngineInLocalParam = true;

HamJet::Types::HJTypes::TimeInterval MockParameters::ThrottleRampTimeParam = 0;
HamJet::Types::HJTypes::RPM MockParameters::IdleRPMParam = 0;
HamJet::Types::HJTypes::RPM MockParameters::MaximumRPMParam = 0;

HamJet::Types::HJTypes::PowerTremendouslyHighLong MockParameters::ImpellerRatingAt1000Param =
    HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PowerTremendouslyHighLong>( 35000 );

// Class Implementation
namespace AVX3
{

    using namespace MockParameters;

    bool PCUPropulsionLineParameters::AllowHybridModeTransitionsAtSpeed()
    {
        return false;
    }

    bool PCUPropulsionLineParameters::GearboxInterfaceIsFitted()
    {
        return GearboxInterfaceIsFittedParam;
    }

    bool PropulsionControlParameters::EngineStartInhibitOutputIsFitted()
    {
        return EngineStartInhibitOutputIsFittedParam;
    }

    bool PropulsionControlParameters::EngineStateInputIsFitted()
    {
        return EngineStateInputIsFittedParam;
    }

    bool PropulsionControlParameters::EngineSpeedInputIsFitted()
    {
        return EngineSpeedInputIsFittedParam;
    }

    HamJet::Types::HJTypes::Gain PropulsionControlParameters::EngineFrequencyToRPMGain()
    {
        return EngineFrequencyToRPMGainParam;
    }

    HamJet::Types::HJTypes::RPMBipolar PCUPropulsionLineParameters::EngineFrequencyToRPMOffset()
    {
        return EngineRPMOffsetParam;
    }

    bool PropulsionControlParameters::RolloverStateInputIsFitted()
    {
        return RolloverStateInputIsFittedParam;
    }

    bool PropulsionControlParameters::EngineDisengageInputIsFitted()
    {
        return EngineDisengageInputIsFittedParam;
    }

    HamJet::Types::HJTypes::RPM PropulsionControlParameters::JetShaftSpeedThreshold()
    {
        return JetShaftSpeedThresholdParam;
    }

    HamJet::Types::HJTypes::PressureShort PropulsionControlParameters::JetHydraulicOilPressureThreshold()
    {
        return JetHydraulicOilPressureThresholdParam;
    }

    HamJet::Types::HJTypes::TimeInterval PropulsionControlParameters::CheckEngineStateDelay()
    {
        return CheckEngineStateDelayParam;
    }

    bool PropulsionControlParameters::GearboxOutputsNotFitted()
    {
        return ( !GearboxDriveOutputIsFittedParam &&
            !GearboxBackflushOutputIsFittedParam &&
            !GearboxNeutralOutputIsFittedParam );
    }

    bool PropulsionControlParameters::GearboxDriveOutputIsFitted()
    {
        return GearboxDriveOutputIsFittedParam;
    }

    bool PropulsionControlParameters::GearboxBackflushOutputIsFitted()
    {
        return GearboxBackflushOutputIsFittedParam;
    }

    bool PropulsionControlParameters::GearboxNeutralOutputIsFitted()
    {
        return GearboxNeutralOutputIsFittedParam;
    }

    bool PropulsionControlParameters::GearboxFeedbackNotFitted()
    {
        return ( !GearboxDriveFeedbackIsFittedParam &&
            !GearboxBackflushFeedbackIsFittedParam &&
            !GearboxNeutralFeedbackIsFittedParam );
    }

    bool PropulsionControlParameters::GearboxDriveFeedbackIsFitted()
    {
        return GearboxDriveFeedbackIsFittedParam;
    }

    bool PropulsionControlParameters::GearboxBackflushFeedbackIsFitted()
    {
        return GearboxBackflushFeedbackIsFittedParam;
    }

    bool PropulsionControlParameters::GearboxNeutralFeedbackIsFitted()
    {
        return GearboxNeutralFeedbackIsFittedParam;
    }


    HamJet::Types::HJTypes::GearboxFeedbackSource PropulsionControlParameters::GearboxFeedback1()
    {
        return gearboxFeedback1Param;
    }

    HamJet::Types::HJTypes::GearboxFeedbackSource PropulsionControlParameters::GearboxFeedback2()
    {
        return gearboxFeedback1Param;
    }

    HamJet::Types::HJTypes::TimeInterval PropulsionControlParameters::GearboxSimulatedFeedbackEngageTime()
    {
        // Mocks have symmetrical simulated gearbox feedback
        return GearboxSimulatedFeedbackDelayParam;
    }

    HamJet::Types::HJTypes::TimeInterval PropulsionControlParameters::GearboxSimulatedFeedbackDisengageTime()
    {
        // Mocks have symmetrical simulated gearbox feedback
        return GearboxSimulatedFeedbackDelayParam;
    }

    bool PropulsionControlParameters::GearboxShiftInhibit1InputIsInverted()
    {
        return GearboxShiftInhibit1InputIsInvertedParam;
    }

    bool PropulsionControlParameters::GearboxShiftInhibit2InputIsInverted()
    {
        return GearboxShiftInhibit2InputIsInvertedParam;
    }

    bool PropulsionControlParameters::GearboxFeedbackIsInverted()
    {
        return GearboxFeedbackIsInvertedParam;
    }

    HamJet::Types::HJTypes::PercentageUnipolar PropulsionControlParameters::ThrottleOutputEngageLimit()
    {
        return ThrottleOutputEngageLimitParam;
    }

    HamJet::Types::HJTypes::PercentageUnipolar PropulsionControlParameters::ThrottleOutputDisengageLimit()
    {
        return ThrottleOutputDisengageLimitParam;
    }

    HamJet::Types::HJTypes::Current PropulsionControlParameters::GearboxDriveEngagedThreshold()
    {
        return GearboxDriveEngagedThresholdParam;
    }

    HamJet::Types::HJTypes::Current PropulsionControlParameters::GearboxNeutralEngagedThreshold()
    {
        return GearboxNeutralEngagedThresholdParam;
    }

    HamJet::Types::HJTypes::Current PropulsionControlParameters::GearboxBackflushEngagedThreshold()
    {
        return GearboxBackflushEngagedThresholdParam;
    }

    bool PropulsionControlParameters::RemoteGearboxControlAvailableWhileEngineInLocal()
    {
        return RemoteGearboxControlAvailableWhileEngineInLocalParam;
    }

    bool PropulsionControlParameters::BackupGearboxControlAvailableWhileEngineInLocal()
    {
        return BackupGearboxControlAvailableWhileEngineInLocalParam;
    }

    bool PropulsionControlParameters::LocalGearboxControlAvailableWhileEngineInLocal()
    {
        return LocalGearboxControlAvailableWhileEngineInLocalParam;
    }

    HamJet::Types::HJTypes::TimeInterval PCUPropulsionLineParameters::ThrottleRampTime()
    {
        return ThrottleRampTimeParam;
    }

    HamJet::Types::HJTypes::RPM PCUPropulsionLineParameters::IdleRPM()
    {
        return IdleRPMParam;
    }

    HamJet::Types::HJTypes::RPM PCUPropulsionLineParameters::IdleElectricRPM()
    {
        return IdleRPMParam;
    }

    HamJet::Types::HJTypes::RPM PCUPropulsionLineParameters::MaximumRPM()
    {
        return MaximumRPMParam;
    }

    HamJet::Types::HJTypes::RPM PCUPropulsionLineParameters::MaximumElectricOnlyRPM()
    {
        return MaximumRPMParam;
    }

    HamJet::Types::HJTypes::PercentageUnipolar PCUPropulsionLineParameters::ThrottleForIdenticalDieselAndElectricRPM()
    {
        return HamJet::Types::HJTypes::PercentageUnipolar::NotFitted;
    }

    HamJet::Types::HJTypes::TimeInterval PCUPropulsionLineParameters::AutomaticEngineStartGiveUpTime()
    {
        return HamJet::Types::HJTypes::TimeInterval::NotFitted;
    }

    HamJet::Types::HJTypes::TimeIntervalUltraHigh PCUPropulsionLineParameters::AutomaticEngineStopDelay()
    {
        return HamJet::Types::HJTypes::TimeIntervalUltraHigh::NotFitted;
    }

    HamJet::Types::HJTypes::PowerTremendouslyHighLong PCUPropulsionLineParameters::ImpellerRatingAt1000()
    {
        return ImpellerRatingAt1000Param;
    }

    HamJet::Types::HJTypes::ShaftSpeedThrottleDemandPair PCUPropulsionLineParameters::ShaftSpeedThrottleResponse( uint_fast8_t instance )
    {
        return {};
    }

    HamJet::Types::HJTypes::Ratio PCUPropulsionLineParameters::GearboxRatio()
    {
        return HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Ratio>( 1.0 );
    }
}
