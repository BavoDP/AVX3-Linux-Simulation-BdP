/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a PCUPropulsionLine -t ../Common//Templates/Parameters.h.tmpl -o Source/Generated/Parameters.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
///
/// $generated
///

#pragma once

#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "XCTypes/Types.h"
#include "NMEA0183Types/Types.h"
#include "HamRTime/Collections/ArrayWrapper.h"

namespace AVX3
{

        // PCUPropulsionLine
    namespace AutomaticGearboxControlParameters
    {
        HamJet::Types::HJTypes::TimeInterval AutomaticShaftDisengagementDelay();
    }

    // Auxiliary Clutch Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace AuxiliaryClutchParameters
    {
        HamJet::Types::HJTypes::RPM MinimumPTIEngageRPM();
        HamJet::Types::HJTypes::RPM MaximumPTIEngageRPM();
        HamJet::Types::HJTypes::RPM PTIEngageRPMTolerance();
        HamJet::Types::HJTypes::RPM MinimumPTIDisengageRPM();
        HamJet::Types::HJTypes::RPM MaximumPTIDisengageRPM();
        HamJet::Types::HJTypes::RPM PTIDisengageRPMTolerance();
        HamJet::Types::HJTypes::TimeInterval InhibitDurationAfterMainClutchEngagement();
         ();
    }
    */

    // Emergency Disengage Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace EmergencyDisengageParameters
    {
        bool EmergencyDisengageInput1IsFitted();
        HamJet::Types::HJTypes::TriggeringType EmergencyDisengageInput1SignalType();
        bool EmergencyDisengageInput2IsFitted();
        HamJet::Types::HJTypes::TriggeringType EmergencyDisengageInput2SignalType();
        HamJet::Types::HJTypes::TimeInterval NeutralDelay();
         ();
    }
    */

    // Engine Interface Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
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
        HamJet::Types::HJTypes::OutputFunction ThrottleSelectSwitchOutputFunction();
        HamJet::Types::HJTypes::SwitchState ThrottleSelectSwitchActiveState();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh ThrottleSelectSwitchPulseTime();
        HamJet::Types::HJTypes::OutputFunction ThrottleIncrementOutputFunction();
        HamJet::Types::HJTypes::SwitchState ThrottleIncrementActiveState();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh ThrottleIncrementPulseTime();
        HamJet::Types::HJTypes::OutputFunction ThrottleDecrementOutputFunction();
        HamJet::Types::HJTypes::SwitchState ThrottleDecrementActiveState();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh ThrottleDecrementPulseTime();
        HamJet::Types::HJTypes::OutputFunction EngineStartInterlockOutputFunction();
        HamJet::Types::HJTypes::SwitchState EngineStartInterlockActiveState();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh EngineStartInterlockPulseTime();
         ();
    }
    */

    // Engine RPM Controller Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace EngineRPMControllerParameters
    {
        HamJet::Types::HJTypes::RPM MaximumTotalContribution();
        HamJet::Types::HJTypes::GainLow ProportionalGain();
        HamJet::Types::HJTypes::GainLow IntegralGain();
        HamJet::Types::HJTypes::Gain AntiWindup();
         ();
    }
    */

    // Engine Start-Stop Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace EngineStartStopParameters
    {
        HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartGiveUpTime();
        HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartStaggerDelay();
        HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartRampDelay();
        HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartRampTime();
        HamJet::Types::HJTypes::TimeIntervalUltraHigh AutomaticEngineStopDelay();
        bool RequireFirstEngineStartByOperator();
         ();
    }
    */

    // Extended Input Output Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace ExtendedInputOutputParameters
    {
        inline constexpr auto MaximumDigitalIOIDCount = 10;
        const HamJet::RTE::Collections::ArrayWrapper<uint8_t,10>& DigitalIOID();
        inline constexpr auto MaximumDigitalOutputFunctionCount = 10;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::OutputFunction,10>& DigitalOutputFunction();
        inline constexpr auto MaximumDigitalInputFunctionCount = 10;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::InputFunction,10>& DigitalInputFunction();
        inline constexpr auto MaximumDigitalIOActiveStateCount = 10;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::SwitchState,10>& DigitalIOActiveState();
        inline constexpr auto MaximumDigitalOutputPulseTimeCount = 10;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::TimeIntervalVeryHigh,10>& DigitalOutputPulseTime();
        inline constexpr auto MaximumRelayFunctionCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::OutputFunction,2>& RelayFunction();
        inline constexpr auto MaximumRelayActiveStateCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::SwitchState,2>& RelayActiveState();
        inline constexpr auto MaximumRelayPulseTimeCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::TimeIntervalVeryHigh,2>& RelayPulseTime();
        inline constexpr auto MaximumRelayIDCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<uint8_t,2>& RelayID();
        inline constexpr auto MaximumAnalogInputFunctionCount = 4;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::AnalogInputFunction,4>& AnalogInputFunction();
        inline constexpr auto MaximumAnalogInputIDCount = 4;
        const HamJet::RTE::Collections::ArrayWrapper<uint8_t,4>& AnalogInputID();
        inline constexpr auto MaximumAnalogOutputFunctionCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::AnalogOutputFunction,2>& AnalogOutputFunction();
        inline constexpr auto MaximumAnalogOutputIDCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<uint8_t,2>& AnalogOutputID();
    }
    */

    // FFS Interface Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace FFSInterfaceParameters
    {
        bool EngineIsShared();
        HamJet::Types::HJTypes::PercentageShortish FixedThrottle();
        HamJet::Types::HJTypes::PercentageShortish PumpStationThrottleMaximum();
        HamJet::Types::HJTypes::TimeInterval ThrottleRampTime();
         ();
    }
    */

    // Internal Combustion Powertrain Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace InternalCombustionPowertrainParameters
    {
        HamJet::Types::HJTypes::RPM IdleRPMDeadband();
         ();
    }
    */

    // Gearbox Control Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace GearboxControlParameters
    {
        HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime();
    }
    */

    // Gearbox Interface Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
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
        HamJet::Types::HJTypes::OutputFunction DriveSolenoidOutputFunction();
        HamJet::Types::HJTypes::SwitchState DriveSolenoidActiveState();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh DriveSolenoidPulseTime();
        HamJet::Types::HJTypes::InputFunction DriveFeedbackInputFunction();
        HamJet::Types::HJTypes::SwitchState DriveFeedbackActiveState();
        HamJet::Types::HJTypes::OutputFunction NeutralSolenoidOutputFunction();
        HamJet::Types::HJTypes::SwitchState NeutralSolenoidActiveState();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh NeutralSolenoidPulseTime();
        HamJet::Types::HJTypes::InputFunction NeutralFeedbackInputFunction();
        HamJet::Types::HJTypes::SwitchState NeutralFeedbackActiveState();
        HamJet::Types::HJTypes::OutputFunction BackflushSolenoidOutputFunction();
        HamJet::Types::HJTypes::SwitchState BackflushSolenoidActiveState();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh BackflushSolenoidPulseTime();
        HamJet::Types::HJTypes::InputFunction BackflushFeedbackInputFunction();
        HamJet::Types::HJTypes::SwitchState BackflushFeedbackActiveState();
        HamJet::Types::HJTypes::InputFunction Feedback1InputFunction();
        HamJet::Types::HJTypes::SwitchState Feedback1ActiveState();
        HamJet::Types::HJTypes::InputFunction Feedback2InputFunction();
        HamJet::Types::HJTypes::SwitchState Feedback2ActiveState();
        HamJet::Types::HJTypes::InputFunction ShiftInhibit1InputFunction();
        HamJet::Types::HJTypes::SwitchState ShiftInhibit1ActiveState();
        HamJet::Types::HJTypes::InputFunction ShiftInhibit2InputFunction();
        HamJet::Types::HJTypes::SwitchState ShiftInhibit2ActiveState();
    }
    */

    // Gearbox Interlocks Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace GearboxInterlocksParameters
    {
        inline constexpr auto MaximumThrottleOutputEngageLimitCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,6>& ThrottleOutputEngageLimit();
        inline constexpr auto MaximumThrottleOutputDisengageLimitCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,6>& ThrottleOutputDisengageLimit();
         ();
    }
    */

    // Gearbox Ratios Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace GearboxRatiosParameters
    {
        inline constexpr auto MaximumDriveRatioCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RatioHigh,6>& DriveRatio();
        inline constexpr auto MaximumBackflushRatioCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RatioHigh,6>& BackflushRatio();
        inline constexpr auto MaximumAuxiliaryClutchRatioCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RatioHigh,6>& AuxiliaryClutchRatio();
        inline constexpr auto MaximumDriveHighRatioCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RatioHigh,6>& DriveHighRatio();
    }
    */

    // Hybrid Power Curve Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace HybridPowerCurveParameters
    {
        // Generation
        inline constexpr auto MaximumGenerationShaftSpeedCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RPMBipolar,15>& GenerationShaftSpeed();
        inline constexpr auto MaximumGenerationPowerCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PowerUltraHigh,15>& GenerationPower();
         Generation();
    }
    */

    // Hybrid Power Curve Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace HybridPowerCurveParameters
    {
        // AllSpeedBoost
        inline constexpr auto MaximumAllSpeedBoostShaftSpeedCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RPMBipolar,15>& AllSpeedBoostShaftSpeed();
        inline constexpr auto MaximumAllSpeedBoostPowerCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PowerUltraHigh,15>& AllSpeedBoostPower();
         AllSpeedBoost();
    }
    */

    // Hybrid Power Curve Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace HybridPowerCurveParameters
    {
        // HighSpeedBoost
        inline constexpr auto MaximumHighSpeedBoostShaftSpeedCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RPMBipolar,15>& HighSpeedBoostShaftSpeed();
        inline constexpr auto MaximumHighSpeedBoostPowerCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PowerUltraHigh,15>& HighSpeedBoostPower();
         HighSpeedBoost();
    }
    */

    // Hybrid Propulsion Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace HybridPropulsionParameters
    {
        HamJet::Types::HJTypes::RPM MaximumElectricOnlyRPM();
        HamJet::Types::HJTypes::RPM MaximumDieselOnlyRPM();
        HamJet::Types::HJTypes::RPM IdleElectricRPM();
        HamJet::Types::HJTypes::PercentageUnipolar ThrottleForIdenticalDieselAndElectricRPM();
        HamJet::Types::HJTypes::TimeInterval AutomaticDieselToElectricDelay();
        HamJet::Types::HJTypes::RPM MinimumAutomaticDieselRPM();
        HamJet::Types::HJTypes::TimeInterval TransitionGearChangeWaitTime();
        HamJet::Types::HJTypes::TimeInterval TransitionAuxiliaryClutchChangeWaitTime();
        bool AllowTransitionsAtSpeed();
        HamJet::Types::HJTypes::TimeInterval TransitionUpdateOutputsGiveUpTime();
        HamJet::Types::HJTypes::PercentageUnipolar TransitionAtSpeedThrottleThreshold();
        HamJet::Types::HJTypes::TorqueBipolar MatchedTorqueTolerance();
        HamJet::Types::HJTypes::RPMBipolar ElectricMachineIsStoppedThreshold();
        HamJet::Types::HJTypes::TorqueBipolar BoostIsDisengagedThreshold();
        HamJet::Types::HJTypes::PowerUltraHighBipolar GenerationIsDisengagedThreshold();
        HamJet::Types::HJTypes::RPM MinimumGenerationEngageRPM();
        HamJet::Types::HJTypes::RPM MaximumGenerationEngageRPM();
        HamJet::Types::HJTypes::RPM GenerationEngageRPMTolerance();
        HamJet::Types::HJTypes::RPM MinimumGenerationDisengageRPM();
        HamJet::Types::HJTypes::RPM MaximumGenerationDisengageRPM();
        HamJet::Types::HJTypes::RPM GenerationDisengageRPMTolerance();
         ();
    }
    */

    // Jet Axis Ramp Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace JetAxisRampParameters
    {
        HamJet::Types::HJTypes::TimeInterval SteeringRampTime();
        HamJet::Types::HJTypes::TimeInterval ReverseRampTime();
    }
    */

    // Jet Characteristics Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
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
         ();
    }
    */

    // Propulsion Controller Jet Axis Setup Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace PropulsionControllerJetAxisSetupParameters
    {
        // Reverse
        HamJet::Types::HJTypes::PercentageUnipolar ReverseMidStroke();
         Reverse();
    }
    */

    // Propulsion Controller Jet Axis Setup Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace PropulsionControllerJetAxisSetupParameters
    {
        // Steering
        HamJet::Types::HJTypes::PercentageUnipolar SteeringMidStroke();
         Steering();
    }
    */

    // Propulsion Line Control Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace PropulsionLineControlParameters
    {
        HamJet::Types::HJTypes::PercentageUnipolar ReverseDuctClearThrottleLimit();
        HamJet::Types::HJTypes::TimeInterval ReverseDuctClearTimeout();
        HamJet::Types::HJTypes::RPM IdleJetShaftRPM();
        HamJet::Types::HJTypes::RPM MaximumJetShaftRPM();
        HamJet::Types::HJTypes::TimeInterval ZeroThrustElectricStopDelay();
         ();
    }
    */

    namespace PropulsionLineRelayParameters
    {
        HamJet::Types::HJTypes::RelayFunction AuxiliaryRelay1Function();
        HamJet::Types::HJTypes::SwitchState AuxiliaryRelay1ActiveState();
        HamJet::Types::HJTypes::RelayFunction AuxiliaryRelay2Function();
        HamJet::Types::HJTypes::SwitchState AuxiliaryRelay2ActiveState();
        HamJet::Types::HJTypes::RelayFunction IdleSwitch1Function();
        HamJet::Types::HJTypes::SwitchState IdleSwitch1ActiveState();
        HamJet::Types::HJTypes::RelayFunction IdleSwitch2Function();
        HamJet::Types::HJTypes::SwitchState IdleSwitch2ActiveState();
        HamJet::Types::HJTypes::PercentageUnipolar IdleSwitchThreshold();
        HamJet::Types::HJTypes::PercentageUnipolar HighThrottleSwitchThreshold();
        HamJet::Types::HJTypes::OutputFunction AuxiliaryRelay1OutputFunction();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh AuxiliaryRelay1PulseTime();
        HamJet::Types::HJTypes::OutputFunction AuxiliaryRelay2OutputFunction();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh AuxiliaryRelay2PulseTime();
        HamJet::Types::HJTypes::OutputFunction IdleSwitch1OutputFunction();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh IdleSwitch1PulseTime();
        HamJet::Types::HJTypes::OutputFunction IdleSwitch2OutputFunction();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh IdleSwitch2PulseTime();
         ();
    }

    // Propulsion Line State Detection Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace PropulsionLineStateDetectionParameters
    {
        HamJet::Types::HJTypes::RPM JetShaftSpeedThreshold();
        HamJet::Types::HJTypes::PressureShort JetHydraulicOilPressureThreshold();
        HamJet::Types::HJTypes::TimeInterval CheckEngineStateDelay();
        HamJet::Types::HJTypes::TimeInterval HydraulicPowerTimeThreshold();
        HamJet::Types::HJTypes::HydraulicPowerDetectionMethod HydraulicPowerDetectionMethod();
        HamJet::Types::HJTypes::RPM JetShaftFreewheelingDetectionShaftSpeed();
        HamJet::Types::HJTypes::TimeInterval JetShaftFreewheelingDetectionTime();
         ();
    }
    */

    namespace RPMLimitsParameters
    {
        inline constexpr auto MaximumIdleJetShaftRPMCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RPM,6>& IdleJetShaftRPM();
        inline constexpr auto MaximumMaximumJetShaftRPMCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RPM,6>& MaximumJetShaftRPM();
         ();
    }

    // Shaft Brake Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace ShaftBrakeParameters
    {
        HamJet::Types::HJTypes::RPM ShaftSpeedThreshold();
        HamJet::Types::HJTypes::TimeInterval EngagementDelay();
        HamJet::Types::HJTypes::TimeInterval MonitorDelay();
        HamJet::Types::HJTypes::TimeInterval NeutralDelay();
         ();
    }
    */

    namespace StaticCavitationProtectionParameters
    {
        HamJet::Types::HJTypes::GainBipolarHigh CoefficientA();
        HamJet::Types::HJTypes::GainBipolarHigh CoefficientB();
        HamJet::Types::HJTypes::RPM CoefficientC();
         ();
    }

    // Throttle Control Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace ThrottleControlParameters
    {
        HamJet::Types::HJTypes::PercentageUnipolar MinimumThrottleOutput();
        HamJet::Types::HJTypes::PercentageUnipolar MaximumThrottleOutput();
        HamJet::Types::HJTypes::PercentageUnipolar ReverseDuctProtectionThrottleLimit();
        bool ReverseDuctThrottleInhibitIsEnabled();
        HamJet::Types::HJTypes::PercentageUnipolar RemoteDriveIdleThrottleJack();
         ();
    }
    */

    // Throttle Interface Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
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
         Primary();
    }
    */

    // Throttle Interface Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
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
         Secondary();
    }
    */

    // Throttle Ramp Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace ThrottleRampParameters
    {
        HamJet::Types::HJTypes::TimeInterval ThrottleRampTime();
    }
    */

    // Throttle Response Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace ThrottleResponseParameters
    {
        inline constexpr auto MaximumJetShaftSpeedCount = 11;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RPM,11>& JetShaftSpeed();
        inline constexpr auto MaximumThrottleDemandCount = 11;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,11>& ThrottleDemand();
         ();
    }
    */

    // Vessel Wide Propulsion Line Control Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace VesselWidePropulsionLineControlParameters
    {
        bool ForceEngineIdleOnEntryToBackupOrLocal();
        bool ForceEngineDisengageOnEntryToBackupOrLocal();
        bool ForceEngineDisengageOnExitFromBackupOrLocal();
        bool ThrottleShutdownOnLossOfJetControl();
        bool AllowRemoteJetControlDuringThrottleShutdown();
         ();
    }
    */

    // Physical Properties Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace PhysicalPropertiesParameters
    {
        HamJet::Types::HJTypes::Density WaterDensity();
    }
    */

    // FiFi Control Set Throttle Control Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace FiFiControlSetThrottleControlParameters
    {
        inline constexpr auto MaximumThrottleMaximumCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageShortish,6>& ThrottleMaximum();
         ();
    }
    */

    // Direct Propulsion Control Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace DirectPropulsionControlParameters
    {
        HamJet::Types::HJTypes::ThrustLong MagnitudeLimit();
        HamJet::Types::HJTypes::Signal MagnitudeThresholdToFeedbackDemandedAzimuth();
        HamJet::Types::HJTypes::PercentageUnipolar DPIIdleThrottleJack();
         ();
    }
    */

}
