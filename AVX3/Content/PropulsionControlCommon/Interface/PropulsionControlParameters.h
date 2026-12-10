/// Defines the Parameters Interface required by the Propulsion Control Common library.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "HamRTime/Collections/ArrayWrapper.h"
#include "JetMechanics.h"


// Types
namespace AVX3
{
    class PropulsionControlParameters
    {
    public:
        static bool RemoteGearboxControlAvailableWhileEngineInLocal();
        static bool BackupGearboxControlAvailableWhileEngineInLocal();
        static bool LocalGearboxControlAvailableWhileEngineInLocal();

        static bool RolloverStateInputIsFitted();
        static bool EngineDisengageInputIsFitted();
        static HamJet::Types::HJTypes::TriggeringType RolloverStateInputSignalType();
        static HamJet::Types::HJTypes::TriggeringType EngineDisengageInputSignalType();
        static HamJet::Types::HJTypes::TimeInterval EmergencyDisengageNeutralDelay();


        /// Local Configuration
        static HamJet::Types::HJTypes::HydraulicPowerDetectionMethod HydraulicPowerDetectionMethod();
        static bool ThrustVectorControlMethodIsEnabled();
        static HamJet::Types::HJTypes::VesselPropulsionType PropulsionType();
        static bool AllowHybridModeTransitionsAtSpeed();
        static HamJet::Types::HJTypes::ElectricMachineCoupling ElectricMachineCoupling();
        static bool GearboxBackflushIsFitted();
        static HamJet::Types::HJTypes::ShaftBrakeConfiguration ShaftBrakeConfiguration();

        /// System Parameters
        static HamJet::Types::HJTypes::TimeInterval ThrottleRampTime();
        static HamJet::Types::HJTypes::TimeInterval ReverseRampTime();
        static HamJet::Types::HJTypes::TimeInterval SteeringRampTime();
        static bool ForceEngineIdleOnEntryToBackupOrLocal();
        static bool ForceEngineDisengageOnEntryToBackupOrLocal();
        static bool ForceEngineDisengageOnExitFromBackupOrLocal();
        static bool ThrottleShutdownOnLossOfJetControl();
        static bool AllowRemoteJetControlDuringThrottleShutdown();
        static LinearThrottle ReverseDuctProtectionThrottleLimit();
        static bool ReverseDuctThrottleInhibitIsEnabled();

        static LinearThrottle ReverseDuctClearThrottleLimit();
        static HamJet::Types::HJTypes::TimeInterval ReverseDuctClearTimeout();

        static HamJet::Types::HJTypes::RPM InternalCombustionIdleRPMDeadband();

        /// Gearbox Interface Configuration
        static bool GearboxInterfaceIsFitted();

        /// Engine Interface Configuration
        static bool EngineStateInputIsFitted();
        static bool EngineSpeedInputIsFitted();
        static uint8_t EngineRPMIntervalsPerRevolution();

        /// Engine Interface Configuration
        static bool UseInternalThrottleSwitching();
        static HamJet::Types::HJTypes::ThrottleType PrimaryThrottleOutputType();
        static bool SecondaryThrottleOutputIsFitted();
        static HamJet::Types::HJTypes::ThrottleType SecondaryThrottleOutputType();
        static bool PrimaryAndSecondaryThrottlesAreSimultaneous();
        static bool ThrottleSelectIsWiredToIncrementDecrement();

        /// Gearbox Interface Parameters
        static HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime();
        static HamJet::Types::HJTypes::TimeInterval GearboxSimulatedFeedbackEngageTime();
        static HamJet::Types::HJTypes::TimeInterval GearboxSimulatedFeedbackDisengageTime();
        static LinearThrottle ThrottleOutputEngageLimit();
        static LinearThrottle ThrottleOutputDisengageLimit();
        static JetShaftRPM HighSpeedEngageTolerance();
        static LinearThrottle RemoteDriveIdleThrottleJack();
        static HamJet::Types::HJTypes::Current GearboxDriveEngagedThreshold();
        static HamJet::Types::HJTypes::Current GearboxNeutralEngagedThreshold();
        static HamJet::Types::HJTypes::Current GearboxBackflushEngagedThreshold();
        static HamJet::Types::HJTypes::RatioHigh GearboxDriveRatio();
        static HamJet::Types::HJTypes::RatioHigh GearboxDriveHighRatio();
        static HamJet::Types::HJTypes::RatioHigh GearboxBackflushRatio();
        static HamJet::Types::HJTypes::RatioHigh GearboxAuxiliaryRatio();
        static HamJet::Types::HJTypes::RPM AuxiliaryClutchMinimumPTIEngageRPM();
        static HamJet::Types::HJTypes::RPM AuxiliaryClutchMaximumPTIEngageRPM();
        static HamJet::Types::HJTypes::RPM AuxiliaryClutchPTIEngageRPMTolerance();
        static HamJet::Types::HJTypes::RPM AuxiliaryClutchMinimumPTIDisengageRPM();
        static HamJet::Types::HJTypes::RPM AuxiliaryClutchMaximumPTIDisengageRPM();
        static HamJet::Types::HJTypes::RPM AuxiliaryClutchPTIDisengageRPMTolerance();
        static HamJet::Types::HJTypes::TimeInterval AuxiliaryClutchInhibitDurationAfterMainClutchEngagement();
        // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
        static HamJet::Types::HJTypes::TimeInterval AutomaticShaftDisengagementDelay();

        /// Propulsion-Line State Detection
        static HamJet::Types::HJTypes::TimeInterval HydraulicPowerTimeThreshold();
        static JetShaftRPM JetShaftSpeedThreshold();
        static HamJet::Types::HJTypes::PressureShort JetHydraulicOilPressureThreshold();
        static HamJet::Types::HJTypes::TimeInterval CheckEngineStateDelay();
        static HamJet::Types::HJTypes::RPM JetShaftFreewheelingDetectionShaftSpeed();
        static HamJet::Types::HJTypes::TimeInterval JetShaftFreewheelingDetectionTime();

        /// Physical Properties Parameters
        static HamJet::Types::HJTypes::Density WaterDensity();

        /// Vectored Control Parameters
        static HamJet::Types::HJTypes::PowerTremendouslyHighLong ImpellerRatingAt1000();
        static HamJet::Types::HJTypes::AngleDegreesBipolar JetDeadrise();
        static JetShaftRPM UpperJetShaftSpeedLimit();

        /// Input Function Parameters
        static HamJet::Types::HJTypes::InputFunction GearboxDriveFeedbackInputFunction();
        static HamJet::Types::HJTypes::SwitchState GearboxDriveFeedbackActiveState();

        static HamJet::Types::HJTypes::InputFunction GearboxNeutralFeedbackInputFunction();
        static HamJet::Types::HJTypes::SwitchState GearboxNeutralFeedbackActiveState();

        static HamJet::Types::HJTypes::InputFunction GearboxBackflushFeedbackInputFunction();
        static HamJet::Types::HJTypes::SwitchState GearboxBackflushFeedbackActiveState();

        static HamJet::Types::HJTypes::InputFunction ShiftInhibit1InputFunction();
        static HamJet::Types::HJTypes::SwitchState ShiftInhibit1ActiveState();

        static HamJet::Types::HJTypes::InputFunction ShiftInhibit2InputFunction();
        static HamJet::Types::HJTypes::SwitchState ShiftInhibit2ActiveState();

        static HamJet::Types::HJTypes::InputFunction GearboxFeedback1InputFunction();
        static HamJet::Types::HJTypes::SwitchState GearboxFeedback1ActiveState();

        static HamJet::Types::HJTypes::InputFunction GearboxFeedback2InputFunction();
        static HamJet::Types::HJTypes::SwitchState GearboxFeedback2ActiveState();

        /// Output Function Parameters
        static HamJet::Types::HJTypes::OutputFunction AuxiliaryRelay1OutputFunction();
        static HamJet::Types::HJTypes::SwitchState AuxiliaryRelay1ActiveState();
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh AuxiliaryRelay1PulseTime();

        static HamJet::Types::HJTypes::OutputFunction AuxiliaryRelay2OutputFunction();
        static HamJet::Types::HJTypes::SwitchState AuxiliaryRelay2ActiveState();
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh AuxiliaryRelay2PulseTime();

        static HamJet::Types::HJTypes::OutputFunction IdleSwitch1OutputFunction();
        static HamJet::Types::HJTypes::SwitchState IdleSwitch1ActiveState();
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh IdleSwitch1PulseTime();

        static HamJet::Types::HJTypes::OutputFunction IdleSwitch2OutputFunction();
        static HamJet::Types::HJTypes::SwitchState IdleSwitch2ActiveState();
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh IdleSwitch2PulseTime();

        static HamJet::Types::HJTypes::OutputFunction GearboxDriveOutputFunction();
        static HamJet::Types::HJTypes::SwitchState GearboxDriveOutputActiveState();
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh GearboxDrivePulseTime();

        static HamJet::Types::HJTypes::OutputFunction GearboxNeutralOutputFunction();
        static HamJet::Types::HJTypes::SwitchState GearboxNeutralOutputActiveState();
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh GearboxNeutralPulseTime();

        static HamJet::Types::HJTypes::OutputFunction GearboxBackflushOutputFunction();
        static HamJet::Types::HJTypes::SwitchState GearboxBackflushOutputActiveState();
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh GearboxBackflushPulseTime();

        static HamJet::Types::HJTypes::OutputFunction ThrottleIncrementOutputFunction();
        static HamJet::Types::HJTypes::SwitchState ThrottleIncrementOutputActiveState();
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh ThrottleIncrementPulseTime();

        static HamJet::Types::HJTypes::OutputFunction ThrottleDecrementOutputFunction();
        static HamJet::Types::HJTypes::SwitchState ThrottleDecrementOutputActiveState();
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh ThrottleDecrementPulseTime();

        static HamJet::Types::HJTypes::OutputFunction ThrottleSelectSwitchOutputFunction();
        static HamJet::Types::HJTypes::SwitchState ThrottleSelectSwitchActiveState();
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh ThrottleSelectSwitchPulseTime();

        static HamJet::Types::HJTypes::OutputFunction EngineStartInterlockOutputFunction();
        static HamJet::Types::HJTypes::SwitchState EngineStartInterlockActiveState();
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh EngineStartInterlockPulseTime();

        // IO Expansion
        static const int ExtendedDIOConfigurationCapacity = 12;
        static HamJet::Types::HJTypes::DIOConfiguration ExtendedDIOConfigurations( uint_fast8_t id );
        static const int ExtendedAnalogInputCapacity = 4;
        static HamJet::Types::HJTypes::AnalogInputFunction ExtendedAnalogInputs( uint_fast8_t id );
        static const int ExtendedAnalogOutputCapacity = 2;
        static HamJet::Types::HJTypes::AnalogOutputFunction ExtendedAnalogOutputs( uint_fast8_t id );

        /// Jet Characteristics Parameters
        ///     Performance Characteristics Parameters
        static HamJet::Types::HJTypes::PercentageShortish PumpEfficiency();
        static HamJet::Types::HJTypes::PercentageShortish InletEfficiency();
        static HamJet::Types::HJTypes::Ratio WakeFactor();
        static HamJet::Types::HJTypes::RatioHighShort MaximumStreamToVesselVelocityRatio();
        static HamJet::Types::HJTypes::Ratio StaticReductionFactor();
        static HamJet::Types::HJTypes::PercentageShortish DuctEfficiency();

        ///     Geometry Parameters
        static HamJet::Types::HJTypes::LengthLow NozzleRadius();
        static HamJet::Types::HJTypes::LengthLow HorizontalSplitterToBucketPivot();
        static HamJet::Types::HJTypes::LengthLow BucketCylinderEndToBucketPivot();
        static HamJet::Types::HJTypes::LengthLow BucketCylinderPivotToBucketPivot();
        static HamJet::Types::HJTypes::LengthLow BucketPivotOffset();
        static HamJet::Types::HJTypes::AngleDegreesBipolar HorizontalSplitterToBucketCylinderEndAngle();
        static HamJet::Types::HJTypes::AngleDegreesBipolar BucketCylinderPivotAngle();
        static HamJet::Types::HJTypes::LengthLow BucketPivotToNozzlePivotOffset();
        static HamJet::Types::HJTypes::LengthLow MinimumBucketCylinderPivotToBucketCylinderEnd();
        static HamJet::Types::HJTypes::AngleDegreesBipolar DuctOutletAngleInVertical();
        static HamJet::Types::HJTypes::AngleDegreesBipolar DuctOutletAngleInHorizontal();
        static HamJet::Types::HJTypes::AngleDegreesBipolar SteeringNozzleLimit();
        // Note: All of these values are accounting for the soft end-stops:
        static HamJet::Types::HJTypes::LengthLow MinimumBucketCylinderExtension();
        static HamJet::Types::HJTypes::LengthLow CutBucketCylinderExtension();
        static HamJet::Types::HJTypes::LengthLow DefaultZeroSpeedBucketCylinderExtension();
        static HamJet::Types::HJTypes::LengthLow MaximumBucketCylinderExtension();
        static HamJet::Types::HJTypes::PercentageUnipolar FullAheadStroke();
        static HamJet::Types::HJTypes::PercentageUnipolar FullReverseStroke();
        static HamJet::Types::HJTypes::AngleDegreesBipolar FullPortSteeringNozzleAngle();
        static HamJet::Types::HJTypes::AngleDegreesBipolar FullStarboardSteeringNozzleAngle();
        static HamJet::Types::HJTypes::PercentageUnipolar FullPortSteeringStroke();
        static HamJet::Types::HJTypes::PercentageUnipolar FullStarboardSteeringStroke();

        ///     Iteration Parameters
        static HamJet::Types::HJTypes::RatioVeryHighBipolarShortish SteeringSlope();
        static HamJet::Types::HJTypes::RatioUltraHighBipolar BucketCylinderSlope();

        ///     Jet Setup Parameters
        static HamJet::Types::HJTypes::Current JetSetupDefaultReverseCurrent();
        static HamJet::Types::HJTypes::Current JetSetupDefaultSteeringCurrent();

        /// Engine Interface Parameters
        static PhysicalThrottle ThrottleOutputMinimum();
        static PhysicalThrottle ThrottleOutputMaximum();

        static PhysicalThrottle ThrottleOutputIdleSwitchThreshold();
        static PhysicalThrottle ThrottleOutputHighSwitchThreshold();

        static HamJet::Types::HJTypes::Voltage PrimaryThrottleMinimumVoltage();
        static HamJet::Types::HJTypes::Voltage PrimaryThrottleMaximumVoltage();

        static HamJet::Types::HJTypes::CurrentUltraLow PrimaryThrottleMinimumCurrent();
        static HamJet::Types::HJTypes::CurrentUltraLow PrimaryThrottleMaximumCurrent();

        static HamJet::Types::HJTypes::PercentageUnipolar PrimaryThrottleMinimumDutyCycle();
        static HamJet::Types::HJTypes::PercentageUnipolar PrimaryThrottleMaximumDutyCycle();

        static HamJet::Types::HJTypes::Frequency PrimaryThrottleMinimumFrequency();
        static HamJet::Types::HJTypes::Frequency PrimaryThrottleMaximumFrequency();

        static HamJet::Types::HJTypes::Voltage SecondaryThrottleMinimumVoltage();
        static HamJet::Types::HJTypes::Voltage SecondaryThrottleMaximumVoltage();

        static HamJet::Types::HJTypes::CurrentUltraLow SecondaryThrottleMinimumCurrent();
        static HamJet::Types::HJTypes::CurrentUltraLow SecondaryThrottleMaximumCurrent();

        static HamJet::Types::HJTypes::PercentageUnipolar SecondaryThrottleMinimumDutyCycle();
        static HamJet::Types::HJTypes::PercentageUnipolar SecondaryThrottleMaximumDutyCycle();

        static HamJet::Types::HJTypes::Frequency SecondaryThrottleMinimumFrequency();
        static HamJet::Types::HJTypes::Frequency SecondaryThrottleMaximumFrequency();

        static HamJet::Types::HJTypes::Voltage PrimaryThrottleVoltageBias();
        static HamJet::Types::HJTypes::CurrentUltraLow PrimaryThrottleCurrentBias();
        static HamJet::Types::HJTypes::ResistanceHigh PrimaryThrottleInputImpedance();
        static HamJet::Types::HJTypes::Voltage SecondaryThrottleVoltageBias();
        static HamJet::Types::HJTypes::CurrentUltraLow SecondaryThrottleCurrentBias();
        static HamJet::Types::HJTypes::ResistanceHigh SecondaryThrottleInputImpedance();

        // Derived Parameters, will return Error if not able to be derived:
        static HamJet::Types::HJTypes::PercentageUnipolar DefaultReverseMidPosition();
        static HamJet::Types::HJTypes::PercentageUnipolar DefaultSteeringMidPosition();

        /// Hybrid Control Parameters
        static JetShaftRPM IdleRPM();
        static JetShaftRPM IdleElectricRPM();
        static JetShaftRPM MaximumElectricOnlyRPM();
        static JetShaftRPM MaximumDieselOnlyRPM();
        static JetShaftRPM MaximumRPM();
        static LinearThrottle ThrottleForIdenticalDieselAndElectricRPM();
        static HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartGiveUpTime();
        static HamJet::Types::HJTypes::TimeIntervalUltraHigh AutomaticEngineStopDelay();
        static HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartStaggerDelay();
        static HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartThrottleRampDelay();
        static HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartThrottleRampTime();
        static bool RequireFirstEngineStartByOperator();
        static HamJet::Types::HJTypes::TimeInterval ZeroThrustElectricStopDelay();
        static JetShaftRPM MinimumAutomaticDieselRPM();
        static HamJet::Types::HJTypes::TimeInterval AutomaticDieselToElectricDelay();
        static HamJet::Types::HJTypes::TimeInterval HybridTransitionGearChangeWaitTime();
        static HamJet::Types::HJTypes::TimeInterval HybridTransitionAuxiliaryClutchChangeWaitTime();
        static HamJet::Types::HJTypes::TimeInterval HybridTransitionUpdateOutputsGiveUpTime();
        static LinearThrottle AtSpeedThrottleThreshold();
        static bool GenerationPowerControlIsFitted();
        static bool AllowShaftEngagementControlInGeneration();
        static bool AllowTransitionsBetweenGenerationAndElectric();
        static HamJet::Types::HJTypes::TorqueBipolar MatchedTorqueTolerance();
        static HamJet::Types::HJTypes::RPMBipolar ElectricMachineIsStoppedThreshold();
        static HamJet::Types::HJTypes::TorqueBipolar BoostIsDisengagedThreshold();
        static HamJet::Types::HJTypes::PowerUltraHighBipolar GenerationIsDisengagedThreshold();
        static HamJet::Types::HJTypes::RPM MinimumGenerationEngageRPM();
        static HamJet::Types::HJTypes::RPM MaximumGenerationEngageRPM();
        static HamJet::Types::HJTypes::RPM GenerationEngageRPMTolerance();
        static HamJet::Types::HJTypes::RPM MinimumGenerationDisengageRPM();
        static HamJet::Types::HJTypes::RPM MaximumGenerationDisengageRPM();
        static HamJet::Types::HJTypes::RPM GenerationDisengageRPMTolerance();

        ///      Generation Power Curve
        static const int GenerationPowerCurveCapacity = 15;
        static const HamJet::Types::HJTypes::ShaftSpeedPowerPair* GenerationPowerCurve();
        static HamJet::Types::HJTypes::ShaftSpeedPowerPair GenerationPowerCurve( uint_fast8_t instance );

        ///      High-Speed Boost Power Curve
        static const int HighSpeedBoostPowerCurveCapacity = 15;
        static const HamJet::Types::HJTypes::ShaftSpeedPowerPair* HighSpeedBoostPowerCurve();
        static HamJet::Types::HJTypes::ShaftSpeedPowerPair HighSpeedBoostPowerCurve( uint_fast8_t instance );

        ///      All-Speed Boost Power Curve
        static const int AllSpeedBoostPowerCurveCapacity = 15;
        static const HamJet::Types::HJTypes::ShaftSpeedPowerPair* AllSpeedBoostPowerCurve();
        static HamJet::Types::HJTypes::ShaftSpeedPowerPair AllSpeedBoostPowerCurve( uint_fast8_t instance );

        ///     Shaft Brake Parameters
        static HamJet::Types::HJTypes::RPM ShaftBrakeShaftSpeedThreshold();
        static HamJet::Types::HJTypes::TimeInterval ShaftBrakeEngagementDelay();
        static HamJet::Types::HJTypes::TimeInterval ShaftBrakeMonitorDelay();
        static HamJet::Types::HJTypes::TimeInterval ShaftBrakeNeutralDelay();
        /// FFS Interface
        static bool FFSIsFitted();
        static bool FiFiTypeIsSharedEngine();
        static HamJet::Types::HJTypes::PercentageUnipolar FiFiControlSetThrottleMaximum();
        static HamJet::Types::HJTypes::PercentageUnipolar FFSFixedThrottle();
        static HamJet::Types::HJTypes::PercentageUnipolar FFSPumpStationThrottleMaximum();
        static HamJet::Types::HJTypes::TimeInterval FiFiThrottleRampTime();

        /// Direct Propulsion Control
        static HamJet::Types::HJTypes::ThrustLong DPIMagnitudeLimit();
        static HamJet::Types::HJTypes::Signal DPIMagnitudeThresholdToFeedbackDemandedAzimuth();
        static LinearThrottle DPIIdleThrottleJack();

    private:
        PropulsionControlParameters() = delete;
    };

}
// namespace AVX3

// PENDING: CAP Merge:
// These Parameters must exist to satisfy the code-gen Parameters.cpp, even though they are unused.
// Do not use these in trunk, this entire file should be merged from the CAP branch when it's ready.
namespace AVX3
{
    namespace EmergencyDisengageParameters
    {
        bool RolloverStateInputIsFitted();
        bool EngineDisengageInputIsFitted();
        HamJet::Types::HJTypes::TimeInterval NeutralDelay();
    }

    namespace EngineInterfaceParameters
    {
        bool StartInhibitOutputIsFitted();
        bool StateInputIsFitted();
        bool ShaftSpeedSensorIsFitted();
        HamJet::Types::HJTypes::ValidatedUInt8 ShaftFeatureCount();
        HamJet::Types::HJTypes::SwitchState ThrottleSelectSwitchPrimaryState();
        HamJet::Types::HJTypes::ThrottleType PrimaryThrottleOutputType();
        HamJet::Types::HJTypes::ThrottleType SecondaryThrottleOutputType();
        bool PrimaryAndSecondaryThrottlesAreSimultaneous();
        bool ThrottleSelectIsWiredToIncrementDecrement();
    }

    namespace GearboxInterfaceParameters
    {
        bool RemoteControlAvailableWhileEngineInLocal();
        bool BackupControlAvailableWhileEngineInLocal();
        bool LocalControlAvailableWhileEngineInLocal();
        HamJet::Types::HJTypes::Current DriveEngagedThreshold();
        HamJet::Types::HJTypes::Current NeutralEngagedThreshold();
        HamJet::Types::HJTypes::Current BackflushEngagedThreshold();
        bool DriveOutputIsFitted();
        bool BackflushOutputIsFitted();
        bool NeutralOutputIsFitted();
        bool DriveFeedbackIsFitted();
        bool BackflushFeedbackIsFitted();
        bool NeutralFeedbackIsFitted();
        bool ShiftInhibit1InputIsInverted();
        bool ShiftInhibit2InputIsInverted();
        bool FeedbackIsInverted();
        HamJet::Types::HJTypes::GearboxFeedbackSource Feedback1();
        HamJet::Types::HJTypes::GearboxFeedbackSource Feedback2();
        HamJet::Types::HJTypes::TimeInterval SimulatedFeedbackEngageTime();
        HamJet::Types::HJTypes::TimeInterval SimulatedFeedbackDisengageTime();
    }

    namespace GearboxInterlocksParameters
    {
        inline constexpr auto MaximumThrottleOutputEngageLimitCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 6>& ThrottleOutputEngageLimit();
        inline constexpr auto MaximumThrottleOutputDisengageLimitCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 6>& ThrottleOutputDisengageLimit();
    }

    namespace JetAxisRampParameters
    {
        HamJet::Types::HJTypes::TimeInterval SteeringRampTime();
        HamJet::Types::HJTypes::TimeInterval ReverseRampTime();
    }

    namespace JetCharacteristicsParameters
    {
        HamJet::Types::HJTypes::RatioVeryHighBipolarShortish SteeringSlope();
        HamJet::Types::HJTypes::RatioVeryHighBipolarShortish BucketCylinderSlope();
        HamJet::Types::HJTypes::LengthLow NozzleRadius();
        HamJet::Types::HJTypes::LengthLow HorizontalSplitterToBucketPivot();
        HamJet::Types::HJTypes::LengthLow BucketCylinderEndToBucketPivot();
        HamJet::Types::HJTypes::LengthLow BucketCylinderPivotToBucketPivot();
        HamJet::Types::HJTypes::LengthLow BucketPivotOffset();
        HamJet::Types::HJTypes::AngleDegreesBipolar HorizontalSplitterToBucketCylinderEndAngle();
        HamJet::Types::HJTypes::AngleDegreesBipolar BucketCylinderPivotAngle();
        HamJet::Types::HJTypes::LengthLow BucketPivotToNozzlePivotOffset();
        HamJet::Types::HJTypes::LengthLow MinimumBucketCylinderPivotToBucketCylinderEnd();
        HamJet::Types::HJTypes::AngleDegreesBipolar DuctOutletAngleInVertical();
        HamJet::Types::HJTypes::AngleDegreesBipolar DuctOutletAngleInHorizontal();
        HamJet::Types::HJTypes::AngleDegreesBipolar SteeringNozzleLimit();
        HamJet::Types::HJTypes::LengthLow MinimumBucketCylinderExtension();
        HamJet::Types::HJTypes::LengthLow CutBucketCylinderExtension();
        HamJet::Types::HJTypes::LengthLow DefaultZeroSpeedBucketCylinderExtension();
        HamJet::Types::HJTypes::LengthLow MaximumBucketCylinderExtension();
        HamJet::Types::HJTypes::PercentageUnipolar FullAheadStroke();
        HamJet::Types::HJTypes::PercentageUnipolar FullReverseStroke();
        HamJet::Types::HJTypes::AngleDegreesBipolar FullPortSteeringNozzleAngle();
        HamJet::Types::HJTypes::AngleDegreesBipolar FullStarboardSteeringNozzleAngle();
        HamJet::Types::HJTypes::PercentageUnipolar FullPortSteeringStroke();
        HamJet::Types::HJTypes::PercentageUnipolar FullStarboardSteeringStroke();
        HamJet::Types::HJTypes::PercentageShortish PumpEfficiency();
        HamJet::Types::HJTypes::PercentageShortish InletEfficiency();
        HamJet::Types::HJTypes::Ratio WakeFactor();
        HamJet::Types::HJTypes::RatioHighShort MaximumStreamToVesselVelocityRatio();
        HamJet::Types::HJTypes::Ratio StaticReductionFactor();
        HamJet::Types::HJTypes::PercentageShortish DuctEfficiency();
        HamJet::Types::HJTypes::PowerTremendouslyHighLong ImpellerRatingAt1000RPM();
        HamJet::Types::HJTypes::AngleDegreesBipolar JetDeadrise();
        HamJet::Types::HJTypes::RPM VectoredControlUpperJetShaftSpeedLimit();
    }

    namespace PropulsionControllerJetAxisSetupParameters
    {
        // Reverse
        HamJet::Types::HJTypes::PercentageUnipolar ReverseMidStroke();
    }

    namespace PropulsionControllerJetAxisSetupParameters
    {
        // Steering
        HamJet::Types::HJTypes::PercentageUnipolar SteeringMidStroke();
    }

    namespace PropulsionLineControlParameters
    {
        bool ForceEngineIdleOnEntryToBackupOrLocal();
        bool ForceEngineDisengageOnEntryToBackupOrLocal();
        bool ForceEngineDisengageOnExitFromBackupOrLocal();
        bool ThrottleShutdownOnLossOfJetControl();
        bool AllowRemoteJetControlDuringThrottleShutdown();
        HamJet::Types::HJTypes::Density WaterDensity();
        HamJet::Types::HJTypes::PercentageUnipolar ReverseDuctClearThrottleLimit();
        HamJet::Types::HJTypes::TimeInterval ReverseDuctClearTimeout();
    }

    namespace PropulsionLineStateDetectionParameters
    {
        HamJet::Types::HJTypes::RPM JetShaftSpeedThreshold();
        HamJet::Types::HJTypes::PressureShort JetHydraulicOilPressureThreshold();
        HamJet::Types::HJTypes::TimeInterval CheckEngineStateDelay();
        HamJet::Types::HJTypes::TimeInterval HydraulicPowerTimeThreshold();
        HamJet::Types::HJTypes::HydraulicPowerDetectionMethod HydraulicPowerDetectionMethod();
        HamJet::Types::HJTypes::RPM JetShaftFreewheelingDetectionShaftSpeed();
        HamJet::Types::HJTypes::TimeInterval JetShaftFreewheelingDetectionTime();
    }

    namespace ThrottleControlParameters
    {
        HamJet::Types::HJTypes::PercentageUnipolar MinimumThrottleOutput();
        HamJet::Types::HJTypes::PercentageUnipolar MaximumThrottleOutput();
        HamJet::Types::HJTypes::PercentageUnipolar ReverseDuctProtectionThrottleLimit();
        bool ReverseDuctThrottleInhibitIsEnabled();
        HamJet::Types::HJTypes::PercentageUnipolar RemoteDriveIdleThrottleJack();
    }

    namespace ThrottleInterfaceParameters
    {
        // Primary
        HamJet::Types::HJTypes::Voltage PrimaryBiasVoltage();
        HamJet::Types::HJTypes::CurrentUltraLow PrimaryBiasCurrent();
        HamJet::Types::HJTypes::ResistanceHigh PrimaryInputImpedance();
        HamJet::Types::HJTypes::Voltage PrimaryVoltageMinimum();
        HamJet::Types::HJTypes::Voltage PrimaryVoltageMaximum();
        HamJet::Types::HJTypes::CurrentUltraLow PrimaryCurrentMinimum();
        HamJet::Types::HJTypes::CurrentUltraLow PrimaryCurrentMaximum();
        HamJet::Types::HJTypes::Voltage PrimaryFrequencyVoltage();
        HamJet::Types::HJTypes::Frequency PrimaryFrequencyMinimum();
        HamJet::Types::HJTypes::Frequency PrimaryFrequencyMaximum();
        HamJet::Types::HJTypes::Voltage PrimaryPWMVoltage();
        HamJet::Types::HJTypes::Frequency PrimaryPWMFrequency();
        HamJet::Types::HJTypes::PercentageUnipolar PrimaryPWMMinimum();
        HamJet::Types::HJTypes::PercentageUnipolar PrimaryPWMMaximum();
    }

    namespace ThrottleInterfaceParameters
    {
        // Secondary
        HamJet::Types::HJTypes::Voltage SecondaryBiasVoltage();
        HamJet::Types::HJTypes::CurrentUltraLow SecondaryBiasCurrent();
        HamJet::Types::HJTypes::ResistanceHigh SecondaryInputImpedance();
        HamJet::Types::HJTypes::Voltage SecondaryVoltageMinimum();
        HamJet::Types::HJTypes::Voltage SecondaryVoltageMaximum();
        HamJet::Types::HJTypes::CurrentUltraLow SecondaryCurrentMinimum();
        HamJet::Types::HJTypes::CurrentUltraLow SecondaryCurrentMaximum();
        HamJet::Types::HJTypes::Voltage SecondaryFrequencyVoltage();
        HamJet::Types::HJTypes::Frequency SecondaryFrequencyMinimum();
        HamJet::Types::HJTypes::Frequency SecondaryFrequencyMaximum();
        HamJet::Types::HJTypes::Voltage SecondaryPWMVoltage();
        HamJet::Types::HJTypes::Frequency SecondaryPWMFrequency();
        HamJet::Types::HJTypes::PercentageUnipolar SecondaryPWMMinimum();
        HamJet::Types::HJTypes::PercentageUnipolar SecondaryPWMMaximum();
    }

    namespace ThrottleRampParameters
    {
        HamJet::Types::HJTypes::TimeInterval ThrottleRampTime();
    }

    namespace ThrottleResponseParameters
    {
        inline constexpr auto MaximumJetShaftSpeedCount = 11;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RPM, 11>& JetShaftSpeed();
        inline constexpr auto MaximumThrottleDemandCount = 11;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 11>& ThrottleDemand();
    }

    namespace ShaftBrakeParameters
    {
        HamJet::Types::HJTypes::RPM ShaftBrakeShaftSpeedThreshold();
        HamJet::Types::HJTypes::TimeInterval ShaftBrakeEngagementDelay();
        HamJet::Types::HJTypes::TimeInterval ShaftBrakeMonitorDelay();
        HamJet::Types::HJTypes::TimeInterval ShaftBrakeNeutralDelay();
    }
}
