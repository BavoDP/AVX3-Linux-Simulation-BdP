/// Mock the variables for PropulsionControlParameters.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"

namespace MockParameters
{
    extern bool GearboxInterfaceIsFittedParam;
    extern bool EngineStateInputIsFittedParam;
    extern bool EngineSpeedInputIsFittedParam;
    extern HamJet::Types::HJTypes::Gain EngineFrequencyToRPMGainParam;
    extern HamJet::Types::HJTypes::RPMBipolar EngineFrequencyToRPMOffsetParam;
    extern uint8_t EngineRPMIntervalsPerRevolutionParam;
    extern bool RolloverStateInputIsFittedParam;
    extern bool EngineDisengageInputIsFittedParam;
    extern HamJet::Types::HJTypes::TriggeringType RolloverStateInputSignalTypeParam;
    extern HamJet::Types::HJTypes::TriggeringType EngineDisengageInputSignalTypeParam;


    extern HamJet::Types::HJTypes::HydraulicPowerDetectionMethod HydraulicPowerDetectionMethodParam;
    extern HamJet::Types::HJTypes::TimeInterval HydraulicPowerTimeThresholdParam;
    extern HamJet::Types::HJTypes::RPM JetShaftSpeedThresholdParam;
    extern HamJet::Types::HJTypes::PressureShort JetHydraulicOilPressureThresholdParam;
    extern HamJet::Types::HJTypes::TimeInterval CheckEngineStateDelayParam;

    extern HamJet::Types::HJTypes::TimeInterval GearChangeWaitTimeParam;
    extern HamJet::Types::HJTypes::TimeInterval GearboxSimulatedFeedbackDelayParam;

    extern HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputEngageLimitParam;
    extern HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputDisengageLimitParam;
    extern HamJet::Types::HJTypes::RPM HighSpeedThrottleEngageToleranceParam;

    extern HamJet::Types::HJTypes::Current GearboxDriveEngagedThresholdParam;
    extern HamJet::Types::HJTypes::Current GearboxNeutralEngagedThresholdParam;
    extern HamJet::Types::HJTypes::Current GearboxBackflushEngagedThresholdParam;

    extern bool GearboxBackflushIsFittedParam;

    extern bool RemoteGearboxControlAvailableWhileEngineInLocalParam;
    extern bool BackupGearboxControlAvailableWhileEngineInLocalParam;
    extern bool LocalGearboxControlAvailableWhileEngineInLocalParam;

    extern HamJet::Types::HJTypes::ThrottleType PrimaryThrottleOutputTypeParam;
    extern HamJet::Types::HJTypes::ThrottleType SecondaryThrottleOutputTypeParam;

    extern HamJet::Types::HJTypes::Voltage PrimaryThrottleVoltageBiasParam;
    extern HamJet::Types::HJTypes::CurrentUltraLow PrimaryThrottleCurrentBiasParam;
    extern HamJet::Types::HJTypes::ResistanceHigh PrimaryThrottleInputImpedanceParam;
    extern HamJet::Types::HJTypes::Voltage SecondaryThrottleVoltageBiasParam;
    extern HamJet::Types::HJTypes::CurrentUltraLow SecondaryThrottleCurrentBiasParam;
    extern HamJet::Types::HJTypes::ResistanceHigh SecondaryThrottleInputImpedanceParam;

    extern HamJet::Types::HJTypes::RatioHigh GearboxDriveRatioParam;
    extern HamJet::Types::HJTypes::RatioHigh GearboxDriveHighRatioParam;
    extern HamJet::Types::HJTypes::RatioHigh GearboxBackflushRatioParam;
    extern HamJet::Types::HJTypes::RatioHigh GearboxAuxiliaryRatioParam;
    extern HamJet::Types::HJTypes::TimeInterval AuxiliaryClutchInhibitDurationAfterMainClutchEngagementParam;
    extern HamJet::Types::HJTypes::TimeInterval ThrottleRampTimeParam;
    extern HamJet::Types::HJTypes::RPM IdleRPMParam;
    extern HamJet::Types::HJTypes::RPM MaximumRPMParam;
    extern HamJet::Types::HJTypes::RPM MaximumElectricOnlyRPMParam;
    extern HamJet::Types::HJTypes::RPM MaximumDieselOnlyRPMParam;
    extern HamJet::Types::HJTypes::RPM MinimumAutomaticDieselRPMParam;
    extern HamJet::Types::HJTypes::TimeInterval AutomaticDieselToElectricDelayParam;
    extern HamJet::Types::HJTypes::RPM AtSpeedShaftSpeedThresholdParam;
    extern HamJet::Types::HJTypes::PercentageUnipolar AtSpeedThrottleThresholdParam;
    extern bool GenerationPowerControlIsFittedParam;
    extern HamJet::Types::HJTypes::TimeInterval AutomaticShaftDisengagementDelayParam;

    extern HamJet::Types::HJTypes::RPM InternalCombustionIdleRPMDeadbandParam;

    extern HamJet::Types::HJTypes::PercentageUnipolar ThrottleForIdenticalDieselAndElectricRPMParam;
    extern HamJet::Types::HJTypes::RPM IdleElectricRPMParam;

    extern HamJet::Types::HJTypes::PowerTremendouslyHighLong ImpellerRatingAt1000Param;

    extern HamJet::Types::HJTypes::VesselPropulsionType PropulsionTypeParam;
    extern bool ForceEngineDisengageOnEntryToBackupOrLocalParam;
    extern bool ForceEngineDisengageOnExitFromBackupOrLocalParam;

    extern HamJet::Types::HJTypes::ElectricMachineCoupling ElectricMachineCouplingParam;
    extern HamJet::Types::HJTypes::ShaftBrakeConfiguration ShaftBrakeConfigurationParam;
    extern HamJet::Types::HJTypes::RPM JetShaftFreewheelingDetectionShaftSpeedParam;
    extern HamJet::Types::HJTypes::TimeInterval JetShaftFreewheelingDetectionTimeParam;
    extern HamJet::Types::HJTypes::RPM ShaftBrakeShaftSpeedThresholdParam;
    extern HamJet::Types::HJTypes::TimeInterval ShaftBrakeEngagementDelayParam;
    extern HamJet::Types::HJTypes::TimeInterval ShaftBrakeMonitorDelayParam;
    extern HamJet::Types::HJTypes::TimeInterval ShaftBrakeNeutralDelayParam;
}
