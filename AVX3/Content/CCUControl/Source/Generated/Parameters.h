/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a CCUControl -t ../Common//Templates/Parameters.h.tmpl -o Source/Generated/Parameters.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

        // CCUControl
    // Advanced Control Jet Thrust Envelope Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace AdvancedControlJetThrustEnvelopeParameters
    {
        inline constexpr auto MaximumJetThrustEnvelopeAheadMaxCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::ThrustLong,6>& JetThrustEnvelopeAheadMax();
        inline constexpr auto MaximumJetThrustEnvelopeAsternMaxCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::ThrustLong,6>& JetThrustEnvelopeAsternMax();
        inline constexpr auto MaximumJetThrustEnvelopeSwayMaxCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::ThrustLong,6>& JetThrustEnvelopeSwayMax();
    }
    */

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

    // Bearing Oil Level Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace BearingOilLevelParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
    }
    */

    // Bearing Oil Pressure Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace BearingOilPressureParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
    }
    */

    // Bearing Oil Temperature Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace BearingOilTemperatureParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
        HamJet::Types::HJTypes::GainSuperHighLong SensorGain();
        HamJet::Types::HJTypes::TemperatureBipolar SensorOffset();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMaximum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMinimum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish HighLimit();
         ();
    }
    */

    // Bow Thruster Offset Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace BowThrusterOffsetParameters
    {
        inline constexpr auto MaximumInXCount = 3;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::LengthHigh,3>& InX();
        inline constexpr auto MaximumInYCount = 3;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Length,3>& InY();
    }
    */

    // Vector Control Bow Thruster Thrust Envelope Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace VectorControlBowThrusterThrustEnvelopeParameters
    {
        inline constexpr auto MaximumMaximumSwayThrustCount = 3;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::ThrustLong,3>& MaximumSwayThrust();
    }
    */

    namespace CombinedControlSensorInputParameters
    {
        bool BearingOilLevelPowerIs12V();
        bool BearingOilLevelEnablePullUp();
        bool BearingOilLevelEnablePullDown();
        HamJet::Types::HJTypes::Gain BearingOilLevelInputGain();
        bool BearingOilPressurePowerIs12V();
        bool BearingOilPressureEnablePullUp();
        bool BearingOilPressureEnablePullDown();
        HamJet::Types::HJTypes::Gain BearingOilPressureInputGain();
        bool BearingOilTemperaturePowerIs12V();
        bool BearingOilTemperatureEnablePullUp();
        bool BearingOilTemperatureEnablePullDown();
        HamJet::Types::HJTypes::Gain BearingOilTemperatureInputGain();
        bool HydraulicOilLevelPowerIs12V();
        bool HydraulicOilLevelEnablePullUp();
        bool HydraulicOilLevelEnablePullDown();
        HamJet::Types::HJTypes::Gain HydraulicOilLevelInputGain();
        bool HydraulicOilPressurePowerIs12V();
        bool HydraulicOilPressureEnablePullUp();
        bool HydraulicOilPressureEnablePullDown();
        HamJet::Types::HJTypes::Gain HydraulicOilPressureInputGain();
        bool HydraulicOilTemperaturePowerIs12V();
        bool HydraulicOilTemperatureEnablePullUp();
        bool HydraulicOilTemperatureEnablePullDown();
        HamJet::Types::HJTypes::Gain HydraulicOilTemperatureInputGain();
        HamJet::Types::HJTypes::SignalType PositionSensorSignalType();
         ();
    }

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

    // Internal Combustion Powertrain Parameters exist here but are exposed via the PropulsionControlParameters like so...
    /*
    namespace InternalCombustionPowertrainParameters
    {
        HamJet::Types::HJTypes::RPM IdleRPMDeadband();
         ();
    }
    */

    // Gearbox Control Parameters exist here but are exposed via the VesselControlParameters like so...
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

    // Hydraulic Oil Level Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace HydraulicOilLevelParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
    }
    */

    // Hydraulic Oil Pressure Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace HydraulicOilPressureParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
        HamJet::Types::HJTypes::GainSuperHighLong SensorGain();
        HamJet::Types::HJTypes::PressureBipolar SensorOffset();
        HamJet::Types::HJTypes::PressureShort SensorMaximum();
        HamJet::Types::HJTypes::PressureShort SensorMinimum();
        HamJet::Types::HJTypes::PressureShort LowLimit();
        HamJet::Types::HJTypes::PressureShort HighLimit();
    }
    */

    // Hydraulic Oil Temperature Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace HydraulicOilTemperatureParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
        HamJet::Types::HJTypes::GainSuperHighLong SensorGain();
        HamJet::Types::HJTypes::TemperatureBipolar SensorOffset();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMaximum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMinimum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish HighLimit();
         ();
    }
    */

    // Jet Axis Position Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisPositionParameters
    {
        // Reverse
        HamJet::Types::HJTypes::Gain ReversePositionKp();
        HamJet::Types::HJTypes::Gain ReversePositionKd();
        HamJet::Types::HJTypes::ValidatedUInt8 ReversePositionN();
        HamJet::Types::HJTypes::Current ReversePositionIMax();
        HamJet::Types::HJTypes::Current ReversePositionIThreshold();
        HamJet::Types::HJTypes::Current ReversePositionISlewLimit();
        HamJet::Types::HJTypes::PercentageLowShort ReversePositionErrorThreshold();
        HamJet::Types::HJTypes::PercentageShort ReverseOpenLoopCurrent();
        HamJet::Types::HJTypes::TimeInterval ReverseOpenLoopPulseTime();
        HamJet::Types::HJTypes::TimeIntervalShort ReverseGiveUpOnUnachievedPositionTime();
        HamJet::Types::HJTypes::Discrete ReverseSolenoidPolarityInversion();
        HamJet::Types::HJTypes::Discrete ReversePositionSensorPolarityInversion();
        HamJet::Types::HJTypes::TimeIntervalLowShort ReverseStuckTimeout();
        HamJet::Types::HJTypes::ValidatedUInt16 ReverseCurrentKp();
        HamJet::Types::HJTypes::ValidatedUInt16 ReverseCurrentKi();
        HamJet::Types::HJTypes::Frequency ReverseCurrentPWMFrequency();
        HamJet::Types::HJTypes::Frequency ReverseCurrentDitherFrequency();
        HamJet::Types::HJTypes::Current ReverseCurrentDitherAmplitude();
         Reverse();
    }
    */

    // Jet Axis Position Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisPositionParameters
    {
        // Steering
        HamJet::Types::HJTypes::Gain SteeringPositionKp();
        HamJet::Types::HJTypes::Gain SteeringPositionKd();
        HamJet::Types::HJTypes::ValidatedUInt8 SteeringPositionN();
        HamJet::Types::HJTypes::Current SteeringPositionIMax();
        HamJet::Types::HJTypes::Current SteeringPositionIThreshold();
        HamJet::Types::HJTypes::Current SteeringPositionISlewLimit();
        HamJet::Types::HJTypes::PercentageLowShort SteeringPositionErrorThreshold();
        HamJet::Types::HJTypes::PercentageShort SteeringOpenLoopCurrent();
        HamJet::Types::HJTypes::TimeInterval SteeringOpenLoopPulseTime();
        HamJet::Types::HJTypes::TimeIntervalShort SteeringGiveUpOnUnachievedPositionTime();
        HamJet::Types::HJTypes::Discrete SteeringSolenoidPolarityInversion();
        HamJet::Types::HJTypes::Discrete SteeringPositionSensorPolarityInversion();
        HamJet::Types::HJTypes::TimeIntervalLowShort SteeringStuckTimeout();
        HamJet::Types::HJTypes::ValidatedUInt16 SteeringCurrentKp();
        HamJet::Types::HJTypes::ValidatedUInt16 SteeringCurrentKi();
        HamJet::Types::HJTypes::Frequency SteeringCurrentPWMFrequency();
        HamJet::Types::HJTypes::Frequency SteeringCurrentDitherFrequency();
        HamJet::Types::HJTypes::Current SteeringCurrentDitherAmplitude();
         Steering();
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

    // Jet Axis Response Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisResponseParameters
    {
        // Reverse
        inline constexpr auto MaximumReverseSensorRatioCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Ratio,15>& ReverseSensorRatio();
        inline constexpr auto MaximumReverseExtensionCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Position,15>& ReverseExtension();
         Reverse();
    }
    */

    // Jet Axis Response Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisResponseParameters
    {
        // Steering
        inline constexpr auto MaximumSteeringSensorRatioCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Ratio,15>& SteeringSensorRatio();
        inline constexpr auto MaximumSteeringExtensionCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Position,15>& SteeringExtension();
         Steering();
    }
    */

    // Jet Axis End Stops Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisEndStopsParameters
    {
        // Reverse
        HamJet::Types::HJTypes::Ratio ReverseLowPoint();
        HamJet::Types::HJTypes::Ratio ReverseHighPoint();
        HamJet::Types::HJTypes::Ratio ReverseCentre();
    }
    */

    // Jet Axis End Stops Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisEndStopsParameters
    {
        // Steering
        HamJet::Types::HJTypes::Ratio SteeringLowPoint();
        HamJet::Types::HJTypes::Ratio SteeringHighPoint();
        HamJet::Types::HJTypes::Ratio SteeringCentre();
    }
    */

    // Jet Axis IDeadband Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisIDeadbandParameters
    {
        // Reverse
        HamJet::Types::HJTypes::Current ReversePlusIdeadband();
        HamJet::Types::HJTypes::Current ReverseMinusIdeadband();
    }
    */

    // Jet Axis IDeadband Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisIDeadbandParameters
    {
        // Steering
        HamJet::Types::HJTypes::Current SteeringPlusIdeadband();
        HamJet::Types::HJTypes::Current SteeringMinusIdeadband();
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

    // Jet Interface Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetInterfaceParameters
    {
        bool ShaftSpeedSensorIsFitted();
        HamJet::Types::HJTypes::ValidatedUInt8 ShaftFeatureCount();
        bool ShaftSpeedSensorPowerIs12V();
        bool AxisPositionSensorPowerIs12V();
         ();
    }
    */

    // Jet Offset Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace JetOffsetParameters
    {
        inline constexpr auto MaximumInXCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::LengthHigh,6>& InX();
        inline constexpr auto MaximumInYCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Length,6>& InY();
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

    // Standard Control Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace StandardControlParameters
    {
        HamJet::Types::HJTypes::ValidatedUInt8 HelmWheelCurveId();
        HamJet::Types::HJTypes::ValidatedUInt8 HelmJoystickCurveId();
        HamJet::Types::HJTypes::ValidatedUInt8 HelmTillerCurveId();
        HamJet::Types::HJTypes::ValidatedUInt8 SteeringJoystickCurveId();
        bool BucketAssistedSteeringOn();
        HamJet::Types::HJTypes::PercentageShort LeverWidth();
        bool CentreDemandAllocationIsCalculated();
        HamJet::Types::HJTypes::PercentageShort CentreDemandAllocationBias();
        HamJet::Types::HJTypes::PercentageUnipolar CombinedLeverMaximumAsternThrottle();
        bool ForceEngineIdleOnEntryToRemoteBackup();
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

    // Three Axis Control Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace ThreeAxisControlParameters
    {
        HamJet::Types::HJTypes::PercentageShort MaximumSwayThrottle();
        HamJet::Types::HJTypes::PercentageShort MaximumSwayThrottleWithBowThruster();
        HamJet::Types::HJTypes::PercentageShort MaximumAheadThrottle();
        HamJet::Types::HJTypes::PercentageShort MaximumAsternThrottle();
        HamJet::Types::HJTypes::PercentageShort MaximumYawThrottle();
        HamJet::Types::HJTypes::AngleDegrees SwayHeadingCompensation();
        HamJet::Types::HJTypes::PercentageShort SwaySurgeCompensation();
        HamJet::Types::HJTypes::PercentageShort FullAheadDemand();
        HamJet::Types::HJTypes::PercentageShort MaximumThrottle();
        HamJet::Types::HJTypes::PercentageShort IdleThrottleMaximum();
        HamJet::Types::HJTypes::PercentageShort FullThrottleMinimum();
        HamJet::Types::HJTypes::PercentageShort FullThrottleMaximum();
        HamJet::Types::HJTypes::PercentageUnipolar ThrottleSlew();
        HamJet::Types::HJTypes::TimeIntervalHigh MaximumThrottleSustainTime();
        HamJet::Types::HJTypes::UnityScalar AtEndstopMargin();
        bool UseGatedGain();
    }
    */

    // Three Axis Input Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace ThreeAxisInputParameters
    {
        HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband();
    }
    */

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

    // Throttle Lever Curve Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace ThrottleLeverCurveParameters
    {
        inline constexpr auto MaximumInputCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,15>& Input();
        inline constexpr auto MaximumDemandCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,15>& Demand();
         ();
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

    // Vessel Control Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace VesselControlParameters
    {
        HamJet::Types::HJTypes::TimeInterval SettleTimeout();
        HamJet::Types::HJTypes::Velocity SurgeStationaryLimit();
        HamJet::Types::HJTypes::Velocity SwayStationaryLimit();
        HamJet::Types::HJTypes::AngularVelocity YawStationaryLimit();
        bool AdvancedControlOnlyUseOuterPropulsionLines();
        HamJet::Types::HJTypes::PercentageShort MaximumIdleThrottleAdjustment();
        HamJet::Types::HJTypes::PercentageShort AdvancedControlIdleThrottleLimit();
        HamJet::Types::HJTypes::PercentageShort AdvancedControlIdleThrottleJack();
        bool IlluminationOffIsAllowed();
        HamJet::Types::HJTypes::PercentageShort AutopilotEngageLimit();
        bool AllowAdvancedControlsInElectricMode();
        bool NightVisionModeIsAllowed();
        HamJet::Types::HJTypes::TimeIntervalUltraHigh AdvancedControlMaximumThrustAlarmTimeLimit();
        HamJet::Types::HJTypes::LengthHigh AdvancedControlCannotHoldPositionWarningLimit();
        HamJet::Types::HJTypes::LengthHigh AdvancedControlCannotHoldPositionAlarmLimit();
        HamJet::Types::HJTypes::AngleDegreesShortish AdvancedControlCannotHoldHeadingWarningLimit();
        HamJet::Types::HJTypes::AngleDegreesShortish AdvancedControlCannotHoldHeadingAlarmLimit();
        HamJet::Types::HJTypes::TimeInterval ElectricShaftEngagementWaitTime();
        HamJet::Types::HJTypes::PercentageShortFine AutomaticShaftEngagementThrottleThreshold();
        HamJet::Types::HJTypes::TimeInterval AutomaticShaftEngagementDelay();
        HamJet::Types::HJTypes::PercentageBipolarShortish AutomaticShaftEngagementReverseDuctThreshold();
        bool AutopilotPreventsDP();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh ChargePermissionExpiryTime();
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

}
