/// Mock the variables for PCUPropulsionLineParameters.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"

namespace MockParameters
{
    extern bool GearboxInterfaceIsFittedParam;
    extern bool EngineStartInhibitOutputIsFittedParam;
    extern bool EngineStateInputIsFittedParam;
    extern bool EngineSpeedInputIsFittedParam;
    extern HamJet::Types::HJTypes::Gain EngineFrequencyToRPMGainParam;
    extern HamJet::Types::HJTypes::RPMBipolar EngineRPMOffsetParam;
    extern bool RolloverStateInputIsFittedParam;
    extern bool EngineDisengageInputIsFittedParam;


    extern HamJet::Types::HJTypes::RPM JetShaftSpeedThresholdParam;
    extern HamJet::Types::HJTypes::PressureShort JetHydraulicOilPressureThresholdParam;
    extern HamJet::Types::HJTypes::TimeInterval CheckEngineStateDelayParam;

    extern bool GearboxDriveOutputIsFittedParam;
    extern bool GearboxBackflushOutputIsFittedParam;
    extern bool GearboxNeutralOutputIsFittedParam;
    extern bool GearboxDriveFeedbackIsFittedParam;
    extern bool GearboxBackflushFeedbackIsFittedParam;
    extern bool GearboxNeutralFeedbackIsFittedParam;
    extern HamJet::Types::HJTypes::GearboxFeedbackSource gearboxFeedback1Param;
    extern HamJet::Types::HJTypes::GearboxFeedbackSource gearboxFeedback2Param;

    extern HamJet::Types::HJTypes::TimeInterval GearboxSimulatedFeedbackDelayParam;

    extern bool GearboxShiftInhibit1InputIsInvertedParam;
    extern bool GearboxShiftInhibit2InputIsInvertedParam;
    extern bool GearboxFeedbackIsInvertedParam;
    extern HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputEngageLimitParam;
    extern HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputDisengageLimitParam;

    extern HamJet::Types::HJTypes::Current GearboxDriveEngagedThresholdParam;
    extern HamJet::Types::HJTypes::Current GearboxNeutralEngagedThresholdParam;
    extern HamJet::Types::HJTypes::Current GearboxBackflushEngagedThresholdParam;

    extern bool RemoteGearboxControlAvailableWhileEngineInLocalParam;
    extern bool BackupGearboxControlAvailableWhileEngineInLocalParam;
    extern bool LocalGearboxControlAvailableWhileEngineInLocalParam;

    extern HamJet::Types::HJTypes::TimeInterval ThrottleRampTimeParam;
    extern HamJet::Types::HJTypes::RPM IdleRPMParam;
    extern HamJet::Types::HJTypes::RPM MaximumRPMParam;

    extern HamJet::Types::HJTypes::PowerTremendouslyHighLong ImpellerRatingAt1000Param;
}