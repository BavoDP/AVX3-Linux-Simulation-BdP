/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

// Include Files
#include "CCUControlParameters.h"
#include "CCUControl.h"
#include "Context.h"

#include "HJTypes/Utilities.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Data::Utilities;


namespace
{
    // Global Configuration
    DataItem<bool> isLockable( false );
    DataItem<VesselPropulsionType> propulsionType( VesselPropulsionType::InternalCombustion );
    DataItem<bool> isExemptFromRegistration( false );
    DataItem<bool> sduBackupIsFitted( false );

    // Hybrid/Electric configuration
    DataItem<bool> hybridBoostModeIsAvailable( false );
    DataItem<bool> hybridBoostModeRequiresButtonHold( false );
    DataItem<bool> hybridGenerationModeIsAvailable( false );
    DataItem<bool> hybridAutomaticModeIsFitted( false );
    DataItem<bool> hybridPowerModeDependsOnBatterySOC( false );
    DataItem<bool> gearboxBackflushIsFitted( false );
    DataItem<bool> allowHybridModeTransitionsAtSpeed( false );

    // Parameters default values are documented in:
    // \\hamctl\Information Libraries\Resources Library\Knowledge\Technology\SoftwareKnowledgeBase.xlsx
    DataItem<PercentageShort> apEngageLimit( PercentageShort::NotFitted );

    DataItem<ValidatedUInt8> helmWheelCurveId( 0 );
    DataItem<ValidatedUInt8> helmJoystickCurveId( 0 );
    DataItem<ValidatedUInt8> helmTillerCurveId( 0 );
    DataItem<ValidatedUInt8> steeringJoystickCurveId( 0 );
    DataItem<bool> bucketAssistedSteeringOn( false );
    DataItem<PercentageShort> leverWidth( PercentageShort::FromConstant( 20 ) );
    // Default values are brought from MECS
    DataItem<bool> centreDemandAllocationIsCalculated( true );
    DataItem<PercentageShort> centreDemandAllocationBias( PercentageShort::FromConstant( 25 ) );
    DataItem<PercentageUnipolar> combinedLeverMaximumAsternThrottle( PercentageUnipolar::NotFitted );
    DataItem<bool> forceEngineIdleOnEntryToRemoteBackup( false );
    DataItemVector<InputDemandPair, DEPRECATEDVesselControlParameters::MaximumThrottleLeverCurveCount> throttleLeverCurve;

    DataItem<bool> illuminationOffIsAllowed( false );
    DataItem<bool> nightVisionModeIsAllowed{ false };

    // Default values are brought from bA1.
    DataItem<PercentageShort> initialMaximumSwayThrottle( PercentageShort::FromConstant( 30 ) );
    DataItem<PercentageShort> initialMaximumAheadThrottle( PercentageShort::FromConstant( 15 ) );
    DataItem<PercentageShort> initialMaximumAsternThrottle( PercentageShort::FromConstant( 15 ) );
    DataItem<PercentageShort> initialMaximumYawThrottle( PercentageShort::FromConstant( 30 ) );
    DataItem<AngleDegrees> initialSwayHeadingCompensation( AngleDegrees::FromConstant( 50 ) );
    DataItem<PercentageShort> initialSwaySurgeCompensation( PercentageShort::FromConstant( 35 ) );
    DataItem<PercentageShort> fullAheadDemand( PercentageShort::FromConstant( 95 ) );
    DataItem<SignalBipolar> zeroInputDeadband( SignalBipolar::NotFitted );
    // Default values are specified in Systems Team SYSML "3Axis Controls.vsd/MISC Gain Maths"
    DataItem<PercentageShort> initialThreeAxisMaximumThrottle( PercentageShort::FromConstant( 40 ) );
    DataItem<PercentageShort> threeAxisIdleThrottleMaximum( PercentageShort::FromConstant( 25 ) );
    DataItem<PercentageShort> threeAxisFullThrottleMinimum( PercentageShort::FromConstant( 50 ) );

    DataItems<JetOffset, DEPRECATEDVesselControlParameters::JetOffsetsCapacity> jetOffsets( { LengthHigh::NotFitted, Length::NotFitted } );
    DataItems<PropulsionLineLocation, DEPRECATEDVesselControlParameters::JetOffsetsCapacity> jetOffsetLocations( PropulsionLineLocation::Unknown );

    DataItem<TimeInterval> settleTimeout( TimeInterval::NotFitted );
    DataItem<Velocity> surgeStationaryLimit( Velocity::NotFitted );
    DataItem<Velocity> swayStationaryLimit( Velocity::NotFitted );
    DataItem<AngularVelocity> yawStationaryLimit( AngularVelocity::NotFitted );

    DataItem<bool> onlyUseOuterPropulsionLines( false );
    DataItem<bool> allowAdvancedControlsInElectricMode( false );

    /// 2 seconds is a good default for RNLI and simulated feedback
    /// NOTE that Parameter Definitions restrict this to a sensible range (> 0) and do NOT allow "NotFitted" (unless not required).
    /// In any case we don't need any validity or range protection on this value as an out-of-range value is not dangerous.
    /// A '0' value will simply result in a disabled Gearbox (no changes will have time to occur). This will be obvious at the first Gearbox usage.
    /// An invalid or 'NotFitted' value will just be a REALLY long wait time - which in all cases can be escaped with a Button Press
    /// in the case that the Gearbox does not follow up.
    DataItem<TimeInterval> gearChangeWaitTime( TimeInterval::FromConstant( 2 ) );
    /// 30 seconds is a conservatively long amount of time, much longer than it takes the EM to spin up,
    /// but short enough to time out before the operator goes and does something else and forgets about it
    DataItem<TimeInterval> electricShaftEngagementWaitTime( Convert::ConstantTo<HJTypes::TimeInterval>( 30 ) );

    // Default to NotFitted for vessels without automatically-engage-able gearboxes
    DataItem<PercentageBipolarShortish> autoDriveReverseDuctThreshold( PercentageBipolarShortish::NotFitted );
    DataItem<PercentageShortFine> autoDriveThrottleThreshold( PercentageShortFine::NotFitted );
    DataItem<TimeInterval> automaticShaftEngagementTimeout( TimeInterval::NotFitted );
    // Default to no-delay for vessels without automatically-engage-able gearboxes
    // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
    DataItem<TimeInterval> automaticShaftDisengagementDelay( TimeInterval::Minimum );

    // Default Effective Range of Vessel Idle Throttle Adjustment is the original 0-25 %
    // Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design
    //              \2016-04 Node Application Architecture\Work\Adjustments\AVX Adjustments Summary.xlsx
    DataItem<PercentageShort> maximumIdleThrottleAdjustment( PercentageShort::FromConstant( 25 ) );
    DataItem<PercentageShort> advancedControlIdleThrottleLimit( PercentageShort::NotFitted );
    DataItem<PercentageShort> advancedControlIdleThrottleJack( PercentageShort::NotFitted );

    // Jet Axis Controller Parameters (JetControlParametersProvider Interface)

    // Position sensing
    DataItem<SignalType> jetPositionSensingSignalType( SignalType::NotFitted );
    DataItem<bool> jetPositionSensingPowerIs12V( false );

    // Hydraulic Oil
    DataItem<bool> hydraulicOilLevelPowerIs12V( false );
    DataItem<bool> hydraulicOilLevelEnablePullUp( false );
    DataItem<bool> hydraulicOilLevelEnablePullDown( false );
    DataItem<Gain> hydraulicOilLevelInputGain( Gain::NotFitted );

    DataItem<bool> hydraulicOilTemperaturePowerIs12V( false );
    DataItem<bool> hydraulicOilTemperatureEnablePullUp( false );
    DataItem<bool> hydraulicOilTemperatureEnablePullDown( false );
    DataItem<Gain> hydraulicOilTemperatureInputGain( Gain::NotFitted );

    DataItem<bool> hydraulicOilPressurePowerIs12V( false );
    DataItem<bool> hydraulicOilPressureEnablePullUp( false );
    DataItem<bool> hydraulicOilPressureEnablePullDown( false );
    DataItem<Gain> hydraulicOilPressureInputGain( Gain::NotFitted );

    // Bearing Oil
    DataItem<bool> bearingOilLevelPowerIs12V( false );
    DataItem<bool> bearingOilLevelEnablePullUp( false );
    DataItem<bool> bearingOilLevelEnablePullDown( false );
    DataItem<Gain> bearingOilLevelInputGain( Gain::NotFitted );

    DataItem<bool> bearingOilTemperaturePowerIs12V( false );
    DataItem<bool> bearingOilTemperatureEnablePullUp( false );
    DataItem<bool> bearingOilTemperatureEnablePullDown( false );
    DataItem<Gain> bearingOilTemperatureInputGain( Gain::NotFitted );

    DataItem<bool> bearingOilPressurePowerIs12V( false );
    DataItem<bool> bearingOilPressureEnablePullUp( false );
    DataItem<bool> bearingOilPressureEnablePullDown( false );
    DataItem<Gain> bearingOilPressureInputGain( Gain::NotFitted );

    // Jet Shaft Speed Parameters
    DataItem<bool> shaftSpeedInputIsFitted( true );
    DataItem<ValidatedUInt8> jetShaftFeatureCount( 0 );
    DataItem<bool> shaftSpeedPowerIs12V( false );

    // Gearbox Interface Configuration
    DataItem<bool> gearboxInterfaceIsFitted( false );

    // Engine Interface Configuration
    DataItem<bool> useInternalThrottleSwitching( false );
    DataItem<ThrottleType> primaryThrottleOutputType( ThrottleType::Invalid );
    DataItem<bool> secondaryThrottleOutputIsFitted( false );
    DataItem<ThrottleType> secondaryThrottleOutputType( ThrottleType::NotFitted );
    DataItem<bool> primaryAndSecondaryThrottlesAreSimultaneous( false );
    DataItem<bool> throttleSelectIsWiredToIncrementDecrement( false );
    DataItem<bool> engineStateInputIsFitted( false );
    DataItem<bool> engineSpeedInputIsFitted( false );
    DataItem<ValidatedUInt8> engineRPMIntervalsPerRevolution( ValidatedUInt8::NotFitted );

    // Local Configuration
    DataItem<HydraulicPowerDetectionMethod> hydraulicPowerDetectionMethod( HydraulicPowerDetectionMethod::NotFitted );
    DataItem<bool> engineDisengageInputIsFitted( false );
    DataItem<bool> thrustVectorControlMethodIsEnabled( false );

    // System Parameters
    DataItem<TimeInterval> throttleRampTime( TimeInterval::FromConstant( 5 ) );
    DataItem<TimeInterval> reverseRampTime( TimeInterval::FromConstant( 5 ) );
    DataItem<TimeInterval> steeringRampTime( TimeInterval::FromConstant( 5 ) );
    DataItem<bool> forceEngineIdleOnEntryToBackupOrLocal( false );
    DataItem<bool> forceEngineDisengageOnEntryToBackupOrLocal( false );
    DataItem<bool> forceEngineDisengageOnExitFromBackupOrLocal( false );
    DataItem<bool> throttleShutdownOnLossOfJetControl( false );
    DataItem<bool> allowRemoteJetControlDuringThrottleShutdown( false );
    DataItem<PercentageUnipolar> reverseDuctProtectionThrottleLimit( PercentageUnipolar::NotFitted );
    DataItem<bool> reverseDuctThrottleInhibitIsEnabled( true );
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
    DataItem<CurrentUltraLow> primaryThrottleCurrentBias( CurrentUltraLow::Error );
    DataItem<ResistanceHigh> primaryThrottleInputImpedance( ResistanceHigh::Error );
    DataItem<Voltage> secondaryThrottleVoltageBias( Voltage::Error );
    DataItem<CurrentUltraLow> secondaryThrottleCurrentBias( CurrentUltraLow::Error );
    DataItem<ResistanceHigh> secondaryThrottleInputImpedance( ResistanceHigh::Error );

    // Propulsion-Line State Detection Parameters
    // NOTE: The RNLI had defaults of 400RPM for 1 second for Hydraulic Power Detection
    DataItem<RPM> jetShaftSpeedThreshold( RPM::Error );
    DataItem<PressureShort> jetHydraulicOilPressureThreshold( PressureShort::Error );
    DataItem<TimeInterval> checkEngineStateDelay( TimeInterval::Error );
    DataItem<TimeInterval> hydraulicPowerTimeThreshold( TimeInterval::NotFitted );
    DataItem<RPM> jetShaftFreewheelingDetectionShaftSpeed( RPM::NotFitted );
    DataItem<TimeInterval> jetShaftFreewheelingDetectionTime( TimeInterval::NotFitted );

    // Gearbox Interface Parameters
    DataItem<TimeInterval> gearboxSimulatedFeedbackEngageTime( TimeInterval::FromConstant( 1 ) );
    DataItem<TimeInterval> gearboxSimulatedFeedbackDisengageTime( TimeInterval::FromConstant( 1 ) );
    DataItem<PercentageUnipolar> throttleOutputEngageLimit( PercentageUnipolar::FromConstant( 10 ) );
    DataItem<PercentageUnipolar> throttleOutputDisengageLimit( PercentageUnipolar::FromConstant( 10 ) );
    DataItem<PercentageUnipolar> remoteDriveIdleThrottleJack( PercentageUnipolar::FromConstant( 0 ) );
    DataItem<Current> gearboxDriveEngagedThreshold( Current::NotFitted );
    DataItem<Current> gearboxNeutralEngagedThreshold( Current::NotFitted );
    DataItem<Current> gearboxBackflushEngagedThreshold( Current::NotFitted );
    DataItem<RatioHigh> gearboxDriveRatio( RatioHigh::NotFitted );
    DataItem<RatioHigh> gearboxDriveHighRatio( RatioHigh::NotFitted );
    DataItem<RatioHigh> gearboxBackflushRatio( RatioHigh::NotFitted );
    DataItem<RPM> highSpeedEngageTolerance( RPM::NotFitted );

    // Emergency Disengage Parameters
    DataItem<TriggeringType> engineDisengageInputSignalType( TriggeringType::Invalid );
    DataItem<TimeInterval> emergencyDisengageNeutralDelay( TimeInterval::FromConstant( 5 ) );
    // Physical Properties Parameters
    DataItem<Density> waterDensity( Density::Error );

    // Vectored Control Parameters
    DataItem<PowerTremendouslyHighLong> impellerRatingAt1000( PowerTremendouslyHighLong::Error );
    DataItem<AngleDegreesBipolar> jetDeadrise( AngleDegreesBipolar::Error );
    DataItem<RPM> upperJetShaftSpeedLimit( RPM::Error );

    // Jet Characteristics Parameters
    //      Performance Characteristics Parameters
    DataItem<PercentageShortish> pumpEfficiency( PercentageShortish::Error );
    DataItem<PercentageShortish> inletEfficiency( PercentageShortish::Error );
    DataItem<Ratio> wakeFactor( Ratio::Error );
    DataItem<RatioHighShort> maximumStreamToVesselVelocityRatio( RatioHighShort::Error );
    DataItem<Ratio> staticReductionFactor( Ratio::Error );
    DataItem<PercentageShortish> ductEfficiency( PercentageShortish::Error );

    //      Geometry Parameters
    DataItem<LengthLow> nozzleRadius( LengthLow::Error );
    DataItem<LengthLow> horizontalSplitterToBucketPivot( LengthLow::Error );
    DataItem<LengthLow> bucketCylinderEndToBucketPivot( LengthLow::Error );
    DataItem<LengthLow> bucketCylinderPivotToBucketPivot( LengthLow::Error );
    DataItem<LengthLow> bucketPivotOffset( LengthLow::Error );
    DataItem<AngleDegreesBipolar> horizontalSplitterToBucketCylinderEndAngle( AngleDegreesBipolar::Error );
    DataItem<AngleDegreesBipolar> bucketCylinderPivotAngle( AngleDegreesBipolar::Error );
    DataItem<LengthLow> bucketPivotToNozzlePivotOffset( LengthLow::Error );
    DataItem<LengthLow> minimumBucketCylinderPivotToBucketCylinderEnd( LengthLow::Error );
    DataItem<AngleDegreesBipolar> ductOutletAngleInVertical( AngleDegreesBipolar::Error );
    DataItem<AngleDegreesBipolar> ductOutletAngleInHorizontal( AngleDegreesBipolar::Error );
    DataItem<AngleDegreesBipolar> steeringNozzleLimit( AngleDegreesBipolar::Error );
    DataItem<LengthLow> minimumBucketCylinderExtension( LengthLow::Error );
    DataItem<LengthLow> cutBucketCylinderExtension( LengthLow::Error );
    DataItem<LengthLow> defaultZeroSpeedBucketCylinderExtension( LengthLow::Error );
    DataItem<LengthLow> maximumBucketCylinderExtension( LengthLow::Error );
    DataItem<PercentageUnipolar> fullAheadStroke( PercentageUnipolar::Error );
    DataItem<PercentageUnipolar> fullReverseStroke( PercentageUnipolar::Error );
    DataItem<AngleDegreesBipolar> fullPortSteeringNozzleAngle( AngleDegreesBipolar::Error );
    DataItem<AngleDegreesBipolar> fullStarboardSteeringNozzleAngle( AngleDegreesBipolar::Error );
    DataItem<PercentageUnipolar> fullPortSteeringStroke( PercentageUnipolar::Error );
    DataItem<PercentageUnipolar> fullStarboardSteeringStroke( PercentageUnipolar::Error );

    //      Iteration Parameters
    DataItem<RatioVeryHighBipolarShortish> steeringSlope( RatioVeryHighBipolarShortish::Error );
    DataItem<RatioUltraHighBipolar> bucketCylinderSlope( RatioUltraHighBipolar ::Error );

    //      Jet Setup Parameters
    DataItem<Current> jetSetupDefaultReverseCurrent( Current::Error );
    DataItem<Current> jetSetupDefaultSteeringCurrent( Current::Error );

    // Input Function Parameters
    DataItem<InputFunction> shiftInhibit1InputFunction( InputFunction::NotFitted );
    DataItem<SwitchState> shiftInhibit1ActiveState( SwitchState::NotFitted );

    DataItem<InputFunction> gearboxFeedback1InputFunction( InputFunction::NotFitted );
    DataItem<SwitchState> gearboxFeedback1ActiveState( SwitchState::NotFitted );

    DataItem<InputFunction> gearboxFeedback2InputFunction( InputFunction::NotFitted );
    DataItem<SwitchState> gearboxFeedback2ActiveState( SwitchState::NotFitted );

    // Output Function Parameters
    DataItem<OutputFunction> idleSwitchFunction( OutputFunction::NotFitted );
    DataItem<SwitchState> idleSwitchActiveState( SwitchState::NotFitted );
    DataItem<TimeIntervalVeryHigh> idleSwitchPulseTime( TimeIntervalVeryHigh::NotFitted );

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
    DataItem<TimeInterval> automaticEngineStartThrottleRampDelay( TimeInterval::NotFitted );
    DataItem<TimeInterval> automaticEngineStartThrottleRampTime( TimeInterval::NotFitted );
    DataItem<bool> requireFirstEngineStartByOperator( false );
    DataItem<TimeInterval> zeroThrustElectricStopDelay( TimeInterval::NotFitted );
    DataItem<RPM> minimumAutomaticDieselRPM( RPM::NotFitted );
    DataItem<TimeInterval> automaticDieselToElectricDelay( TimeInterval::NotFitted );
    DataItem<TimeInterval> hybridTransitionGearChangeWaitTime( TimeInterval::NotFitted );
    DataItem<TimeInterval> hybridTransitionAuxiliaryClutchChangeWaitTime( TimeInterval::NotFitted );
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
    PropulsionLineSpecificDataItem<HJTypes::ElectricMachineCoupling> electricMachineCoupling{ HJTypes::ElectricMachineCoupling::NotFitted };
    PropulsionLineSpecificDataItem<HJTypes::ShaftBrakeConfiguration> shaftBrakeConfiguration{ HJTypes::ShaftBrakeConfiguration::NotFitted };

    DataItems<ShaftSpeedPowerPair, PropulsionControlParameters::GenerationPowerCurveCapacity>
        generationPowerCurve( { RPMBipolar::NotFitted, PowerUltraHigh::NotFitted } );
    DataItems<ShaftSpeedPowerPair, PropulsionControlParameters::HighSpeedBoostPowerCurveCapacity>
        highSpeedBoostPowerCurve( { RPMBipolar::NotFitted, PowerUltraHigh::NotFitted } );
    DataItems<ShaftSpeedPowerPair, PropulsionControlParameters::AllSpeedBoostPowerCurveCapacity>
        allSpeedBoostPowerCurve( { RPMBipolar::NotFitted, PowerUltraHigh::NotFitted } );

    /// Shore Charging
    DataItem<HamJet::Types::HJTypes::TimeIntervalVeryHigh> shoreChargingChargePermissionExpiryTime( HJTypes::TimeIntervalVeryHigh::NotFitted );

    // Gearbox Control While Engine In Local
    DataItem<bool> remoteGearboxControlAvailableWhileEngineInLocal( false );
    DataItem<bool> backupGearboxControlAvailableWhileEngineInLocal( false );
    DataItem<bool> localGearboxControlAvailableWhileEngineInLocal( false );
}
// Anonymous namespace

void CCUControlParameters::Init()
{
    if ( CCUControl::NodeRecordExists() )
    {
        static auto newParametersLoadedCallback = NewParametersLoadedCallback( &NewParametersLoaded );
        JetControlParameters::Init( &newParametersLoadedCallback );

        const auto& parameters = CCUControl::Parameters();
        const auto& propulsionLine = parameters.PropulsionLine;

        // Global Configuration
        const auto& localConfiguration = CCUControl::Configuration().Local;
        thrustVectorControlMethodIsEnabled.Set( localConfiguration.ThrustVectorControlMethodIsEnabled );
        isLockable.Set( localConfiguration.IsLockable );
        isExemptFromRegistration.Set( localConfiguration.IsExemptFromRegistration );
        sduBackupIsFitted.Set( localConfiguration.SDUBackupIsFitted );
        allowHybridModeTransitionsAtSpeed.Set( localConfiguration.AllowHybridModeTransitionsAtSpeed );
        generationPowerControlIsFitted.Set( localConfiguration.GenerationPowerControlIsFitted );
        allowShaftEngagementControlInGeneration.Set( localConfiguration.AllowShaftEngagementControlInGeneration );
        allowTransitionsBetweenGenerationAndElectric.Set( localConfiguration.AllowTransitionsBetweenGenerationAndElectric );

        // Vessel Configuration
        const auto& vesselConfiguration = CCUControl::Configuration().Vessel;
        propulsionType.Set( vesselConfiguration.PropulsionType );
        hybridBoostModeIsAvailable.Set( vesselConfiguration.HybridBoostModeIsFitted );
        hybridBoostModeRequiresButtonHold.Set( vesselConfiguration.HybridBoostModeRequiresButtonHold );
        hybridGenerationModeIsAvailable.Set( vesselConfiguration.HybridGenerationModeIsFitted );
        hybridAutomaticModeIsFitted.Set( vesselConfiguration.HybridAutomaticModeIsFitted );
        hybridPowerModeDependsOnBatterySOC.Set( vesselConfiguration.HybridPowerModeDependsOnBatterySOC );

        // Populate Propulsion Line Specific Data Items
        for ( uint_fast8_t i = 0; i < CCUControl::Binding().PropulsionLineCount; i++ )
        {
            const auto& propulsionLineData = CCUControl::Binding().PropulsionLine[i].PropulsionController;
            if ( const auto& location = propulsionLineData.Location;
                IsValid( location ) )
            {
                electricMachineCoupling[location].Set( propulsionLineData.ElectricMachineCoupling );
                shaftBrakeConfiguration[location].Set( propulsionLineData.ShaftBrakeConfiguration );
            }
        }

        apEngageLimit.Set( parameters.Autopilot.EngageLimit );

        helmWheelCurveId.Set( parameters.StandardControl.HelmWheelCurveId );
        helmJoystickCurveId.Set( parameters.StandardControl.HelmJoystickCurveId );
        helmTillerCurveId.Set( parameters.StandardControl.HelmTillerCurveId );
        steeringJoystickCurveId.Set( parameters.StandardControl.SteeringJoystickCurveId );
        bucketAssistedSteeringOn.Set( parameters.StandardControl.BucketAssistedSteeringOn );
        leverWidth.Set( parameters.StandardControl.LeverWidth );

        centreDemandAllocationIsCalculated.Set( parameters.StandardControl.CentreDemandAllocationIsCalculated );
        centreDemandAllocationBias.Set( parameters.StandardControl.CentreDemandAllocationBias );
        combinedLeverMaximumAsternThrottle.Set( parameters.StandardControl.CombinedLeverMaximumAsternThrottle );
        throttleLeverCurve.Reset();
        for ( uint32_t i = 0; i < parameters.ThrottleLeverCurveCount; i++ )
        {
            const auto& point = parameters.ThrottleLeverCurve[i];
            throttleLeverCurve.Add( { point.Input, point.Demand } );
        }
        forceEngineIdleOnEntryToRemoteBackup.Set( parameters.StandardControl.ForceEngineIdleOnEntryToRemoteBackup );

        initialMaximumSwayThrottle.Set( parameters.ThreeAxisControl.InitialMaximumSwayThrottle );
        initialMaximumAheadThrottle.Set( parameters.ThreeAxisControl.InitialMaximumAheadThrottle );
        initialMaximumAsternThrottle.Set( parameters.ThreeAxisControl.InitialMaximumAsternThrottle );
        initialMaximumYawThrottle.Set( parameters.ThreeAxisControl.InitialMaximumYawThrottle );
        initialSwayHeadingCompensation.Set( parameters.ThreeAxisControl.InitialSwayHeadingCompensation );
        initialSwaySurgeCompensation.Set( parameters.ThreeAxisControl.InitialSwaySurgeCompensation );
        fullAheadDemand.Set( parameters.ThreeAxisControl.FullAheadDemand );
        zeroInputDeadband.Set( parameters.ThreeAxisControl.ZeroInputDeadband );
        initialThreeAxisMaximumThrottle.Set( parameters.ThreeAxisControl.InitialMaximumThrottle );
        threeAxisIdleThrottleMaximum.Set( parameters.ThreeAxisControl.IdleThrottleMaximum );
        threeAxisFullThrottleMinimum.Set( parameters.ThreeAxisControl.FullThrottleMinimum );

        illuminationOffIsAllowed.Set( parameters.HMI.IlluminationOffIsAllowed );
        nightVisionModeIsAllowed.Set( parameters.HMI.NightVisionModeIsAllowed );

        for ( uint_fast8_t i = 0; i < DEPRECATEDVesselControlParameters::JetOffsetsCapacity; ++i )
        {
            if ( i < parameters.JetOffsetsCount )
            {
                // NOTE: This relies HEAVILY on the order being the same between the Jet Offset Parameters and
                // the Propulsion-Line Binding Locations - THEY MUST MATCH!!! And we can't enforce it in code (without changing the Node Record)...
                jetOffsets.Set( i, { parameters.JetOffsets[i].InX,
                                     parameters.JetOffsets[i].InY } );
                jetOffsetLocations.Set( i, CCUControl::Binding().PropulsionLine[i].PropulsionController.Location );
            }
            else
            {
                jetOffsets.ResetToDefault( i );
                jetOffsetLocations.ResetToDefault( i );
            }
        }

        settleTimeout.Set( parameters.AdvancedControls.SettleTimeout );
        surgeStationaryLimit.Set( parameters.AdvancedControls.SurgeStationaryLimit );
        swayStationaryLimit.Set( parameters.AdvancedControls.SwayStationaryLimit );
        yawStationaryLimit.Set( parameters.AdvancedControls.YawStationaryLimit );

        onlyUseOuterPropulsionLines.Set( parameters.AdvancedControls.OnlyUseOuterPropulsionLines );
        allowAdvancedControlsInElectricMode.Set( parameters.AdvancedControls.AllowAdvancedControlsInElectricMode );

        gearChangeWaitTime.Set( parameters.GearboxControl.GearChangeWaitTime );
        electricShaftEngagementWaitTime.Set( parameters.GearboxControl.ElectricShaftEngagementWaitTime );

        autoDriveReverseDuctThreshold.Set( parameters.GearboxControl.AutomaticShaftEngagementReverseDuctThreshold );
        autoDriveThrottleThreshold.Set( parameters.GearboxControl.AutomaticShaftEngagementThrottleThreshold );
        automaticShaftEngagementTimeout.Set( parameters.GearboxControl.AutomaticShaftEngagementDelay );
        // This value is the same for ALL Boost Jets in the system, but only applies to Boost Jets (well, P-Lines with
        // Automatic Gearbox Demand control - which currently means Boost Jets).
        // Whether the CCUControl uses this value for its *own* GearboxManager will depend on its *own* Jet Role.
        // Whether it uses this value when controlling the Gearbox Demand for *another* P-Line will depend on *that* P-Line's Jet Role...
        // Clear as mud?
        automaticShaftDisengagementDelay.SetOrDefault( IsInRange( parameters.GearboxControl.AutomaticShaftDisengagementDelay ),
                                                       parameters.GearboxControl.AutomaticShaftDisengagementDelay );

        maximumIdleThrottleAdjustment.Set( parameters.EngineControl.MaximumIdleThrottleAdjustment );
        advancedControlIdleThrottleLimit.Set( parameters.EngineControl.AdvancedControlIdleThrottleLimit );
        advancedControlIdleThrottleJack.Set( parameters.EngineControl.AdvancedControlIdleThrottleJack );

        // Jet Axis Controller Parameters (JetControlParametersProvider Interface)
        // Position Sensing
        {
            const auto& positionSensing = propulsionLine.JetAxisController.PositionSensing;
            jetPositionSensingSignalType.Set( positionSensing.SignalType );
            jetPositionSensingPowerIs12V.Set( positionSensing.PowerIs12V );
        }
        // Steering Position
        {
            const auto& steeringPosition = propulsionLine.JetAxisController.SteeringPosition;
            _steeringPositionKp.Set( steeringPosition.Kp );
            _steeringPositionKd.Set( steeringPosition.Kd );
            _steeringPositionN.Set( steeringPosition.N );
            _steeringPositionIMax.Set( steeringPosition.IMax );
            _steeringPositionIThreshold.Set( steeringPosition.IThreshold );
            _steeringPositionISlewLimit.Set( steeringPosition.ISlewLimit );
            _steeringPositionErrorThreshold.Set( steeringPosition.ErrorThreshold );
            _steeringOpenLoopCurrent.Set( steeringPosition.OpenLoopCurrent );
            _steeringOpenLoopPulseTime.Set( steeringPosition.OpenLoopPulseTime );
            _steeringGiveUpOnUnachievedPositionTime.Set( steeringPosition.GiveUpOnUnachievedPositionTime );
            _steeringSolenoidPolarityInversion.Set( steeringPosition.SolenoidPolarityInversion );
            _steeringPositionSensorPolarityInversion.Set( steeringPosition.PositionSensorPolarityInversion );
            _steeringStuckTimeout.Set( steeringPosition.StuckTimeout );
        }
        // ReversePosition
        {
            const auto& reversePosition = propulsionLine.JetAxisController.ReversePosition;
            _reversePositionKp.Set( reversePosition.Kp );
            _reversePositionKd.Set( reversePosition.Kd );
            _reversePositionN.Set( reversePosition.N );
            _reversePositionIMax.Set( reversePosition.IMax );
            _reversePositionIThreshold.Set( reversePosition.IThreshold );
            _reversePositionISlewLimit.Set( reversePosition.ISlewLimit );
            _reversePositionErrorThreshold.Set( reversePosition.ErrorThreshold );
            _reverseOpenLoopCurrent.Set( reversePosition.OpenLoopCurrent );
            _reverseOpenLoopPulseTime.Set( reversePosition.OpenLoopPulseTime );
            _reverseGiveUpOnUnachievedPositionTime.Set( reversePosition.GiveUpOnUnachievedPositionTime );
            _reverseSolenoidPolarityInversion.Set( reversePosition.SolenoidPolarityInversion );
            _reversePositionSensorPolarityInversion.Set( reversePosition.PositionSensorPolarityInversion );
            _reverseStuckTimeout.Set( reversePosition.StuckTimeout );
        }
        // SteeringCurrent
        {
            const auto& steeringCurrent = propulsionLine.JetAxisController.SteeringCurrent;
            _steeringCurrentKp.Set( steeringCurrent.Kp );
            _steeringCurrentKi.Set( steeringCurrent.Ki );
            _steeringCurrentPWMFrequency.Set( steeringCurrent.PWMFrequency );
            _steeringCurrentDitherFrequency.Set( steeringCurrent.DitherFrequency );
            _steeringCurrentDitherAmplitude.Set( steeringCurrent.DitherAmplitude );
        }
        // ReverseCurrent
        {
            const auto& reverseCurrent = propulsionLine.JetAxisController.ReverseCurrent;
            _reverseCurrentKp.Set( reverseCurrent.Kp );
            _reverseCurrentKi.Set( reverseCurrent.Ki );
            _reverseCurrentPWMFrequency.Set( reverseCurrent.PWMFrequency );
            _reverseCurrentDitherFrequency.Set( reverseCurrent.DitherFrequency );
            _reverseCurrentDitherAmplitude.Set( reverseCurrent.DitherAmplitude );
        }

        // Hydraulic Oil
        {
            bool isFitted = propulsionLine.JetOilStatus.HydraulicOilLevelIsFitted;
            const auto& sensor = propulsionLine.JetOilStatus.HydraulicOilLevel;
            _hydraulicOilLevelSignalType.SetOrDefault( isFitted, sensor.SignalType );
            _hydraulicOilLevelInput.SetOrDefault( isFitted, sensor.Input );
            hydraulicOilLevelPowerIs12V.SetOrDefault( isFitted, sensor.PowerIs12V );
            hydraulicOilLevelEnablePullUp.SetOrDefault( isFitted, sensor.EnablePullUp );
            hydraulicOilLevelEnablePullDown.SetOrDefault( isFitted, sensor.EnablePullDown );
            hydraulicOilLevelInputGain.SetOrDefault( isFitted, sensor.InputGain );
        }
        {
            bool isFitted = propulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted;
            const auto& sensor = propulsionLine.JetOilStatus.HydraulicOilTemperature;
            _hydraulicOilTemperatureSignalType.SetOrDefault( isFitted, sensor.SignalType );
            _hydraulicOilTemperatureInput.SetOrDefault( isFitted, sensor.Input );
            hydraulicOilTemperaturePowerIs12V.SetOrDefault( isFitted, sensor.PowerIs12V );
            hydraulicOilTemperatureEnablePullUp.SetOrDefault( isFitted, sensor.EnablePullUp );
            hydraulicOilTemperatureEnablePullDown.SetOrDefault( isFitted, sensor.EnablePullDown );
            hydraulicOilTemperatureInputGain.SetOrDefault( isFitted, sensor.InputGain );
            _hydraulicOilTemperatureGain.SetOrDefault( isFitted, sensor.Gain );
            _hydraulicOilTemperatureOffset.SetOrDefault( isFitted, sensor.Offset );
            _hydraulicOilTemperatureHighLimit.SetOrDefault( isFitted, sensor.HighLimit );
            _hydraulicOilTemperatureSensorMaximum.SetOrDefault( isFitted, sensor.SensorMaximum );
            _hydraulicOilTemperatureSensorMinimum.SetOrDefault( isFitted, sensor.SensorMinimum );
        }
        {
            bool isFitted = propulsionLine.JetOilStatus.HydraulicOilPressureIsFitted;
            const auto& sensor = propulsionLine.JetOilStatus.HydraulicOilPressure;
            _hydraulicOilPressureSignalType.SetOrDefault( isFitted, sensor.SignalType );
            _hydraulicOilPressureInput.SetOrDefault( isFitted, sensor.Input );
            hydraulicOilPressurePowerIs12V.SetOrDefault( isFitted, sensor.PowerIs12V );
            hydraulicOilPressureEnablePullUp.SetOrDefault( isFitted, sensor.EnablePullUp );
            hydraulicOilPressureEnablePullDown.SetOrDefault( isFitted, sensor.EnablePullDown );
            hydraulicOilPressureInputGain.SetOrDefault( isFitted, sensor.InputGain );
            _hydraulicOilPressureGain.SetOrDefault( isFitted, sensor.Gain );
            _hydraulicOilPressureOffset.SetOrDefault( isFitted, sensor.Offset );
            _hydraulicOilPressureLowLimit.SetOrDefault( isFitted, sensor.LowLimit );
            _hydraulicOilPressureHighLimit.SetOrDefault( isFitted, sensor.HighLimit );
            _hydraulicOilPressureSensorMaximum.SetOrDefault( isFitted, sensor.SensorMaximum );
            _hydraulicOilPressureSensorMinimum.SetOrDefault( isFitted, sensor.SensorMinimum );
        }

        // Bearing Oil
        {
            bool isFitted = propulsionLine.JetOilStatus.BearingOilLevelIsFitted;
            const auto& sensor = propulsionLine.JetOilStatus.BearingOilLevel;
            _bearingOilLevelSignalType.SetOrDefault( isFitted, sensor.SignalType );
            _bearingOilLevelInput.SetOrDefault( isFitted, sensor.Input );
            bearingOilLevelPowerIs12V.SetOrDefault( isFitted, sensor.PowerIs12V );
            bearingOilLevelEnablePullUp.SetOrDefault( isFitted, sensor.EnablePullUp );
            bearingOilLevelEnablePullDown.SetOrDefault( isFitted, sensor.EnablePullDown );
            bearingOilLevelInputGain.SetOrDefault( isFitted, sensor.InputGain );
        }
        {
            bool isFitted = propulsionLine.JetOilStatus.BearingOilTemperatureIsFitted;
            const auto& sensor = propulsionLine.JetOilStatus.BearingOilTemperature;
            _bearingOilTemperatureSignalType.SetOrDefault( isFitted, sensor.SignalType );
            _bearingOilTemperatureInput.SetOrDefault( isFitted, sensor.Input );
            bearingOilTemperaturePowerIs12V.SetOrDefault( isFitted, sensor.PowerIs12V );
            bearingOilTemperatureEnablePullUp.SetOrDefault( isFitted, sensor.EnablePullUp );
            bearingOilTemperatureEnablePullDown.SetOrDefault( isFitted, sensor.EnablePullDown );
            bearingOilTemperatureInputGain.SetOrDefault( isFitted, sensor.InputGain );
            _bearingOilTemperatureGain.SetOrDefault( isFitted, sensor.Gain );
            _bearingOilTemperatureOffset.SetOrDefault( isFitted, sensor.Offset );
            _bearingOilTemperatureHighLimit.SetOrDefault( isFitted, sensor.HighLimit );
            _bearingOilTemperatureSensorMaximum.SetOrDefault( isFitted, sensor.SensorMaximum );
            _bearingOilTemperatureSensorMinimum.SetOrDefault( isFitted, sensor.SensorMinimum );
        }
        {
            bool isFitted = propulsionLine.JetOilStatus.BearingOilPressureIsFitted;
            const auto& sensor = propulsionLine.JetOilStatus.BearingOilPressure;
            _bearingOilPressureSignalType.SetOrDefault( isFitted, sensor.SignalType );
            _bearingOilPressureInput.SetOrDefault( isFitted, sensor.Input );
            bearingOilPressurePowerIs12V.SetOrDefault( isFitted, sensor.PowerIs12V );
            bearingOilPressureEnablePullUp.SetOrDefault( isFitted, sensor.EnablePullUp );
            bearingOilPressureEnablePullDown.SetOrDefault( isFitted, sensor.EnablePullDown );
            bearingOilPressureInputGain.SetOrDefault( isFitted, sensor.InputGain );
        }

        // Jet Shaft Speed
        shaftSpeedInputIsFitted.Set( propulsionLine.JetShaftSpeed.ShaftSpeedInputIsFitted );
        {
            bool isFitted = shaftSpeedInputIsFitted.Value();
            const auto& sensor = propulsionLine.JetShaftSpeed.ShaftSpeedInput;
            jetShaftFeatureCount.SetOrDefault( isFitted, sensor.FeatureCount );
            shaftSpeedPowerIs12V.SetOrDefault( isFitted, sensor.PowerIs12V );
        }

        // Gearbox Interface Configuration
        // This should always be found, if it's not the Node Record Content check should have saved us, so we can just default here without
        // worrying too much about the failure mode (but still avoid setting up a crash).
        const auto* plocalPropulsionLine = CCUControl::FindPropulsionLine( CCUControl::Binding(), CCUControl::Context().Local.Location );
        gearboxInterfaceIsFitted.Set( ( plocalPropulsionLine != nullptr ) && plocalPropulsionLine->GearboxIsFitted );

        // Engine Interface Configuration
        const auto& engineInterfaceConfiguration = CCUControl::Configuration().EngineInterface;
        useInternalThrottleSwitching.Set( engineInterfaceConfiguration.UseInternalThrottleSwitching );
        primaryThrottleOutputType.Set( engineInterfaceConfiguration.PrimaryThrottleOutputType );
        secondaryThrottleOutputIsFitted.Set( engineInterfaceConfiguration.SecondaryThrottleOutputIsFitted );
        secondaryThrottleOutputType.Set( engineInterfaceConfiguration.SecondaryThrottleOutputType );
        primaryAndSecondaryThrottlesAreSimultaneous.Set( engineInterfaceConfiguration.PrimaryAndSecondaryThrottlesAreSimultaneous );
        throttleSelectIsWiredToIncrementDecrement.Set( engineInterfaceConfiguration.ThrottleSelectIsWiredToIncrementDecrement );
        engineStateInputIsFitted.Set( engineInterfaceConfiguration.EngineStateInputIsFitted );
        engineSpeedInputIsFitted.Set( engineInterfaceConfiguration.EngineSpeedInputIsFitted );
        engineRPMIntervalsPerRevolution.Set( propulsionLine.EngineInterface.RPMSensor.ShaftFeatureCount );

        // Local Configuration
        hydraulicPowerDetectionMethod.Set( localConfiguration.HydraulicPowerDetectionMethod );
        engineDisengageInputIsFitted.Set( localConfiguration.EngineDisengageInputIsFitted );
        thrustVectorControlMethodIsEnabled.Set( localConfiguration.ThrustVectorControlMethodIsEnabled );

        // System Parameters
        const auto& system = propulsionLine.System;
        {
            throttleRampTime.Set( system.RampTimes.ThrottleRampTime );
            reverseRampTime.Set( system.RampTimes.ReverseRampTime );
            steeringRampTime.Set( system.RampTimes.SteeringRampTime );
            reverseDuctClearThrottleLimit.Set( system.Control.ReverseDuctClearThrottleLimit );
            reverseDuctClearTimeout.Set( system.Control.ReverseDuctClearTimeout );
            forceEngineIdleOnEntryToBackupOrLocal.Set( system.Control.ForceEngineIdleOnEntryToBackupOrLocal );
            forceEngineDisengageOnEntryToBackupOrLocal.Set( system.Control.ForceEngineDisengageOnEntryToBackupOrLocal );
            forceEngineDisengageOnExitFromBackupOrLocal.Set( system.Control.ForceEngineDisengageOnExitFromBackupOrLocal );
            throttleShutdownOnLossOfJetControl.Set( system.Control.ThrottleShutdownOnLossOfJetControl );
            allowRemoteJetControlDuringThrottleShutdown.Set( system.Control.AllowRemoteJetControlDuringThrottleShutdown );
            reverseDuctProtectionThrottleLimit.Set( system.Interlocks.ReverseDuctProtectionThrottleLimit );
            reverseDuctThrottleInhibitIsEnabled.Set( system.Interlocks.ReverseDuctThrottleInhibitIsEnabled );
        }

        // Engine Interface Parameters
        {
            const auto& engineInterface = propulsionLine.EngineInterface;
            throttleOutputMinimum.Set( engineInterface.ThrottleOutput.Minimum );
            throttleOutputMaximum.Set( engineInterface.ThrottleOutput.Maximum );
            throttleOutputIdleSwitchThreshold.Set( engineInterface.ThrottleOutput.IdleSwitchThreshold );
            throttleOutputHighSwitchThreshold.Set( engineInterface.ThrottleOutput.HighThrottleThreshold );
        }

        //    Primary Throttle
        {
            const auto& primaryThrottle = propulsionLine.EngineInterface.PrimaryThrottle;
            {
                primaryThrottleVoltageBias.Set( primaryThrottle.Bias.Voltage );
                primaryThrottleCurrentBias.Set( primaryThrottle.Bias.Current );
                // NOTE: This used to default to 100K Input Impedance for ALL...
                // See Ticket #6448 (http://hamctl/trac/ticket/6448) : PCUPropulsionLine Node Record needs to have Throttle Input Impedance added
                primaryThrottleInputImpedance.Set( primaryThrottle.Bias.ThrottleInputImpedance );
            }
            {
                bool isFitted = primaryThrottle.VoltageIsFitted;
                primaryThrottleMinimumVoltage.SetOrDefault( isFitted, primaryThrottle.Voltage.Minimum );
                primaryThrottleMaximumVoltage.SetOrDefault( isFitted, primaryThrottle.Voltage.Maximum );
            }
            {
                bool isFitted = primaryThrottle.CurrentIsFitted;
                primaryThrottleMinimumCurrent.SetOrDefault( isFitted, primaryThrottle.Current.Minimum );
                primaryThrottleMaximumCurrent.SetOrDefault( isFitted, primaryThrottle.Current.Maximum );
            }
            {
                bool isFitted = primaryThrottle.FrequencyIsFitted;
                primaryThrottleMinimumFrequency.SetOrDefault( isFitted, primaryThrottle.Frequency.Minimum );
                primaryThrottleMaximumFrequency.SetOrDefault( isFitted, primaryThrottle.Frequency.Maximum );
                if ( isFitted )
                {
                    // Store the Output Voltage in BOTH Min/Max Voltage
                    primaryThrottleMinimumVoltage.SetOrDefault( isFitted, primaryThrottle.Frequency.Voltage );
                    primaryThrottleMaximumVoltage.SetOrDefault( isFitted, primaryThrottle.Frequency.Voltage );
                }
            }
            {
                bool isFitted = primaryThrottle.PWMIsFitted;
                primaryThrottleMinimumDutyCycle.SetOrDefault( isFitted, primaryThrottle.PWM.Minimum );
                primaryThrottleMaximumDutyCycle.SetOrDefault( isFitted, primaryThrottle.PWM.Maximum );
                if ( isFitted )
                {
                    // Store the Output Voltage in BOTH Min/Max Voltage
                    primaryThrottleMinimumVoltage.SetOrDefault( isFitted, primaryThrottle.PWM.Voltage );
                    primaryThrottleMaximumVoltage.SetOrDefault( isFitted, primaryThrottle.PWM.Voltage );
                    // Store the Output Frequency in BOTH Min/Max Frequency
                    primaryThrottleMinimumFrequency.SetOrDefault( isFitted, primaryThrottle.PWM.Frequency );
                    primaryThrottleMaximumFrequency.SetOrDefault( isFitted, primaryThrottle.PWM.Frequency );
                }
            }
        }

        {
            const auto& secondaryThrottle = propulsionLine.EngineInterface.SecondaryThrottle;
            {
                secondaryThrottleVoltageBias.Set( secondaryThrottle.Bias.Voltage );
                secondaryThrottleCurrentBias.Set( secondaryThrottle.Bias.Current );
                // NOTE: This used to default to 100K Input Impedance for ALL...
                // See Ticket #6448 (http://hamctl/trac/ticket/6448) : PCUPropulsionLine Node Record needs to have Throttle Input Impedance added
                secondaryThrottleInputImpedance.Set( secondaryThrottle.Bias.ThrottleInputImpedance );
            }

            {
                bool isFitted = secondaryThrottle.VoltageIsFitted;
                secondaryThrottleMinimumVoltage.SetOrDefault( isFitted, secondaryThrottle.Voltage.Minimum );
                secondaryThrottleMaximumVoltage.SetOrDefault( isFitted, secondaryThrottle.Voltage.Maximum );
            }
            {
                bool isFitted = secondaryThrottle.CurrentIsFitted;
                secondaryThrottleMinimumCurrent.SetOrDefault( isFitted, secondaryThrottle.Current.Minimum );
                secondaryThrottleMaximumCurrent.SetOrDefault( isFitted, secondaryThrottle.Current.Maximum );
            }
            {
                bool isFitted = secondaryThrottle.FrequencyIsFitted;
                secondaryThrottleMinimumFrequency.SetOrDefault( isFitted, secondaryThrottle.Frequency.Minimum );
                secondaryThrottleMaximumFrequency.SetOrDefault( isFitted, secondaryThrottle.Frequency.Maximum );
                if ( isFitted )
                {
                    // Store the Output Voltage in BOTH Min/Max Voltage
                    secondaryThrottleMinimumVoltage.SetOrDefault( isFitted, secondaryThrottle.Frequency.Voltage );
                    secondaryThrottleMaximumVoltage.SetOrDefault( isFitted, secondaryThrottle.Frequency.Voltage );
                }
            }
            {
                bool isFitted = secondaryThrottle.PWMIsFitted;
                secondaryThrottleMinimumDutyCycle.SetOrDefault( isFitted, secondaryThrottle.PWM.Minimum );
                secondaryThrottleMaximumDutyCycle.SetOrDefault( isFitted, secondaryThrottle.PWM.Maximum );
                if ( isFitted )
                {
                    // Store the Output Voltage in BOTH Min/Max Voltage
                    secondaryThrottleMinimumVoltage.SetOrDefault( isFitted, secondaryThrottle.PWM.Voltage );
                    secondaryThrottleMaximumVoltage.SetOrDefault( isFitted, secondaryThrottle.PWM.Voltage );
                    // Store the Output Frequency in BOTH Min/Max Frequency
                    secondaryThrottleMinimumFrequency.SetOrDefault( isFitted, secondaryThrottle.PWM.Frequency );
                    secondaryThrottleMaximumFrequency.SetOrDefault( isFitted, secondaryThrottle.PWM.Frequency );
                }
            }
        }

        // Propulsion-Line State Detection Parameters
        {
            const auto& propulsionLineStateDetection = propulsionLine.PropulsionLineStateDetection;
            jetShaftSpeedThreshold.Set( propulsionLineStateDetection.JetShaftSpeedThreshold );
            jetHydraulicOilPressureThreshold.Set( propulsionLineStateDetection.JetHydraulicOilPressureThreshold );
            checkEngineStateDelay.Set( propulsionLineStateDetection.CheckEngineStateDelay );
            hydraulicPowerTimeThreshold.Set( propulsionLineStateDetection.HydraulicPowerTimeThreshold );
            jetShaftFreewheelingDetectionShaftSpeed.Set( propulsionLineStateDetection.JetShaftFreewheelingDetectionShaftSpeed );
            jetShaftFreewheelingDetectionTime.Set( propulsionLineStateDetection.JetShaftFreewheelingDetectionTime );
        }

        // Gearbox Interface Parameters
        {
            bool isFitted = gearboxInterfaceIsFitted.Value();
            gearboxSimulatedFeedbackEngageTime.SetOrDefault( isFitted, CCUControl::Configuration().GearboxInterface.SimulatedFeedbackEngageTime );
            gearboxSimulatedFeedbackDisengageTime.SetOrDefault( isFitted, CCUControl::Configuration().GearboxInterface.SimulatedFeedbackDisengageTime );
            gearboxDriveRatio.SetOrDefault( isFitted, propulsionLine.GearboxInterface.Ratios.DriveRatio );
            gearboxDriveHighRatio.SetOrDefault( isFitted, propulsionLine.GearboxInterface.Ratios.DriveHighRatio );
            gearboxBackflushRatio.SetOrDefault( isFitted, propulsionLine.GearboxInterface.Ratios.BackflushRatio );
            // PENDING FBA3 - Hard coded
            highSpeedEngageTolerance.SetOrDefault( isFitted, RPM::FromConstant( 200 ) );
            remoteDriveIdleThrottleJack.Set( propulsionLine.GearboxInterface.Limits.RemoteDriveIdleThrottleJack );
        }

        // Shaft Engagement Control Parameters
        throttleOutputEngageLimit.Set( propulsionLine.GearboxInterface.Limits.ThrottleOutputEngageLimit );
        throttleOutputDisengageLimit.Set( propulsionLine.GearboxInterface.Limits.ThrottleOutputDisengageLimit );

        // Emergency Disengage Parameters
        engineDisengageInputSignalType.Set( propulsionLine.EmergencyDisengage.SignalTypes.EngineDisengageInputSignalType );
        emergencyDisengageNeutralDelay.Set( propulsionLine.EmergencyDisengage.Delays.NeutralDelay );

        // Physical Properties Parameters
        waterDensity.Set( propulsionLine.PhysicalProperties.WaterDensity );

        // Vectored Control Parameters
        impellerRatingAt1000.Set( propulsionLine.VectoredControl.ImpellerRatingAt1000 );
        jetDeadrise.Set( propulsionLine.VectoredControl.JetDeadrise );
        upperJetShaftSpeedLimit.Set( propulsionLine.VectoredControl.UpperJetShaftSpeedLimit );

        // Jet Characteristics Parameters
        //      Performance Characteristics Parameters
        {
            const auto& performanceCharacteristics = propulsionLine.JetCharacteristics.PerformanceCharacteristics;
            pumpEfficiency.Set( performanceCharacteristics.PumpEfficiency );
            inletEfficiency.Set( performanceCharacteristics.InletEfficiency );
            wakeFactor.Set( performanceCharacteristics.WakeFactor );
            maximumStreamToVesselVelocityRatio.Set( performanceCharacteristics.MaximumStreamToVesselVelocityRatio );
            staticReductionFactor.Set( performanceCharacteristics.StaticReductionFactor );
            ductEfficiency.Set( performanceCharacteristics.DuctEfficiency );
        }

        //      Geometry Characteristics Parameters
        {
            const auto& geometry = propulsionLine.JetCharacteristics.Geometry;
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
        steeringSlope.Set( propulsionLine.JetCharacteristics.Iteration.SteeringSlope );
        bucketCylinderSlope.Set( propulsionLine.JetCharacteristics.Iteration.BucketCylinderSlope );

        //     Jet Setup Parameters
        // PENDING:(WLF:) #8105 "FST: Solenoid IDeadband Measurements (baseline currents are governed by parameters)" / HLDM:742
        // http://hamctl/trac/ticket/8105
        // We are deliberately nobbling this for now until we can fix the algorithm to support "stepping backwards" when the starting
        // current is above the actual Deadband.
        // Otherwise we would be stuck forever with a sub-standard implementation that would not allow us to improve these values to
        // speed things up later...
        //
        jetSetupDefaultReverseCurrent.Set( Current::Values::NotFitted /*propulsionLine.JetCharacteristics.JetSetup.DefaultReverseCurrent*/ );
        jetSetupDefaultSteeringCurrent.Set( Current::Values::NotFitted /*propulsionLine.JetCharacteristics.JetSetup.DefaultSteeringCurrent*/ );

        // Input and Output Functions
        {
            const auto& relayParameters = propulsionLine.Relay;

            idleSwitchFunction.Set( relayParameters.IdleSwitch1OutputFunction );
            idleSwitchActiveState.Set( relayParameters.IdleSwitch1ActiveState );
            idleSwitchPulseTime.Set( relayParameters.IdleSwitch1PulseTime );
        }

        {
            const auto& gearboxInterface = CCUControl::Configuration().GearboxInterface;

            gearboxFeedback1InputFunction.Set( gearboxInterface.Feedback1InputFunction );
            gearboxFeedback1ActiveState.Set( gearboxInterface.Feedback1ActiveState );

            gearboxFeedback2InputFunction.Set( gearboxInterface.Feedback2InputFunction );
            gearboxFeedback2ActiveState.Set( gearboxInterface.Feedback2ActiveState );

            shiftInhibit1InputFunction.Set( gearboxInterface.ShiftInhibit1InputFunction );
            shiftInhibit1ActiveState.Set( gearboxInterface.ShiftInhibit1ActiveState );

            gearboxDriveOutputFunction.Set( gearboxInterface.DriveSolenoidOutputFunction );
            gearboxDriveOutputActiveState.Set( gearboxInterface.DriveSolenoidActiveState );
            gearboxDrivePulseTime.Set( gearboxInterface.DriveSolenoidPulseTime );
            gearboxDriveEngagedThreshold.Set( propulsionLine.GearboxInterface.OutputMonitor.DriveEngagedThreshold );

            gearboxNeutralOutputFunction.Set( gearboxInterface.NeutralSolenoidOutputFunction );
            gearboxNeutralOutputActiveState.Set( gearboxInterface.NeutralSolenoidActiveState );
            gearboxNeutralPulseTime.Set( gearboxInterface.NeutralSolenoidPulseTime );
            gearboxNeutralEngagedThreshold.Set( propulsionLine.GearboxInterface.OutputMonitor.NeutralEngagedThreshold );

            gearboxBackflushOutputFunction.Set( gearboxInterface.BackflushSolenoidOutputFunction );
            gearboxBackflushOutputActiveState.Set( gearboxInterface.BackflushSolenoidActiveState );
            gearboxBackflushPulseTime.Set( gearboxInterface.BackflushSolenoidPulseTime );
            gearboxBackflushEngagedThreshold.Set( propulsionLine.GearboxInterface.OutputMonitor.BackflushEngagedThreshold );
        }

        {
            const auto& engineInterface = engineInterfaceConfiguration;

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

        // Axis Response
        static_assert( MaximumAxisResponseCount >=
                       CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::MaximumSteeringAxisResponseCount,
                       "Insufficient storage allocated for Parameter Vector" );
        _steeringAxisResponse.Reset();
        for ( uint32_t i = 0; i < propulsionLine.JetCharacteristics.SteeringAxisResponseCount; i++ )
        {
            _steeringAxisResponse.Add(
                {
                    propulsionLine.JetCharacteristics.SteeringAxisResponse[i].SensorRatio,
                    propulsionLine.JetCharacteristics.SteeringAxisResponse[i].Extension,
                } );
        }

        static_assert( MaximumAxisResponseCount >=
                       CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::MaximumReverseAxisResponseCount,
                       "Insufficient storage allocated for Parameter Vector" );
        _reverseAxisResponse.Reset();
        for ( uint32_t i = 0; i < propulsionLine.JetCharacteristics.ReverseAxisResponseCount; i++ )
        {
            _reverseAxisResponse.Add(
                {
                    propulsionLine.JetCharacteristics.ReverseAxisResponse[i].SensorRatio,
                    propulsionLine.JetCharacteristics.ReverseAxisResponse[i].Extension,
                } );
        }

        // Hybrid Propulsion Parameters
        {
            const auto& hybridPropulsion = propulsionLine.HybridPropulsion;
            maximumElectricOnlyRPM.Set( hybridPropulsion.RPMLimits.MaximumElectricOnlyRPM );
            maximumDieselOnlyRPM.Set( hybridPropulsion.RPMLimits.MaximumDieselOnlyRPM );
            maximumRPM.Set( hybridPropulsion.RPMLimits.MaximumRPM );
            idleRPM.Set( hybridPropulsion.RPMLimits.IdleRPM );
            idleElectricRPM.Set( hybridPropulsion.RPMLimits.IdleElectricRPM );
            throttleForIdenticalDieselAndElectricRPM.Set( hybridPropulsion.RPMLimits.ThrottleForIdenticalDieselAndElectricRPM );
            automaticEngineStartGiveUpTime.Set( hybridPropulsion.EngineStartStop.AutomaticEngineStartGiveUpTime );
            automaticEngineStopDelay.Set( hybridPropulsion.EngineStartStop.AutomaticEngineStopDelay );
            automaticEngineStartStaggerDelay.Set( hybridPropulsion.EngineStartStop.AutomaticEngineStartStaggerDelay );
            automaticEngineStartThrottleRampDelay.Set( hybridPropulsion.EngineStartStop.AutomaticEngineStartRampDelay );
            automaticEngineStartThrottleRampTime.Set( hybridPropulsion.EngineStartStop.AutomaticEngineStartRampTime );
            requireFirstEngineStartByOperator.Set( hybridPropulsion.EngineStartStop.RequireFirstEngineStartByOperator );
            zeroThrustElectricStopDelay.Set( hybridPropulsion.EngineStartStop.ZeroThrustElectricStopDelay );
            minimumAutomaticDieselRPM.Set( hybridPropulsion.RPMLimits.MinimumAutomaticDieselRPM );
            automaticDieselToElectricDelay.Set( hybridPropulsion.EngineStartStop.AutomaticDieselToElectricDelay );
            matchedTorqueTolerance.Set( hybridPropulsion.ModeTransitions.MatchedTorqueTolerance );
            electricMachineIsStoppedThreshold.Set( hybridPropulsion.ModeTransitions.ElectricMachineIsStoppedThreshold );
            boostIsDisengagedThreshold.Set( hybridPropulsion.ModeTransitions.BoostIsDisengagedThreshold );
            generationIsDisengagedThreshold.Set( hybridPropulsion.ModeTransitions.GenerationIsDisengagedThreshold );
            minimumGenerationEngageRPM.Set( hybridPropulsion.RPMLimits.MinimumGenerationEngageRPM );
            maximumGenerationEngageRPM.Set( hybridPropulsion.RPMLimits.MaximumGenerationEngageRPM );
            generationEngageRPMTolerance.Set( hybridPropulsion.RPMLimits.GenerationEngageRPMTolerance );
            minimumGenerationDisengageRPM.Set( hybridPropulsion.RPMLimits.MinimumGenerationDisengageRPM );
            maximumGenerationDisengageRPM.Set( hybridPropulsion.RPMLimits.MaximumGenerationDisengageRPM );
            generationDisengageRPMTolerance.Set( hybridPropulsion.RPMLimits.GenerationDisengageRPMTolerance );
            hybridTransitionGearChangeWaitTime.Set( hybridPropulsion.ModeTransitions.GearChangeWaitTime );
            hybridTransitionAuxiliaryClutchChangeWaitTime.Set( hybridPropulsion.ModeTransitions.AuxiliaryClutchChangeWaitTime );
            hybridTransitionUpdateOutputsGiveUpTime.Set( hybridPropulsion.ModeTransitions.UpdateOutputsGiveUpTime );
            atSpeedThrottleThreshold.Set( hybridPropulsion.ModeTransitions.AtSpeedThrottleThreshold );
            internalCombustionIdleDeadband.Set( propulsionLine.System.InternalCombustionPowertrain.IdleRPMDeadband );

            for ( uint_fast8_t i = 0; i < PropulsionControlParameters::GenerationPowerCurveCapacity; ++i )
            {
                if ( i < propulsionLine.HybridPropulsion.GenerationPowerCurveCount )
                {
                    generationPowerCurve.Set( i, { propulsionLine.HybridPropulsion.GenerationPowerCurve[i].ShaftSpeed,
                                                   propulsionLine.HybridPropulsion.GenerationPowerCurve[i].Power } );
                }
                else
                {
                    generationPowerCurve.ResetToDefault( i );
                }
            }

            for ( uint_fast8_t i = 0; i < PropulsionControlParameters::HighSpeedBoostPowerCurveCapacity; ++i )
            {
                if ( i < propulsionLine.HybridPropulsion.HighSpeedBoostPowerCurveCount )
                {
                    highSpeedBoostPowerCurve.Set( i, { propulsionLine.HybridPropulsion.HighSpeedBoostPowerCurve[i].ShaftSpeed,
                                                       propulsionLine.HybridPropulsion.HighSpeedBoostPowerCurve[i].Power } );
                }
                else
                {
                    highSpeedBoostPowerCurve.ResetToDefault( i );
                }
            }

            for ( uint_fast8_t i = 0; i < PropulsionControlParameters::AllSpeedBoostPowerCurveCapacity; ++i )
            {
                if ( i < propulsionLine.HybridPropulsion.AllSpeedBoostPowerCurveCount )
                {
                    allSpeedBoostPowerCurve.Set( i, { propulsionLine.HybridPropulsion.AllSpeedBoostPowerCurve[i].ShaftSpeed,
                                                      propulsionLine.HybridPropulsion.AllSpeedBoostPowerCurve[i].Power } );
                }
                else
                {
                    allSpeedBoostPowerCurve.ResetToDefault( i );
                }
            }
        }

        shoreChargingChargePermissionExpiryTime.Set( parameters.ShoreCharging.ChargePermissionExpiryTime );

        // Gearbox Control While Engine In Local
        {
            const auto& controlAvailabilityWhileEngineInLocal = propulsionLine.GearboxInterface.ControlAvailabilityWhileEngineInLocal;
            remoteGearboxControlAvailableWhileEngineInLocal.Set( controlAvailabilityWhileEngineInLocal.RemoteControlAvailable );
            backupGearboxControlAvailableWhileEngineInLocal.Set( controlAvailabilityWhileEngineInLocal.BackupControlAvailable );
            localGearboxControlAvailableWhileEngineInLocal.Set( controlAvailabilityWhileEngineInLocal.LocalControlAvailable );
        }

        // Gearbox Backflush
        if ( plocalPropulsionLine != nullptr )
        {
            gearboxBackflushIsFitted.Set( plocalPropulsionLine->GearboxBackflushIsFitted );
        }
        else
        {
            gearboxBackflushIsFitted.ResetToDefault();
        }
    }
    else
    {
        thrustVectorControlMethodIsEnabled.ResetToDefault();
        isLockable.ResetToDefault();
        propulsionType.ResetToDefault();
        isExemptFromRegistration.ResetToDefault();
        sduBackupIsFitted.ResetToDefault();

        hybridBoostModeIsAvailable.ResetToDefault();
        hybridBoostModeRequiresButtonHold.ResetToDefault();
        hybridGenerationModeIsAvailable.ResetToDefault();
        hybridAutomaticModeIsFitted.ResetToDefault();
        hybridPowerModeDependsOnBatterySOC.ResetToDefault();

        gearboxBackflushIsFitted.ResetToDefault();

        apEngageLimit.ResetToDefault();

        helmWheelCurveId.ResetToDefault();
        helmJoystickCurveId.ResetToDefault();
        helmTillerCurveId.ResetToDefault();
        steeringJoystickCurveId.ResetToDefault();
        bucketAssistedSteeringOn.ResetToDefault();
        leverWidth.ResetToDefault();
        centreDemandAllocationIsCalculated.ResetToDefault();
        centreDemandAllocationBias.ResetToDefault();
        combinedLeverMaximumAsternThrottle.ResetToDefault();
        throttleLeverCurve.Reset();
        forceEngineIdleOnEntryToRemoteBackup.ResetToDefault();

        initialMaximumSwayThrottle.ResetToDefault();
        initialMaximumAheadThrottle.ResetToDefault();
        initialMaximumAsternThrottle.ResetToDefault();
        initialMaximumYawThrottle.ResetToDefault();
        initialSwayHeadingCompensation.ResetToDefault();
        initialSwaySurgeCompensation.ResetToDefault();
        fullAheadDemand.ResetToDefault();
        zeroInputDeadband.ResetToDefault();
        initialThreeAxisMaximumThrottle.ResetToDefault();
        threeAxisIdleThrottleMaximum.ResetToDefault();
        threeAxisFullThrottleMinimum.ResetToDefault();

        illuminationOffIsAllowed.ResetToDefault();
        nightVisionModeIsAllowed.ResetToDefault();

        jetOffsets.ResetToDefault();
        jetOffsetLocations.ResetToDefault();

        settleTimeout.ResetToDefault();
        surgeStationaryLimit.ResetToDefault();
        swayStationaryLimit.ResetToDefault();
        yawStationaryLimit.ResetToDefault();

        onlyUseOuterPropulsionLines.ResetToDefault();
        allowAdvancedControlsInElectricMode.ResetToDefault();

        gearChangeWaitTime.ResetToDefault();
        electricShaftEngagementWaitTime.ResetToDefault();
        autoDriveReverseDuctThreshold.ResetToDefault();
        autoDriveThrottleThreshold.ResetToDefault();
        automaticShaftEngagementTimeout.ResetToDefault();
        automaticShaftDisengagementDelay.ResetToDefault();
        gearboxDriveRatio.ResetToDefault();
        gearboxDriveHighRatio.ResetToDefault();
        gearboxBackflushRatio.ResetToDefault();
        highSpeedEngageTolerance.ResetToDefault();

        maximumIdleThrottleAdjustment.ResetToDefault();
        advancedControlIdleThrottleLimit.ResetToDefault();
        advancedControlIdleThrottleJack.ResetToDefault();

        // Steering Position
        _steeringPositionKp.ResetToDefault();
        _steeringPositionKd.ResetToDefault();
        _steeringPositionN.ResetToDefault();
        _steeringPositionIMax.ResetToDefault();
        _steeringPositionIThreshold.ResetToDefault();
        _steeringPositionISlewLimit.ResetToDefault();
        _steeringPositionErrorThreshold.ResetToDefault();
        _steeringOpenLoopCurrent.ResetToDefault();
        _steeringOpenLoopPulseTime.ResetToDefault();
        _steeringGiveUpOnUnachievedPositionTime.ResetToDefault();
        _steeringSolenoidPolarityInversion.ResetToDefault();
        _steeringPositionSensorPolarityInversion.ResetToDefault();
        _steeringStuckTimeout.ResetToDefault();
        // ReversePosition
        _reversePositionKp.ResetToDefault();
        _reversePositionKd.ResetToDefault();
        _reversePositionN.ResetToDefault();
        _reversePositionIMax.ResetToDefault();
        _reversePositionIThreshold.ResetToDefault();
        _reversePositionISlewLimit.ResetToDefault();
        _reversePositionErrorThreshold.ResetToDefault();
        _reverseOpenLoopCurrent.ResetToDefault();
        _reverseOpenLoopPulseTime.ResetToDefault();
        _reverseGiveUpOnUnachievedPositionTime.ResetToDefault();
        _reverseSolenoidPolarityInversion.ResetToDefault();
        _reversePositionSensorPolarityInversion.ResetToDefault();
        _reverseStuckTimeout.ResetToDefault();
        // SteeringCurrent
        _steeringCurrentKp.ResetToDefault();
        _steeringCurrentKi.ResetToDefault();
        _steeringCurrentPWMFrequency.ResetToDefault();
        _steeringCurrentDitherFrequency.ResetToDefault();
        _steeringCurrentDitherAmplitude.ResetToDefault();
        // ReverseCurrent
        _reverseCurrentKp.ResetToDefault();
        _reverseCurrentKi.ResetToDefault();
        _reverseCurrentPWMFrequency.ResetToDefault();
        _reverseCurrentDitherFrequency.ResetToDefault();
        _reverseCurrentDitherAmplitude.ResetToDefault();

        // Hydraulic Oil Fault Thresholds
        _hydraulicOilTemperatureHighLimit.ResetToDefault();
        _hydraulicOilPressureLowLimit.ResetToDefault();
        _hydraulicOilPressureHighLimit.ResetToDefault();

        // Hydraulic Oil Sensors
        _hydraulicOilLevelSignalType.ResetToDefault();
        _hydraulicOilLevelInput.ResetToDefault();
        hydraulicOilLevelInputGain.ResetToDefault();

        _hydraulicOilTemperatureSignalType.ResetToDefault();
        _hydraulicOilTemperatureInput.ResetToDefault();
        hydraulicOilTemperatureInputGain.ResetToDefault();
        _hydraulicOilTemperatureGain.ResetToDefault();
        _hydraulicOilTemperatureOffset.ResetToDefault();
        _hydraulicOilTemperatureSensorMaximum.ResetToDefault();
        _hydraulicOilTemperatureSensorMinimum.ResetToDefault();

        _hydraulicOilPressureSignalType.ResetToDefault();
        _hydraulicOilPressureInput.ResetToDefault();
        hydraulicOilPressureInputGain.ResetToDefault();
        _hydraulicOilPressureGain.ResetToDefault();
        _hydraulicOilPressureOffset.ResetToDefault();
        _hydraulicOilPressureSensorMaximum.ResetToDefault();
        _hydraulicOilPressureSensorMinimum.ResetToDefault();

        // Bearing Oil Sensors
        _bearingOilLevelSignalType.ResetToDefault();
        _bearingOilLevelInput.ResetToDefault();
        bearingOilLevelInputGain.ResetToDefault();

        _bearingOilTemperatureSignalType.ResetToDefault();
        _bearingOilTemperatureInput.ResetToDefault();
        bearingOilTemperatureInputGain.ResetToDefault();
        _bearingOilTemperatureGain.ResetToDefault();
        _bearingOilTemperatureOffset.ResetToDefault();
        _bearingOilTemperatureSensorMaximum.ResetToDefault();
        _bearingOilTemperatureSensorMinimum.ResetToDefault();

        _bearingOilPressureSignalType.ResetToDefault();
        _bearingOilPressureInput.ResetToDefault();
        bearingOilPressureInputGain.ResetToDefault();

        // Jet Shaft
        shaftSpeedInputIsFitted.ResetToDefault();
        jetShaftFeatureCount.ResetToDefault();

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
        engineDisengageInputIsFitted.ResetToDefault();
        thrustVectorControlMethodIsEnabled.ResetToDefault();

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
        primaryThrottleCurrentBias.ResetToDefault();
        primaryThrottleInputImpedance.ResetToDefault();
        secondaryThrottleVoltageBias.ResetToDefault();
        secondaryThrottleCurrentBias.ResetToDefault();
        secondaryThrottleInputImpedance.ResetToDefault();

        // Propulsion-Line State Detection Parameters
        jetShaftSpeedThreshold.ResetToDefault();
        jetHydraulicOilPressureThreshold.ResetToDefault();
        checkEngineStateDelay.ResetToDefault();
        hydraulicPowerTimeThreshold.ResetToDefault();
        jetShaftFreewheelingDetectionShaftSpeed.ResetToDefault();
        jetShaftFreewheelingDetectionTime.ResetToDefault();

        // Gearbox Interface Parameters
        gearboxSimulatedFeedbackEngageTime.ResetToDefault();
        gearboxSimulatedFeedbackDisengageTime.ResetToDefault();
        throttleOutputEngageLimit.ResetToDefault();
        throttleOutputDisengageLimit.ResetToDefault();
        remoteDriveIdleThrottleJack.ResetToDefault();

        // Emergency Disengage Parameters
        engineDisengageInputSignalType.ResetToDefault();
        emergencyDisengageNeutralDelay.ResetToDefault();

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

        // Input Functions
        shiftInhibit1InputFunction.ResetToDefault();
        shiftInhibit1ActiveState.ResetToDefault();

        gearboxFeedback1InputFunction.ResetToDefault();
        gearboxFeedback1ActiveState.ResetToDefault();

        gearboxFeedback2InputFunction.ResetToDefault();
        gearboxFeedback2ActiveState.ResetToDefault();

        // Output Functions
        idleSwitchFunction.ResetToDefault();
        idleSwitchActiveState.ResetToDefault();
        idleSwitchPulseTime.ResetToDefault();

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

        // Axis Response
        _steeringAxisResponse.Reset();
        _reverseAxisResponse.Reset();

        // Hybrid Parameters
        idleRPM.ResetToDefault();
        idleElectricRPM.ResetToDefault();
        maximumElectricOnlyRPM.ResetToDefault();
        maximumDieselOnlyRPM.ResetToDefault();
        maximumRPM.ResetToDefault();
        throttleForIdenticalDieselAndElectricRPM.ResetToDefault();
        automaticEngineStartGiveUpTime.ResetToDefault();
        automaticEngineStopDelay.ResetToDefault();
        automaticEngineStartThrottleRampDelay.ResetToDefault();
        automaticEngineStartThrottleRampTime.ResetToDefault();
        automaticEngineStartStaggerDelay.ResetToDefault();
        requireFirstEngineStartByOperator.ResetToDefault();
        zeroThrustElectricStopDelay.ResetToDefault();
        minimumAutomaticDieselRPM.ResetToDefault();
        automaticDieselToElectricDelay.ResetToDefault();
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
        hybridTransitionGearChangeWaitTime.ResetToDefault();
        hybridTransitionAuxiliaryClutchChangeWaitTime.ResetToDefault();
        hybridTransitionUpdateOutputsGiveUpTime.ResetToDefault();
        atSpeedThrottleThreshold.ResetToDefault();
        internalCombustionIdleDeadband.ResetToDefault();
        allowHybridModeTransitionsAtSpeed.ResetToDefault();
        electricMachineCoupling.ForAll( [] ( auto& data ) { data.ResetToDefault(); } );
        shaftBrakeConfiguration.ForAll( [] ( auto& shaftBrakeConfiguration ) { shaftBrakeConfiguration.ResetToDefault(); } );
        generationPowerCurve.ResetToDefault();
        highSpeedBoostPowerCurve.ResetToDefault();
        allSpeedBoostPowerCurve.ResetToDefault();

        // Gearbox Control While Engine In Local
        remoteGearboxControlAvailableWhileEngineInLocal.ResetToDefault();
        backupGearboxControlAvailableWhileEngineInLocal.ResetToDefault();
        localGearboxControlAvailableWhileEngineInLocal.ResetToDefault();
    }
    NewParametersLoaded();
}


bool DEPRECATEDVesselControlParameters::ThrustVectorControlMethodIsEnabled()
{
    return thrustVectorControlMethodIsEnabled.Value();
}

bool DEPRECATEDVesselControlParameters::IsLockable()
{
    return isLockable.Value();
}

bool DEPRECATEDVesselControlParameters::IsExemptFromRegistration()
{
    return isExemptFromRegistration.Value();
}

bool DEPRECATEDVesselControlParameters::SDUBackupIsFitted()
{
    return sduBackupIsFitted.Value();
}

bool DEPRECATEDVesselControlParameters::FFSIsFitted()
{
    // PENDING: FiFi: Not support here yet.
    return false;
}

bool DEPRECATEDVesselControlParameters::DPIsFitted()
{
    // PENDING: DP: Not supported in AVXexpress - probably never will be (and if it ever is we'll most likely need DPIUs on the Ring Bus)
    return false;
}

bool DEPRECATEDVesselControlParameters::HybridBoostModeIsFitted()
{
    return hybridBoostModeIsAvailable.Value();
}

bool DEPRECATEDVesselControlParameters::HybridBoostModeRequiresButtonHold()
{
    return hybridBoostModeRequiresButtonHold.Value();
}

bool DEPRECATEDVesselControlParameters::HybridGenerationModeIsFitted()
{
    return hybridGenerationModeIsAvailable.Value();
}

bool DEPRECATEDVesselControlParameters::HybridAutomaticModeIsFitted()
{
    return hybridAutomaticModeIsFitted.Value();
}

bool DEPRECATEDVesselControlParameters::HybridPowerModeDependsOnBatterySOC()
{
    return hybridPowerModeDependsOnBatterySOC.Value();
}

bool PropulsionControlParameters::RolloverStateInputIsFitted()
{
    // NEVER fitted for CCU...
    return false;
}

HydraulicPowerDetectionMethod PropulsionControlParameters::HydraulicPowerDetectionMethod()
{
    return hydraulicPowerDetectionMethod.Value();
}


bool PropulsionControlParameters::GearboxInterfaceIsFitted()
{
    return gearboxInterfaceIsFitted.Value();
}


PercentageShort DEPRECATEDVesselControlParameters::APEngageLimit()
{
    return apEngageLimit.Value();
}

bool DEPRECATEDVesselControlParameters::AutopilotPreventsDP()
{
    // PENDING: DP: Not supported in AVXexpress - probably never will be (and if it ever is we'll most likely need DPIUs on the Ring Bus)
    return false;
}

ValidatedUInt8 DEPRECATEDVesselControlParameters::HelmWheelCurveId()
{
    return helmWheelCurveId.Value();
}

ValidatedUInt8 DEPRECATEDVesselControlParameters::HelmJoystickCurveId()
{
    return helmJoystickCurveId.Value();
}

ValidatedUInt8 DEPRECATEDVesselControlParameters::HelmTillerCurveId()
{
    return helmTillerCurveId.Value();
}

ValidatedUInt8 DEPRECATEDVesselControlParameters::SteeringJoystickCurveId()
{
    return steeringJoystickCurveId.Value();
}

bool DEPRECATEDVesselControlParameters::BucketAssistedSteeringOn()
{
    return bucketAssistedSteeringOn.Value();
}

PercentageShort DEPRECATEDVesselControlParameters::LeverWidth()
{
    return leverWidth.Value();
}

bool DEPRECATEDVesselControlParameters::CentreDemandAllocationIsCalculated()
{
    return centreDemandAllocationIsCalculated.Value();
}

bool DEPRECATEDVesselControlParameters::ForceEngineIdleOnEntryToRemoteBackup()
{
    return forceEngineIdleOnEntryToRemoteBackup.Value();
}

PercentageShort DEPRECATEDVesselControlParameters::CentreDemandAllocationBias()
{
    return centreDemandAllocationBias.Value();
}

PercentageUnipolar DEPRECATEDVesselControlParameters::CombinedLeverMaximumAsternThrottle()
{
    return combinedLeverMaximumAsternThrottle.Value();
}


HamJet::RTE::Collections::Span<const InputDemandPair*> DEPRECATEDVesselControlParameters::ThrottleLeverCurve()
{
    return throttleLeverCurve.Values();
}

PercentageShort CCUControlParameters::InitialMaximumSwayThrottle()
{
    return initialMaximumSwayThrottle.Value();
}

PercentageShort CCUControlParameters::InitialMaximumAheadThrottle()
{
    return initialMaximumAheadThrottle.Value();
}

PercentageShort CCUControlParameters::InitialMaximumAsternThrottle()
{
    return initialMaximumAsternThrottle.Value();
}

PercentageShort CCUControlParameters::InitialMaximumYawThrottle()
{
    return initialMaximumYawThrottle.Value();
}

PercentageShort DEPRECATEDVesselControlParameters::FullAheadDemand()
{
    return fullAheadDemand.Value();
}

SignalBipolar DEPRECATEDVesselControlParameters::ZeroInputDeadband()
{
    return zeroInputDeadband.Value();
}

AngleDegrees CCUControlParameters::InitialHelmCompensation()
{
    return initialSwayHeadingCompensation.Value();
}

PercentageShort CCUControlParameters::InitialSidewaysAheadDemand()
{
    return initialSwaySurgeCompensation.Value();
}

PercentageShort CCUControlParameters::InitialThreeAxisMaximumThrottle()
{
    return initialThreeAxisMaximumThrottle.Value();
}

PercentageShort DEPRECATEDVesselControlParameters::ThreeAxisIdleThrottleMaximum()
{
    return threeAxisIdleThrottleMaximum.Value();
}

PercentageShort DEPRECATEDVesselControlParameters::ThreeAxisFullThrottleMinimum()
{
    return threeAxisFullThrottleMinimum.Value();
}

bool DEPRECATEDVesselControlParameters::IlluminationOffIsAllowed()
{
    return illuminationOffIsAllowed.Value();
}

bool DEPRECATEDVesselControlParameters::NightVisionModeIsAllowed()
{
    return nightVisionModeIsAllowed.Value();
}

const JetOffset* DEPRECATEDVesselControlParameters::JetOffsets()
{
    return jetOffsets.Values();
}

PropulsionLineLocation DEPRECATEDVesselControlParameters::JetOffsetLocation( uint_fast8_t instance )
{
    return jetOffsetLocations.Value( instance );
}

JetOffset DEPRECATEDVesselControlParameters::JetOffset( PropulsionLineLocation location )
{
    for ( uint_fast8_t i = 0; i < CCUControl::Parameters().JetOffsetsCount; i++ )
    {
        if ( jetOffsetLocations.Value( i ) == location )
        {
            return jetOffsets.Value( i );
        }
    }
    return jetOffsets.DefaultValue();
}

TimeInterval DEPRECATEDVesselControlParameters::SettleTimeout()
{
    return settleTimeout.Value();
}

Velocity DEPRECATEDVesselControlParameters::SurgeStationaryLimit()
{
    return surgeStationaryLimit.Value();
}

Velocity DEPRECATEDVesselControlParameters::SwayStationaryLimit()
{
    return swayStationaryLimit.Value();
}

AngularVelocity DEPRECATEDVesselControlParameters::YawStationaryLimit()
{
    return yawStationaryLimit.Value();
}

bool DEPRECATEDVesselControlParameters::AdvancedControlsOnlyUseOuterPropulsionLines()
{
    return onlyUseOuterPropulsionLines.Value();
}

bool DEPRECATEDVesselControlParameters::AllowAdvancedControlsInElectricMode()
{
    return allowAdvancedControlsInElectricMode.Value();
}

TimeInterval DEPRECATEDVesselControlParameters::GearChangeWaitTime()
{
    return gearChangeWaitTime.Value();
}

PercentageBipolarShortish DEPRECATEDVesselControlParameters::AutoDriveReverseDuctThreshold()
{
    return autoDriveReverseDuctThreshold.Value();
}

PercentageShortFine DEPRECATEDVesselControlParameters::AutoDriveThrottleThreshold()
{
    return autoDriveThrottleThreshold.Value();
}

TimeInterval DEPRECATEDVesselControlParameters::AutomaticShaftEngagementTimeout()
{
    return automaticShaftEngagementTimeout.Value();
}

TimeInterval DEPRECATEDVesselControlParameters::ElectricShaftEngagementWaitTime()
{
    return electricShaftEngagementWaitTime.Value();
}

ElectricMachineCoupling DEPRECATEDVesselControlParameters::ElectricMachineCoupling( PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return ElectricMachineCoupling::NotFitted;
    }
    return electricMachineCoupling[location].Value();
}

ShaftBrakeConfiguration DEPRECATEDVesselControlParameters::ShaftBrakeConfiguration( HJTypes::PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return ShaftBrakeConfiguration::NotFitted;
    }
    return shaftBrakeConfiguration[location].Value();
}

TimeInterval DEPRECATEDVesselControlParameters::AutomaticShaftDisengagementDelay()
{
    // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
    // Return the same number for *ALL* P-Lines
    return automaticShaftDisengagementDelay.Value();
}


TimeIntervalVeryHigh DEPRECATEDVesselControlParameters::ShoreChargingChargePermissionExpiryTime()
{
    return shoreChargingChargePermissionExpiryTime.Value();
}

PercentageShort DEPRECATEDVesselControlParameters::MaximumIdleThrottleAdjustment()
{
    return maximumIdleThrottleAdjustment.Value();
}

PercentageShort DEPRECATEDVesselControlParameters::AdvancedControlIdleThrottleLimit()
{
    return advancedControlIdleThrottleLimit.Value();
}

PercentageShort DEPRECATEDVesselControlParameters::AdvancedControlIdleThrottleJack()
{
    return advancedControlIdleThrottleJack.Value();
}

PercentageUnipolar DEPRECATEDVesselControlParameters::FFSThrottleMaximum( PropulsionLineLocation location )
{
    // PENDING: FiFi: To-Do!!!
    return PercentageUnipolar::NotFitted;
}

RatioHighShort DEPRECATEDVesselControlParameters::FFSThrottleSensitivityFactor( PropulsionLineLocation location )
{
    // PENDING: FiFi: To-Do!!!
    return RatioHighShort::NotFitted;
}

bool DEPRECATEDVesselControlParameters::FiFiIsAllowedInThreeAxisControl()
{
    // PENDING: FiFi: To-Do!!!
    return false;
}

SignalType JetControlParameters::JetPositionSensingSignalType()
{
    return jetPositionSensingSignalType.Value();
}

bool JetControlParameters::JetPositionSensingPowerIs12V()
{
    return jetPositionSensingPowerIs12V.Value();
}

bool JetControlParameters::SteeringNozzleIsFitted()
{
    // ALWAYS fitted for CCU...
    return true;
}

bool JetControlParameters::ReverseDuctIsFitted()
{
    // ALWAYS fitted for CCU...
    return true;
}

Span<const SensorRatioHydraulicExtensionPair*> JetControlParameters::SteeringAxisResponse()
{
    return _steeringAxisResponse.Values();
}

Span<const SensorRatioHydraulicExtensionPair*> JetControlParameters::ReverseAxisResponse()
{
    return _reverseAxisResponse.Values();
}

Gain CCUControlParameters::HydraulicOilLevelInputGain()
{
    return hydraulicOilLevelInputGain.Value();
}

bool CCUControlParameters::HydraulicOilLevelPowerIs12V()
{
    return hydraulicOilLevelPowerIs12V.Value();
}

bool CCUControlParameters::HydraulicOilLevelEnablePullUp()
{
    return hydraulicOilLevelEnablePullUp.Value();
}

bool CCUControlParameters::HydraulicOilLevelEnablePullDown()
{
    return hydraulicOilLevelEnablePullDown.Value();
}

Gain CCUControlParameters::HydraulicOilTemperatureInputGain()
{
    return hydraulicOilTemperatureInputGain.Value();
}

bool CCUControlParameters::HydraulicOilTemperaturePowerIs12V()
{
    return hydraulicOilTemperaturePowerIs12V.Value();
}

bool CCUControlParameters::HydraulicOilTemperatureEnablePullUp()
{
    return hydraulicOilTemperatureEnablePullUp.Value();
}

bool CCUControlParameters::HydraulicOilTemperatureEnablePullDown()
{
    return hydraulicOilTemperatureEnablePullDown.Value();
}

Gain CCUControlParameters::HydraulicOilPressureInputGain()
{
    return hydraulicOilPressureInputGain.Value();
}

bool CCUControlParameters::HydraulicOilPressurePowerIs12V()
{
    return hydraulicOilPressurePowerIs12V.Value();
}

bool CCUControlParameters::HydraulicOilPressureEnablePullUp()
{
    return hydraulicOilPressureEnablePullUp.Value();
}

bool CCUControlParameters::HydraulicOilPressureEnablePullDown()
{
    return hydraulicOilPressureEnablePullDown.Value();
}

Gain CCUControlParameters::BearingOilLevelInputGain()
{
    return bearingOilLevelInputGain.Value();
}

bool CCUControlParameters::BearingOilLevelPowerIs12V()
{
    return bearingOilLevelPowerIs12V.Value();
}

bool CCUControlParameters::BearingOilLevelEnablePullUp()
{
    return bearingOilLevelEnablePullUp.Value();
}

bool CCUControlParameters::BearingOilLevelEnablePullDown()
{
    return bearingOilLevelEnablePullDown.Value();
}

Gain CCUControlParameters::BearingOilTemperatureInputGain()
{
    return bearingOilTemperatureInputGain.Value();
}

bool CCUControlParameters::BearingOilTemperaturePowerIs12V()
{
    return bearingOilTemperaturePowerIs12V.Value();
}

bool CCUControlParameters::BearingOilTemperatureEnablePullUp()
{
    return bearingOilTemperatureEnablePullUp.Value();
}

bool CCUControlParameters::BearingOilTemperatureEnablePullDown()
{
    return bearingOilTemperatureEnablePullDown.Value();
}

Gain CCUControlParameters::BearingOilPressureInputGain()
{
    return bearingOilPressureInputGain.Value();
}

bool CCUControlParameters::BearingOilPressurePowerIs12V()
{
    return bearingOilPressurePowerIs12V.Value();
}

bool CCUControlParameters::BearingOilPressureEnablePullUp()
{
    return bearingOilPressureEnablePullUp.Value();
}

bool CCUControlParameters::BearingOilPressureEnablePullDown()
{
    return bearingOilPressureEnablePullDown.Value();
}

bool CCUControlParameters::ShaftSpeedInputIsFitted()
{
    return shaftSpeedInputIsFitted.Value();
}

ValidatedUInt8 CCUControlParameters::JetShaftFeatureCount()
{
    return jetShaftFeatureCount.Value();
}

bool CCUControlParameters::ShaftSpeedPowerIs12V()
{
    return shaftSpeedPowerIs12V.Value();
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
    // No Local Control in CCU...
    return false;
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

bool PropulsionControlParameters::EngineDisengageInputIsFitted()
{
    return engineDisengageInputIsFitted.Value();
}

bool PropulsionControlParameters::ThrustVectorControlMethodIsEnabled()
{
    return thrustVectorControlMethodIsEnabled.Value();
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
    return primaryThrottleCurrentBias.Value();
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
    return secondaryThrottleCurrentBias.Value();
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
    // PENDING: Not implemented for CCU yet!
    return RatioHigh::NotFitted;
}

RPM PropulsionControlParameters::AuxiliaryClutchMinimumPTIEngageRPM()
{
    // PENDING: Not implemented for CCU yet!
    return RPM::NotFitted;
}

RPM PropulsionControlParameters::AuxiliaryClutchMaximumPTIEngageRPM()
{
    // PENDING: Not implemented for CCU yet!
    return RPM::NotFitted;
}

RPM PropulsionControlParameters::AuxiliaryClutchPTIEngageRPMTolerance()
{
    // PENDING: Not implemented for CCU yet!
    return RPM::NotFitted;
}

RPM PropulsionControlParameters::AuxiliaryClutchMinimumPTIDisengageRPM()
{
    // PENDING: Not implemented for CCU yet!
    return RPM::NotFitted;
}

RPM PropulsionControlParameters::AuxiliaryClutchMaximumPTIDisengageRPM()
{
    // PENDING: Not implemented for CCU yet!
    return RPM::NotFitted;
}

RPM PropulsionControlParameters::AuxiliaryClutchPTIDisengageRPMTolerance()
{
    // PENDING: Not implemented for CCU yet!
    return RPM::NotFitted;
}

TimeInterval PropulsionControlParameters::AuxiliaryClutchInhibitDurationAfterMainClutchEngagement()
{
    // PENDING: Not implemented for CCU yet!
    return TimeInterval::NotFitted;
}

TimeInterval PropulsionControlParameters::AutomaticShaftDisengagementDelay()
{
    // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
    // This one is for US specifically - Always return '0' if we're a Normal Jet Role...
    if ( !Utilities::IsBoostRole( Context::JetRole() ) )
    {
        return automaticShaftDisengagementDelay.DefaultValue();
    }
    return automaticShaftDisengagementDelay.Value();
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

TriggeringType PropulsionControlParameters::EngineDisengageInputSignalType()
{
    return engineDisengageInputSignalType.Value();
}

TriggeringType PropulsionControlParameters::RolloverStateInputSignalType()
{
    return TriggeringType::Invalid;
}

TimeInterval PropulsionControlParameters::EmergencyDisengageNeutralDelay()
{
    return emergencyDisengageNeutralDelay.Value();
}

Density PropulsionControlParameters::WaterDensity()
{
    return waterDensity.Value();
}

bool PropulsionControlParameters::ReverseDuctThrottleInhibitIsEnabled()
{
    return reverseDuctThrottleInhibitIsEnabled.Value();
}

RPM PropulsionControlParameters::InternalCombustionIdleRPMDeadband()
{
    return internalCombustionIdleDeadband.Value();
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

PercentageUnipolar PropulsionControlParameters::FullReverseStroke()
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

RatioUltraHighBipolar  PropulsionControlParameters::BucketCylinderSlope()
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
    return automaticEngineStartThrottleRampDelay.Value();
}

TimeInterval PropulsionControlParameters::AutomaticEngineStartThrottleRampTime()
{
    return automaticEngineStartThrottleRampTime.Value();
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
    return hybridTransitionAuxiliaryClutchChangeWaitTime.Value();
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

ShaftSpeedPowerPair PropulsionControlParameters::GenerationPowerCurve( uint_fast8_t instance )
{
    return generationPowerCurve.Value( instance );
}

const ShaftSpeedPowerPair* PropulsionControlParameters::HighSpeedBoostPowerCurve()
{
    return highSpeedBoostPowerCurve.Values();
}

ShaftSpeedPowerPair PropulsionControlParameters::HighSpeedBoostPowerCurve( uint_fast8_t instance )
{
    return highSpeedBoostPowerCurve.Value( instance );
}

const ShaftSpeedPowerPair* PropulsionControlParameters::AllSpeedBoostPowerCurve()
{
    return allSpeedBoostPowerCurve.Values();
}

ShaftSpeedPowerPair PropulsionControlParameters::AllSpeedBoostPowerCurve( uint_fast8_t instance )
{
    return allSpeedBoostPowerCurve.Value( instance );
}

bool PropulsionControlParameters::AllowHybridModeTransitionsAtSpeed()
{
    return allowHybridModeTransitionsAtSpeed.Value();
}

ElectricMachineCoupling PropulsionControlParameters::ElectricMachineCoupling()
{
    return DEPRECATEDVesselControlParameters::ElectricMachineCoupling( Context::PropulsionLineLocation() );
}

ShaftBrakeConfiguration PropulsionControlParameters::ShaftBrakeConfiguration()
{
    return DEPRECATEDVesselControlParameters::ShaftBrakeConfiguration( Context::PropulsionLineLocation() );
}

bool PropulsionControlParameters::GearboxBackflushIsFitted()
{
    return gearboxBackflushIsFitted.Value();
}

VesselPropulsionType PropulsionControlParameters::PropulsionType()
{
    return propulsionType.Value();
}

VesselPropulsionType DEPRECATEDVesselControlParameters::PropulsionType()
{
    return propulsionType.Value();
}

InputFunction PropulsionControlParameters::GearboxDriveFeedbackInputFunction()
{
    return InputFunction::NotFitted;
}

SwitchState PropulsionControlParameters::GearboxDriveFeedbackActiveState()
{
    return SwitchState::NotFitted;
}

InputFunction PropulsionControlParameters::GearboxNeutralFeedbackInputFunction()
{
    return InputFunction::NotFitted;
}

SwitchState PropulsionControlParameters::GearboxNeutralFeedbackActiveState()
{
    return SwitchState::NotFitted;
}

InputFunction PropulsionControlParameters::GearboxBackflushFeedbackInputFunction()
{
    return InputFunction::NotFitted;
}

SwitchState PropulsionControlParameters::GearboxBackflushFeedbackActiveState()
{
    return SwitchState::NotFitted;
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
    return InputFunction::NotFitted;
}

SwitchState PropulsionControlParameters::ShiftInhibit2ActiveState()
{
    return SwitchState::NotFitted;
}

InputFunction PropulsionControlParameters::GearboxFeedback1InputFunction()
{
    return gearboxFeedback1InputFunction.Value();
}

SwitchState PropulsionControlParameters::GearboxFeedback1ActiveState()
{
    return gearboxFeedback1ActiveState.Value();
}

InputFunction PropulsionControlParameters::GearboxFeedback2InputFunction()
{
    return gearboxFeedback2InputFunction.Value();
}

SwitchState PropulsionControlParameters::GearboxFeedback2ActiveState()
{
    return gearboxFeedback2ActiveState.Value();
}

OutputFunction PropulsionControlParameters::AuxiliaryRelay1OutputFunction()
{
    return OutputFunction::NotFitted;
}

SwitchState PropulsionControlParameters::AuxiliaryRelay1ActiveState()
{
    return SwitchState::NotFitted;
}

TimeIntervalVeryHigh PropulsionControlParameters::AuxiliaryRelay1PulseTime()
{
    return TimeIntervalVeryHigh::NotFitted;
}

OutputFunction PropulsionControlParameters::AuxiliaryRelay2OutputFunction()
{
    return OutputFunction::NotFitted;
}

SwitchState PropulsionControlParameters::AuxiliaryRelay2ActiveState()
{
    return SwitchState::NotFitted;
}

TimeIntervalVeryHigh PropulsionControlParameters::AuxiliaryRelay2PulseTime()
{
    return TimeIntervalVeryHigh::NotFitted;
}

OutputFunction PropulsionControlParameters::IdleSwitch1OutputFunction()
{
    return idleSwitchFunction.Value();
}

SwitchState PropulsionControlParameters::IdleSwitch1ActiveState()
{
    return idleSwitchActiveState.Value();
}

TimeIntervalVeryHigh PropulsionControlParameters::IdleSwitch1PulseTime()
{
    return idleSwitchPulseTime.Value();
}

OutputFunction PropulsionControlParameters::IdleSwitch2OutputFunction()
{
    return OutputFunction::NotFitted;
}

SwitchState PropulsionControlParameters::IdleSwitch2ActiveState()
{
    return SwitchState::NotFitted;
}

TimeIntervalVeryHigh PropulsionControlParameters::IdleSwitch2PulseTime()
{
    return TimeIntervalVeryHigh::NotFitted;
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

RPM PropulsionControlParameters::JetShaftFreewheelingDetectionShaftSpeed()
{
    return jetShaftFreewheelingDetectionShaftSpeed.Value();
}

TimeInterval PropulsionControlParameters::JetShaftFreewheelingDetectionTime()
{
    return jetShaftFreewheelingDetectionTime.Value();
}

RPM PropulsionControlParameters::ShaftBrakeShaftSpeedThreshold()
{
    // PENDING: Shaft Brake: Not implemented for CCU yet!
    return RPM::NotFitted;
}

TimeInterval PropulsionControlParameters::ShaftBrakeEngagementDelay()
{
    // PENDING: Shaft Brake: Not implemented for CCU yet!
    return TimeInterval::NotFitted;
}

TimeInterval PropulsionControlParameters::ShaftBrakeMonitorDelay()
{
    // PENDING: Shaft Brake: Not implemented for CCU yet!
    return TimeInterval::NotFitted;
}

TimeInterval PropulsionControlParameters::ShaftBrakeNeutralDelay()
{
    // PENDING: Shaft Brake: Not implemented for CCU yet!
    return TimeInterval::NotFitted;
}

bool PropulsionControlParameters::FFSIsFitted()
{
    // PENDING: FiFi: To-Do!!!
    return false;
}

PercentageUnipolar PropulsionControlParameters::FFSFixedThrottle()
{
    // PENDING: FiFi: NOT REQUIRED FOR PHASE 1!!! Hard-coded to 'Not Fitted'.
    return PercentageUnipolar::NotFitted;
}

PercentageUnipolar PropulsionControlParameters::FFSPumpStationThrottleMaximum()
{
    // PENDING: FiFi: To-Do!!!
    return PercentageUnipolar::NotFitted;
}

bool PropulsionControlParameters::FiFiTypeIsSharedEngine()
{
    // PENDING: FiFi: To-Do!!!
    return false;
}

TimeInterval PropulsionControlParameters::FiFiThrottleRampTime()
{
    // PENDING: FiFi: To-Do!!!
    return TimeInterval::NotFitted;
}

PercentageUnipolar PropulsionControlParameters::FiFiControlSetThrottleMaximum()
{
    return DEPRECATEDVesselControlParameters::FFSThrottleMaximum( Context::PropulsionLineLocation() );
}

ThrustLong PropulsionControlParameters::DPIMagnitudeLimit()
{
    // PENDING: DP: Not supported in AVXexpress
    return ThrustLong::NotFitted;
}

Signal PropulsionControlParameters::DPIMagnitudeThresholdToFeedbackDemandedAzimuth()
{
    // PENDING: DP: Not supported in AVXexpress
    return Signal::NotFitted;
}

LinearThrottle PropulsionControlParameters::DPIIdleThrottleJack()
{
    // PENDING: DP: Not supported in AVXexpress
    return LinearThrottle{ PercentageUnipolar::NotFitted };
}
