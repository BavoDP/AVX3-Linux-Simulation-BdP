/// Mock the PropulsionControlParameters for Unit Tests.
///
///

// Includes
#include "MockPropulsionControlParameters.h"
#include "PropulsionControlParameters.h"
#include "PropulsionControlMeasurements.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;


bool MockParameters::GearboxInterfaceIsFittedParam = false;
bool MockParameters::EngineStateInputIsFittedParam = false;
bool MockParameters::EngineSpeedInputIsFittedParam = false;
uint8_t MockParameters::EngineRPMIntervalsPerRevolutionParam = 0;

bool MockParameters::RolloverStateInputIsFittedParam = false;
bool MockParameters::EngineDisengageInputIsFittedParam = false;
TriggeringType MockParameters::RolloverStateInputSignalTypeParam = TriggeringType::EdgeTriggered;
TriggeringType MockParameters::EngineDisengageInputSignalTypeParam = TriggeringType::EdgeTriggered;

HydraulicPowerDetectionMethod MockParameters::HydraulicPowerDetectionMethodParam = HydraulicPowerDetectionMethod::NotFitted;
TimeInterval MockParameters::HydraulicPowerTimeThresholdParam = TimeInterval::NotFitted;
RPM MockParameters::JetShaftSpeedThresholdParam = 0;
PressureShort MockParameters::JetHydraulicOilPressureThresholdParam = 0;
TimeInterval MockParameters::CheckEngineStateDelayParam = 0;

TimeInterval MockParameters::GearChangeWaitTimeParam = TimeInterval::FromConstant( 5 );
TimeInterval MockParameters::GearboxSimulatedFeedbackDelayParam = 0;

PercentageUnipolar MockParameters::ThrottleOutputEngageLimitParam = PercentageUnipolar::FromConstant( 0 );
PercentageUnipolar MockParameters::ThrottleOutputDisengageLimitParam = PercentageUnipolar::FromConstant( 0 );
RPM MockParameters::HighSpeedThrottleEngageToleranceParam = RPM::NotFitted;

Current MockParameters::GearboxDriveEngagedThresholdParam = Current::NotFitted;
Current MockParameters::GearboxNeutralEngagedThresholdParam = Current::NotFitted;
Current MockParameters::GearboxBackflushEngagedThresholdParam = Current::NotFitted;
bool MockParameters::RemoteGearboxControlAvailableWhileEngineInLocalParam = true;
bool MockParameters::BackupGearboxControlAvailableWhileEngineInLocalParam = true;
bool MockParameters::LocalGearboxControlAvailableWhileEngineInLocalParam = true;

bool MockParameters::GearboxBackflushIsFittedParam = false;


ThrottleType MockParameters::PrimaryThrottleOutputTypeParam( ThrottleType::Invalid );
ThrottleType MockParameters::SecondaryThrottleOutputTypeParam( ThrottleType::Invalid );
Voltage MockParameters::PrimaryThrottleVoltageBiasParam = Voltage::Error;
CurrentUltraLow MockParameters::PrimaryThrottleCurrentBiasParam = CurrentUltraLow::Error;
ResistanceHigh MockParameters::PrimaryThrottleInputImpedanceParam = ResistanceHigh::Error;
Voltage MockParameters::SecondaryThrottleVoltageBiasParam = Voltage::Error;
CurrentUltraLow MockParameters::SecondaryThrottleCurrentBiasParam = CurrentUltraLow::Error;
ResistanceHigh MockParameters::SecondaryThrottleInputImpedanceParam = ResistanceHigh::Error;

RatioHigh MockParameters::GearboxDriveRatioParam = Ratio::Error;
RatioHigh MockParameters::GearboxDriveHighRatioParam = Ratio::Error;
RatioHigh MockParameters::GearboxBackflushRatioParam = Ratio::Error;
RatioHigh MockParameters::GearboxAuxiliaryRatioParam = Ratio::Error;
TimeInterval MockParameters::AuxiliaryClutchInhibitDurationAfterMainClutchEngagementParam = TimeInterval::Error;
TimeInterval MockParameters::ThrottleRampTimeParam = 0;
RPM MockParameters::IdleRPMParam = 0;
RPM MockParameters::MaximumRPMParam = 0;
RPM MockParameters::MaximumElectricOnlyRPMParam = 0;
RPM MockParameters::MaximumDieselOnlyRPMParam = 0;
RPM MockParameters::MinimumAutomaticDieselRPMParam = 0;
TimeInterval MockParameters::AutomaticDieselToElectricDelayParam = 0;
bool MockParameters::GenerationPowerControlIsFittedParam = 0;
RPM MockParameters::AtSpeedShaftSpeedThresholdParam = Convert::ConstantTo<RPM>( 800 );
PercentageUnipolar MockParameters::AtSpeedThrottleThresholdParam = Convert::ConstantTo<PercentageUnipolar>( 20 );
// NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
TimeInterval MockParameters::AutomaticShaftDisengagementDelayParam = TimeInterval::Minimum;

RPM MockParameters::InternalCombustionIdleRPMDeadbandParam = Convert::ConstantTo<RPM>( 10 );

RPM MockParameters::IdleElectricRPMParam = 0;
PercentageUnipolar MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = PercentageUnipolar::NotFitted;

PowerTremendouslyHighLong MockParameters::ImpellerRatingAt1000Param =
HamJet::Data::Utilities::Convert::ConstantTo<PowerTremendouslyHighLong>( 35000 );

VesselPropulsionType MockParameters::PropulsionTypeParam = VesselPropulsionType::InternalCombustion;

bool MockParameters::ForceEngineDisengageOnEntryToBackupOrLocalParam = false;
bool MockParameters::ForceEngineDisengageOnExitFromBackupOrLocalParam = false;

ElectricMachineCoupling MockParameters::ElectricMachineCouplingParam = ElectricMachineCoupling::NotFitted;
ShaftBrakeConfiguration MockParameters::ShaftBrakeConfigurationParam = ShaftBrakeConfiguration::NotFitted;
RPM MockParameters::JetShaftFreewheelingDetectionShaftSpeedParam = 0;
TimeInterval MockParameters::JetShaftFreewheelingDetectionTimeParam = 0;
RPM MockParameters::ShaftBrakeShaftSpeedThresholdParam = 0;
TimeInterval MockParameters::ShaftBrakeEngagementDelayParam = 0;
TimeInterval MockParameters::ShaftBrakeMonitorDelayParam = 0;
TimeInterval MockParameters::ShaftBrakeNeutralDelayParam = 0;
// Class Implementation
namespace AVX3
{

    using namespace MockParameters;

    bool PropulsionControlParameters::RolloverStateInputIsFitted()
    {
        return RolloverStateInputIsFittedParam;
    }

    bool PropulsionControlParameters::EngineDisengageInputIsFitted()
    {
        return EngineDisengageInputIsFittedParam;
    }

    TriggeringType PropulsionControlParameters::RolloverStateInputSignalType()
    {
        return RolloverStateInputSignalTypeParam;
    }

    TriggeringType PropulsionControlParameters::EngineDisengageInputSignalType()
    {
        return EngineDisengageInputSignalTypeParam;
    }


    bool PropulsionControlParameters::GearboxInterfaceIsFitted()
    {
        return GearboxInterfaceIsFittedParam;
    }

    bool PropulsionControlParameters::EngineStateInputIsFitted()
    {
        return EngineStateInputIsFittedParam;
    }

    bool PropulsionControlParameters::EngineSpeedInputIsFitted()
    {
        return EngineSpeedInputIsFittedParam;
    }

    uint8_t PropulsionControlParameters::EngineRPMIntervalsPerRevolution()
    {
        return EngineRPMIntervalsPerRevolutionParam;
    }

    HJTypes::HydraulicPowerDetectionMethod PropulsionControlParameters::HydraulicPowerDetectionMethod()
    {
        return HydraulicPowerDetectionMethodParam;
    }

    TimeInterval PropulsionControlParameters::HydraulicPowerTimeThreshold()
    {
        return HydraulicPowerTimeThresholdParam;
    }

    JetShaftRPM PropulsionControlParameters::JetShaftSpeedThreshold()
    {
        return JetShaftRPM{ JetShaftSpeedThresholdParam };
    }

    PressureShort PropulsionControlParameters::JetHydraulicOilPressureThreshold()
    {
        return JetHydraulicOilPressureThresholdParam;
    }

    TimeInterval PropulsionControlParameters::CheckEngineStateDelay()
    {
        return CheckEngineStateDelayParam;
    }

    TimeInterval PropulsionControlParameters::GearChangeWaitTime()
    {
        return GearChangeWaitTimeParam;
    }

    TimeInterval PropulsionControlParameters::GearboxSimulatedFeedbackEngageTime()
    {
        // Mocks have symmetrical simulated gearbox feedback
        return GearboxSimulatedFeedbackDelayParam;
    }

    TimeInterval PropulsionControlParameters::GearboxSimulatedFeedbackDisengageTime()
    {
        // Mocks have symmetrical simulated gearbox feedback
        return GearboxSimulatedFeedbackDelayParam;
    }

    LinearThrottle PropulsionControlParameters::ThrottleOutputEngageLimit()
    {
        return LinearThrottle{ ThrottleOutputEngageLimitParam };
    }

    LinearThrottle PropulsionControlParameters::ThrottleOutputDisengageLimit()
    {
        return LinearThrottle{ ThrottleOutputDisengageLimitParam };
    }

    JetShaftRPM PropulsionControlParameters::HighSpeedEngageTolerance()
    {
        return JetShaftRPM{ HighSpeedThrottleEngageToleranceParam };
    }

    Current PropulsionControlParameters::GearboxDriveEngagedThreshold()
    {
        return GearboxDriveEngagedThresholdParam;
    }

    Current PropulsionControlParameters::GearboxNeutralEngagedThreshold()
    {
        return GearboxNeutralEngagedThresholdParam;
    }

    Current PropulsionControlParameters::GearboxBackflushEngagedThreshold()
    {
        return GearboxBackflushEngagedThresholdParam;
    }

    bool PropulsionControlParameters::GearboxBackflushIsFitted()
    {
        return GearboxBackflushIsFittedParam;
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

    ThrottleType PropulsionControlParameters::PrimaryThrottleOutputType()
    {
        return PrimaryThrottleOutputTypeParam;
    }

    ThrottleType PropulsionControlParameters::SecondaryThrottleOutputType()
    {
        return SecondaryThrottleOutputTypeParam;
    }


    Voltage PropulsionControlParameters::PrimaryThrottleVoltageBias()
    {
        return PrimaryThrottleVoltageBiasParam;
    }

    CurrentUltraLow PropulsionControlParameters::PrimaryThrottleCurrentBias()
    {
        return PrimaryThrottleCurrentBiasParam;
    }

    ResistanceHigh PropulsionControlParameters::PrimaryThrottleInputImpedance()
    {
        return PrimaryThrottleInputImpedanceParam;
    }

    Voltage PropulsionControlParameters::SecondaryThrottleVoltageBias()
    {
        return SecondaryThrottleVoltageBiasParam;
    }

    CurrentUltraLow PropulsionControlParameters::SecondaryThrottleCurrentBias()
    {
        return SecondaryThrottleCurrentBiasParam;
    }

    ResistanceHigh PropulsionControlParameters::SecondaryThrottleInputImpedance()
    {
        return SecondaryThrottleInputImpedanceParam;
    }

    RatioHigh PropulsionControlParameters::GearboxDriveRatio()
    {
        return GearboxDriveRatioParam;
    }

    RatioHigh PropulsionControlParameters::GearboxDriveHighRatio()
    {
        return GearboxDriveHighRatioParam;
    }

    RatioHigh PropulsionControlParameters::GearboxBackflushRatio()
    {
        return GearboxBackflushRatioParam;
    }

    RatioHigh PropulsionControlParameters::GearboxAuxiliaryRatio()
    {
        return GearboxAuxiliaryRatioParam;
    }

    RPM PropulsionControlParameters::AuxiliaryClutchMinimumPTIEngageRPM()
    {
        return RPM::NotFitted;
    }

    RPM PropulsionControlParameters::AuxiliaryClutchMaximumPTIEngageRPM()
    {
        return RPM::NotFitted;
    }

    RPM PropulsionControlParameters::AuxiliaryClutchPTIEngageRPMTolerance()
    {
        return RPM::NotFitted;
    }

    RPM PropulsionControlParameters::AuxiliaryClutchMinimumPTIDisengageRPM()
    {
        return RPM::NotFitted;
    }

    RPM PropulsionControlParameters::AuxiliaryClutchMaximumPTIDisengageRPM()
    {
        return RPM::NotFitted;
    }

    RPM PropulsionControlParameters::AuxiliaryClutchPTIDisengageRPMTolerance()
    {
        return RPM::NotFitted;
    }

    TimeInterval PropulsionControlParameters::AuxiliaryClutchInhibitDurationAfterMainClutchEngagement()
    {
        return AuxiliaryClutchInhibitDurationAfterMainClutchEngagementParam;
    }

    TimeInterval PropulsionControlParameters::AutomaticShaftDisengagementDelay()
    {
        // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
        return AutomaticShaftDisengagementDelayParam;
    }

    LinearThrottle PropulsionControlParameters::AtSpeedThrottleThreshold()
    {
        return LinearThrottle{ AtSpeedThrottleThresholdParam };
    }

    TorqueBipolar PropulsionControlParameters::MatchedTorqueTolerance()
    {
        // Same as prior hard coded CloseEnough<TorqueBipolar>
        return TorqueBipolar::FromConstant( 50 );
    }

    RPMBipolar PropulsionControlParameters::ElectricMachineIsStoppedThreshold()
    {
        // Same as prior hard coded CloseEnough<RPMBipolar>
        return RPMBipolar::FromConstant( 100 );
    }

    TorqueBipolar PropulsionControlParameters::BoostIsDisengagedThreshold()
    {
        // Same as prior hard coded CloseEnough<TorqueBipolar>
        return TorqueBipolar::FromConstant( 50 );
    }

    PowerUltraHighBipolar PropulsionControlParameters::GenerationIsDisengagedThreshold()
    {
        // Same as prior hard coded CloseEnough<PowerUltraHighBipolar>
        return PowerUltraHighBipolar::FromConstant( 5000 );
    }

    RPM PropulsionControlParameters::MinimumGenerationEngageRPM()
    {
        return RPM::NotFitted;
    }

    RPM PropulsionControlParameters::MaximumGenerationEngageRPM()
    {
        return RPM::NotFitted;
    }

    RPM PropulsionControlParameters::GenerationEngageRPMTolerance()
    {
        return RPM::NotFitted;
    }

    RPM PropulsionControlParameters::MinimumGenerationDisengageRPM()
    {
        return RPM::NotFitted;
    }

    RPM PropulsionControlParameters::MaximumGenerationDisengageRPM()
    {
        return RPM::NotFitted;
    }

    RPM PropulsionControlParameters::GenerationDisengageRPMTolerance()
    {
        return RPM::NotFitted;
    }

    RPM PropulsionControlParameters::InternalCombustionIdleRPMDeadband()
    {
        return InternalCombustionIdleRPMDeadbandParam;
    }

    TimeInterval PropulsionControlParameters::ThrottleRampTime()
    {
        return ThrottleRampTimeParam;
    }

    JetShaftRPM PropulsionControlParameters::IdleRPM()
    {
        return JetShaftRPM{ IdleRPMParam };
    }

    JetShaftRPM PropulsionControlParameters::MaximumRPM()
    {
        return JetShaftRPM{ MaximumRPMParam };
    }

    JetShaftRPM PropulsionControlParameters::MaximumDieselOnlyRPM()
    {
        return JetShaftRPM{ MaximumDieselOnlyRPMParam };
    }

    JetShaftRPM PropulsionControlParameters::MaximumElectricOnlyRPM()
    {
        return JetShaftRPM{ MaximumElectricOnlyRPMParam };
    }

    JetShaftRPM PropulsionControlParameters::MinimumAutomaticDieselRPM()
    {
        return JetShaftRPM{ MinimumAutomaticDieselRPMParam };
    }

    TimeInterval PropulsionControlParameters::AutomaticDieselToElectricDelay()
    {
        return AutomaticDieselToElectricDelayParam;
    }

    bool PropulsionControlParameters::GenerationPowerControlIsFitted()
    {
        return GenerationPowerControlIsFittedParam;
    }

    JetShaftRPM PropulsionControlParameters::IdleElectricRPM()
    {
        return JetShaftRPM{ IdleElectricRPMParam };
    }

    LinearThrottle PropulsionControlParameters::ThrottleForIdenticalDieselAndElectricRPM()
    {
        return LinearThrottle{ ThrottleForIdenticalDieselAndElectricRPMParam };
    }

    PowerTremendouslyHighLong PropulsionControlParameters::ImpellerRatingAt1000()
    {
        return ImpellerRatingAt1000Param;
    }

    VesselPropulsionType PropulsionControlParameters::PropulsionType()
    {
        return PropulsionTypeParam;
    }

    // No need to Mock these (yet)
    OutputFunction PropulsionControlParameters::GearboxDriveOutputFunction()
    {
        return OutputFunction::DriveGearboxSolenoid;
    }

    SwitchState PropulsionControlParameters::GearboxDriveOutputActiveState()
    {
        return SwitchState::Closed;
    }

    OutputFunction PropulsionControlParameters::GearboxNeutralOutputFunction()
    {
        return OutputFunction::NeutralGearboxSolenoid;
    }

    SwitchState PropulsionControlParameters::GearboxNeutralOutputActiveState()
    {
        return SwitchState::Closed;
    }

    OutputFunction PropulsionControlParameters::GearboxBackflushOutputFunction()
    {
        return OutputFunction::BackflushGearboxSolenoid;
    }

    SwitchState PropulsionControlParameters::GearboxBackflushOutputActiveState()
    {
        return SwitchState::Closed;
    }

    bool PropulsionControlParameters::ForceEngineDisengageOnEntryToBackupOrLocal()
    {
        return ForceEngineDisengageOnEntryToBackupOrLocalParam;
    }

    bool PropulsionControlParameters::ForceEngineDisengageOnExitFromBackupOrLocal()
    {
        return ForceEngineDisengageOnExitFromBackupOrLocalParam;
    }

    ElectricMachineCoupling PropulsionControlParameters::ElectricMachineCoupling()
    {
        return ElectricMachineCouplingParam;
    }

    ShaftBrakeConfiguration PropulsionControlParameters::ShaftBrakeConfiguration()
    {
        return ShaftBrakeConfigurationParam;
    }

    RPM PropulsionControlParameters::JetShaftFreewheelingDetectionShaftSpeed()
    {
        return JetShaftFreewheelingDetectionShaftSpeedParam;
    }

    TimeInterval PropulsionControlParameters::JetShaftFreewheelingDetectionTime()
    {
        return JetShaftFreewheelingDetectionTimeParam;
    }

    RPM PropulsionControlParameters::ShaftBrakeShaftSpeedThreshold()
    {
        return ShaftBrakeShaftSpeedThresholdParam;
    }

    TimeInterval PropulsionControlParameters::ShaftBrakeEngagementDelay()
    {
        return ShaftBrakeEngagementDelayParam;
    }

    TimeInterval PropulsionControlParameters::ShaftBrakeMonitorDelay()
    {
        return ShaftBrakeMonitorDelayParam;
    }

    TimeInterval PropulsionControlParameters::ShaftBrakeNeutralDelay()
    {
        return ShaftBrakeNeutralDelayParam;
    }
    bool PropulsionControlParameters::FFSIsFitted()
    {
        // PENDING: FiFi: To-Do!!! Add unit test
        return true;
    }

    PercentageUnipolar PropulsionControlParameters::FiFiControlSetThrottleMaximum()
    {
        return PercentageUnipolar::NotFitted;
    }

    PercentageUnipolar PropulsionControlParameters::FFSFixedThrottle()
    {
        // PENDING: FiFi: To-Do!!! Add unit test
        return PercentageUnipolar::NotFitted;
    }

    PercentageUnipolar PropulsionControlParameters::FFSPumpStationThrottleMaximum()
    {
        // PENDING: FiFi: To-Do!!! Add unit test
        return PercentageUnipolar::NotFitted;
    }

    bool PropulsionControlParameters::FiFiTypeIsSharedEngine()
    {
        // PENDING: FiFi: To-Do!!! Add unit test
        return false;
    }

    // Actually Measurements, but once CAP arrives this won't be a meaningful distinction, and these are just stubbed anyway
    // until someone actually writes a unit test that interacts with this feature.
    GainBipolarHigh PropulsionControlMeasurements::StaticCavitationProtectionCoefficientA() { return GainBipolarHigh::Error; }
    GainBipolarHigh PropulsionControlMeasurements::StaticCavitationProtectionCoefficientB() { return GainBipolarHigh::Error; }
    RPM PropulsionControlMeasurements::StaticCavitationProtectionCoefficientC() { return RPM::Error; }

}
// namespace AVX3
