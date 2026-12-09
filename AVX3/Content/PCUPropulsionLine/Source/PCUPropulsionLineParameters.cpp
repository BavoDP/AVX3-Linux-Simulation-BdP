/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "PCUPropulsionLineParameters.h"
#include "PCUPropulsionLine.h"
#include "PCUPropulsionLineMeasurements.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Utilities.h"

#include "HamRTime/Math/Math.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Math;
using namespace HamJet::Data::Utilities;


namespace
{
    // Override Interface Configuration
    DataItem<bool> overrideInterfaceIsFitted(false);

    // Gearbox Interface Configuration
    DataItem<bool> gearboxInterfaceIsFitted(false);

    // Engine Interface Configuration
    DataItem<bool> useInternalThrottleSwitching( false );
    DataItem<ThrottleType> primaryThrottleOutputType( ThrottleType::Invalid );
    DataItem<bool> secondaryThrottleOutputIsFitted(false);
    DataItem<ThrottleType> secondaryThrottleOutputType( ThrottleType::NotFitted );
    DataItem<bool> primaryAndSecondaryThrottlesAreSimultaneous(false);
    DataItem<bool> throttleSelectIsWiredToIncrementDecrement(false);
    DataItem<bool> engineStateInputIsFitted(false);
    DataItem<bool> engineSpeedInputIsFitted(false);
    DataItem<ValidatedUInt8> engineRPMIntervalsPerRevolution( ValidatedUInt8::NotFitted );

    // Local Configuration
    DataItem<HydraulicPowerDetectionMethod> hydraulicPowerDetectionMethod( HydraulicPowerDetectionMethod::NotFitted );
    DataItem<bool> rolloverStateInputIsFitted( false );
    DataItem<bool> engineDisengageInputIsFitted( false );
    DataItem<bool> thrustVectorControlMethodIsEnabled(false);
    DataItem<VesselPropulsionType> propulsionType( VesselPropulsionType::InternalCombustion );
    DataItem<bool> allowHybridModeTransitionsAtSpeed( false );
    DataItem<ElectricMachineCoupling> electricMachineCoupling( ElectricMachineCoupling::NotFitted );
    DataItem<ShaftBrakeConfiguration> shaftBrakeConfiguration( ShaftBrakeConfiguration::NotFitted );
    DataItem<bool> gearboxBackflushIsFitted( false );



    // System Parameters
    DataItem<TimeInterval> throttleRampTime( TimeInterval::FromConstant( 5 ) );
    DataItem<TimeInterval> reverseRampTime( TimeInterval::FromConstant( 5 ) );
    DataItem<TimeInterval> steeringRampTime( TimeInterval::FromConstant( 5 ) );
    DataItem<bool> forceEngineIdleOnEntryToBackupOrLocal( false );
    DataItem<bool> forceEngineDisengageOnEntryToBackupOrLocal( false );
    DataItem<bool> forceEngineDisengageOnExitFromBackupOrLocal( false );
    DataItem<bool> throttleShutdownOnLossOfJetControl( false );
    DataItem<bool> allowRemoteJetControlDuringThrottleShutdown(false);
    DataItem<PercentageUnipolar> reverseDuctProtectionThrottleLimit( PercentageUnipolar::NotFitted );
    DataItem<bool> reverseDuctThrottleInhibitIsEnabled(true);
    DataItem<PercentageUnipolar> reverseDuctClearThrottleLimit( PercentageUnipolar::NotFitted );
    DataItem<TimeInterval> reverseDuctClearTimeout( TimeInterval::FromConstant( 0 ) );

    // Engine Interface Parameters
    DataItem<PercentageUnipolar> throttleOutputMinimum( PercentageUnipolar::Error );
    DataItem<PercentageUnipolar> throttleOutputMaximum( PercentageUnipolar::Error );
    DataItem<PercentageUnipolar> throttleOutputIdleSwitchThreshold( PercentageUnipolar::Error );
    DataItem<PercentageUnipolar> throttleOutputHighSwitchThreshold( PercentageUnipolar::Error );
    DataItem<Voltage> primaryThrottleMinimumVoltage( Voltage::Error );
    DataItem<Voltage> primaryThrottleMaximumVoltage( Voltage::Error );
    DataItem<CurrentUltraLow> primaryThrottleMinimumCurrent( CurrentUltraLow::Error );
    DataItem<CurrentUltraLow> primaryThrottleMaximumCurrent( CurrentUltraLow::Error );
    DataItem<PercentageUnipolar> primaryThrottleMinimumDutyCycle( PercentageUnipolar::Error );
    DataItem<PercentageUnipolar> primaryThrottleMaximumDutyCycle( PercentageUnipolar::Error );
    DataItem<Frequency> primaryThrottleMinimumFrequency( Frequency::Error );
    DataItem<Frequency> primaryThrottleMaximumFrequency( Frequency::Error );
    DataItem<Voltage> secondaryThrottleMinimumVoltage( Voltage::Error );
    DataItem<Voltage> secondaryThrottleMaximumVoltage( Voltage::Error );
    DataItem<CurrentUltraLow> secondaryThrottleMinimumCurrent( CurrentUltraLow::Error );
    DataItem<CurrentUltraLow> secondaryThrottleMaximumCurrent( CurrentUltraLow::Error );
    DataItem<PercentageUnipolar> secondaryThrottleMinimumDutyCycle( PercentageUnipolar::Error );
    DataItem<PercentageUnipolar> secondaryThrottleMaximumDutyCycle( PercentageUnipolar::Error );
    DataItem<Frequency> secondaryThrottleMinimumFrequency( Frequency::Error );
    DataItem<Frequency> secondaryThrottleMaximumFrequency( Frequency::Error );
    DataItem<Voltage> primaryThrottleVoltageBias( Voltage::Error );
    DataItem<ResistanceHigh> primaryThrottleInputImpedance( ResistanceHigh::Error );
    DataItem<Voltage> secondaryThrottleVoltageBias( Voltage::Error );
    DataItem<ResistanceHigh> secondaryThrottleInputImpedance( ResistanceHigh::Error );

    // Propulsion-Line State Detection Parameters
    // NOTE: The RNLI had defaults of 400RPM for 1 second for Hydraulic Power Detection
    DataItem<RPM> jetShaftSpeedThreshold( RPM::Error );
    DataItem<PressureShort> jetHydraulicOilPressureThreshold( PressureShort::Error );
    DataItem<TimeInterval> checkEngineStateDelay( TimeInterval::Error );
    DataItem<TimeInterval> hydraulicPowerTimeThreshold( TimeInterval::NotFitted );
    DataItem<RatioHigh> gearboxDriveRatio( RatioHigh::NotFitted );
    DataItem<RatioHigh> gearboxDriveHighRatio( RatioHigh::NotFitted );
    DataItem<RatioHigh> gearboxBackflushRatio( RatioHigh::NotFitted );
    DataItem<RatioHigh> gearboxAuxiliaryRatio( RatioHigh::NotFitted );
    DataItem<RPM> auxiliaryClutchMinimumPTIEngageRPM( RPM::NotFitted );
    DataItem<RPM> auxiliaryClutchMaximumPTIEngageRPM( RPM::NotFitted );
    DataItem<RPM> auxiliaryClutchPTIEngageRPMTolerance( RPM::NotFitted );
    DataItem<RPM> auxiliaryClutchMinimumPTIDisengageRPM( RPM::NotFitted );
    DataItem<RPM> auxiliaryClutchMaximumPTIDisengageRPM( RPM::NotFitted );
    DataItem<RPM> auxiliaryClutchPTIDisengageRPMTolerance( RPM::NotFitted );
    DataItem<RPM> jetShaftFreewheelingDetectionShaftSpeed( RPM::NotFitted );
    DataItem<TimeInterval> jetShaftFreewheelingDetectionTime( TimeInterval::NotFitted );

    // Gearbox Interface Parameters
    DataItem<TimeInterval> gearChangeWaitTime( TimeInterval::NotFitted );
    DataItem<TimeInterval> gearboxSimulatedFeedbackEngageTime( TimeInterval::FromConstant( 1 ) );
    DataItem<TimeInterval> gearboxSimulatedFeedbackDisengageTime( TimeInterval::FromConstant( 1 ) );
    DataItem<PercentageUnipolar> throttleOutputEngageLimit( PercentageUnipolar::FromConstant( 10 ) );
    DataItem<PercentageUnipolar> throttleOutputDisengageLimit( PercentageUnipolar::FromConstant( 10 ) );
    DataItem<RPM> highSpeedEngageTolerance( RPM::NotFitted );
    DataItem<PercentageUnipolar> remoteDriveIdleThrottleJack( PercentageUnipolar::FromConstant( 0 ) );
    DataItem<Current> gearboxDriveEngagedThreshold( Current::NotFitted );
    DataItem<Current> gearboxNeutralEngagedThreshold( Current::NotFitted );
    DataItem<Current> gearboxBackflushEngagedThreshold( Current::NotFitted );
    DataItem<TimeInterval> auxiliaryClutchInhibitDurationAfterMainClutchEngagement( TimeInterval::NotFitted );
    // Default to no-delay for vessels without automatically-engage-able gearboxes
    // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
    DataItem<TimeInterval> automaticShaftDisengagementDelay( TimeInterval::Minimum );

    // Emergency Disengage Parameters
    DataItem<TriggeringType> rolloverStateInputSignalType( TriggeringType::Invalid );
    DataItem<TriggeringType> engineDisengageInputSignalType( TriggeringType::Invalid );
    DataItem<TimeInterval> emergencyDisengageNeutralDelay( TimeInterval::FromConstant( 5 ) );

    // Physical Properties Parameters
    DataItem<Density> waterDensity( Density::Error );

    // Vectored Control Parameters
    DataItem<PowerTremendouslyHighLong> impellerRatingAt1000(PowerTremendouslyHighLong::Error);
    DataItem<AngleDegreesBipolar> jetDeadrise(AngleDegreesBipolar::Error);
    DataItem<RPM> upperJetShaftSpeedLimit( RPM::Error );

    // Jet Characteristics Parameters
    //      Performance Characteristics Parameters
    DataItem<PercentageShortish> pumpEfficiency( PercentageShortish::Error );
    DataItem<PercentageShortish> inletEfficiency( PercentageShortish::Error );
    DataItem<Ratio> wakeFactor(Ratio::Error);
    DataItem<RatioHighShort> maximumStreamToVesselVelocityRatio(RatioHighShort::Error);
    DataItem<Ratio> staticReductionFactor(Ratio::Error);
    DataItem<PercentageShortish> ductEfficiency(PercentageShortish::Error);

    //      Geometry Parameters
    DataItem<LengthLow> nozzleRadius(LengthLow::Error);
    DataItem<LengthLow> horizontalSplitterToBucketPivot(LengthLow::Error);
    DataItem<LengthLow> bucketCylinderEndToBucketPivot(LengthLow::Error);
    DataItem<LengthLow> bucketCylinderPivotToBucketPivot(LengthLow::Error);
    DataItem<LengthLow> bucketPivotOffset(LengthLow::Error);
    DataItem<AngleDegreesBipolar> horizontalSplitterToBucketCylinderEndAngle(AngleDegreesBipolar::Error);
    DataItem<AngleDegreesBipolar> bucketCylinderPivotAngle(AngleDegreesBipolar::Error);
    DataItem<LengthLow> bucketPivotToNozzlePivotOffset(LengthLow::Error);
    DataItem<LengthLow> minimumBucketCylinderPivotToBucketCylinderEnd(LengthLow::Error);
    DataItem<AngleDegreesBipolar> ductOutletAngleInVertical(AngleDegreesBipolar::Error);
    DataItem<AngleDegreesBipolar> ductOutletAngleInHorizontal(AngleDegreesBipolar::Error);
    DataItem<AngleDegreesBipolar> steeringNozzleLimit(AngleDegreesBipolar::Error);
    DataItem<LengthLow> minimumBucketCylinderExtension(LengthLow::Error);
    DataItem<LengthLow> cutBucketCylinderExtension(LengthLow::Error);
    DataItem<LengthLow> defaultZeroSpeedBucketCylinderExtension(LengthLow::Error);
    DataItem<LengthLow> maximumBucketCylinderExtension(LengthLow::Error);
    DataItem<PercentageUnipolar> fullAheadStroke( PercentageUnipolar::Error );
    DataItem<PercentageUnipolar> fullReverseStroke( PercentageUnipolar::Error );
    DataItem<AngleDegreesBipolar> fullPortSteeringNozzleAngle( AngleDegreesBipolar::Error );
    DataItem<AngleDegreesBipolar> fullStarboardSteeringNozzleAngle( AngleDegreesBipolar::Error );
    DataItem<PercentageUnipolar> fullPortSteeringStroke( PercentageUnipolar::Error );
    DataItem<PercentageUnipolar> fullStarboardSteeringStroke( PercentageUnipolar::Error );

    //      Iteration Parameters
    DataItem<RatioVeryHighBipolarShortish> steeringSlope( RatioVeryHighBipolarShortish::Error );
    DataItem<RatioUltraHighBipolar> bucketCylinderSlope( RatioUltraHighBipolar::Error );

    //      Jet Setup Parameters
    DataItem<Current> jetSetupDefaultReverseCurrent( Current::Error );
    DataItem<Current> jetSetupDefaultSteeringCurrent( Current::Error );

    // Input Function Parameters
    DataItem<InputFunction> gearboxDriveFeedbackInputFunction( InputFunction::NotFitted );
    DataItem<SwitchState> gearboxDriveFeedbackActiveState( SwitchState::NotFitted );

    DataItem<InputFunction> gearboxNeutralFeedbackInputFunction( InputFunction::NotFitted );
    DataItem<SwitchState> gearboxNeutralFeedbackActiveState( SwitchState::NotFitted );

    DataItem<InputFunction> gearboxBackflushFeedbackInputFunction( InputFunction::NotFitted );
    DataItem<SwitchState> gearboxBackflushFeedbackActiveState( SwitchState::NotFitted );

    DataItem<InputFunction> shiftInhibit1InputFunction( InputFunction::NotFitted );
    DataItem<SwitchState> shiftInhibit1ActiveState( SwitchState::NotFitted );

    DataItem<InputFunction> shiftInhibit2InputFunction( InputFunction::NotFitted );
    DataItem<SwitchState> shiftInhibit2ActiveState( SwitchState::NotFitted );

    // Output Function Parameters
    DataItem<OutputFunction> auxiliaryRelay1Function( OutputFunction::NotFitted );
    DataItem<SwitchState> auxiliaryRelay1ActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> auxiliaryRelay1PulseTime( TimeIntervalVeryHigh::NotFitted );
    DataItem<OutputFunction> auxiliaryRelay2Function( OutputFunction::NotFitted );
    DataItem<SwitchState> auxiliaryRelay2ActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> auxiliaryRelay2PulseTime( TimeIntervalVeryHigh::NotFitted );
    DataItem<OutputFunction> idleSwitch1Function( OutputFunction::NotFitted );
    DataItem<SwitchState> idleSwitch1ActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> idleSwitch1PulseTime( TimeIntervalVeryHigh::NotFitted );
    DataItem<OutputFunction> idleSwitch2Function( OutputFunction::NotFitted );
    DataItem<SwitchState> idleSwitch2ActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> idleSwitch2PulseTime( TimeIntervalVeryHigh::NotFitted );

    DataItem<OutputFunction> gearboxDriveOutputFunction( OutputFunction::NotFitted );
    DataItem<SwitchState> gearboxDriveOutputActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> gearboxDrivePulseTime( TimeIntervalVeryHigh::NotFitted );

    DataItem<OutputFunction> gearboxNeutralOutputFunction( OutputFunction::NotFitted );
    DataItem<SwitchState> gearboxNeutralOutputActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> gearboxNeutralPulseTime( TimeIntervalVeryHigh::NotFitted );

    DataItem<OutputFunction> gearboxBackflushOutputFunction( OutputFunction::NotFitted );
    DataItem<SwitchState> gearboxBackflushOutputActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> gearboxBackflushPulseTime( TimeIntervalVeryHigh::NotFitted );

    DataItem<OutputFunction> throttleIncrementOutputFunction( OutputFunction::NotFitted );
    DataItem<SwitchState> throttleIncrementOutputActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> throttleIncrementPulseTime( TimeIntervalVeryHigh::NotFitted );

    DataItem<OutputFunction> throttleDecrementOutputFunction( OutputFunction::NotFitted );
    DataItem<SwitchState> throttleDecrementOutputActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> throttleDecrementPulseTime( TimeIntervalVeryHigh::NotFitted );

    DataItem<OutputFunction> throttleSelectSwitchOutputFunction( OutputFunction::NotFitted );
    DataItem<SwitchState> throttleSelectSwitchActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> throttleSelectSwitchPulseTime( TimeIntervalVeryHigh::NotFitted );

    DataItem<OutputFunction> engineStartInterlockOutputFunction( OutputFunction::NotFitted );
    DataItem<SwitchState> engineStartInterlockActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> engineStartInterlockPulseTime( TimeIntervalVeryHigh::NotFitted );

    DataItems<DIOConfiguration, PropulsionControlParameters::ExtendedDIOConfigurationCapacity> extendedDIOConfigurations
    (
        {
            OutputFunction::NotFitted, InputFunction::NotFitted, SwitchState::NotFitted, TimeIntervalVeryHigh::NotFitted
        }
    );

    DataItems<AnalogInputFunction, PropulsionControlParameters::ExtendedAnalogInputCapacity> extendedAnalogIns
    (
        AnalogInputFunction::NotFitted
    );

    DataItems<AnalogOutputFunction, PropulsionControlParameters::ExtendedAnalogOutputCapacity> extendedAnalogOuts
    (
        AnalogOutputFunction::NotFitted
    );

    // Gearbox Control While Engine In Local
    DataItem<bool> remoteGearboxControlAvailableWhileEngineInLocal( false );
    DataItem<bool> backupGearboxControlAvailableWhileEngineInLocal( false );
    DataItem<bool> localGearboxControlAvailableWhileEngineInLocal( false );

    // Hybrid Parameters
    DataItem<RPM> maximumElectricOnlyRPM( RPM::NotFitted );
    DataItem<RPM> maximumDieselOnlyRPM( RPM::NotFitted );
    DataItem<RPM> idleRPM( RPM::NotFitted );
    DataItem<RPM> idleElectricRPM( RPM::NotFitted );
    DataItem<RPM> maximumRPM( RPM::NotFitted );
    DataItem<PercentageUnipolar> throttleForIdenticalDieselAndElectricRPM( PercentageUnipolar::NotFitted );
    DataItem<TimeInterval> automaticEngineStartGiveUpTime( TimeInterval::NotFitted );
    DataItem<TimeIntervalUltraHigh> automaticEngineStopDelay( TimeIntervalUltraHigh::NotFitted );
    DataItem<TimeInterval> automaticEngineStartStaggerDelay( TimeInterval::NotFitted );
    DataItem<TimeInterval> automaticEngineStartRampDelay( TimeInterval::NotFitted );
    DataItem<TimeInterval> automaticEngineStartRampTime( TimeInterval::NotFitted );
    DataItem<bool> requireFirstEngineStartByOperator( false );
    DataItem<TimeInterval> zeroThrustElectricStopDelay( TimeInterval::NotFitted );
    DataItem<RPM> minimumAutomaticDieselRPM( RPM::NotFitted );
    DataItem<TimeInterval> automaticDieselToElectricDelay( TimeInterval::NotFitted );
    DataItem<TimeInterval> hybridTransitionGearChangeWaitTime( TimeInterval::NotFitted );
    DataItem<TimeInterval> hybridTransistionAuxiliaryClutchChangeWaitTime( TimeInterval::NotFitted );
    DataItem<TimeInterval> hybridTransitionUpdateOutputsGiveUpTime( TimeInterval::NotFitted );
    DataItem<PercentageUnipolar> atSpeedThrottleThreshold( PercentageUnipolar::NotFitted );
    DataItem<bool> generationPowerControlIsFitted( false );
    DataItem<bool> allowShaftEngagementControlInGeneration( false );
    DataItem<bool> allowTransitionsBetweenGenerationAndElectric( false );
    DataItem<TorqueBipolar> matchedTorqueTolerance( TorqueBipolar::NotFitted );
    DataItem<RPMBipolar> electricMachineIsStoppedThreshold( RPMBipolar::NotFitted );
    DataItem<TorqueBipolar> boostIsDisengagedThreshold( TorqueBipolar::NotFitted );
    DataItem<PowerUltraHighBipolar> generationIsDisengagedThreshold( PowerUltraHighBipolar::NotFitted );
    DataItem<RPM> minimumGenerationEngageRPM( RPM::NotFitted );
    DataItem<RPM> maximumGenerationEngageRPM( RPM::NotFitted );
    DataItem<RPM> generationEngageRPMTolerance( RPM::NotFitted );
    DataItem<RPM> minimumGenerationDisengageRPM( RPM::NotFitted );
    DataItem<RPM> maximumGenerationDisengageRPM( RPM::NotFitted );
    DataItem<RPM> generationDisengageRPMTolerance( RPM::NotFitted );
    DataItem<RPM> internalCombustionIdleDeadband( RPM::NotFitted );

    //      Generation Power Curve
    DataItems<ShaftSpeedPowerPair, PropulsionControlParameters::GenerationPowerCurveCapacity>
            generationPowerCurve({ RPM::Error, PowerUltraHigh::Error });

    //      High-Speed Boost Power Curve
    DataItems<ShaftSpeedPowerPair, PropulsionControlParameters::HighSpeedBoostPowerCurveCapacity>
            highSpeedBoostPowerCurve({ RPM::Error, PowerUltraHigh::Error });

    //      All-Speed Boost Power Curve
    DataItems<ShaftSpeedPowerPair, PropulsionControlParameters::AllSpeedBoostPowerCurveCapacity>
            allSpeedBoostPowerCurve({ RPM::Error, PowerUltraHigh::Error });

    // Shaft Brake Parameters
    DataItem<RPM> shaftBrakeShaftSpeedThreshold( RPM::NotFitted );
    DataItem<TimeInterval> shaftBrakeEngagementDelay( TimeInterval::NotFitted );
    DataItem<TimeInterval> shaftBrakeMonitorDelay( TimeInterval::NotFitted );
    DataItem<TimeInterval> shaftBrakeNeutralDelay( TimeInterval::NotFitted );

    // FFS Interface
    DataItem<bool> ffsIsFitted( false );
    DataItem<bool> fifiTypeIsSharedEngine( false );
    DataItem<PercentageUnipolar> fifiControlSetThrottleMaximum( PercentageUnipolar::NotFitted );
    DataItem<PercentageUnipolar> ffsFixedThrottle( PercentageUnipolar::NotFitted );
    DataItem<PercentageUnipolar> ffsPumpStationThrottleMaximum( PercentageUnipolar::NotFitted );
    DataItem<TimeInterval> fifiThrottleRampTime( TimeInterval::NotFitted );

    // Direct Propulsion Control
    DataItem<ThrustLong> dpiMagnitudeLimit( ThrustLong::NotFitted );
    DataItem<Signal> dpiMagnitudeThresholdToFeedbackDemandedAzimuth( Signal::NotFitted );
    DataItem<PercentageUnipolar> dpiIdleThrottleJack( PercentageUnipolar::NotFitted );
}
// Anonymous namespace


void PCUPropulsionLineParameters::Init()
{
    if ( PCUPropulsionLine::NodeRecordExists() )
    {
        const auto& config = PCUPropulsionLine::Configuration();
        const auto& parameters = PCUPropulsionLine::Parameters().PropulsionLine;

        // Override Interface Configuration
        overrideInterfaceIsFitted.Set( config.OverrideInterfaceIsFitted );

        // Gearbox Interface Configuration
        // PENDING - GearboxIsFitted and GearboxInterfaceIsFitted are two different concerns
        // ALL PCUs have a Gearbox Interface fitted (currently). It may or may not be being used to
        // interface to a real gearbox.
        gearboxInterfaceIsFitted.Set( config.Local.GearboxIsFitted );

        // Engine Interface Configuration
        useInternalThrottleSwitching.Set( config.EngineInterface.UseInternalThrottleSwitching );
        primaryThrottleOutputType.Set( config.EngineInterface.PrimaryThrottleOutputType );
        secondaryThrottleOutputIsFitted.Set( config.EngineInterface.SecondaryThrottleOutputIsFitted );
        secondaryThrottleOutputType.Set( config.EngineInterface.SecondaryThrottleOutputType );
        primaryAndSecondaryThrottlesAreSimultaneous.Set( config.EngineInterface.PrimaryAndSecondaryThrottlesAreSimultaneous );
        throttleSelectIsWiredToIncrementDecrement.Set( config.EngineInterface.ThrottleSelectIsWiredToIncrementDecrement );
        engineStateInputIsFitted.Set( config.EngineInterface.EngineStateInputIsFitted );
        engineSpeedInputIsFitted.Set( config.EngineInterface.EngineSpeedInputIsFitted );
        engineRPMIntervalsPerRevolution.Set( parameters.EngineInterface.RPMSensor.ShaftFeatureCount );

        // Local Configuration
        hydraulicPowerDetectionMethod.Set( config.Local.HydraulicPowerDetectionMethod );
        rolloverStateInputIsFitted.Set( config.Local.RolloverStateInputIsFitted );
        engineDisengageInputIsFitted.Set( config.Local.EngineDisengageInputIsFitted );
        thrustVectorControlMethodIsEnabled.Set( config.Local.ThrustVectorControlMethodIsEnabled );
        propulsionType.Set( config.Local.PropulsionType );
        allowHybridModeTransitionsAtSpeed.Set( config.Local.AllowHybridModeTransitionsAtSpeed );
        electricMachineCoupling.Set( config.Local.ElectricMachineCoupling );
        gearboxBackflushIsFitted.Set( config.Local.GearboxBackflushIsFitted );
        shaftBrakeConfiguration.Set( config.Local.ShaftBrakeConfiguration );
        // System Parameters
        throttleRampTime.Set( parameters.System.RampTimes.ThrottleRampTime );
        reverseRampTime.Set( parameters.System.RampTimes.ReverseRampTime );
        steeringRampTime.Set( parameters.System.RampTimes.SteeringRampTime );
        reverseDuctClearThrottleLimit.Set( parameters.System.Control.ReverseDuctClearThrottleLimit );
        reverseDuctClearTimeout.Set( parameters.System.Control.ReverseDuctClearTimeout );
        forceEngineIdleOnEntryToBackupOrLocal.Set( parameters.System.Control.ForceEngineIdleOnEntryToBackupOrLocal );
        forceEngineDisengageOnEntryToBackupOrLocal.Set( parameters.System.Control.ForceEngineDisengageOnEntryToBackupOrLocal );
        forceEngineDisengageOnExitFromBackupOrLocal.Set( parameters.System.Control.ForceEngineDisengageOnExitFromBackupOrLocal );
        throttleShutdownOnLossOfJetControl.Set( parameters.System.Control.ThrottleShutdownOnLossOfJetControl );
        allowRemoteJetControlDuringThrottleShutdown.Set( parameters.System.Control.AllowRemoteJetControlDuringThrottleShutdown );
        reverseDuctProtectionThrottleLimit.Set( parameters.System.Interlocks.ReverseDuctProtectionThrottleLimit );
        reverseDuctThrottleInhibitIsEnabled.Set( parameters.System.Interlocks.ReverseDuctThrottleInhibitIsEnabled );

        internalCombustionIdleDeadband.Set( parameters.System.InternalCombustionPowertrain.IdleRPMDeadband );

        // Engine Interface Parameters
        throttleOutputMinimum.Set( parameters.EngineInterface.ThrottleOutput.Minimum );
        throttleOutputMaximum.Set( parameters.EngineInterface.ThrottleOutput.Maximum );
        throttleOutputIdleSwitchThreshold.Set( parameters.EngineInterface.ThrottleOutput.IdleSwitchThreshold );
        throttleOutputHighSwitchThreshold.Set( parameters.EngineInterface.ThrottleOutput.HighThrottleThreshold );

        primaryThrottleVoltageBias.Set( parameters.EngineInterface.PrimaryThrottle.Bias.Voltage );
        // NOTE: This used to default to 100K Input Impedance for ALL...
        // See Ticket #6448 (http://hamctl/trac/ticket/6448) : PCUPropulsionLine Node Record needs to have Throttle Input Impedance added
        primaryThrottleInputImpedance.Set( parameters.EngineInterface.PrimaryThrottle.Bias.ThrottleInputImpedance );

        primaryThrottleMinimumVoltage.ResetToDefault();
        primaryThrottleMaximumVoltage.ResetToDefault();
        primaryThrottleMinimumCurrent.ResetToDefault();
        primaryThrottleMaximumCurrent.ResetToDefault();
        primaryThrottleMinimumFrequency.ResetToDefault();
        primaryThrottleMaximumFrequency.ResetToDefault();
        primaryThrottleMinimumDutyCycle.ResetToDefault();
        primaryThrottleMaximumDutyCycle.ResetToDefault();
        if ( parameters.EngineInterface.PrimaryThrottle.VoltageIsFitted )
        {
            primaryThrottleMinimumVoltage.Set( parameters.EngineInterface.PrimaryThrottle.Voltage.Minimum );
            primaryThrottleMaximumVoltage.Set( parameters.EngineInterface.PrimaryThrottle.Voltage.Maximum );
        }
        if ( parameters.EngineInterface.PrimaryThrottle.CurrentIsFitted )
        {
            primaryThrottleMinimumCurrent.Set( parameters.EngineInterface.PrimaryThrottle.Current.Minimum );
            primaryThrottleMaximumCurrent.Set( parameters.EngineInterface.PrimaryThrottle.Current.Maximum );
        }
        if ( parameters.EngineInterface.PrimaryThrottle.FrequencyIsFitted )
        {
            primaryThrottleMinimumFrequency.Set( parameters.EngineInterface.PrimaryThrottle.Frequency.Minimum );
            primaryThrottleMaximumFrequency.Set( parameters.EngineInterface.PrimaryThrottle.Frequency.Maximum );
            // Store the Output Voltage in BOTH Min/Max Voltage
            primaryThrottleMinimumVoltage.Set( parameters.EngineInterface.PrimaryThrottle.Frequency.Voltage );
            primaryThrottleMaximumVoltage.Set( parameters.EngineInterface.PrimaryThrottle.Frequency.Voltage );
        }
        if ( parameters.EngineInterface.PrimaryThrottle.PWMIsFitted )
        {
            primaryThrottleMinimumDutyCycle.Set( parameters.EngineInterface.PrimaryThrottle.PWM.Minimum );
            primaryThrottleMaximumDutyCycle.Set( parameters.EngineInterface.PrimaryThrottle.PWM.Maximum );
            // Store the Output Voltage in BOTH Min/Max Voltage
            primaryThrottleMinimumVoltage.Set( parameters.EngineInterface.PrimaryThrottle.PWM.Voltage );
            primaryThrottleMaximumVoltage.Set( parameters.EngineInterface.PrimaryThrottle.PWM.Voltage );
            // Store the Output Frequency in BOTH Min/Max Frequency
            primaryThrottleMinimumFrequency.Set( parameters.EngineInterface.PrimaryThrottle.PWM.Frequency );
            primaryThrottleMaximumFrequency.Set( parameters.EngineInterface.PrimaryThrottle.PWM.Frequency );
        }

        secondaryThrottleVoltageBias.Set( parameters.EngineInterface.SecondaryThrottle.Bias.Voltage );
        // NOTE: This used to default to 100K Input Impedance for ALL...
        // See Ticket #6448 (http://hamctl/trac/ticket/6448) : PCUPropulsionLine Node Record needs to have Throttle Input Impedance added
        secondaryThrottleInputImpedance.Set( parameters.EngineInterface.SecondaryThrottle.Bias.ThrottleInputImpedance );

        secondaryThrottleMinimumVoltage.ResetToDefault();
        secondaryThrottleMaximumVoltage.ResetToDefault();
        secondaryThrottleMinimumCurrent.ResetToDefault();
        secondaryThrottleMaximumCurrent.ResetToDefault();
        secondaryThrottleMinimumFrequency.ResetToDefault();
        secondaryThrottleMaximumFrequency.ResetToDefault();
        secondaryThrottleMinimumDutyCycle.ResetToDefault();
        secondaryThrottleMaximumDutyCycle.ResetToDefault();
        if ( parameters.EngineInterface.SecondaryThrottle.VoltageIsFitted )
        {
            secondaryThrottleMinimumVoltage.Set( parameters.EngineInterface.SecondaryThrottle.Voltage.Minimum );
            secondaryThrottleMaximumVoltage.Set( parameters.EngineInterface.SecondaryThrottle.Voltage.Maximum );
        }
        if ( parameters.EngineInterface.SecondaryThrottle.CurrentIsFitted )
        {
            secondaryThrottleMinimumCurrent.Set( parameters.EngineInterface.SecondaryThrottle.Current.Minimum );
            secondaryThrottleMaximumCurrent.Set( parameters.EngineInterface.SecondaryThrottle.Current.Maximum );
        }
        if ( parameters.EngineInterface.SecondaryThrottle.FrequencyIsFitted )
        {
            secondaryThrottleMinimumVoltage.Set( parameters.EngineInterface.SecondaryThrottle.Frequency.Voltage );
            secondaryThrottleMaximumVoltage.Set( parameters.EngineInterface.SecondaryThrottle.Frequency.Voltage );
            secondaryThrottleMinimumFrequency.Set( parameters.EngineInterface.SecondaryThrottle.Frequency.Minimum );
            secondaryThrottleMaximumFrequency.Set( parameters.EngineInterface.SecondaryThrottle.Frequency.Maximum );
        }
        if ( parameters.EngineInterface.SecondaryThrottle.PWMIsFitted )
        {
            secondaryThrottleMinimumVoltage.Set( parameters.EngineInterface.SecondaryThrottle.PWM.Voltage );
            secondaryThrottleMaximumVoltage.Set( parameters.EngineInterface.SecondaryThrottle.PWM.Voltage );
            secondaryThrottleMinimumFrequency.Set( parameters.EngineInterface.SecondaryThrottle.PWM.Frequency );
            secondaryThrottleMaximumFrequency.Set( parameters.EngineInterface.SecondaryThrottle.PWM.Frequency );
            secondaryThrottleMinimumDutyCycle.Set( parameters.EngineInterface.SecondaryThrottle.PWM.Minimum );
            secondaryThrottleMaximumDutyCycle.Set( parameters.EngineInterface.SecondaryThrottle.PWM.Maximum );
        }

        // Propulsion-Line State Detection Parameters
        jetShaftSpeedThreshold.Set( parameters.PropulsionLineStateDetection.JetShaftSpeedThreshold );
        jetHydraulicOilPressureThreshold.Set( parameters.PropulsionLineStateDetection.JetHydraulicOilPressureThreshold );
        checkEngineStateDelay.Set( parameters.PropulsionLineStateDetection.CheckEngineStateDelay );
        hydraulicPowerTimeThreshold.Set( parameters.PropulsionLineStateDetection.HydraulicPowerTimeThreshold );
        jetShaftFreewheelingDetectionShaftSpeed.Set( parameters.PropulsionLineStateDetection.JetShaftFreewheelingDetectionShaftSpeed );
        jetShaftFreewheelingDetectionTime.Set( parameters.PropulsionLineStateDetection.JetShaftFreewheelingDetectionTime );

        // Gearbox Interface Parameters
        // PENDING GearboxInterface used to have an option = IsFitted, so this code was written to use that - it would have been invalid to do anything else.
        // With CAP S1, these parameters are always in the Node Record - but will be set to defaults (as specified in ParameterDefinitions2.xml)
        // It would be more consistent to not gate setting them on gearboxInterfaceIsFitted
        if ( gearboxInterfaceIsFitted.Value() )
        {
            gearChangeWaitTime.Set( parameters.GearboxInterface.GearboxControl.GearChangeWaitTime );

            gearboxSimulatedFeedbackEngageTime.Set( config.GearboxInterface.SimulatedFeedbackEngageTime );
            gearboxSimulatedFeedbackDisengageTime.Set( config.GearboxInterface.SimulatedFeedbackDisengageTime );
            // PENDING FBA3 - Hard coded
            highSpeedEngageTolerance.Set( RPM::FromConstant( 200 ) );
            remoteDriveIdleThrottleJack.Set( parameters.GearboxInterface.Limits.RemoteDriveIdleThrottleJack );
            gearboxDriveRatio.Set( parameters.GearboxInterface.Ratios.DriveRatio );
            gearboxDriveHighRatio.Set( parameters.GearboxInterface.Ratios.DriveHighRatio );
            gearboxBackflushRatio.Set( parameters.GearboxInterface.Ratios.BackflushRatio );
            gearboxAuxiliaryRatio.Set( parameters.GearboxInterface.Ratios.AuxiliaryClutchRatio );
            auxiliaryClutchMinimumPTIEngageRPM.Set( parameters.GearboxInterface.AuxiliaryClutch.MinimumPTIEngageRPM );
            auxiliaryClutchMaximumPTIEngageRPM.Set( parameters.GearboxInterface.AuxiliaryClutch.MaximumPTIEngageRPM );
            auxiliaryClutchPTIEngageRPMTolerance.Set( parameters.GearboxInterface.AuxiliaryClutch.PTIEngageRPMTolerance );
            auxiliaryClutchMinimumPTIDisengageRPM.Set( parameters.GearboxInterface.AuxiliaryClutch.MinimumPTIDisengageRPM );
            auxiliaryClutchMaximumPTIDisengageRPM.Set( parameters.GearboxInterface.AuxiliaryClutch.MaximumPTIDisengageRPM );
            auxiliaryClutchPTIDisengageRPMTolerance.Set( parameters.GearboxInterface.AuxiliaryClutch.PTIDisengageRPMTolerance );
            auxiliaryClutchInhibitDurationAfterMainClutchEngagement.Set( parameters.GearboxInterface.AuxiliaryClutch.InhibitDurationAfterMainClutchEngagement );

            // Always default (0) for Normal jets
            // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
            automaticShaftDisengagementDelay.SetOrDefault( Utilities::IsBoostRole( config.Local.JetRole ) &&
                                                           HamJet::Types::IsInRange( parameters.System.GearboxControl.AutomaticShaftDisengagementDelay ),
                                                           parameters.System.GearboxControl.AutomaticShaftDisengagementDelay );
        }
        else
        {
            gearboxSimulatedFeedbackEngageTime.ResetToDefault();
            gearboxSimulatedFeedbackDisengageTime.ResetToDefault();
            highSpeedEngageTolerance.ResetToDefault();
            gearboxDriveRatio.ResetToDefault();
            gearboxDriveHighRatio.ResetToDefault();
            gearboxBackflushRatio.ResetToDefault();
            gearboxAuxiliaryRatio.ResetToDefault();
            auxiliaryClutchMinimumPTIEngageRPM.ResetToDefault();
            auxiliaryClutchMaximumPTIEngageRPM.ResetToDefault();
            auxiliaryClutchPTIEngageRPMTolerance.ResetToDefault();
            auxiliaryClutchMinimumPTIDisengageRPM.ResetToDefault();
            auxiliaryClutchMaximumPTIDisengageRPM.ResetToDefault();
            auxiliaryClutchPTIDisengageRPMTolerance.ResetToDefault();
            auxiliaryClutchInhibitDurationAfterMainClutchEngagement.ResetToDefault();
            automaticShaftDisengagementDelay.ResetToDefault();
        }

        // Shaft Engagement Control Parameters
        throttleOutputEngageLimit.Set( parameters.GearboxInterface.Limits.ThrottleOutputEngageLimit );
        throttleOutputDisengageLimit.Set( parameters.GearboxInterface.Limits.ThrottleOutputDisengageLimit );

        // Emergency Disengage Parameters
        rolloverStateInputSignalType.Set( parameters.EmergencyDisengage.SignalTypes.RolloverStateInputSignalType );
        engineDisengageInputSignalType.Set( parameters.EmergencyDisengage.SignalTypes.EngineDisengageInputSignalType );
        emergencyDisengageNeutralDelay.Set( parameters.EmergencyDisengage.Delays.NeutralDelay );

        // Physical Properties Parameters
        waterDensity.Set( parameters.PhysicalProperties.WaterDensity );

        // Vectored Control Parameters
        impellerRatingAt1000.Set( parameters.VectoredControl.ImpellerRatingAt1000 );
        jetDeadrise.Set( parameters.VectoredControl.JetDeadrise );
        upperJetShaftSpeedLimit.Set( parameters.VectoredControl.UpperJetShaftSpeedLimit );

        // Jet Characteristics Parameters
        //      Performance Characteristics Parameters
        pumpEfficiency.Set( parameters.JetCharacteristics.PerformanceCharacteristics.PumpEfficiency );
        inletEfficiency.Set( parameters.JetCharacteristics.PerformanceCharacteristics.InletEfficiency );
        wakeFactor.Set( parameters.JetCharacteristics.PerformanceCharacteristics.WakeFactor );
        maximumStreamToVesselVelocityRatio.Set( parameters.JetCharacteristics.PerformanceCharacteristics.MaximumStreamToVesselVelocityRatio );
        staticReductionFactor.Set( parameters.JetCharacteristics.PerformanceCharacteristics.StaticReductionFactor );
        ductEfficiency.Set( parameters.JetCharacteristics.PerformanceCharacteristics.DuctEfficiency );

        //      Geometry Characteristics Parameters
        {
            const auto& geometry = parameters.JetCharacteristics.Geometry;
            nozzleRadius.Set( geometry.NozzleRadius );
            horizontalSplitterToBucketPivot.Set( geometry.HorizontalSplitterToBucketPivot );
            bucketCylinderEndToBucketPivot.Set( geometry.BucketCylinderEndToBucketPivot );
            bucketCylinderPivotToBucketPivot.Set( geometry.BucketCylinderPivotToBucketPivot );
            bucketPivotOffset.Set( geometry.BucketPivotOffset );
            horizontalSplitterToBucketCylinderEndAngle.Set( geometry.HorizontalSplitterToBucketCylinderEndAngle );
            bucketCylinderPivotAngle.Set( geometry.BucketCylinderPivotAngle );
            bucketPivotToNozzlePivotOffset.Set( geometry.BucketPivotToNozzlePivotOffset );
            minimumBucketCylinderPivotToBucketCylinderEnd.Set( geometry.MinimumBucketCylinderPivotToBucketCylinderEnd );
            ductOutletAngleInVertical.Set( geometry.DuctOutletAngleInVertical );
            ductOutletAngleInHorizontal.Set( geometry.DuctOutletAngleInHorizontal );
            steeringNozzleLimit.Set( geometry.SteeringNozzleLimit );
            minimumBucketCylinderExtension.Set( geometry.MinimumBucketCylinderExtension );
            cutBucketCylinderExtension.Set( geometry.CutBucketCylinderExtension );
            defaultZeroSpeedBucketCylinderExtension.Set( geometry.DefaultZeroSpeedBucketCylinderExtension );
            maximumBucketCylinderExtension.Set( geometry.MaximumBucketCylinderExtension );
            fullAheadStroke.Set( geometry.FullAheadStroke );
            fullReverseStroke.Set( geometry.FullReverseStroke );
            fullPortSteeringNozzleAngle.Set( geometry.FullPortSteeringNozzleAngle );
            fullStarboardSteeringNozzleAngle.Set( geometry.FullStarboardSteeringNozzleAngle );
            fullPortSteeringStroke.Set( geometry.FullPortSteeringStroke );
            fullStarboardSteeringStroke.Set( geometry.FullStarboardSteeringStroke );
        }

        //      Iteration Parameters
        steeringSlope.Set( parameters.JetCharacteristics.Iteration.SteeringSlope );
        bucketCylinderSlope.Set( parameters.JetCharacteristics.Iteration.BucketCylinderSlope );

        //      Jet Setup Parameters
        // PENDING:(WLF:) #8105 "FST: Solenoid IDeadband Measurements (baseline currents are governed by parameters)" / HLDM:742
        // http://hamctl/trac/ticket/8105
        // We are deliberately nobbling this for now until we can fix the algorithm to support "stepping backwards" when the starting
        // current is above the actual Deadband.
        // Otherwise we would be stuck forever with a sub-standard implementation that would not allow us to improve these values to
        // speed things up later...
        //
        jetSetupDefaultReverseCurrent.Set( Current::Values::NotFitted /*parameters.JetCharacteristics.JetSetup.DefaultReverseCurrent*/ );
        jetSetupDefaultSteeringCurrent.Set( Current::Values::NotFitted /*parameters.JetCharacteristics.JetSetup.DefaultSteeringCurrent*/ );

        // Input and Output Functions
        {
            const auto& relayParameters = parameters.Relay;

            auxiliaryRelay1Function.Set( relayParameters.AuxiliaryRelay1OutputFunction );
            auxiliaryRelay1ActiveState.Set( relayParameters.AuxiliaryRelay1ActiveState );
            auxiliaryRelay1PulseTime.Set( relayParameters.AuxiliaryRelay1PulseTime );
            auxiliaryRelay2Function.Set( relayParameters.AuxiliaryRelay2OutputFunction );
            auxiliaryRelay2ActiveState.Set( relayParameters.AuxiliaryRelay2ActiveState );
            auxiliaryRelay2PulseTime.Set( relayParameters.AuxiliaryRelay2PulseTime );
            idleSwitch1Function.Set( relayParameters.IdleSwitch1OutputFunction );
            idleSwitch1ActiveState.Set( relayParameters.IdleSwitch1ActiveState );
            idleSwitch1PulseTime.Set( relayParameters.IdleSwitch1PulseTime );
            idleSwitch2Function.Set( relayParameters.IdleSwitch2OutputFunction );
            idleSwitch2ActiveState.Set( relayParameters.IdleSwitch2ActiveState );
            idleSwitch2PulseTime.Set( relayParameters.IdleSwitch2PulseTime );
        }

        {
            const auto& gearboxInterface = config.GearboxInterface;

            gearboxDriveFeedbackInputFunction.Set( gearboxInterface.DriveFeedbackInputFunction );
            gearboxDriveFeedbackActiveState.Set( gearboxInterface.DriveFeedbackActiveState );
            gearboxDriveEngagedThreshold.Set( parameters.GearboxInterface.OutputMonitor.DriveEngagedThreshold );

            gearboxNeutralFeedbackInputFunction.Set( gearboxInterface.NeutralFeedbackInputFunction );
            gearboxNeutralFeedbackActiveState.Set( gearboxInterface.NeutralFeedbackActiveState );
            gearboxNeutralEngagedThreshold.Set( parameters.GearboxInterface.OutputMonitor.NeutralEngagedThreshold );

            gearboxBackflushFeedbackInputFunction.Set( gearboxInterface.BackflushFeedbackInputFunction );
            gearboxBackflushFeedbackActiveState.Set( gearboxInterface.BackflushFeedbackActiveState );
            gearboxBackflushEngagedThreshold.Set( parameters.GearboxInterface.OutputMonitor.BackflushEngagedThreshold );

            shiftInhibit1InputFunction.Set( gearboxInterface.ShiftInhibit1InputFunction );
            shiftInhibit1ActiveState.Set( gearboxInterface.ShiftInhibit1ActiveState );

            shiftInhibit2InputFunction.Set( gearboxInterface.ShiftInhibit2InputFunction );
            shiftInhibit2ActiveState.Set( gearboxInterface.ShiftInhibit2ActiveState );

            gearboxDriveOutputFunction.Set( gearboxInterface.DriveSolenoidOutputFunction );
            gearboxDriveOutputActiveState.Set( gearboxInterface.DriveSolenoidActiveState );
            gearboxDrivePulseTime.Set( gearboxInterface.DriveSolenoidPulseTime );

            gearboxNeutralOutputFunction.Set( gearboxInterface.NeutralSolenoidOutputFunction );
            gearboxNeutralOutputActiveState.Set( gearboxInterface.NeutralSolenoidActiveState );
            gearboxNeutralPulseTime.Set( gearboxInterface.NeutralSolenoidPulseTime );

            gearboxBackflushOutputFunction.Set( gearboxInterface.BackflushSolenoidOutputFunction );
            gearboxBackflushOutputActiveState.Set( gearboxInterface.BackflushSolenoidActiveState );
            gearboxBackflushPulseTime.Set( gearboxInterface.BackflushSolenoidPulseTime );
        }

        {
            const auto& engineInterface = config.EngineInterface;

            throttleIncrementOutputFunction.Set( engineInterface.ThrottleIncrementOutputFunction );
            throttleIncrementOutputActiveState.Set( engineInterface.ThrottleIncrementActiveState );
            throttleIncrementPulseTime.Set( engineInterface.ThrottleIncrementPulseTime );

            throttleDecrementOutputFunction.Set( engineInterface.ThrottleDecrementOutputFunction );
            throttleDecrementOutputActiveState.Set( engineInterface.ThrottleDecrementActiveState );
            throttleDecrementPulseTime.Set( engineInterface.ThrottleDecrementPulseTime );

            throttleSelectSwitchOutputFunction.Set( engineInterface.ThrottleSelectSwitchOutputFunction );
            throttleSelectSwitchActiveState.Set( engineInterface.ThrottleSelectSwitchActiveState );
            throttleSelectSwitchPulseTime.Set( engineInterface.ThrottleSelectSwitchPulseTime );

            engineStartInterlockOutputFunction.Set( engineInterface.EngineStartInterlockOutputFunction );
            engineStartInterlockActiveState.Set( engineInterface.EngineStartInterlockActiveState );
            engineStartInterlockPulseTime.Set( engineInterface.EngineStartInterlockPulseTime );
        }

        const auto& ioExpanderParameters = parameters.IOExpander;
        static_assert( PropulsionControlParameters::ExtendedDIOConfigurationCapacity >=
                         ( ioExpanderParameters.MaximumDigitalIOCount + ioExpanderParameters.MaximumRelayOutputCount ),
                       "Parameter needs to be sized to include all extended digital IOs and relay outputs." );
        // Setup extended digital IOs config
        extendedDIOConfigurations.ResetToDefault();
        {
            for ( uint_fast8_t i = 0; i < ioExpanderParameters.DigitalIOCount; ++i )
            {
                const auto& digitalIOParameters = ioExpanderParameters.DigitalIO[i];
                // IDs are 1-based, index is 0-based...
                extendedDIOConfigurations.Set( digitalIOParameters.ID - 1, { digitalIOParameters.OutputFunction,
                                                                             digitalIOParameters.InputFunction,
                                                                             digitalIOParameters.ActiveState,
                                                                             digitalIOParameters.PulseTime, } );
            }
        }
        // Setup extended relay outputs config
        {
            for ( uint_fast8_t i = 0; i < ioExpanderParameters.RelayOutputCount; ++i )
            {
                const auto& relayOutputParameters = ioExpanderParameters.RelayOutput[i];
                // IDs are 1-based, index is 0-based...
                extendedDIOConfigurations.Set( relayOutputParameters.ID - 1 + ioExpanderParameters.MaximumDigitalIOCount,
                                                    { relayOutputParameters.Function,
                                                      InputFunction::NotFitted,
                                                      relayOutputParameters.ActiveState,
                                                      relayOutputParameters.PulseTime, } );
            }
        }
        // Setup extended Analog Input and Output Functions
        {
            extendedAnalogIns.ResetToDefault();
            for ( uint_fast8_t i = 0; i < ioExpanderParameters.AnalogInputCount; i++ )
            {
                // IDs are 1-based, index is 0-based...
                extendedAnalogIns.Set( ioExpanderParameters.AnalogInput[i].ID - 1, ioExpanderParameters.AnalogInput[i].Function );
            }
            extendedAnalogOuts.ResetToDefault();
            for ( uint_fast8_t i = 0; i < ioExpanderParameters.AnalogOutputCount; i++ )
            {
                // IDs are 1-based, index is 0-based...
                extendedAnalogOuts.Set( ioExpanderParameters.AnalogOutput[i].ID - 1, ioExpanderParameters.AnalogOutput[i].Function );
            }
        }

        // Gearbox Control While Engine In Local
        remoteGearboxControlAvailableWhileEngineInLocal.Set( parameters.GearboxInterface.ControlAvailabilityWhileEngineInLocal.RemoteControlAvailable );
        backupGearboxControlAvailableWhileEngineInLocal.Set( parameters.GearboxInterface.ControlAvailabilityWhileEngineInLocal.BackupControlAvailable );
        localGearboxControlAvailableWhileEngineInLocal.Set( parameters.GearboxInterface.ControlAvailabilityWhileEngineInLocal.LocalControlAvailable );


        // Hybrid Propulsion Parameters
        maximumElectricOnlyRPM.Set( parameters.HybridPropulsion.RPMLimits.MaximumElectricOnlyRPM );
        maximumDieselOnlyRPM.Set( parameters.HybridPropulsion.RPMLimits.MaximumDieselOnlyRPM );
        maximumRPM.Set( parameters.HybridPropulsion.RPMLimits.MaximumRPM );
        idleRPM.Set( parameters.HybridPropulsion.RPMLimits.IdleRPM );
        idleElectricRPM.Set( parameters.HybridPropulsion.RPMLimits.IdleElectricRPM );
        throttleForIdenticalDieselAndElectricRPM.Set( parameters.HybridPropulsion.RPMLimits.ThrottleForIdenticalDieselAndElectricRPM );
        automaticEngineStartGiveUpTime.Set( parameters.HybridPropulsion.EngineStartStop.AutomaticEngineStartGiveUpTime );
        automaticEngineStopDelay.Set( parameters.HybridPropulsion.EngineStartStop.AutomaticEngineStopDelay );
        automaticEngineStartStaggerDelay.Set( parameters.HybridPropulsion.EngineStartStop.AutomaticEngineStartStaggerDelay );
        automaticEngineStartRampDelay.Set( parameters.HybridPropulsion.EngineStartStop.AutomaticEngineStartRampDelay );
        automaticEngineStartRampTime.Set( parameters.HybridPropulsion.EngineStartStop.AutomaticEngineStartRampTime );
        requireFirstEngineStartByOperator.Set( parameters.HybridPropulsion.EngineStartStop.RequireFirstEngineStartByOperator );
        zeroThrustElectricStopDelay.Set( parameters.HybridPropulsion.EngineStartStop.ZeroThrustElectricStopDelay );
        hybridTransitionGearChangeWaitTime.Set( parameters.HybridPropulsion.ModeTransitions.GearChangeWaitTime );
        hybridTransistionAuxiliaryClutchChangeWaitTime.Set( parameters.HybridPropulsion.ModeTransitions.AuxiliaryClutchChangeWaitTime );
        hybridTransitionUpdateOutputsGiveUpTime.Set( parameters.HybridPropulsion.ModeTransitions.UpdateOutputsGiveUpTime );
        atSpeedThrottleThreshold.Set( parameters.HybridPropulsion.ModeTransitions.AtSpeedThrottleThreshold );
        minimumAutomaticDieselRPM.Set( parameters.HybridPropulsion.RPMLimits.MinimumAutomaticDieselRPM );
        automaticDieselToElectricDelay.Set( parameters.HybridPropulsion.EngineStartStop.AutomaticDieselToElectricDelay );
        generationPowerControlIsFitted.Set( config.Local.GenerationPowerControlIsFitted );
        allowShaftEngagementControlInGeneration.Set( config.Local.AllowShaftEngagementControlInGeneration );
        allowTransitionsBetweenGenerationAndElectric.Set( config.Local.AllowTransitionsBetweenGenerationAndElectric );
        matchedTorqueTolerance.Set( parameters.HybridPropulsion.ModeTransitions.MatchedTorqueTolerance );
        electricMachineIsStoppedThreshold.Set( parameters.HybridPropulsion.ModeTransitions.ElectricMachineIsStoppedThreshold );
        boostIsDisengagedThreshold.Set( parameters.HybridPropulsion.ModeTransitions.BoostIsDisengagedThreshold );
        generationIsDisengagedThreshold.Set( parameters.HybridPropulsion.ModeTransitions.GenerationIsDisengagedThreshold );
        minimumGenerationEngageRPM.Set( parameters.HybridPropulsion.RPMLimits.MinimumGenerationEngageRPM );
        maximumGenerationEngageRPM.Set( parameters.HybridPropulsion.RPMLimits.MaximumGenerationEngageRPM );
        generationEngageRPMTolerance.Set( parameters.HybridPropulsion.RPMLimits.GenerationEngageRPMTolerance );
        minimumGenerationDisengageRPM.Set( parameters.HybridPropulsion.RPMLimits.MinimumGenerationDisengageRPM );
        maximumGenerationDisengageRPM.Set( parameters.HybridPropulsion.RPMLimits.MaximumGenerationDisengageRPM );
        generationDisengageRPMTolerance.Set( parameters.HybridPropulsion.RPMLimits.GenerationDisengageRPMTolerance );

        //      Generation Power Curve
        for ( uint_fast8_t i = 0; i < PropulsionControlParameters::GenerationPowerCurveCapacity; ++i )
        {
            if ( i < parameters.HybridPropulsion.GenerationPowerCurveCount )
            {
                generationPowerCurve.Set( i, { parameters.HybridPropulsion.GenerationPowerCurve[i].ShaftSpeed,
                                                parameters.HybridPropulsion.GenerationPowerCurve[i].Power } );
            }
            else
            {
                generationPowerCurve.ResetToDefault( i );
            }
        }

        //      High-Speed Boost Power Curve
        for ( uint_fast8_t i = 0; i < PropulsionControlParameters::HighSpeedBoostPowerCurveCapacity; ++i )
        {
            if ( i < parameters.HybridPropulsion.HighSpeedBoostPowerCurveCount )
            {
                highSpeedBoostPowerCurve.Set( i, { parameters.HybridPropulsion.HighSpeedBoostPowerCurve[i].ShaftSpeed,
                                                    parameters.HybridPropulsion.HighSpeedBoostPowerCurve[i].Power } );
            }
            else
            {
                highSpeedBoostPowerCurve.ResetToDefault( i );
            }
        }

        //      All-Speed Boost Power Curve
        for ( uint_fast8_t i = 0; i < PropulsionControlParameters::AllSpeedBoostPowerCurveCapacity; ++i )
        {
            if ( i < parameters.HybridPropulsion.AllSpeedBoostPowerCurveCount )
            {
                allSpeedBoostPowerCurve.Set( i, { parameters.HybridPropulsion.AllSpeedBoostPowerCurve[i].ShaftSpeed,
                                                   parameters.HybridPropulsion.AllSpeedBoostPowerCurve[i].Power } );
            }
            else
            {
                allSpeedBoostPowerCurve.ResetToDefault( i );
            }
        }
        //    Shaft Brake Parameters
        if( shaftBrakeConfiguration.Value() != ShaftBrakeConfiguration::NotFitted )
        {
            shaftBrakeShaftSpeedThreshold.Set( parameters.ShaftBrake.ShaftSpeedThreshold );
            shaftBrakeEngagementDelay.Set( parameters.ShaftBrake.EngagementDelay );
            shaftBrakeMonitorDelay.Set( parameters.ShaftBrake.MonitorDelay );
            shaftBrakeNeutralDelay.Set( parameters.ShaftBrake.NeutralDelay );
        }

        // FFS Interface
        ffsIsFitted.Set( parameters.FFSInterfaceIsFitted );
        fifiTypeIsSharedEngine.SetOrDefault( ffsIsFitted.Value(), parameters.FFSInterface.EngineIsShared );
        fifiControlSetThrottleMaximum.SetOrDefault( ffsIsFitted.Value(), Convert::TypeToWithSpecialValues<PercentageUnipolar>( parameters.FFSControl.FiFiControlSetThrottleMaximum ) );
        ffsFixedThrottle.SetOrDefault( ffsIsFitted.Value(), Convert::TypeToWithSpecialValues<PercentageUnipolar>( parameters.FFSInterface.FixedThrottle ) );
        ffsPumpStationThrottleMaximum.SetOrDefault( ffsIsFitted.Value(), Convert::TypeToWithSpecialValues<PercentageUnipolar>( parameters.FFSInterface.PumpStationThrottleMaximum ) );
        fifiThrottleRampTime.SetOrDefault( ffsIsFitted.Value(), parameters.FFSInterface.ThrottleRampTime );

        // Direct Propulsion Control
        const bool dpiIsFitted = parameters.DirectPropulsionControlIsFitted;
        dpiMagnitudeLimit.SetOrDefault( dpiIsFitted, parameters.DirectPropulsionControl.MagnitudeLimit );
        dpiMagnitudeThresholdToFeedbackDemandedAzimuth.SetOrDefault( dpiIsFitted, parameters.DirectPropulsionControl.MagnitudeThresholdToFeedbackDemandedAzimuth );
        dpiIdleThrottleJack.SetOrDefault( dpiIsFitted, parameters.DirectPropulsionControl.DPIIdleThrottleJack );
    }
    else
    {
        // Override Interface Configuration
        overrideInterfaceIsFitted.ResetToDefault();

        // Gearbox Interface Configuration
        gearboxInterfaceIsFitted.ResetToDefault();

        // Engine Interface Configuration
        useInternalThrottleSwitching.ResetToDefault();
        primaryThrottleOutputType.ResetToDefault();
        secondaryThrottleOutputIsFitted.ResetToDefault();
        secondaryThrottleOutputType.ResetToDefault();
        primaryAndSecondaryThrottlesAreSimultaneous.ResetToDefault();
        throttleSelectIsWiredToIncrementDecrement.ResetToDefault();
        engineStateInputIsFitted.ResetToDefault();
        engineSpeedInputIsFitted.ResetToDefault();
        engineRPMIntervalsPerRevolution.ResetToDefault();

        // Local Configuration
        hydraulicPowerDetectionMethod.ResetToDefault();
        rolloverStateInputIsFitted.ResetToDefault();
        engineDisengageInputIsFitted.ResetToDefault();
        thrustVectorControlMethodIsEnabled.ResetToDefault();
        propulsionType.ResetToDefault();
        allowHybridModeTransitionsAtSpeed.ResetToDefault();
        electricMachineCoupling.ResetToDefault();
        gearboxBackflushIsFitted.ResetToDefault();
        shaftBrakeConfiguration.ResetToDefault();

        // System Parameters
        throttleRampTime.ResetToDefault();
        reverseRampTime.ResetToDefault();
        steeringRampTime.ResetToDefault();
        reverseDuctClearThrottleLimit.ResetToDefault();
        reverseDuctClearTimeout.ResetToDefault();
        forceEngineIdleOnEntryToBackupOrLocal.ResetToDefault();
        forceEngineDisengageOnEntryToBackupOrLocal.ResetToDefault();
        forceEngineDisengageOnExitFromBackupOrLocal.ResetToDefault();
        throttleShutdownOnLossOfJetControl.ResetToDefault();
        allowRemoteJetControlDuringThrottleShutdown.ResetToDefault();
        reverseDuctProtectionThrottleLimit.ResetToDefault();
        internalCombustionIdleDeadband.ResetToDefault();

        // Engine Interface Parameters
        throttleOutputMinimum.ResetToDefault();
        throttleOutputMaximum.ResetToDefault();
        throttleOutputIdleSwitchThreshold.ResetToDefault();
        throttleOutputHighSwitchThreshold.ResetToDefault();
        primaryThrottleMinimumVoltage.ResetToDefault();
        primaryThrottleMaximumVoltage.ResetToDefault();
        primaryThrottleMinimumCurrent.ResetToDefault();
        primaryThrottleMaximumCurrent.ResetToDefault();
        primaryThrottleMinimumDutyCycle.ResetToDefault();
        primaryThrottleMaximumDutyCycle.ResetToDefault();
        primaryThrottleMinimumFrequency.ResetToDefault();
        primaryThrottleMaximumFrequency.ResetToDefault();
        secondaryThrottleMinimumVoltage.ResetToDefault();
        secondaryThrottleMaximumVoltage.ResetToDefault();
        secondaryThrottleMinimumCurrent.ResetToDefault();
        secondaryThrottleMaximumCurrent.ResetToDefault();
        secondaryThrottleMinimumDutyCycle.ResetToDefault();
        secondaryThrottleMaximumDutyCycle.ResetToDefault();
        secondaryThrottleMinimumFrequency.ResetToDefault();
        secondaryThrottleMaximumFrequency.ResetToDefault();
        primaryThrottleVoltageBias.ResetToDefault();
        primaryThrottleInputImpedance.ResetToDefault();
        secondaryThrottleVoltageBias.ResetToDefault();
        secondaryThrottleInputImpedance.ResetToDefault();

        // Propulsion-Line State Detection Parameters
        jetShaftSpeedThreshold.ResetToDefault();
        jetHydraulicOilPressureThreshold.ResetToDefault();
        checkEngineStateDelay.ResetToDefault();
        hydraulicPowerTimeThreshold.ResetToDefault();
        jetShaftFreewheelingDetectionShaftSpeed.ResetToDefault();
        jetShaftFreewheelingDetectionTime.ResetToDefault();

        // Gearbox Interface Parameters
        gearChangeWaitTime.ResetToDefault();
        gearboxSimulatedFeedbackEngageTime.ResetToDefault();
        gearboxSimulatedFeedbackDisengageTime.ResetToDefault();
        throttleOutputEngageLimit.ResetToDefault();
        throttleOutputDisengageLimit.ResetToDefault();
        highSpeedEngageTolerance.ResetToDefault();
        remoteDriveIdleThrottleJack.ResetToDefault();
        gearboxDriveEngagedThreshold.ResetToDefault();
        gearboxNeutralEngagedThreshold.ResetToDefault();
        gearboxBackflushEngagedThreshold.ResetToDefault();
        gearboxDriveRatio.ResetToDefault();
        gearboxDriveHighRatio.ResetToDefault();
        gearboxBackflushRatio.ResetToDefault();
        gearboxAuxiliaryRatio.ResetToDefault();
        auxiliaryClutchMinimumPTIEngageRPM.ResetToDefault();
        auxiliaryClutchMaximumPTIEngageRPM.ResetToDefault();
        auxiliaryClutchPTIEngageRPMTolerance.ResetToDefault();
        auxiliaryClutchMinimumPTIDisengageRPM.ResetToDefault();
        auxiliaryClutchMaximumPTIDisengageRPM.ResetToDefault();
        auxiliaryClutchPTIDisengageRPMTolerance.ResetToDefault();
        auxiliaryClutchInhibitDurationAfterMainClutchEngagement.ResetToDefault();
        automaticShaftDisengagementDelay.ResetToDefault();

        // Emergency Disengage Parameters
        emergencyDisengageNeutralDelay.ResetToDefault();
        rolloverStateInputSignalType.ResetToDefault();
        engineDisengageInputSignalType.ResetToDefault();

        // Physical Properties Parameters
        waterDensity.ResetToDefault();

        // Direct Surface Control Parameters
        reverseDuctThrottleInhibitIsEnabled.ResetToDefault();


        // Vectored Control Parameters
        impellerRatingAt1000.ResetToDefault();
        jetDeadrise.ResetToDefault();
        upperJetShaftSpeedLimit.ResetToDefault();

        // Jet Characteristics Parameters
        //      Performance Characteristics Parameters
        pumpEfficiency.ResetToDefault();
        inletEfficiency.ResetToDefault();
        wakeFactor.ResetToDefault();
        maximumStreamToVesselVelocityRatio.ResetToDefault();
        staticReductionFactor.ResetToDefault();
        ductEfficiency.ResetToDefault();

        //      Geometry Parameters
        nozzleRadius.ResetToDefault();
        horizontalSplitterToBucketPivot.ResetToDefault();
        bucketCylinderEndToBucketPivot.ResetToDefault();
        bucketCylinderPivotToBucketPivot.ResetToDefault();
        bucketPivotOffset.ResetToDefault();
        horizontalSplitterToBucketCylinderEndAngle.ResetToDefault();
        bucketCylinderPivotAngle.ResetToDefault();
        bucketPivotToNozzlePivotOffset.ResetToDefault();
        minimumBucketCylinderPivotToBucketCylinderEnd.ResetToDefault();
        ductOutletAngleInVertical.ResetToDefault();
        ductOutletAngleInHorizontal.ResetToDefault();
        steeringNozzleLimit.ResetToDefault();
        minimumBucketCylinderExtension.ResetToDefault();
        cutBucketCylinderExtension.ResetToDefault();
        defaultZeroSpeedBucketCylinderExtension.ResetToDefault();
        maximumBucketCylinderExtension.ResetToDefault();
        fullAheadStroke.ResetToDefault();
        fullReverseStroke.ResetToDefault();
        fullPortSteeringNozzleAngle.ResetToDefault();
        fullStarboardSteeringNozzleAngle.ResetToDefault();
        fullPortSteeringStroke.ResetToDefault();
        fullStarboardSteeringStroke.ResetToDefault();

        //      Iteration Parameters
        steeringSlope.ResetToDefault();
        bucketCylinderSlope.ResetToDefault();

        //      Jet Setup Parameters
        jetSetupDefaultReverseCurrent.ResetToDefault();
        jetSetupDefaultSteeringCurrent.ResetToDefault();

        // Input Function Parameters
        gearboxDriveFeedbackInputFunction.ResetToDefault();
        gearboxDriveFeedbackActiveState.ResetToDefault();

        gearboxNeutralFeedbackInputFunction.ResetToDefault();
        gearboxNeutralFeedbackActiveState.ResetToDefault();

        gearboxBackflushFeedbackInputFunction.ResetToDefault();
        gearboxBackflushFeedbackActiveState.ResetToDefault();

        shiftInhibit1InputFunction.ResetToDefault();
        shiftInhibit1ActiveState.ResetToDefault();

        shiftInhibit2InputFunction.ResetToDefault();
        shiftInhibit2ActiveState.ResetToDefault();

        // Output Function Parameters
        auxiliaryRelay1Function.ResetToDefault();
        auxiliaryRelay1ActiveState.ResetToDefault();
        auxiliaryRelay1PulseTime.ResetToDefault();
        auxiliaryRelay2Function.ResetToDefault();
        auxiliaryRelay2ActiveState.ResetToDefault();
        auxiliaryRelay2PulseTime.ResetToDefault();
        idleSwitch1Function.ResetToDefault();
        idleSwitch1ActiveState.ResetToDefault();
        idleSwitch1PulseTime.ResetToDefault();
        idleSwitch2Function.ResetToDefault();
        idleSwitch2ActiveState.ResetToDefault();
        idleSwitch2PulseTime.ResetToDefault();

        gearboxDriveOutputFunction.ResetToDefault();
        gearboxDriveOutputActiveState.ResetToDefault();
        gearboxDrivePulseTime.ResetToDefault();

        gearboxNeutralOutputFunction.ResetToDefault();
        gearboxNeutralOutputActiveState.ResetToDefault();
        gearboxNeutralPulseTime.ResetToDefault();

        gearboxBackflushOutputFunction.ResetToDefault();
        gearboxBackflushOutputActiveState.ResetToDefault();
        gearboxBackflushPulseTime.ResetToDefault();

        throttleIncrementOutputFunction.ResetToDefault();
        throttleIncrementOutputActiveState.ResetToDefault();
        throttleIncrementPulseTime.ResetToDefault();

        throttleDecrementOutputFunction.ResetToDefault();
        throttleDecrementOutputActiveState.ResetToDefault();
        throttleDecrementPulseTime.ResetToDefault();

        throttleSelectSwitchOutputFunction.ResetToDefault();
        throttleSelectSwitchActiveState.ResetToDefault();
        throttleSelectSwitchPulseTime.ResetToDefault();

        engineStartInterlockOutputFunction.ResetToDefault();
        engineStartInterlockActiveState.ResetToDefault();
        engineStartInterlockPulseTime.ResetToDefault();

        // Extended Input Output Configurations
        extendedDIOConfigurations.ResetToDefault();
        extendedAnalogIns.ResetToDefault();
        extendedAnalogOuts.ResetToDefault();

        // Gearbox Control While Engine In Local
        remoteGearboxControlAvailableWhileEngineInLocal.ResetToDefault();
        backupGearboxControlAvailableWhileEngineInLocal.ResetToDefault();
        localGearboxControlAvailableWhileEngineInLocal.ResetToDefault();

        // Hybrid Propulsion Parameters
        maximumElectricOnlyRPM.ResetToDefault();
        maximumDieselOnlyRPM.ResetToDefault();
        maximumRPM.ResetToDefault();
        idleRPM.ResetToDefault();
        idleElectricRPM.ResetToDefault();
        throttleForIdenticalDieselAndElectricRPM.ResetToDefault();
        automaticEngineStartGiveUpTime.ResetToDefault();
        automaticEngineStopDelay.ResetToDefault();
        automaticEngineStartStaggerDelay.ResetToDefault();
        automaticEngineStartRampDelay.ResetToDefault();
        automaticEngineStartRampTime.ResetToDefault();
        requireFirstEngineStartByOperator.ResetToDefault();
        zeroThrustElectricStopDelay.ResetToDefault();
        minimumAutomaticDieselRPM.ResetToDefault();
        automaticDieselToElectricDelay.ResetToDefault();
        hybridTransitionGearChangeWaitTime.ResetToDefault();
        hybridTransistionAuxiliaryClutchChangeWaitTime.ResetToDefault();
        hybridTransitionUpdateOutputsGiveUpTime.ResetToDefault();
        atSpeedThrottleThreshold.ResetToDefault();
        generationPowerControlIsFitted.ResetToDefault();
        allowShaftEngagementControlInGeneration.ResetToDefault();
        allowTransitionsBetweenGenerationAndElectric.ResetToDefault();
        matchedTorqueTolerance.ResetToDefault();
        electricMachineIsStoppedThreshold.ResetToDefault();
        boostIsDisengagedThreshold.ResetToDefault();
        generationIsDisengagedThreshold.ResetToDefault();
        minimumGenerationEngageRPM.ResetToDefault();
        maximumGenerationEngageRPM.ResetToDefault();
        generationEngageRPMTolerance.ResetToDefault();
        minimumGenerationDisengageRPM.ResetToDefault();
        maximumGenerationDisengageRPM.ResetToDefault();
        generationDisengageRPMTolerance.ResetToDefault();

        //      Generation Power Curve
        generationPowerCurve.ResetToDefault();

        //      High-Speed Boost Power Curve
        highSpeedBoostPowerCurve.ResetToDefault();

        //      All-Speed Boost Power Curve
        allSpeedBoostPowerCurve.ResetToDefault();

        // Shaft Brake
        shaftBrakeShaftSpeedThreshold.ResetToDefault();
        shaftBrakeEngagementDelay.ResetToDefault();
        shaftBrakeMonitorDelay.ResetToDefault();
        shaftBrakeNeutralDelay.ResetToDefault();

        // FFS Interface
        ffsIsFitted.ResetToDefault();
        fifiTypeIsSharedEngine.ResetToDefault();
        fifiControlSetThrottleMaximum.ResetToDefault();
        ffsFixedThrottle.ResetToDefault();
        ffsPumpStationThrottleMaximum.ResetToDefault();
        fifiThrottleRampTime.ResetToDefault();

        // Direct Propulsion Control
        dpiMagnitudeLimit.ResetToDefault();
        dpiMagnitudeThresholdToFeedbackDemandedAzimuth.ResetToDefault();
        dpiIdleThrottleJack.ResetToDefault();
    }

    NewParametersLoaded();
}

bool PCUPropulsionLineParameters::OverrideInterfaceIsFitted()
{
    return overrideInterfaceIsFitted.Value();
}

bool PropulsionControlParameters::GearboxInterfaceIsFitted()
{
    return gearboxInterfaceIsFitted.Value();
}

bool PropulsionControlParameters::UseInternalThrottleSwitching()
{
    return useInternalThrottleSwitching.Value();
}

ThrottleType PropulsionControlParameters::PrimaryThrottleOutputType()
{
    return primaryThrottleOutputType.Value();
}

bool PropulsionControlParameters::SecondaryThrottleOutputIsFitted()
{
    return secondaryThrottleOutputIsFitted.Value();
}

ThrottleType PropulsionControlParameters::SecondaryThrottleOutputType()
{
    return secondaryThrottleOutputType.Value();
}

bool PropulsionControlParameters::EngineStateInputIsFitted()
{
    return engineStateInputIsFitted.Value();
}

bool PropulsionControlParameters::EngineSpeedInputIsFitted()
{
    return engineSpeedInputIsFitted.Value();
}

uint8_t PropulsionControlParameters::EngineRPMIntervalsPerRevolution()
{
    return engineRPMIntervalsPerRevolution.Value();
}

bool PropulsionControlParameters::PrimaryAndSecondaryThrottlesAreSimultaneous()
{
    return primaryAndSecondaryThrottlesAreSimultaneous.Value();
}

bool PropulsionControlParameters::ThrottleSelectIsWiredToIncrementDecrement()
{
    return throttleSelectIsWiredToIncrementDecrement.Value();
}

HydraulicPowerDetectionMethod PropulsionControlParameters::HydraulicPowerDetectionMethod()
{
    return hydraulicPowerDetectionMethod.Value();
}

bool PropulsionControlParameters::RolloverStateInputIsFitted()
{
    return rolloverStateInputIsFitted.Value();
}

bool PropulsionControlParameters::EngineDisengageInputIsFitted()
{
    return engineDisengageInputIsFitted.Value();
}

bool PropulsionControlParameters::ThrustVectorControlMethodIsEnabled()
{
    return thrustVectorControlMethodIsEnabled.Value();
}

VesselPropulsionType PropulsionControlParameters::PropulsionType()
{
    return propulsionType.Value();
}

bool PropulsionControlParameters::AllowHybridModeTransitionsAtSpeed()
{
    return allowHybridModeTransitionsAtSpeed.Value();
}

ElectricMachineCoupling PropulsionControlParameters::ElectricMachineCoupling()
{
    return electricMachineCoupling.Value();
}

ShaftBrakeConfiguration PropulsionControlParameters::ShaftBrakeConfiguration()
{
    return shaftBrakeConfiguration.Value();
}

bool PropulsionControlParameters::GearboxBackflushIsFitted()
{
    return gearboxBackflushIsFitted.Value();
}

TimeInterval PropulsionControlParameters::ThrottleRampTime()
{
    return throttleRampTime.Value();
}

TimeInterval PropulsionControlParameters::ReverseRampTime()
{
    return reverseRampTime.Value();
}

TimeInterval PropulsionControlParameters::SteeringRampTime()
{
    return steeringRampTime.Value();
}

LinearThrottle PropulsionControlParameters::ReverseDuctClearThrottleLimit()
{
    return LinearThrottle{ reverseDuctClearThrottleLimit.Value() };
}

TimeInterval PropulsionControlParameters::ReverseDuctClearTimeout()
{
    return reverseDuctClearTimeout.Value();
}

bool PropulsionControlParameters::ForceEngineIdleOnEntryToBackupOrLocal()
{
    return forceEngineIdleOnEntryToBackupOrLocal.Value();
}

bool PropulsionControlParameters::ForceEngineDisengageOnEntryToBackupOrLocal()
{
    return forceEngineDisengageOnEntryToBackupOrLocal.Value();
}

bool PropulsionControlParameters::ForceEngineDisengageOnExitFromBackupOrLocal()
{
    return forceEngineDisengageOnExitFromBackupOrLocal.Value();
}

bool PropulsionControlParameters::ThrottleShutdownOnLossOfJetControl()
{
    return throttleShutdownOnLossOfJetControl.Value();
}

bool PropulsionControlParameters::AllowRemoteJetControlDuringThrottleShutdown()
{
    return allowRemoteJetControlDuringThrottleShutdown.Value();
}

LinearThrottle PropulsionControlParameters::ReverseDuctProtectionThrottleLimit()
{
    return LinearThrottle{ reverseDuctProtectionThrottleLimit.Value() };
}

JetShaftRPM PropulsionControlParameters::UpperJetShaftSpeedLimit()
{
    return JetShaftRPM{ upperJetShaftSpeedLimit.Value() };
}

RPM PropulsionControlParameters::InternalCombustionIdleRPMDeadband()
{
    return internalCombustionIdleDeadband.Value();
}

PhysicalThrottle PropulsionControlParameters::ThrottleOutputMinimum()
{
    return PhysicalThrottle{ throttleOutputMinimum.Value() };
}

PhysicalThrottle PropulsionControlParameters::ThrottleOutputMaximum()
{
    return PhysicalThrottle{ throttleOutputMaximum.Value() };
}

PhysicalThrottle PropulsionControlParameters::ThrottleOutputIdleSwitchThreshold()
{
    return PhysicalThrottle{ throttleOutputIdleSwitchThreshold.Value() };
}

PhysicalThrottle PropulsionControlParameters::ThrottleOutputHighSwitchThreshold()
{
    return PhysicalThrottle{ throttleOutputHighSwitchThreshold.Value() };
}

LinearThrottle PropulsionControlParameters::RemoteDriveIdleThrottleJack()
{
    return LinearThrottle{ remoteDriveIdleThrottleJack.Value() };
}

Voltage PropulsionControlParameters::PrimaryThrottleMinimumVoltage()
{
    return primaryThrottleMinimumVoltage.Value();
}

Voltage PropulsionControlParameters::PrimaryThrottleMaximumVoltage()
{
    return primaryThrottleMaximumVoltage.Value();
}

CurrentUltraLow PropulsionControlParameters::PrimaryThrottleMinimumCurrent()
{
    return primaryThrottleMinimumCurrent.Value();
}

CurrentUltraLow PropulsionControlParameters::PrimaryThrottleMaximumCurrent()
{
    return primaryThrottleMaximumCurrent.Value();
}

PercentageUnipolar PropulsionControlParameters::PrimaryThrottleMinimumDutyCycle()
{
    return primaryThrottleMinimumDutyCycle.Value();
}

PercentageUnipolar PropulsionControlParameters::PrimaryThrottleMaximumDutyCycle()
{
    return primaryThrottleMaximumDutyCycle.Value();
}

Frequency PropulsionControlParameters::PrimaryThrottleMinimumFrequency()
{
    return primaryThrottleMinimumFrequency.Value();
}

Frequency PropulsionControlParameters::PrimaryThrottleMaximumFrequency()
{
    return primaryThrottleMaximumFrequency.Value();
}

Voltage PropulsionControlParameters::SecondaryThrottleMinimumVoltage()
{
    return secondaryThrottleMinimumVoltage.Value();
}

Voltage PropulsionControlParameters::SecondaryThrottleMaximumVoltage()
{
    return secondaryThrottleMaximumVoltage.Value();
}

CurrentUltraLow PropulsionControlParameters::SecondaryThrottleMinimumCurrent()
{
    return secondaryThrottleMinimumCurrent.Value();
}

CurrentUltraLow PropulsionControlParameters::SecondaryThrottleMaximumCurrent()
{
    return secondaryThrottleMaximumCurrent.Value();
}

PercentageUnipolar PropulsionControlParameters::SecondaryThrottleMinimumDutyCycle()
{
    return secondaryThrottleMinimumDutyCycle.Value();
}

PercentageUnipolar PropulsionControlParameters::SecondaryThrottleMaximumDutyCycle()
{
    return secondaryThrottleMaximumDutyCycle.Value();
}

Frequency PropulsionControlParameters::SecondaryThrottleMinimumFrequency()
{
    return secondaryThrottleMinimumFrequency.Value();
}

Frequency PropulsionControlParameters::SecondaryThrottleMaximumFrequency()
{
    return secondaryThrottleMaximumFrequency.Value();
}

Voltage PropulsionControlParameters::PrimaryThrottleVoltageBias()
{
    return primaryThrottleVoltageBias.Value();
}

CurrentUltraLow PropulsionControlParameters::PrimaryThrottleCurrentBias()
{
    // PCU does not support Bias for Current-driven Throttles (only CCU does) - ALWAYS report this as 'Not-Fitted'.
    // This is what the `SetThrottleBias()` functions expect when the Bias is un-used.
    return CurrentUltraLow::NotFitted;
}

ResistanceHigh PropulsionControlParameters::PrimaryThrottleInputImpedance()
{
    return primaryThrottleInputImpedance.Value();
}

Voltage PropulsionControlParameters::SecondaryThrottleVoltageBias()
{
    return secondaryThrottleVoltageBias.Value();
}

CurrentUltraLow PropulsionControlParameters::SecondaryThrottleCurrentBias()
{
    // PCU does not support Bias for Current-driven Throttles (only CCU does) - ALWAYS report this as 'Not-Fitted'
    // This is what the `SetThrottleBias()` functions expect when the Bias is un-used.
    return CurrentUltraLow::NotFitted;
}

ResistanceHigh PropulsionControlParameters::SecondaryThrottleInputImpedance()
{
    return secondaryThrottleInputImpedance.Value();
}

JetShaftRPM PropulsionControlParameters::JetShaftSpeedThreshold()
{
    return JetShaftRPM{ jetShaftSpeedThreshold.Value() };
}

PressureShort PropulsionControlParameters::JetHydraulicOilPressureThreshold()
{
    return jetHydraulicOilPressureThreshold.Value();
}

TimeInterval PropulsionControlParameters::CheckEngineStateDelay()
{
    return checkEngineStateDelay.Value();
}

TimeInterval PropulsionControlParameters::HydraulicPowerTimeThreshold()
{
    return hydraulicPowerTimeThreshold.Value();
}

RPM PropulsionControlParameters::JetShaftFreewheelingDetectionShaftSpeed()
{
    return jetShaftFreewheelingDetectionShaftSpeed.Value();
}

TimeInterval PropulsionControlParameters::JetShaftFreewheelingDetectionTime()
{
    return jetShaftFreewheelingDetectionTime.Value();
}

TimeInterval PropulsionControlParameters::GearChangeWaitTime()
{
    return gearChangeWaitTime.Value();
}

TimeInterval PropulsionControlParameters::GearboxSimulatedFeedbackEngageTime()
{
    return gearboxSimulatedFeedbackEngageTime.Value();
}

TimeInterval PropulsionControlParameters::GearboxSimulatedFeedbackDisengageTime()
{
    return gearboxSimulatedFeedbackDisengageTime.Value();
}

LinearThrottle PropulsionControlParameters::ThrottleOutputEngageLimit()
{
    return LinearThrottle{ throttleOutputEngageLimit.Value() };
}

LinearThrottle PropulsionControlParameters::ThrottleOutputDisengageLimit()
{
    return LinearThrottle{ throttleOutputDisengageLimit.Value() };
}

JetShaftRPM PropulsionControlParameters::HighSpeedEngageTolerance()
{
    return JetShaftRPM{ highSpeedEngageTolerance.Value() };
}

Current PropulsionControlParameters::GearboxDriveEngagedThreshold()
{
    return gearboxDriveEngagedThreshold.Value();
}

Current PropulsionControlParameters::GearboxNeutralEngagedThreshold()
{
    return gearboxNeutralEngagedThreshold.Value();
}

Current PropulsionControlParameters::GearboxBackflushEngagedThreshold()
{
    return gearboxBackflushEngagedThreshold.Value();
}

RatioHigh PropulsionControlParameters::GearboxDriveRatio()
{
    return gearboxDriveRatio.Value();
}

RatioHigh PropulsionControlParameters::GearboxDriveHighRatio()
{
    return gearboxDriveHighRatio.Value();
}

RatioHigh PropulsionControlParameters::GearboxBackflushRatio()
{
    return gearboxBackflushRatio.Value();
}

RatioHigh PropulsionControlParameters::GearboxAuxiliaryRatio()
{
    return gearboxAuxiliaryRatio.Value();
}

RPM PropulsionControlParameters::AuxiliaryClutchMinimumPTIEngageRPM()
{
    return auxiliaryClutchMinimumPTIEngageRPM.Value();
}

RPM PropulsionControlParameters::AuxiliaryClutchMaximumPTIEngageRPM()
{
    return auxiliaryClutchMaximumPTIEngageRPM.Value();
}

RPM PropulsionControlParameters::AuxiliaryClutchPTIEngageRPMTolerance()
{
    return auxiliaryClutchPTIEngageRPMTolerance.Value();
}

RPM PropulsionControlParameters::AuxiliaryClutchMinimumPTIDisengageRPM()
{
    return auxiliaryClutchMinimumPTIDisengageRPM.Value();
}

RPM PropulsionControlParameters::AuxiliaryClutchMaximumPTIDisengageRPM()
{
    return auxiliaryClutchMaximumPTIDisengageRPM.Value();
}

RPM PropulsionControlParameters::AuxiliaryClutchPTIDisengageRPMTolerance()
{
    return auxiliaryClutchPTIDisengageRPMTolerance.Value();
}

TimeInterval PropulsionControlParameters::AuxiliaryClutchInhibitDurationAfterMainClutchEngagement()
{
    return auxiliaryClutchInhibitDurationAfterMainClutchEngagement.Value();
}

TimeInterval PropulsionControlParameters::AutomaticShaftDisengagementDelay()
{
    // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
    return automaticShaftDisengagementDelay.Value();
}

TimeInterval PropulsionControlParameters::EmergencyDisengageNeutralDelay()
{
    return emergencyDisengageNeutralDelay.Value();
}

TriggeringType PropulsionControlParameters::RolloverStateInputSignalType()
{
    return rolloverStateInputSignalType.Value();
}

TriggeringType PropulsionControlParameters::EngineDisengageInputSignalType()
{
    return engineDisengageInputSignalType.Value();
}

Density PropulsionControlParameters::WaterDensity()
{
    return waterDensity.Value();
}

bool PropulsionControlParameters::ReverseDuctThrottleInhibitIsEnabled()
{
    return reverseDuctThrottleInhibitIsEnabled.Value();
}

PowerTremendouslyHighLong PropulsionControlParameters::ImpellerRatingAt1000()
{
    return impellerRatingAt1000.Value();
}

AngleDegreesBipolar PropulsionControlParameters::JetDeadrise()
{
    return jetDeadrise.Value();
}

PercentageShortish PropulsionControlParameters::PumpEfficiency()
{
    return pumpEfficiency.Value();
}

PercentageShortish PropulsionControlParameters::InletEfficiency()
{
    return inletEfficiency.Value();
}

LengthLow PropulsionControlParameters::NozzleRadius()
{
    return nozzleRadius.Value();
}

Ratio PropulsionControlParameters::WakeFactor()
{
    return wakeFactor.Value();
}

RatioHighShort PropulsionControlParameters::MaximumStreamToVesselVelocityRatio()
{
    return maximumStreamToVesselVelocityRatio.Value();
}

Ratio PropulsionControlParameters::StaticReductionFactor()
{
    return staticReductionFactor.Value();
}

LengthLow PropulsionControlParameters::HorizontalSplitterToBucketPivot()
{
    return horizontalSplitterToBucketPivot.Value();
}

LengthLow PropulsionControlParameters::BucketCylinderEndToBucketPivot()
{
    return bucketCylinderEndToBucketPivot.Value();
}

LengthLow PropulsionControlParameters::BucketCylinderPivotToBucketPivot()
{
    return bucketCylinderPivotToBucketPivot.Value();
}

LengthLow PropulsionControlParameters::BucketPivotOffset()
{
    return bucketPivotOffset.Value();
}

AngleDegreesBipolar PropulsionControlParameters::HorizontalSplitterToBucketCylinderEndAngle()
{
    return horizontalSplitterToBucketCylinderEndAngle.Value();
}

AngleDegreesBipolar PropulsionControlParameters::BucketCylinderPivotAngle()
{
    return bucketCylinderPivotAngle.Value();
}

LengthLow PropulsionControlParameters::BucketPivotToNozzlePivotOffset()
{
    return bucketPivotToNozzlePivotOffset.Value();
}

LengthLow PropulsionControlParameters::MinimumBucketCylinderPivotToBucketCylinderEnd()
{
    return minimumBucketCylinderPivotToBucketCylinderEnd.Value();
}

AngleDegreesBipolar PropulsionControlParameters::DuctOutletAngleInVertical()
{
    return ductOutletAngleInVertical.Value();
}

AngleDegreesBipolar PropulsionControlParameters::DuctOutletAngleInHorizontal()
{
    return ductOutletAngleInHorizontal.Value();
}

PercentageShortish PropulsionControlParameters::DuctEfficiency()
{
    return ductEfficiency.Value();
}

AngleDegreesBipolar PropulsionControlParameters::SteeringNozzleLimit()
{
    return steeringNozzleLimit.Value();
}

LengthLow PropulsionControlParameters::MinimumBucketCylinderExtension()
{
    return minimumBucketCylinderExtension.Value();
}

LengthLow PropulsionControlParameters::CutBucketCylinderExtension()
{
    return cutBucketCylinderExtension.Value();
}

LengthLow PropulsionControlParameters::DefaultZeroSpeedBucketCylinderExtension()
{
    return defaultZeroSpeedBucketCylinderExtension.Value();
}

LengthLow PropulsionControlParameters::MaximumBucketCylinderExtension()
{
    return maximumBucketCylinderExtension.Value();
}

PercentageUnipolar PropulsionControlParameters::FullAheadStroke()
{
    return fullAheadStroke.Value();
}

PercentageUnipolar PropulsionControlParameters::FullReverseStroke( )
{
    return fullReverseStroke.Value();
}

AngleDegreesBipolar PropulsionControlParameters::FullPortSteeringNozzleAngle()
{
    return fullPortSteeringNozzleAngle.Value();
}

AngleDegreesBipolar PropulsionControlParameters::FullStarboardSteeringNozzleAngle()
{
    return fullStarboardSteeringNozzleAngle.Value();
}

PercentageUnipolar PropulsionControlParameters::FullPortSteeringStroke()
{
    return fullPortSteeringStroke.Value();
}

PercentageUnipolar PropulsionControlParameters::FullStarboardSteeringStroke()
{
    return fullStarboardSteeringStroke.Value();
}

RatioVeryHighBipolarShortish PropulsionControlParameters::SteeringSlope()
{
    return steeringSlope.Value();
}

RatioUltraHighBipolar PropulsionControlParameters::BucketCylinderSlope()
{
    return bucketCylinderSlope.Value();
}

Current PropulsionControlParameters::JetSetupDefaultReverseCurrent()
{
    return jetSetupDefaultReverseCurrent.Value();
}

Current PropulsionControlParameters::JetSetupDefaultSteeringCurrent()
{
    return jetSetupDefaultSteeringCurrent.Value();
}

InputFunction PropulsionControlParameters::GearboxDriveFeedbackInputFunction()
{
    return gearboxDriveFeedbackInputFunction.Value();
}

SwitchState PropulsionControlParameters::GearboxDriveFeedbackActiveState()
{
    return gearboxDriveFeedbackActiveState.Value();
}

InputFunction PropulsionControlParameters::GearboxNeutralFeedbackInputFunction()
{
    return gearboxNeutralFeedbackInputFunction.Value();
}

SwitchState PropulsionControlParameters::GearboxNeutralFeedbackActiveState()
{
    return gearboxNeutralFeedbackActiveState.Value();
}

InputFunction PropulsionControlParameters::GearboxBackflushFeedbackInputFunction()
{
    return gearboxBackflushFeedbackInputFunction.Value();
}

SwitchState PropulsionControlParameters::GearboxBackflushFeedbackActiveState()
{
    return gearboxBackflushFeedbackActiveState.Value();
}

InputFunction PropulsionControlParameters::ShiftInhibit1InputFunction()
{
    return shiftInhibit1InputFunction.Value();
}

SwitchState PropulsionControlParameters::ShiftInhibit1ActiveState()
{
    return shiftInhibit1ActiveState.Value();
}

InputFunction PropulsionControlParameters::ShiftInhibit2InputFunction()
{
    return shiftInhibit2InputFunction.Value();
}

SwitchState PropulsionControlParameters::ShiftInhibit2ActiveState()
{
    return shiftInhibit2ActiveState.Value();
}

InputFunction PropulsionControlParameters::GearboxFeedback1InputFunction()
{
    return InputFunction::NotFitted;
}

SwitchState PropulsionControlParameters::GearboxFeedback1ActiveState()
{
    return SwitchState::NotFitted;
}

InputFunction PropulsionControlParameters::GearboxFeedback2InputFunction()
{
    return InputFunction::NotFitted;
}

SwitchState PropulsionControlParameters::GearboxFeedback2ActiveState()
{
    return SwitchState::NotFitted;
}

OutputFunction PropulsionControlParameters::AuxiliaryRelay1OutputFunction()
{
    return auxiliaryRelay1Function.Value();
}

SwitchState PropulsionControlParameters::AuxiliaryRelay1ActiveState()
{
    return auxiliaryRelay1ActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::AuxiliaryRelay1PulseTime()
{
    return auxiliaryRelay1PulseTime.Value();
}

OutputFunction PropulsionControlParameters::AuxiliaryRelay2OutputFunction()
{
    return auxiliaryRelay2Function.Value();
}

SwitchState PropulsionControlParameters::AuxiliaryRelay2ActiveState()
{
    return auxiliaryRelay2ActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::AuxiliaryRelay2PulseTime()
{
    return auxiliaryRelay2PulseTime.Value();
}

OutputFunction PropulsionControlParameters::IdleSwitch1OutputFunction()
{
    return idleSwitch1Function.Value();
}

SwitchState PropulsionControlParameters::IdleSwitch1ActiveState()
{
    return idleSwitch1ActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::IdleSwitch1PulseTime()
{
    return idleSwitch1PulseTime.Value();
}

OutputFunction PropulsionControlParameters::IdleSwitch2OutputFunction()
{
    return idleSwitch2Function.Value();
}

SwitchState PropulsionControlParameters::IdleSwitch2ActiveState()
{
    return idleSwitch2ActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::IdleSwitch2PulseTime()
{
    return idleSwitch2PulseTime.Value();
}

OutputFunction PropulsionControlParameters::GearboxDriveOutputFunction()
{
    return gearboxDriveOutputFunction.Value();
}

SwitchState PropulsionControlParameters::GearboxDriveOutputActiveState()
{
    return gearboxDriveOutputActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::GearboxDrivePulseTime()
{
    return gearboxDrivePulseTime.Value();
}

OutputFunction PropulsionControlParameters::GearboxNeutralOutputFunction()
{
    return gearboxNeutralOutputFunction.Value();
}

SwitchState PropulsionControlParameters::GearboxNeutralOutputActiveState()
{
    return gearboxNeutralOutputActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::GearboxNeutralPulseTime()
{
    return gearboxNeutralPulseTime.Value();
}

OutputFunction PropulsionControlParameters::GearboxBackflushOutputFunction()
{
    return gearboxBackflushOutputFunction.Value();
}

SwitchState PropulsionControlParameters::GearboxBackflushOutputActiveState()
{
    return gearboxBackflushOutputActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::GearboxBackflushPulseTime()
{
    return gearboxBackflushPulseTime.Value();
}

OutputFunction PropulsionControlParameters::ThrottleIncrementOutputFunction()
{
    return throttleIncrementOutputFunction.Value();
}

SwitchState PropulsionControlParameters::ThrottleIncrementOutputActiveState()
{
    return throttleIncrementOutputActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::ThrottleIncrementPulseTime()
{
    return throttleIncrementPulseTime.Value();
}

OutputFunction PropulsionControlParameters::ThrottleDecrementOutputFunction()
{
    return throttleDecrementOutputFunction.Value();
}

SwitchState PropulsionControlParameters::ThrottleDecrementOutputActiveState()
{
    return throttleDecrementOutputActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::ThrottleDecrementPulseTime()
{
    return throttleDecrementPulseTime.Value();
}

OutputFunction PropulsionControlParameters::ThrottleSelectSwitchOutputFunction()
{
    return throttleSelectSwitchOutputFunction.Value();
}

SwitchState PropulsionControlParameters::ThrottleSelectSwitchActiveState()
{
    return throttleSelectSwitchActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::ThrottleSelectSwitchPulseTime()
{
    return throttleSelectSwitchPulseTime.Value();
}

OutputFunction PropulsionControlParameters::EngineStartInterlockOutputFunction()
{
    return engineStartInterlockOutputFunction.Value();
}

SwitchState PropulsionControlParameters::EngineStartInterlockActiveState()
{
    return engineStartInterlockActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::EngineStartInterlockPulseTime()
{
    return engineStartInterlockPulseTime.Value();
}

DIOConfiguration PropulsionControlParameters::ExtendedDIOConfigurations( uint_fast8_t id )
{
    return extendedDIOConfigurations.Value( id );
}

AnalogInputFunction PropulsionControlParameters::ExtendedAnalogInputs( uint_fast8_t id )
{
    return extendedAnalogIns.Value( id );
}

AnalogOutputFunction PropulsionControlParameters::ExtendedAnalogOutputs( uint_fast8_t id )
{
    return extendedAnalogOuts.Value( id );
}

bool PropulsionControlParameters::RemoteGearboxControlAvailableWhileEngineInLocal()
{
    return remoteGearboxControlAvailableWhileEngineInLocal.Value();
}

bool PropulsionControlParameters::BackupGearboxControlAvailableWhileEngineInLocal()
{
    return backupGearboxControlAvailableWhileEngineInLocal.Value();
}

bool PropulsionControlParameters::LocalGearboxControlAvailableWhileEngineInLocal()
{
    return localGearboxControlAvailableWhileEngineInLocal.Value();
}

JetShaftRPM PropulsionControlParameters::IdleRPM()
{
    return JetShaftRPM{ idleRPM.Value() };
}

JetShaftRPM PropulsionControlParameters::IdleElectricRPM()
{
    return JetShaftRPM{ idleElectricRPM.Value() };
}

JetShaftRPM PropulsionControlParameters::MaximumElectricOnlyRPM()
{
    return JetShaftRPM{ maximumElectricOnlyRPM.Value() };
}

JetShaftRPM PropulsionControlParameters::MaximumDieselOnlyRPM()
{
    return JetShaftRPM{ maximumDieselOnlyRPM.Value() };
}

JetShaftRPM PropulsionControlParameters::MaximumRPM()
{
    return JetShaftRPM{ maximumRPM.Value() };
}

LinearThrottle PropulsionControlParameters::ThrottleForIdenticalDieselAndElectricRPM()
{
    return LinearThrottle{ throttleForIdenticalDieselAndElectricRPM.Value() };
}

TimeInterval PropulsionControlParameters::AutomaticEngineStartGiveUpTime()
{
    return automaticEngineStartGiveUpTime.Value();
}

TimeIntervalUltraHigh PropulsionControlParameters::AutomaticEngineStopDelay()
{
    return automaticEngineStopDelay.Value();
}

TimeInterval PropulsionControlParameters::AutomaticEngineStartThrottleRampDelay()
{
    return automaticEngineStartRampDelay.Value();
}

TimeInterval PropulsionControlParameters::AutomaticEngineStartThrottleRampTime()
{
    return automaticEngineStartRampTime.Value();
}

TimeInterval PropulsionControlParameters::AutomaticEngineStartStaggerDelay()
{
    return automaticEngineStartStaggerDelay.Value();
}

bool PropulsionControlParameters::RequireFirstEngineStartByOperator()
{
    return requireFirstEngineStartByOperator.Value();
}

TimeInterval PropulsionControlParameters::ZeroThrustElectricStopDelay()
{
    return zeroThrustElectricStopDelay.Value();
}

JetShaftRPM PropulsionControlParameters::MinimumAutomaticDieselRPM()
{
    return JetShaftRPM{ minimumAutomaticDieselRPM.Value() };
}

TimeInterval PropulsionControlParameters::AutomaticDieselToElectricDelay()
{
    return automaticDieselToElectricDelay.Value();
}

bool PropulsionControlParameters::GenerationPowerControlIsFitted()
{
    return generationPowerControlIsFitted.Value();
}

bool PropulsionControlParameters::AllowShaftEngagementControlInGeneration()
{
    return allowShaftEngagementControlInGeneration.Value();
}

bool PropulsionControlParameters::AllowTransitionsBetweenGenerationAndElectric()
{
    return allowTransitionsBetweenGenerationAndElectric.Value();
}


TorqueBipolar PropulsionControlParameters::MatchedTorqueTolerance()
{
    return matchedTorqueTolerance.Value();
}

RPMBipolar PropulsionControlParameters::ElectricMachineIsStoppedThreshold()
{
    return electricMachineIsStoppedThreshold.Value();
}

TorqueBipolar PropulsionControlParameters::BoostIsDisengagedThreshold()
{
    return boostIsDisengagedThreshold.Value();
}

PowerUltraHighBipolar PropulsionControlParameters::GenerationIsDisengagedThreshold()
{
    return generationIsDisengagedThreshold.Value();
}

RPM PropulsionControlParameters::MinimumGenerationEngageRPM()
{
    return minimumGenerationEngageRPM.Value();
}

RPM PropulsionControlParameters::MaximumGenerationEngageRPM()
{
    return maximumGenerationEngageRPM.Value();
}

RPM PropulsionControlParameters::GenerationEngageRPMTolerance()
{
    return generationEngageRPMTolerance.Value();
}

RPM PropulsionControlParameters::MinimumGenerationDisengageRPM()
{
    return minimumGenerationDisengageRPM.Value();
}

RPM PropulsionControlParameters::MaximumGenerationDisengageRPM()
{
    return maximumGenerationDisengageRPM.Value();
}

RPM PropulsionControlParameters::GenerationDisengageRPMTolerance()
{
    return generationDisengageRPMTolerance.Value();
}

TimeInterval PropulsionControlParameters::HybridTransitionGearChangeWaitTime()
{
    return hybridTransitionGearChangeWaitTime.Value();
}

TimeInterval PropulsionControlParameters::HybridTransitionAuxiliaryClutchChangeWaitTime()
{
    return hybridTransistionAuxiliaryClutchChangeWaitTime.Value();
}

TimeInterval PropulsionControlParameters::HybridTransitionUpdateOutputsGiveUpTime()
{
    return hybridTransitionUpdateOutputsGiveUpTime.Value();
}

LinearThrottle PropulsionControlParameters::AtSpeedThrottleThreshold()
{
    return LinearThrottle{ atSpeedThrottleThreshold.Value() };
}

const ShaftSpeedPowerPair* PropulsionControlParameters::GenerationPowerCurve()
{
    return generationPowerCurve.Values();
}

ShaftSpeedPowerPair PropulsionControlParameters::GenerationPowerCurve(uint_fast8_t instance)
{
    return generationPowerCurve.Value(instance);
}

const ShaftSpeedPowerPair* PropulsionControlParameters::HighSpeedBoostPowerCurve()
{
    return highSpeedBoostPowerCurve.Values();
}

ShaftSpeedPowerPair PropulsionControlParameters::HighSpeedBoostPowerCurve(uint_fast8_t instance)
{
    return highSpeedBoostPowerCurve.Value(instance);
}

const ShaftSpeedPowerPair* PropulsionControlParameters::AllSpeedBoostPowerCurve()
{
    return allSpeedBoostPowerCurve.Values();
}

ShaftSpeedPowerPair PropulsionControlParameters::AllSpeedBoostPowerCurve(uint_fast8_t instance)
{
    return allSpeedBoostPowerCurve.Value(instance);
}

RPM PropulsionControlParameters::ShaftBrakeShaftSpeedThreshold()
{
    return shaftBrakeShaftSpeedThreshold.Value();
}

TimeInterval PropulsionControlParameters::ShaftBrakeEngagementDelay()
{
    return shaftBrakeEngagementDelay.Value();
}

TimeInterval PropulsionControlParameters::ShaftBrakeMonitorDelay()
{
    return shaftBrakeMonitorDelay.Value();
}

TimeInterval PropulsionControlParameters::ShaftBrakeNeutralDelay()
{
    return shaftBrakeNeutralDelay.Value();
}

bool PropulsionControlParameters::FFSIsFitted()
{
    return ffsIsFitted.Value();
}

bool PropulsionControlParameters::FiFiTypeIsSharedEngine()
{
    return fifiTypeIsSharedEngine.Value();
}

PercentageUnipolar PropulsionControlParameters::FiFiControlSetThrottleMaximum()
{
    return fifiControlSetThrottleMaximum.Value();
}

PercentageUnipolar PropulsionControlParameters::FFSFixedThrottle()
{
    return ffsFixedThrottle.Value();
}

PercentageUnipolar PropulsionControlParameters::FFSPumpStationThrottleMaximum()
{
    return ffsPumpStationThrottleMaximum.Value();
}

TimeInterval PropulsionControlParameters::FiFiThrottleRampTime()
{
    return fifiThrottleRampTime.Value();
}

ThrustLong PropulsionControlParameters::DPIMagnitudeLimit()
{
    return dpiMagnitudeLimit.Value();
}

Signal PropulsionControlParameters::DPIMagnitudeThresholdToFeedbackDemandedAzimuth()
{
    return dpiMagnitudeThresholdToFeedbackDemandedAzimuth.Value();
}

LinearThrottle PropulsionControlParameters::DPIIdleThrottleJack()
{
    return LinearThrottle{ dpiIdleThrottleJack.Value() };
}