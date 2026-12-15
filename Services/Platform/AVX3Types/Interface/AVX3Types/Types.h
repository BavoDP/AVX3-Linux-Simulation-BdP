/// Protocol level AVX3Types data-types definition, version 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/AVX3Types/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>
#include "HJTypes/Types.h"

// Defines

// Types

namespace HamJet::Types::AVX3Types
{
    // Enums

    // State of an Alert.
    enum class AlertState : uint8_t
    {
        // 0x0
        Inactive = 0,
        Active,
        ActiveSilenced,
    };

    const char* ToString(AlertState myAlertState, bool abbreviated = false);
    AlertState StringTo(const char* pinput, HamJet::Types::AVX3Types::AlertState fallback);
    static constexpr uint8_t AlertStateWidth = 2;

    // The Identity Number of a Notification
    enum class DEPRECATEDNotificationID : uint8_t
    {
        // 0x0
        None = 0,
        DynamicAutopilotAlign,
        DynamicControlSetAlign,
        DynamicZeroSpeedIdleAlign,
        DynamicReduceThrottles,
        DynamicThrottleShutdown,
        ConfirmAndInstructToDeactivateBackup,
        ConfirmAndInstructToEngageAutopilot,
        ConfirmTransferSuccess,
        ConfirmAutopilotEngaged,
        ConfirmBackflushEngaged,
        WarnTransferDenied,
        WarnGearShiftInhibited,
        WarnThrottleShutdown,
        WarnAutopilotEngaged,
        WarnAutopilotDisengaged,
        WarnAutopilotEngagementDenied,
        WarnAutopilotEngagementDeniedAlignment,
        WarnBackflushThrottleTooHigh,
        WarnBackflushEngagedTooLong,
        WarnSystemRedundancyLost,
        WarnPropulsionSystemRedundancyLost,
        WarnControlStationRedundancyLost,
        WarnDisplayAcknowledgeInputFault,
        WarnEmergencyAllJetsDisengaged,
        WarnNetworkError,
        AlarmBackupOnOffInputFault,
        AlarmBackupThrottleInputFault,
        AlarmBackupGearboxInputFault,
        AlarmBackupSteeringInputFault,
        AlarmBackupReverseInputFault,
        AlarmBackupInputSomeLost,
        AlarmBackupInputAllLost,
        AlarmBackupLampControlFault,
        AlarmRemoteTakeControlInputFault,
        AlarmRemoteThrottleInputFault,
        AlarmRemoteGearboxInputFault,
        AlarmRemoteSteeringInputFault,
        AlarmRemoteReverseInputFault,
        AlarmRemoteThrottleDemandLost,
        AlarmRemoteGearboxDemandLost,
        AlarmRemoteSteeringDemandLost,
        AlarmRemoteReverseDemandLost,
        AlarmRemoteLampControlFault,
        AlarmDisplayNavigationInputFault,
        AlarmDisplayLampControlFault,
        AlarmDisplaySounderControlFault,
        AlarmJetSteeringControlFault,
        AlarmJetReverseControlFault,
        AlarmThrottleFeedbackFault,
        AlarmGearboxFeedbackFault,
        AlarmJetSteeringFeedbackFault,
        AlarmJetReverseFeedbackFault,
        AlarmThrottleControl,
        AlarmGearboxControl,
        AlarmGearboxUncommandedChange,
        AlarmRemoteHelmLost,
        AlarmRemoteReverseLeverLost,
        AlarmRemoteThrottleLeverLost,
        AlarmRemoteControlStationLost,
        AlarmJetControlLost,
        AlarmPropulsionSystemLost,
        AlarmDisplayLeaderLost,
        DEPRECATEDAlarmRemotePowerFaultAtStation,
        DEPRECATEDAlarmRemotePowerFault,
        DEPRECATEDAlarmPropulsionSystemPowerFault,
        AlarmControlSystemPowerFault,
        AlarmHydraulicOilLevelLow,
        AlarmHydraulicOilTempHigh,
        AlarmHydraulicSensorLost,
        AlarmJetFreewheeling,
        AlarmShaftRPMSensorLost,
        AlarmEngineRPMSensorLost,
        AlarmEngineTempHigh,
        AlarmBackupActivated,
        AlarmAutopilotControlError,
        AlarmSystemBindingError,
        AlarmPropulsionBindingError,
        AlarmSystemRedundancyLost,
        // This is required for compatibility with Release 1 systems
        DEPRECATEDRelease1NotificationIDCount,
        // This is the ID of a special Notification to show when the NotificationID is unrecognised
        AlarmUnknownNotification,
        TooManyNotifications,
        WarnNoRemoteControlSetInControl,
        AlarmJetShaftNotRotating,
        GuideToRecentreController,
        AlarmRemoteVirtualAnchorInputFault,
        AlarmRemoteStationKeepingInputFault,
        AlarmRemoteMouseBoatButtonError,
        WarnControlModeAndActionActivated,
        WarnControlModeAndActionDeactivated,
        WarnControlModeAndActionChangeDenied,
        DEPRECATEDWarnJETanchorSetPointApplied,
        AlarmJETanchorFault,
        AlarmJETanchorPoorGPSQuality,
        WarnJETanchorNoDifferentialGPS,
        AlarmJETanchorMaximumThrust,
        WarnJETanchorMaximumThrust,
        AlarmJETanchorCannotHoldPosition,
        WarnJETanchorCannotHoldPosition,
        AlarmJETanchorCannotHoldHeading,
        WarnJETanchorCannotHoldHeading,
        WarnVirtualAnchorSwing,
        WarnJETanchorFunctionNotAvailable,
        WarnTransferDeniedNeedsUnlock,
        WarnControlTransferLocked,
        WarnControlTransferUnlocked,
        AlarmHydraulicOilPressureLow,
        AlarmHydraulicOilPressureHigh,
        AlarmBearingOilLevelLow,
        AlarmBearingOilTempHigh,
        AlarmBearingOilPressureCritical,
        AlarmBearingOilSensorLost,
        AlarmRemoteCombinedInputFault,
        ConfirmCheckBackupControl,
        WarnEngineStartInhibited,
        AlarmDisallowedGPSSoftwareVersion,
        AlarmLocalActivated,
        AlarmDisplayLost,
        AlarmLocalOnOffInputFault,
        AlarmLocalThrottleInputFault,
        AlarmLocalGearboxInputFault,
        AlarmLocalSteeringInputFault,
        AlarmLocalReverseInputFault,
        AlarmLocalNavigationInputFault,
        AlarmLocalAlarmSilenceInputFault,
        AlarmLocalDisplayControlFault,
        AlarmLocalInputLost,
        AlarmInterlocksOverridden,
        WarnSystemTimeNotSet,
        AlarmVoyageDataRecorderInterfaceFault,
        ConfirmRegistrationRequired,
        ConfirmAndInstructToDeactivateLocal,
        ConfirmAndInstructPropulsionLinesNotRemoteControllable,
        ConfirmAndInstructBackupPrecludedByLocal,
        AlarmJETanchorPrecludedFault,
        AlarmHandHeldRemoteDisconnected,
        AlarmSystemConstraintsExceeded,
        AlarmFailsafeDisconnected,
        AlarmEngineLocalControlActive,
        WarnPropulsionLineNetworkError,
        AlarmJETlinkAddressClaimFailure,
        AlarmJETlinkDemandTimeout,
        AlarmRemoteBackupActivated,
        AlarmCannotControlHeadingAndVelocity,
        AlarmElectricMachineControl,
        AlarmElectricMachineFeedback,
        AlarmBatteryStatusLost,
        WarnElectricMachineForcedNeutral,
        AlarmBatteryControllerComms,
        AlarmElectricalControlSystemComms,
        AlarmACIsolatorsOpen,
        AlarmBatteryCellTemperatureCriticallyHigh,
        AlarmBatteryCellTemperatureLow,
        AlarmBatteryCellVoltageHigh,
        AlarmBatteryControllerFault,
        AlarmBatteryConverterComms,
        AlarmBatteryConverterCooling,
        AlarmBatteryConverterCurrentHigh,
        AlarmBatteryConverterEmergencyStop,
        AlarmBatteryConverterFault,
        AlarmBatteryConverterLocalControl,
        AlarmBatteryConverterTemperatureHigh,
        AlarmBatteryConverterVoltageHigh,
        AlarmBatteryCooling,
        AlarmBatteryCurrentHigh,
        AlarmBatteryEmergencyStop,
        AlarmBatteryFault,
        AlarmBatteryFilterCoilPackTemperatureHigh,
        AlarmBatteryFuse,
        AlarmBatteryInterlocked,
        AlarmBatteryLocalControl,
        AlarmBatteryLowStateOfCharge,
        AlarmBatteryMaintenanceChargeNeeded,
        AlarmBatterySpaceDoorOpen,
        AlarmBatterySpaceFireDetected,
        AlarmBatterySpaceFireDetection,
        AlarmBatterySpaceGasDetected,
        AlarmBatterySpaceGasDetection,
        AlarmBatterySpaceAmbientTemperatureHigh,
        AlarmBatteryTemperatureHigh,
        AlarmBatteryTemperatureLow,
        AlarmBatteryVoltageHigh,
        AlarmBatteryVoltageLow,
        AlarmCoolerFuse,
        AlarmDCLinkFault,
        AlarmDCLinkVoltageHigh,
        AlarmDCLinkVoltageLow,
        AlarmDCLinkVoltageMeasurement,
        AlarmElectricMachineFault,
        AlarmElectricMachineTemperatureHigh,
        AlarmElectricMachineTemperatureSensor,
        AlarmElectricPropulsionCooling,
        AlarmElectricalControlSystemFault,
        AlarmElectricalSystem24VSupplyRedundancy,
        AlarmPropulsionInverterComms,
        AlarmPropulsionInverterCurrentHigh,
        AlarmPropulsionInverterEmergencyStop,
        AlarmPropulsionInverterFault,
        AlarmPropulsionInverterFuse,
        AlarmPropulsionInverterLocalControl,
        AlarmPropulsionInverterPowerLimit,
        AlarmPropulsionInverterTemperatureHigh,
        AlarmPropulsionInverterVoltageHigh,
        AlarmPropulsionInverterDCLinkVoltageLow,
        WarnBatteryConverterTemperatureHigh,
        WarnBatteryCurrentHigh,
        WarnBatteryFilterCoilPackTemperatureHigh,
        WarnBatteryTemperatureHigh,
        WarnBatteryVoltageLow,
        WarnDCLinkVoltageHigh,
        WarnDCLinkVoltageLow,
        WarnElectricMachineTemperatureHigh,
        WarnPropulsionInverterTemperatureHigh,
        WarnHybridTransitionFailedToEngageGearbox,
        WarnHybridTransitionFailedToDisengageGearbox,
        WarnBackflushUnavailable,
        WarnTransferDeniedNeedsNeutralIdle,
        WarnTransferDeniedNeedsNeutralCentredController,
        WarnGearboxControlUnavailableNotInRemote,
        WarnGearboxControlUnavailableEngineInLocal,
        WarnGearboxControlUnavailableNotInDiesel,
        WarnHybridTransitionFailedToEngageAuxiliaryClutch,
        WarnHybridTransitionFailedToDisengageAuxiliaryClutch,
        AlarmAuxiliaryClutchUncommandedChange,
        AlarmInternalCombustionAndElectricMachineRPMControlConflict,
        AlarmExternalHybridFeedbackLost,
        WarnBowThrusterActivated,
        WarnBowThrusterDeactivated,
        WarnBowThrusterActivationDenied,
        WarnBowThrusterOperationPausedForRecovery,
        AlarmBowThrusterHydraulicOilPressureTooLow,
        AlarmBowThrusterHydraulicOilPressureTooHigh,
        AlarmBowThrusterHydraulicOilLevelTooLow,
        AlarmBowThrusterHydraulicSensorLost,
        AlarmBowThrusterHydraulicOilTemperatureTooHigh,
        AlarmBowThrusterFaultInputActive,
        AlarmBowThrusterNotDeployed,
        AlarmBowThrusterDeployed,
        AlarmBowThrusterActive,
        AlarmBowThrusterPortSolenoidCurrentFault,
        AlarmBowThrusterStarboardSolenoidCurrentFault,
        AlarmBowThrusterRPMFollowUpFault,
        AlarmBowThrusterRPMSensorLost,
        WarnBowThrusterRecoveryCompleted,
        AlarmElectricMachineLocalControlActive,
        WarnGearboxControlUnavailableElectricMachineInLocal,
        WarnDriveEngagementInhibited,
        WarnDriveDisengagementInhibited,
        WarnShaftBrakeActivated,
        WarnShaftBrakeInhibited,
        AlarmShaftBrakeEngagedFault,
        AlarmShaftBrakeFollowupFault,
        AlarmShaftBrakeFailure,
        AlarmShaftBrakeOutputFault,
        // This includes None and DEPRECATED, so the count of real Notifications is 2 fewer than this
        NotificationIDCount,
    };

    const char* ToString(DEPRECATEDNotificationID myDEPRECATEDNotificationID, bool abbreviated = false);
    DEPRECATEDNotificationID StringTo(const char* pinput, HamJet::Types::AVX3Types::DEPRECATEDNotificationID fallback);
    static constexpr uint8_t DEPRECATEDNotificationIDWidth = 8;

    // The Identity Number of a Notification
    enum class NotificationID : uint16_t
    {
        // 0x0
        None = 0,
        DynamicAutopilotAlign,
        DynamicControlSetAlign,
        DynamicZeroSpeedIdleAlign,
        DynamicReduceThrottles,
        DynamicThrottleShutdown,
        ConfirmAndInstructToDeactivateBackup,
        ConfirmAndInstructToEngageAutopilot,
        ConfirmTransferSuccess,
        ConfirmAutopilotEngaged,
        ConfirmBackflushEngaged,
        WarnTransferDenied,
        WarnGearShiftInhibited,
        WarnThrottleShutdown,
        WarnAutopilotEngaged,
        WarnAutopilotDisengaged,
        WarnAutopilotEngagementDenied,
        WarnAutopilotEngagementDeniedAlignment,
        WarnBackflushThrottleTooHigh,
        WarnBackflushEngagedTooLong,
        WarnSystemRedundancyLost,
        WarnPropulsionSystemRedundancyLost,
        WarnControlStationRedundancyLost,
        WarnDisplayAcknowledgeInputFault,
        WarnEmergencyAllJetsDisengaged,
        WarnNetworkError,
        AlarmBackupOnOffInputFault,
        AlarmBackupThrottleInputFault,
        AlarmBackupGearboxInputFault,
        AlarmBackupSteeringInputFault,
        AlarmBackupReverseInputFault,
        AlarmBackupInputSomeLost,
        AlarmBackupInputAllLost,
        AlarmBackupLampControlFault,
        AlarmRemoteTakeControlInputFault,
        AlarmRemoteThrottleInputFault,
        AlarmRemoteGearboxInputFault,
        AlarmRemoteSteeringInputFault,
        AlarmRemoteReverseInputFault,
        AlarmRemoteThrottleDemandLost,
        AlarmRemoteGearboxDemandLost,
        AlarmRemoteSteeringDemandLost,
        AlarmRemoteReverseDemandLost,
        AlarmRemoteLampControlFault,
        AlarmDisplayNavigationInputFault,
        AlarmDisplayLampControlFault,
        AlarmDisplaySounderControlFault,
        AlarmJetSteeringControlFault,
        AlarmJetReverseControlFault,
        AlarmThrottleFeedbackFault,
        AlarmGearboxFeedbackFault,
        AlarmJetSteeringFeedbackFault,
        AlarmJetReverseFeedbackFault,
        AlarmThrottleControl,
        AlarmGearboxControl,
        AlarmGearboxUncommandedChange,
        AlarmRemoteHelmLost,
        AlarmRemoteReverseLeverLost,
        AlarmRemoteThrottleLeverLost,
        AlarmRemoteControlStationLost,
        AlarmJetControlLost,
        AlarmPropulsionSystemLost,
        AlarmDisplayLeaderLost,
        DEPRECATEDAlarmRemotePowerFaultAtStation,
        DEPRECATEDAlarmRemotePowerFault,
        DEPRECATEDAlarmPropulsionSystemPowerFault,
        AlarmControlSystemPowerFault,
        AlarmHydraulicOilLevelLow,
        AlarmHydraulicOilTempHigh,
        AlarmHydraulicSensorLost,
        AlarmJetFreewheeling,
        AlarmShaftRPMSensorLost,
        AlarmEngineRPMSensorLost,
        AlarmEngineTempHigh,
        AlarmBackupActivated,
        AlarmAutopilotControlError,
        AlarmSystemBindingError,
        AlarmPropulsionBindingError,
        AlarmSystemRedundancyLost,
        // This is required for compatibility with Release 1 systems
        DEPRECATEDRelease1NotificationIDCount,
        // This is the ID of a special Notification to show when the NotificationID is unrecognised
        AlarmUnknownNotification,
        TooManyNotifications,
        WarnNoRemoteControlSetInControl,
        AlarmJetShaftNotRotating,
        GuideToRecentreController,
        AlarmRemoteVirtualAnchorInputFault,
        AlarmRemoteStationKeepingInputFault,
        AlarmRemoteMouseBoatButtonError,
        WarnControlModeAndActionActivated,
        WarnControlModeAndActionDeactivated,
        WarnControlModeAndActionChangeDenied,
        DEPRECATEDWarnJETanchorSetPointApplied,
        AlarmJETanchorFault,
        AlarmJETanchorPoorGPSQuality,
        WarnJETanchorNoDifferentialGPS,
        AlarmJETanchorMaximumThrust,
        WarnJETanchorMaximumThrust,
        AlarmJETanchorCannotHoldPosition,
        WarnJETanchorCannotHoldPosition,
        AlarmJETanchorCannotHoldHeading,
        WarnJETanchorCannotHoldHeading,
        WarnVirtualAnchorSwing,
        WarnJETanchorFunctionNotAvailable,
        WarnTransferDeniedNeedsUnlock,
        WarnControlTransferLocked,
        WarnControlTransferUnlocked,
        AlarmHydraulicOilPressureLow,
        AlarmHydraulicOilPressureHigh,
        AlarmBearingOilLevelLow,
        AlarmBearingOilTempHigh,
        AlarmBearingOilPressureCritical,
        AlarmBearingOilSensorLost,
        AlarmRemoteCombinedInputFault,
        ConfirmCheckBackupControl,
        WarnEngineStartInhibited,
        AlarmDisallowedGPSSoftwareVersion,
        AlarmLocalActivated,
        AlarmDisplayLost,
        AlarmLocalOnOffInputFault,
        AlarmLocalThrottleInputFault,
        AlarmLocalGearboxInputFault,
        AlarmLocalSteeringInputFault,
        AlarmLocalReverseInputFault,
        AlarmLocalNavigationInputFault,
        AlarmLocalAlarmSilenceInputFault,
        AlarmLocalDisplayControlFault,
        AlarmLocalInputLost,
        AlarmInterlocksOverridden,
        WarnSystemTimeNotSet,
        AlarmVoyageDataRecorderInterfaceFault,
        ConfirmRegistrationRequired,
        ConfirmAndInstructToDeactivateLocal,
        ConfirmAndInstructPropulsionLinesNotRemoteControllable,
        ConfirmAndInstructBackupPrecludedByLocal,
        AlarmJETanchorPrecludedFault,
        AlarmHandHeldRemoteDisconnected,
        AlarmSystemConstraintsExceeded,
        AlarmFailsafeDisconnected,
        AlarmEngineLocalControlActive,
        WarnPropulsionLineNetworkError,
        AlarmJETlinkAddressClaimFailure,
        AlarmJETlinkDemandTimeout,
        AlarmRemoteBackupActivated,
        AlarmCannotControlHeadingAndVelocity,
        AlarmElectricMachineControl,
        AlarmElectricMachineFeedback,
        AlarmBatteryStatusLost,
        WarnElectricMachineForcedNeutral,
        AlarmBatteryControllerComms,
        AlarmElectricalControlSystemComms,
        AlarmACIsolatorsOpen,
        AlarmBatteryCellTemperatureCriticallyHigh,
        AlarmBatteryCellTemperatureLow,
        AlarmBatteryCellVoltageHigh,
        AlarmBatteryControllerFault,
        AlarmBatteryConverterComms,
        AlarmBatteryConverterCooling,
        AlarmBatteryConverterCurrentHigh,
        AlarmBatteryConverterEmergencyStop,
        AlarmBatteryConverterFault,
        AlarmBatteryConverterLocalControl,
        AlarmBatteryConverterTemperatureHigh,
        AlarmBatteryConverterVoltageHigh,
        AlarmBatteryCooling,
        AlarmBatteryCurrentHigh,
        AlarmBatteryEmergencyStop,
        AlarmBatteryFault,
        AlarmBatteryFilterCoilPackTemperatureHigh,
        AlarmBatteryFuse,
        AlarmBatteryInterlocked,
        AlarmBatteryLocalControl,
        AlarmBatteryLowStateOfCharge,
        AlarmBatteryMaintenanceChargeNeeded,
        AlarmBatterySpaceDoorOpen,
        AlarmBatterySpaceFireDetected,
        AlarmBatterySpaceFireDetection,
        AlarmBatterySpaceGasDetected,
        AlarmBatterySpaceGasDetection,
        AlarmBatterySpaceAmbientTemperatureHigh,
        AlarmBatteryTemperatureHigh,
        AlarmBatteryTemperatureLow,
        AlarmBatteryVoltageHigh,
        AlarmBatteryVoltageLow,
        AlarmCoolerFuse,
        AlarmDCLinkFault,
        AlarmDCLinkVoltageHigh,
        AlarmDCLinkVoltageLow,
        AlarmDCLinkVoltageMeasurement,
        AlarmElectricMachineFault,
        AlarmElectricMachineTemperatureHigh,
        AlarmElectricMachineTemperatureSensor,
        AlarmElectricPropulsionCooling,
        AlarmElectricalControlSystemFault,
        AlarmElectricalSystem24VSupplyRedundancy,
        AlarmPropulsionInverterComms,
        AlarmPropulsionInverterCurrentHigh,
        AlarmPropulsionInverterEmergencyStop,
        AlarmPropulsionInverterFault,
        AlarmPropulsionInverterFuse,
        AlarmPropulsionInverterLocalControl,
        AlarmPropulsionInverterPowerLimit,
        AlarmPropulsionInverterTemperatureHigh,
        AlarmPropulsionInverterVoltageHigh,
        AlarmPropulsionInverterDCLinkVoltageLow,
        WarnBatteryConverterTemperatureHigh,
        WarnBatteryCurrentHigh,
        WarnBatteryFilterCoilPackTemperatureHigh,
        WarnBatteryTemperatureHigh,
        WarnBatteryVoltageLow,
        WarnDCLinkVoltageHigh,
        WarnDCLinkVoltageLow,
        WarnElectricMachineTemperatureHigh,
        WarnPropulsionInverterTemperatureHigh,
        WarnHybridTransitionFailedToEngageGearbox,
        WarnHybridTransitionFailedToDisengageGearbox,
        WarnBackflushUnavailable,
        WarnTransferDeniedNeedsNeutralIdle,
        WarnTransferDeniedNeedsNeutralCentredController,
        WarnGearboxControlUnavailableNotInRemote,
        WarnGearboxControlUnavailableEngineInLocal,
        WarnGearboxControlUnavailableNotInDiesel,
        WarnHybridTransitionFailedToEngageAuxiliaryClutch,
        WarnHybridTransitionFailedToDisengageAuxiliaryClutch,
        AlarmAuxiliaryClutchUncommandedChange,
        AlarmInternalCombustionAndElectricMachineRPMControlConflict,
        AlarmExternalHybridFeedbackLost,
        WarnBowThrusterActivated,
        WarnBowThrusterDeactivated,
        WarnBowThrusterActivationDenied,
        WarnBowThrusterOperationPausedForRecovery,
        AlarmBowThrusterHydraulicOilPressureTooLow,
        AlarmBowThrusterHydraulicOilPressureTooHigh,
        AlarmBowThrusterHydraulicOilLevelTooLow,
        AlarmBowThrusterHydraulicSensorLost,
        AlarmBowThrusterHydraulicOilTemperatureTooHigh,
        AlarmBowThrusterFaultInputActive,
        AlarmBowThrusterNotDeployed,
        AlarmBowThrusterDeployed,
        AlarmBowThrusterActive,
        AlarmBowThrusterPortSolenoidCurrentFault,
        AlarmBowThrusterStarboardSolenoidCurrentFault,
        AlarmBowThrusterRPMFollowUpFault,
        AlarmBowThrusterRPMSensorLost,
        WarnBowThrusterRecoveryCompleted,
        AlarmElectricMachineLocalControlActive,
        WarnGearboxControlUnavailableElectricMachineInLocal,
        WarnDriveEngagementInhibited,
        WarnDriveDisengagementInhibited,
        WarnShaftBrakeActivated,
        WarnShaftBrakeInhibited,
        AlarmShaftBrakeEngagedFault,
        AlarmShaftBrakeFollowupFault,
        AlarmShaftBrakeFailure,
        AlarmShaftBrakeOutputFault,
        WarnAutomaticGearboxActivationDenied,
        WarnGearChangeDenied,
        AlarmJETfighterOnOffInputFault,
        AlarmJETfighterThrottleIdleInputFault,
        AlarmJETfighterThrottleInputFault,
        WarnJETfighterPriming,
        WarnJETfighterActive,
        WarnJETfighterPumpStationActive,
        WarnJETfighterDeactivated,
        WarnJETfighterDeniedOperatingPosition,
        WarnJETfighterDeniedThrottleTooHigh,
        WarnJETfighterDeniedGearboxEngaged,
        WarnJETfighterDeniedCriteriaNotMet,
        WarnJETfighterDeniedThreeAxisInControl,
        WarnJETfighterExternalFaultInput,
        AlarmJETfighterExternalThrottleDemandTooLow,
        AlarmJETfighterExternalThrottleDemandTooHigh,
        AlarmJETfighterPumpClutchActive,
        AlarmJETfighterGearboxRatioControlFault,
        AlarmPropulsionLineExtendedIOFault,
        AlarmElectricMachineInterfaceFaultPropulsionUnavailable,
        AlarmElectricMachineInterfaceFaultHybridUnavailable,
        AlarmElectricMachineControlCommsPropulsionUnavailable,
        AlarmElectricMachineControlCommsHybridUnavailable,
        WarnGearboxControlUnavailableShaftBrakeEngaged,
        WarnGearboxControlUnavailableNoElectricMachineControl,
        WarnDPxActivated,
        ConfirmDPDeactivated,
        ConfirmDPxDeniedByLocal,
        ConfirmDPxDeniedByBackup,
        ConfirmDPxDeniedByRemoteOverride,
        ConfirmDPxDeniedByDirect1,
        ConfirmDPxDeniedByDirect2,
        AlarmDPxDeniedEmergencyDisengage,
        AlarmDPxDeniedEngineLocal,
        AlarmDPxDeniedGearboxNotInDrive,
        AlarmDPxDeniedNoGearboxControl,
        AlarmDPxDeniedNoEngineControl,
        AlarmDPxDeniedNoJetControl,
        AlarmDPxDeniedInvalidDemand,
        AlarmNoDPxControl,
        AlarmExternalDisplayPowerRedundancyLost,
        AlarmEHDUCommunicationsFromAVXLost,
        AlarmEHDUPropulsionCommunicationsFromAVXLost,
        AlarmEHDUXCICommunicationsFromAVXLost,
        AlarmLostElectricalSystemInterface,
        AlarmLostElectricalSystemInterfaceRedundancy,
        AlarmBatteryControllerRedundancy,
        AlarmElectricalControlSystemRedundancy,
        AlarmGeneratorEngineFault,
        AlarmGeneratorEngineEmergencyStopActivated,
        WarnGeneratorElectricMachineTemperatureTooHigh,
        AlarmGeneratorElectricMachineTemperatureTooHigh,
        AlarmGeneratorElectricMachineTemperatureSensor,
        AlarmGeneratorInverterFault,
        AlarmGeneratorInverterEmergencyStopActivated,
        AlarmGeneratorInverterCommsFault,
        WarnGeneratorInverterTemperatureTooHigh,
        AlarmGeneratorInverterTemperatureTooHigh,
        AlarmGeneratorInverterPowerLimit,
        AlarmGeneratorInverterResolverFault,
        AlarmGeneratorInverterEarthFault,
        AlarmGeneratorInverterLocalControlComms,
        WarnElectricMachineBearingTemperatureHigh,
        AlarmElectricMachineBearingTemperatureHigh,
        WarnElectricMachineWindingTemperatureHigh,
        AlarmElectricMachineWindingTemperatureHigh,
        AlarmPropulsionInverterResolverFault,
        AlarmPropulsionInverterEarthFault,
        AlarmPropulsionInverterLocalControlComms,
        WarnHouseLoadFilterTemperatureHigh,
        WarnHouseLoadTransformerTemperatureHigh,
        AlarmHouseLoadTemperatureSensor,
        AlarmHouseLoadFilterTemperatureHigh,
        AlarmHouseLoadTransformerTemperatureHigh,
        AlarmHouseLoadInverterFault,
        AlarmHouseLoadInverterLocalControl,
        AlarmHouseLoadInverterDCLinkVoltageLow,
        AlarmHouseLoadInverterTemperatureHigh,
        AlarmHouseLoadInverterEmergencyStop,
        AlarmHouseLoadInverterComms,
        AlarmHouseLoadInverterPowerLimit,
        AlarmHouseLoadInverterLocalControlComms,
        WarnHouseLoadInverterTemperatureHigh,
        AlarmBatteryFilterCoilPackTemperatureSensor,
        AlarmElectricalControlSystemToBatteryStringControllerComms,
        AlarmElectricPropulsion24VSupplyRedundancy,
        AlarmBatteryConverter24VSupplyRedundancy,
        AlarmDCLink24VSupplyRedundancy,
        AlarmBatteryCellTemperatureHigh,
        WarnBatteryCellVoltageHigh,
        WarnBatteryCellVoltageLow,
        AlarmBatteryCellVoltageLow,
        AlarmBatterySafetyShutdown,
        AlarmBatteryGroundFault,
        AlarmBatteryContactorFault,
        AlarmBatteryLowTemperatureChargeCurrentHigh,
        WarnBatteryInternalComms,
        AlarmBatteryCoolantLeak,
        AlarmBatteryCoolantTemperatureHigh,
        AlarmBatteryCoolantTemperatureSensor,
        AlarmExternalElectricAndHybridInputFault,
        AlarmElectricalSystemModeControlFault,
        AlarmGeneratorStartedUnexpectedly,
        AlarmBatteryHVILFault,
        WarnBatteryInternalCommsRedundancy,
        WarnBatteryServiceRequired,
        WarnBatteryPreChargeFailed,
        AlarmBatteryControllerCommsRedundancy,
        WarnDCLinkTemperatureHigh,
        AlarmDCLinkTemperatureHigh,
        AlarmElectricalControlSystemHardwareFault,
        AlarmGeneratorInverter24VSupplyRedundancy,
        AlarmHouseLoadInverter24VSupplyRedundancy,
        AlarmPropulsionInverterEmergencyStopInput,
        WarnElectricalControlSystemHardwareFault,
        AlarmGeneratorEngineStartFailed,
        WarnGeneratorEngineNoLongerReady,
        AlarmGeneratorEngineNoLongerReady,
        AlarmGeneratorEmergencyStart,
        WarnGeneratorEngineFault,
        AlarmShoreChargingSequenceFailed,
        AlarmShoreChargingFault,
        AlarmShoreChargingChargerIncompatible,
        AlarmShoreChargingChargerFault,
        AlarmShoreChargingControllerFault,
        AlarmShoreChargingControllerComms,
        AlarmShoreChargingSafetyShutdown,
        AlarmShoreChargeController24VSupplyRedundancy,
        AlarmGeneratorStoppedUnexpectedly,
        AlarmBatteryCellsOutOfBalance,
        AlarmGeneratorInverterLocalControl,
        AlarmDCLinkInsulation,
        WarnBowThrusterAvailable,
        WarnBowThrusterUnavailable,
        WarnBatteryLowStateOfCharge,
        AlarmBatteryLowStateOfChargeAndGeneratorStarted,
        AlarmHouseLoadInverterBreakerOpen,
        WarnShoreChargingTemperatureHigh,
        AlarmShoreChargingTemperatureSensor,
        AlarmShoreChargingTemperatureHigh,
        AlarmBatteryConnectionFailed,
        AlarmGeneratorControlFault,
        AlarmDCLinkInsulationMonitorDisabledUnexpectedly,
        AlarmHouseLoadControlFault,
        // This includes None and DEPRECATED, so the count of real Notifications is 2 fewer than this
        NotificationIDCount,
    };

    const char* ToString(NotificationID myNotificationID, bool abbreviated = false);
    NotificationID StringTo(const char* pinput, HamJet::Types::AVX3Types::NotificationID fallback);
    static constexpr uint8_t NotificationIDWidth = 12;

    // Defined Sounds used for Notifications.
    enum class NotificationSound : uint8_t
    {
        // 0x0
        Silence = 0,
        ThreeVeryShortBeeps,
        OneShortBeep,
        TwoShortBeeps,
        OneLongBeep,
        TwoLongBeeps,
        Continuous,
        Count,
        Invalid,
    };

    const char* ToString(NotificationSound myNotificationSound, bool abbreviated = false);
    NotificationSound StringTo(const char* pinput, HamJet::Types::AVX3Types::NotificationSound fallback);
    static constexpr uint8_t NotificationSoundWidth = 4;

    // Mode of a Propulsion-Line. Abbreviations should be at most 2 characters. These are from the Systems Team
    enum class PropulsionLineMode : uint8_t
    {
        // 0x0
        Initial = 0,
        ThrottleShutdown,
        Local,
        Backup,
        Remote,
        Direct,
        Unknown,
    };

    const char* ToString(PropulsionLineMode myPropulsionLineMode, bool abbreviated = false);
    PropulsionLineMode StringTo(const char* pinput, HamJet::Types::AVX3Types::PropulsionLineMode fallback);
    static constexpr uint8_t PropulsionLineModeWidth = 3;

    // Operating condition of a Node
    enum class OperatingCondition : uint8_t
    {
        // 0x0
        NonFunctional = 0,
        NonParticipating,
        FullyOperational,
        OperationalWithNonCriticalFaults,
    };

    const char* ToString(OperatingCondition myOperatingCondition, bool abbreviated = false);
    OperatingCondition StringTo(const char* pinput, HamJet::Types::AVX3Types::OperatingCondition fallback);
    static constexpr uint8_t OperatingConditionWidth = 2;

    // The function of a Bound Button. A subset of AVX3::Button::Function (see Button.h)
    // only containing functions that can be re-assigned by Binding.
    enum class BoundButtonFunction : uint8_t
    {
        // 0x0
        NoFunction = 0,
        PortOuterGearboxControl,
        PortInnerGearboxControl,
        CentrePortGearboxControl,
        CentreStarboardGearboxControl,
        CentreGearboxControl,
        StarboardInnerGearboxControl,
        StarboardOuterGearboxControl,
        DisplaySoftButton,
        VirtualAnchor,
        StationKeeping,
        HybridAutomatic,
        HybridElectric,
        HybridBoost,
        HybridDiesel,
        HybridGeneration,
    };

    const char* ToString(BoundButtonFunction myBoundButtonFunction, bool abbreviated = false);
    BoundButtonFunction StringTo(const char* pinput, HamJet::Types::AVX3Types::BoundButtonFunction fallback);
    static constexpr uint8_t BoundButtonFunctionWidth = 4;

    // The index of each ButtonState for the HardButtons in messages sent by SDUConsoles.
    // Not sent over the wire, but used to encode and decode HardButton arrays that are sent over the wire.
    enum class SDUConsoleButtonIndex : uint8_t
    {
        // 0x0
        NavigateUp = 0,
        NavigateSelect,
        NavigateDown,
        AlarmAckOrSilence,
    };

    const char* ToString(SDUConsoleButtonIndex mySDUConsoleButtonIndex, bool abbreviated = false);
    SDUConsoleButtonIndex StringTo(const char* pinput, HamJet::Types::AVX3Types::SDUConsoleButtonIndex fallback);
    static constexpr uint8_t SDUConsoleButtonIndexWidth = 4;

    // The index of each ButtonState for the HardButtons in messages sent by PCUBackups.
    // Not sent over the wire, but used to encode and decode HardButton arrays that are sent over the wire.
    enum class PCUBackupButtonIndex : uint8_t
    {
        // 0x0
        SharedGearbox = 0,
    };

    const char* ToString(PCUBackupButtonIndex myPCUBackupButtonIndex, bool abbreviated = false);
    PCUBackupButtonIndex StringTo(const char* pinput, HamJet::Types::AVX3Types::PCUBackupButtonIndex fallback);
    static constexpr uint8_t PCUBackupButtonIndexWidth = 4;

    // The index of each ButtonState for the HardButtons in messages sent by MBUConsoles.
    // Not sent over the wire, but used to encode and decode HardButton arrays that are sent over the wire.
    enum class MBUConsoleButtonIndex : uint8_t
    {
        // 0x0
        Hold = 0,
        GainDecrement,
        GainIncrement,
    };

    const char* ToString(MBUConsoleButtonIndex myMBUConsoleButtonIndex, bool abbreviated = false);
    MBUConsoleButtonIndex StringTo(const char* pinput, HamJet::Types::AVX3Types::MBUConsoleButtonIndex fallback);
    static constexpr uint8_t MBUConsoleButtonIndexWidth = 4;

    // The index of each ButtonState for the HardButtons in messages sent by XCIUControlInterfaces.
    // Not sent over the wire, but used to encode and decode HardButton arrays that are sent over the wire.
    enum class XCIUControlInterfaceButtonIndex : uint8_t
    {
        // 0x0
        PortOuterGearboxControl = 0,
        PortInnerGearboxControl,
        StbdInnerGearboxControl,
        StbdOuterGearboxControl,
    };

    const char* ToString(XCIUControlInterfaceButtonIndex myXCIUControlInterfaceButtonIndex, bool abbreviated = false);
    XCIUControlInterfaceButtonIndex StringTo(const char* pinput, HamJet::Types::AVX3Types::XCIUControlInterfaceButtonIndex fallback);
    static constexpr uint8_t XCIUControlInterfaceButtonIndexWidth = 4;

    // Specifies a Node F/W type AND its current H/W-S/W interface for the AVX3
    // Product Family.
    // Whenever a H/W change is made that is incompatible with existing S/W a new
    // number is allocated.
    // There is no partitioning of this number space into Node types - you just
    // allocate the next available number. E.g.:-
    // H[n]_[UnitType][NodeType][MicroType]_v[Version] = n
    // Note that each Micro type also has a 'baseline' EnvironmentDescriptor used
    // as a fall-back when the Identity / Hardware Table is not available.
    // Apps that need to run even if the hardware table is invalid (e.g. HWV) must
    // use this value in their compatibility table.
    // Boot checks that this EnvironmentDescriptor OR the (valid) Hardware Table /
    // EnvironmentDescriptor appears in the application's compatibility table.
    // These names come from the SID. See:
    // "\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Part Numbering\AVX3 Unit naming and Parts Numbering.xlsx"
    // : 'Unit Numbers'
    // "http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/02%20System%20Implementation/AVX3_R1_MISC_007_AVX%20System%20Implementation%20Document.xlsx"
    // : 'Unit Glossary'
    // "http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/01%20System%20Requirements/02%20Systems%20Models%20(SYSML)/AVX3_R1_PKG_010_SystemModel.xmind"
    // : 'System Model: Network Topology' - 'Network Nodes' Table
    enum class EnvironmentDescriptor : uint16_t
    {
        // 0x0: An invalid value
        Invalid = 0,
        // 0x1
        E1_CIUmainF303,
        // 0x2
        E2_NTUmainF405,
        // 0x3
        E3_VCUmainF405,
        // 0x4
        E4_VCUgateF405,
        // 0x5
        E5_SDUmainF405,
        // 0x6
        E6_SDUapiF405,
        // 0x7
        E7_SDUcomColibriiMX6,
        // 0x8
        E8_CIUmainF303_v1,
        // 0x9
        E9_NTUmainF405_v1,
        // 0xa
        E10_VCUmainF405_v1,
        // 0xb
        E11_VCUgateF405_v1,
        // 0xc
        E12_SDUmainF405_v1,
        // 0xd
        E13_SDUapiF405_v1,
        // 0xe
        E14_SDUcomColibriiMX6_v1,
        // 0xf
        E15_JCUmainF405_v1,
        // 0x11
        E17_XIUmainF303 = 17,
        // 0x12
        E18_XIUxiF303,
        // 0x13
        E19_XIUmainF303_v1,
        // 0x14
        E20_XIUxiF303_v1,
        // 0x15
        E21_PCUmainF405,
        // 0x16
        E22_PCUbackupF405,
        // 0x17
        E23_PCUmainF405_v1,
        // 0x18
        E24_PCUbackupF405_v1,
        // 0x19
        E25_BIUmainF303,
        // 0x1a
        E26_BIUmainF303_v1,
        // 0x1b
        E27_JCUmainF405,
        // 0x1c
        E28_MBUmainF405,
        // 0x1d
        E29_MBUmainF405_v1,
        // 0x1e
        E30_ACUmainF405,
        // 0x20
        E32_ACUmainF405_v1 = 32,
        // 0x21
        E33_ACUacF405,
        // 0x22
        E34_ACUacF405_v1,
        // 0x23
        E35_LCUmainF405,
        // 0x24
        E36_LCUmainF405_v1,
        // 0x25
        E37_SDUcomColibriiMX6_v2,
        // 0x26
        E38_PCUmainF405_v2,
        // 0x27
        E39_PCUbackupF405_v2,
        // 0x28
        E40_GXIUmainF405_v1,
        // 0x29
        E41_GXIUxiF405_v1,
        // 0x2a
        E42_GPIUmainF405,
        // 0x2b
        E43_GPIUmainF405_v1,
        // 0x2c
        E44_xJUmainF405,
        // 0x2d
        E45_xJUmainF405_v1,
        // 0x2e
        E46_HRIUmainF405,
        // 0x2f
        E47_HRIUmainF405_v1,
        // 0x30
        E48_EIUmainF303,
        // 0x31
        E49_EIUmainF303_v1,
        // 0x32
        E50_EIUethF469,
        // 0x33
        E51_EIUethF469_v1,
        // 0x34
        E52_CCUmainF469,
        // 0x35
        E53_CCUmainF469_v1,
        // 0x36
        E54_LCUmainF405_v2,
        // 0x37
        E55_SDUcomColibriiMX6_v3,
        // 0x10
        Reserved0 = 16,
        // 0x1f
        Reserved1 = 31,
        // 0x38
        Reserved2 = 56,
        // 0xff: Probably unprogrammed Flash
        Unknown = 255,
    };

    const char* ToString(EnvironmentDescriptor myEnvironmentDescriptor, bool abbreviated = false);
    EnvironmentDescriptor StringTo(const char* pinput, HamJet::Types::AVX3Types::EnvironmentDescriptor fallback);
    static constexpr uint8_t EnvironmentDescriptorWidth = 16;

    // AVX3 Unit Types.
    // Associates a Unit Type name with an ID for the AVX3 Product Family.
    // These names come from the SID. See:
    // "\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Part Numbering\AVX3 Unit naming and Parts Numbering.xlsx"
    // : 'Unit Numbers'
    // "http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/02%20System%20Implementation/AVX3_R1_MISC_007_AVX%20System%20Implementation%20Document.xlsx"
    // : 'Unit Glossary'
    // "http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/01%20System%20Requirements/02%20Systems%20Models%20(SYSML)/AVX3_R1_PKG_010_SystemModel.xmind"
    // : 'System Model: Network Topology' - 'Network Nodes' Table
    enum class UnitType : uint8_t
    {
        // 0x0
        Invalid = 0,
        // 0x1: Helm Wheel Unit
        HWU,
        // 0x2: Helm Joystick Unit
        HJU,
        // 0x3: Dual Lever Unit
        DLU,
        // 0x4: Backup Input Unit
        BIU,
        // 0x5: Station Display Unit
        SDU,
        // 0x6: Vessel Control Unit
        VCU,
        // 0x7: Network Tee Unit
        NTU,
        // 0x8: Jet Control Unit
        JCU,
        // 0x9: Propulsion Control Unit
        PCU,
        // 0xa: eXternal Interface Unit
        XIU,
        // 0xb: Support Tool Unit
        STU,
        // 0xc: MouseBoat Unit
        MBU,
        // 0xd: Advanced Control Unit
        ACU,
        // 0xe: Local Control Unit
        LCU,
        // 0xf: eXternal Control Interface Unit
        XCIU,
        // 0x10: Voyage Data Recorder Interface Unit
        VDRIU,
        // 0x11: Helm Tiller Unit
        HTU,
        // 0x12: Hand-held Remote Interface Unit
        HRIU,
        // 0x13: Hand-held Remote Joystick Unit
        HRJU,
        // 0x14: Manoeuvring Joystick Unit
        MJU,
        // 0x15: Steering Joystick Unit
        SJU,
        // 0x16: Dynamic Positioning Interface Unit
        DPIU,
        // 0x17: Electric System Interface Unit
        ESIU,
        // 0x18: Ethernet Interface Unit
        EIU,
        // 0x19: Combined Control Unit
        CCU,
        // 0x1a: 2-Axis Manoeuvring Joystick Unit
        SMJU,
        // 0x1b: Bow Thruster Control Unit
        BTCU,
        // 0x1c: Bow Thruster Interface Unit
        BTIU,
        // 0x1d: Bow Thruster Joystick Unit
        BTJU,
        // 0x1e: Fire Fighting Control Unit
        FFCU,
        // 0x1f: Propulsion Control eXpansion Unit
        PCXU,
        // 0xff: Probably unprogrammed Flash
        Unknown = 255,
    };

    const char* ToString(UnitType myUnitType, bool abbreviated = false);
    UnitType StringTo(const char* pinput, HamJet::Types::AVX3Types::UnitType fallback);
    static constexpr uint8_t UnitTypeWidth = 8;

    // AVX3 Application Types.
    // Associates an application name with an ID for the AVX3 Product Family.
    // Applications are specific to a Unit Micro but can support multiple
    // EnvironmentDescriptors.
    // These names come from the SID. See:
    // "\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Part Numbering\AVX3 Unit naming and Parts Numbering.xlsx"
    // : 'Unit Numbers'
    // "http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/02%20System%20Implementation/AVX3_R1_MISC_007_AVX%20System%20Implementation%20Document.xlsx"
    // : 'Unit Glossary'
    // "http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/01%20System%20Requirements/02%20Systems%20Models%20(SYSML)/AVX3_R1_PKG_010_SystemModel.xmind"
    // : 'System Model: Network Topology' - 'Network Nodes' Table
    enum class AppType : uint16_t
    {
        // 0x1
        CIUmainBootloader = 1,
        // 0x2
        NTUmainBootloader,
        // 0x3
        VCUmainBootloader,
        // 0x4
        VCUgateBootloader,
        // 0x5
        CIUmainHWV,
        // 0x6
        NTUmainHWV,
        // 0x7
        VCUmainHWV,
        // 0x8
        VCUgateHWV,
        // 0x9
        CIUConsoleNode,
        // 0xa
        NTUMonitorNode,
        // 0xb
        VCUControlNode,
        // 0xc
        VCUGateKeeperNode,
        // 0xd
        SDUmainBootloader,
        // 0xe
        SDUapiBootloader,
        // 0xf
        SDUmainHWV,
        // 0x10
        SDUapiHWV,
        // 0x11
        SDUConsoleNode,
        // 0x12
        SDUAPINode,
        // 0x13
        JCUControlNode,
        // 0x14
        JCUmainHWV,
        // 0x15
        JCUmainBootloader,
        // 0x16
        XIUmainBootloader,
        // 0x17
        XIUmainHWV,
        // 0x18
        XIUBusGuardianNode,
        // 0x19
        XIUxiBootloader,
        // 0x1a
        XIUxiHWV,
        // 0x1b
        XIUExternalInterfaceNode,
        // 0x1c
        PCUmainBootloader,
        // 0x1d
        PCUbackupBootloader,
        // 0x1e
        PCUmainHWV,
        // 0x1f
        PCUbackupHWV,
        // 0x20
        PCUPropulsionLineNode,
        // 0x21
        PCUBackupControlNode,
        // 0x22
        BIUConsoleNode,
        // 0x23
        BIUmainBootloader,
        // 0x24
        BIUmainHWV,
        // 0x25
        SDUDisplayNode,
        // 0x26
        SDUcomHWV,
        // 0x27
        ExternalSupportNode,
        // 0x28
        RemoteSupportNode,
        // 0x29
        MBUmainBootloader,
        // 0x2a
        MBUmainHWV,
        // 0x2b
        MBUConsoleNode,
        // 0x2c
        ACUmainBootloader,
        // 0x2d
        ACUacBootloader,
        // 0x2e
        ACUmainHWV,
        // 0x2f
        ACUacHWV,
        // 0x30
        ACUBusGuardianNode,
        // 0x31
        ACUControlNode,
        // 0x32
        LCUmainBootloader,
        // 0x33
        LCUmainHWV,
        // 0x34
        LCULocalControlNode,
        // 0x35
        XCIUBusGuardianNode,
        // 0x36
        XCIUControlInterfaceNode,
        // 0x37
        VDRIUBusGuardianNode,
        // 0x38
        VDRIUExternalInterfaceNode,
        // 0x39
        GPIUmainBootloader,
        // 0x3a
        GPIUmainHWV,
        // 0x3b
        xJUmainBootloader,
        // 0x3c
        xJUmainHWV,
        // 0x3d
        HRIUmainBootloader,
        // 0x3e
        HRIUmainHWV,
        // 0x3f
        HRIURemoteInterfaceNode,
        // 0x40
        HRJUConsoleNode,
        // 0x41
        DPIUExternalInterfaceNode,
        // 0x42
        ESIUBusGuardianNode,
        // 0x43
        ESIUControlInterfaceNode,
        // 0x44
        xJUConsoleNode,
        // 0x45
        EIUmainBootloader,
        // 0x46
        EIUethBootloader,
        // 0x47
        EIUmainHWV,
        // 0x48
        EIUethHWV,
        // 0x49
        CCUmainBootloader,
        // 0x4a
        CCUmainHWV,
        // 0x4b
        CCUControlNode,
        // 0x4c
        BTCUControlNode,
        // 0x4d
        BTIUExternalInterfaceNode,
        // 0x4e
        BTJUConsoleNode,
        // 0x4f
        FFCUConsoleNode,
        // 0x50
        PCXUInputOutputNode,
        // 0xfe
        Experiment = 254,
        // 0xffff: Probably unprogrammed Flash
        Unknown = 65535,
    };

    const char* ToString(AppType myAppType, bool abbreviated = false);
    AppType StringTo(const char* pinput, HamJet::Types::AVX3Types::AppType fallback);
    static constexpr uint8_t AppTypeWidth = 16;

    enum class NodeType : uint8_t
    {
        // 0x0
        Invalid = 0,
        // Support Node
        Support,
        // Helm Wheel Unit (CIU) Console Node
        HWUConsole,
        // Helm Joystick Unit (CIU) Console Node
        HJUConsole,
        // Dual Lever Unit (CIU) Console Node
        DLUConsole,
        // Station Display Unit Console Node
        SDUConsole,
        // Station Display Unit Display Node
        SDUDisplay,
        // Station Display Unit Autopilot Interface Node
        SDUAPI,
        // Backup Input Unit Console Node
        BIUConsole,
        // eXternal Interface Unit Bus Guardian Node
        XIUBusGuardian,
        // eXternal Interface Unit External Interface Node
        XIUExternalInterface,
        // Vessel Control Unit Control Node
        VCUControl,
        // Vessel Control Unit Gate-Keeper Node
        VCUGateKeeper,
        // Network Tee Unit Monitor Node
        NTUMonitor,
        // Propulsion Control Unit Propulsion-Line Node
        PCUPropulsionLine,
        // Propulsion Control Unit Backup Control Node
        PCUBackupControl,
        // Jet Control Unit Control Node
        JCUControl,
        // MouseBoat Unit Console Node
        MBUConsole,
        // Advanced Control Unit Bus Guardian Node
        ACUBusGuardian,
        // Advanced Control Unit Control Node
        ACUControl,
        // Local Control Unit Local Control Node
        LCULocalControl,
        // eXternal Control Interface Unit Control Interface Node
        XCIUControlInterface,
        // eXternal Control Interface Unit Bus Guardian Node
        XCIUBusGuardian,
        // Voyage Data Recorder Interface Unit External Interface Node
        VDRIUExternalInterface,
        // Voyage Data Recorder Interface Unit Bus Guardian Node
        VDRIUBusGuardian,
        // Helm Tiller Unit (CIU) Console Node
        HTUConsole,
        // Station Display Unit (SDU) Support Node
        SDUSupport,
        // Hand-held Remote Interface Unit (HRIU) Remote Interface Node
        HRIURemoteInterface,
        // Hand-held Remote Joystick Unit (xJU) Console Node
        HRJUConsole,
        // Manoeuvring Joystick Unit (xJU) Console Node
        MJUConsole,
        // Steering Joystick Unit (xJU) Console Node
        SJUConsole,
        // Dynamic Positioning Interface Unit (GPIU) External Interface Node
        DPIUExternalInterface,
        // Electric System Control Interface Unit Control Interface Node
        ESIUControlInterface,
        // Electric System Control Interface Unit Bus Guardian Node
        ESIUBusGuardian,
        // Combined Control Unit Control Node
        CCUControl,
        // 2-Axis Manoeuvring Joystick Unit (xJU) Console Node
        SMJUConsole,
        // Bow Thruster Control Unit (JCU) Control Node
        BTCUControl,
        // Bow Thruster Interface Unit (GPIU) External Interface Node
        BTIUExternalInterface,
        // Bow Thruster Joystick Unit (xJU) Console Node
        BTJUConsole,
        // Fire Fighting Control Unit (xJU) Console Node
        FFCUConsole,
        // Propulsion Control eXpansion Unit (GPIU) Input-Output Node
        PCXUInputOutput,
        Count,
        // 0x3f
        Unknown = 63,
    };

    const char* ToString(NodeType myNodeType, bool abbreviated = false);
    NodeType StringTo(const char* pinput, HamJet::Types::AVX3Types::NodeType fallback);
    static constexpr uint8_t NodeTypeWidth = 6;

    // State of the leader.
    enum class LeadershipState : uint8_t
    {
        // 0x0
        Uninitialised = 0,
        LocalInitialised,
        Activating,
        StandDown,
        Standby,
        Active,
        StandDownReserve,
        Reserve,
    };

    const char* ToString(LeadershipState myLeadershipState, bool abbreviated = false);
    LeadershipState StringTo(const char* pinput, HamJet::Types::AVX3Types::LeadershipState fallback);
    static constexpr uint8_t LeadershipStateWidth = 3;

    // The Group a Node belongs to or leads.
    enum class Group : uint8_t
    {
        // 0x0
        None = 0,
        Backup,
        Vessel,
        PropulsionLine,
        Support,
        Private,
        VesselOrPropulsionLine,
    };

    const char* ToString(Group myGroup, bool abbreviated = false);
    Group StringTo(const char* pinput, HamJet::Types::AVX3Types::Group fallback);
    static constexpr uint8_t GroupWidth = 3;

    // Non-volatile file-system directory names. The names give a hint at their intended use, and
    // named directories should be considered reserved; storing data in an already named directory
    // will probably lead to bad things happening.
    enum class DirectoryID : uint8_t
    {
        // 0x0
        Root = 0,
        // 0x1
        NodeRecordStore0,
        // 0x2
        MemberMapStore0,
        // 0x3
        NodeRecordStore1,
        // 0x4
        MemberMapStore1,
        // 0x5
        PersistentVariables,
        // 0x6
        Adjustments,
        // 0x7
        RegistrationStore0,
        // 0x8
        RegistrationStore1,
        // 0x9
        Backup,
        // 0xa
        ParametersStore0,
        // 0xb
        ParametersStore1,
        // 0xf
        Last = 15,
    };

    const char* ToString(DirectoryID myDirectoryID, bool abbreviated = false);
    DirectoryID StringTo(const char* pinput, HamJet::Types::AVX3Types::DirectoryID fallback);
    static constexpr uint8_t DirectoryIDWidth = 4;

    // Non-volatile file-system file names for the Root Directory. This is (logically at least) derived from the HJTypes::FileID base
    // type. The intent is to prevent the same ID being used inadvertently by different areas of the code. This only covers the root directory,
    // as the other directories are typically allocated to a code function, and it is up the usage to prevent ID clash.
    // Allocations of file id's, such as here, and including macros and functions that calculate File id's based on PGN etc, are to be tagged
    // with FILEID (uppercase) to enable easy searching.
    enum class RootFileID : uint32_t
    {
        // 0x0
        None = 0,
        // 0x1
        ActiveSetFlag,
        // 0x2
        VesselActiveParameterKey,
        // 0x3
        StoreParameterKey,
        // 0xffffffff
        Last = 4294967295,
    };

    const char* ToString(RootFileID myRootFileID, bool abbreviated = false);
    RootFileID StringTo(const char* pinput, HamJet::Types::AVX3Types::RootFileID fallback);
    static constexpr uint8_t RootFileIDWidth = 32;

    enum class AdjustmentsRecordID : uint8_t
    {
        // 0x0
        None = 0,
        // 0x10
        VesselAdjustments = 16,
        // 0x20: Base value that has the Propulsion-Line Location added to make a specific instance
        PropulsionLineAdjustments = 32,
        // 0x20
        PropulsionLineAdjustmentsPortOuter = 32,
        // 0x21
        PropulsionLineAdjustmentsStarboardOuter,
        // 0x22
        PropulsionLineAdjustmentsPortInner,
        // 0x23
        PropulsionLineAdjustmentsStarboardInner,
        // 0x24
        PropulsionLineAdjustmentsCentre,
        // 0x25
        PropulsionLineAdjustmentsCentrePort,
        // 0x26
        PropulsionLineAdjustmentsCentreStarboard,
        // 0xff
        Cache = 255,
    };

    const char* ToString(AdjustmentsRecordID myAdjustmentsRecordID, bool abbreviated = false);
    AdjustmentsRecordID StringTo(const char* pinput, HamJet::Types::AVX3Types::AdjustmentsRecordID fallback);
    static constexpr uint8_t AdjustmentsRecordIDWidth = 8;

    enum class AdjustmentItemID : uint8_t
    {
        // 0x0
        None = 0,
        IlluminationLevelArea0,
        IlluminationLevelArea1,
        IlluminationLevelArea2,
        IlluminationLevelArea3,
        IlluminationLevelArea4,
        IlluminationLevelArea5,
        ThreeAxisGain,
        VesselIdleThrottle,
        VesselZeroSpeed,
        VesselDeadAhead,
        VesselSwayRotationCompensation,
        EngineSync,
        JetAnchorThrowLength,
        HelmCurve,
        VolumeControlArea0,
        VolumeControlArea1,
        VolumeControlArea2,
        VolumeControlArea3,
        VolumeControlArea4,
        VolumeControlArea5,
        Language,
        NightVisionMode,
        NightVisionIlluminationLevelArea0,
        NightVisionIlluminationLevelArea1,
        NightVisionIlluminationLevelArea2,
        NightVisionIlluminationLevelArea3,
        NightVisionIlluminationLevelArea4,
        NightVisionIlluminationLevelArea5,
        BowThrusterMode,
        VirtualAnchorMode,
        // 0x40
        MinimumThrottleOutput = 64,
        MaximumThrottleOutput,
        SteeringOpenLoopCurrent,
        SteeringOpenLoopPulseTime,
        ReverseOpenLoopCurrent,
        ReverseOpenLoopPulseTime,
        ForceOpenLoopBackup,
        PowerModeLock,
        DPOverride,
    };

    const char* ToString(AdjustmentItemID myAdjustmentItemID, bool abbreviated = false);
    AdjustmentItemID StringTo(const char* pinput, HamJet::Types::AVX3Types::AdjustmentItemID fallback);
    static constexpr uint8_t AdjustmentItemIDWidth = 8;

    // Abbreviations must be used for a fault name greater than 29 characters.
    enum class ACUBusGuardianFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANBus,
        ACUControlLink,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        PowerInternal3V3,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(ACUBusGuardianFaultFlagID myACUBusGuardianFaultFlagID, bool abbreviated = false);
    ACUBusGuardianFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::ACUBusGuardianFaultFlagID fallback);
    static constexpr uint8_t ACUBusGuardianFaultFlagIDWidth = 6;

    // Generic id for use with Flags type.
    enum class GenericFaultFlagID : uint8_t
    {
        // 0x80
        Count = 128,
    };

    const char* ToString(GenericFaultFlagID myGenericFaultFlagID, bool abbreviated = false);
    GenericFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::GenericFaultFlagID fallback);
    static constexpr uint8_t GenericFaultFlagIDWidth = 8;

    // Abbreviations must be used for a fault name greater than 29 characters.
    enum class ACUControlFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANExternalBus,
        ACUBusGuardian0Link,
        ACUBusGuardian1Link,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SourceRedundancy,
        NonVolatileFileSystem,
        SourceFunctionality,
        PowerInternal3V3,
        PowerOutputCAN,
        PowerOutputSerial,
        GPSInput,
        NoGPS,
        DegradedGPS,
        DifferentialGPSInput,
        NoDifferentialGPS,
        MaximumThrust,
        MotionSensorInput,
        DegradedMotionSensor,
        DisallowedGPSSoftwareVersion,
        AdvancedControlsSetup,
        AdvancedControlsMeasurements,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(ACUControlFaultFlagID myACUControlFaultFlagID, bool abbreviated = false);
    ACUControlFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::ACUControlFaultFlagID fallback);
    static constexpr uint8_t ACUControlFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class BIUConsoleFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal5VExternal,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANBackupBus,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        OnOffButton,
        RPMPlusButton,
        RPMMinusButton,
        GearboxButton,
        SteeringPlusButton,
        SteeringMinusButton,
        ReversePlusButton,
        ReverseMinusButton,
        NonVolatileFileSystem,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(BIUConsoleFaultFlagID myBIUConsoleFaultFlagID, bool abbreviated = false);
    BIUConsoleFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::BIUConsoleFaultFlagID fallback);
    static constexpr uint8_t BIUConsoleFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class BTCUControlFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        ApplicationEnvironment,
        LoadedApplication,
        InvalidHardwareTable,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        SystemConstraintsExceeded,
        ParameterKey,
        PowerInput48V,
        PowerMonitorCalibration,
        PowerOutputSensor5V,
        PowerOutputJHPU5V,
        PowerOutputFlex12V,
        PowerOutputRPM12V,
        PowerInternal5V,
        PowerInternal13V6,
        PowerInternal12V,
        PowerInternal3V3,
        CANBus,
        SourceFunctionality,
        LeaderCommunication,
        CurrentController,
        ShaftSpeedSensor,
        HydraulicOilPumpTemperatureSensor,
        HydraulicOilPumpLevelSensor,
        HydraulicOilPumpTemperature,
        HydraulicOilPumpLevel,
        HydraulicOilPumpPressureSensor,
        HydraulicOilPumpPressureLow,
        HydraulicOilPumpPressureHigh,
        BowThrusterFaultInput,
        BowThrusterFaultInputSwitch,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(BTCUControlFaultFlagID myBTCUControlFaultFlagID, bool abbreviated = false);
    BTCUControlFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::BTCUControlFaultFlagID fallback);
    static constexpr uint8_t BTCUControlFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class BTIUExternalInterfaceFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        ApplicationEnvironment,
        LoadedApplication,
        InvalidHardwareTable,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        SystemConstraintsExceeded,
        ParameterKey,
        PowerInput48V,
        PowerMonitorCalibration,
        CANBus,
        SourceFunctionality,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(BTIUExternalInterfaceFaultFlagID myBTIUExternalInterfaceFaultFlagID, bool abbreviated = false);
    BTIUExternalInterfaceFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::BTIUExternalInterfaceFaultFlagID fallback);
    static constexpr uint8_t BTIUExternalInterfaceFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class BTJUConsoleFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        ApplicationEnvironment,
        LoadedApplication,
        InvalidHardwareTable,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        SystemConstraintsExceeded,
        ParameterKey,
        PowerInput48V,
        PowerMonitorCalibration,
        CANBus,
        SourceFunctionality,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(BTJUConsoleFaultFlagID myBTJUConsoleFaultFlagID, bool abbreviated = false);
    BTJUConsoleFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::BTJUConsoleFaultFlagID fallback);
    static constexpr uint8_t BTJUConsoleFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class CCUControlFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInputAV,
        PowerInputBV,
        PowerGearboxInputDrive3V8,
        PowerGearboxInputNeutral3V8,
        PowerGearboxInputBackflush3V8,
        PowerInternal24V,
        PowerInternal5V,
        PowerInternal5VJ,
        PowerInternal3V3,
        PowerInternal3V3EG,
        PowerInternal3V3J,
        PowerInternal13V2,
        PowerStationA48V,
        PowerStationB48V,
        PowerOutputPosition,
        PowerOutputSteering9V,
        PowerOutputReverse9V,
        PowerOutputSensorA,
        PowerOutputSensorB,
        PowerOutputSensorC,
        PowerOutputSensorD,
        PowerMonitorCalibration,
        RemoteControllerPeer,
        PropulsionControllerPeer,
        CANRingCrossBus,
        CANStationBusEnd,
        PeerLink,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        InvalidHardwareTable,
        NonVolatileFileSystem,
        SourceRedundancy,
        SourceFunctionality,
        SystemConstraintsExceeded,
        SteeringAxisMeasurements,
        ReverseAxisMeasurements,
        CurrentController,
        SteeringPositionController,
        ReversePositionController,
        ShaftSpeedSensor,
        NoRemoteControlSetInControl,
        ThrustVectorControl,
        RegistrationRequired,
        ExpectedNodeMissing,
        UnexpectedUnitSeen,
        JetPositionSwitchMismatch,
        PrimaryThrottleActuator,
        SecondaryThrottleActuator,
        ThrottleControl,
        GearboxActuator,
        HydraulicOilPumpTemperatureSensor,
        HydraulicOilPumpLevelSensor,
        HydraulicOilPumpTemperature,
        HydraulicOilPumpLevel,
        HydraulicOilPumpPressureSensor,
        HydraulicOilPumpPressureLow,
        HydraulicOilPumpPressureHigh,
        BearingOilTemperatureSensor,
        BearingOilLevelSensor,
        BearingOilTemperature,
        BearingOilLevel,
        BearingOilPressureSensor,
        BearingOilPressureCritical,
        ShaftNotRotating,
        EngineStartInhibit,
        PrimaryThrottleRef,
        SecondaryThrottleRef,
        PrimaryThrottleBias,
        SecondaryThrottleBias,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(CCUControlFaultFlagID myCCUControlFaultFlagID, bool abbreviated = false);
    CCUControlFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::CCUControlFaultFlagID fallback);
    static constexpr uint8_t CCUControlFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class CIUConsoleFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal5VS,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANBus,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        Axis0,
        Axis1,
        Axis2,
        TakeControlButton,
        NonVolatileFileSystem,
        SourceFunctionality,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        NetworkIntegrity,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(CIUConsoleFaultFlagID myCIUConsoleFaultFlagID, bool abbreviated = false);
    CIUConsoleFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::CIUConsoleFaultFlagID fallback);
    static constexpr uint8_t CIUConsoleFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class DPIUExternalInterfaceFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        ApplicationEnvironment,
        LoadedApplication,
        InvalidHardwareTable,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        SystemConstraintsExceeded,
        ParameterKey,
        SourceFunctionality,
        LeaderCommunication,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal3V3,
        PowerInternal3V3M,
        PowerMonitorCalibration,
        CANPropulsionLineBus,
        PowerAnalogue5VA,
        PowerAnalogue14V7A,
        PowerAnalogueVREFA,
        PowerAnalogue5VB,
        PowerAnalogue14V7B,
        PowerAnalogueVREFB,
        AnalogIOControlA,
        AnalogDeviceA,
        AnalogIOControlB,
        AnalogDeviceB,
        DigitalOutputDevice,
        DigitalInputDevice,
        NonVolatileStorageDevice,
        AzimuthDemandInput,
        MagnitudeDemandInput,
        Number,
    };

    const char* ToString(DPIUExternalInterfaceFaultFlagID myDPIUExternalInterfaceFaultFlagID, bool abbreviated = false);
    DPIUExternalInterfaceFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::DPIUExternalInterfaceFaultFlagID fallback);
    static constexpr uint8_t DPIUExternalInterfaceFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class ESIUBusGuardianFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal3V3,
        PowerInternal3V3E,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANBus,
        ESIUControlInterfaceLink,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(ESIUBusGuardianFaultFlagID myESIUBusGuardianFaultFlagID, bool abbreviated = false);
    ESIUBusGuardianFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::ESIUBusGuardianFaultFlagID fallback);
    static constexpr uint8_t ESIUBusGuardianFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class ESIUControlInterfaceFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInternal5V,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        ControlInterfacePeer,
        CANNMEAABus,
        CANNMEABBus,
        ESIUBusGuardian0Link,
        ESIUBusGuardian1Link,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SourceRedundancy,
        NonVolatileFileSystem,
        SourceFunctionality,
        InvalidHardwareTable,
        EthernetDevice,
        EthernetLink,
        EthernetCommunication,
        ECSModbusConnection,
        ECSModbusCommunication,
        ECSTimeout,
        BSCModbusConnection,
        BSCModbusCommunication,
        SystemConstraintsExceeded,
        DCLinkVoltageMeasurement,
        DCLinkVoltageLowWarning,
        DCLinkVoltageLow,
        DCLinkVoltageHighWarning,
        DCLinkVoltageHigh,
        ParameterKey,
        ECSDataConnection,
        BSCDataConnection,
        ECSEthernetCommunication,
        BSCEthernetCommunication,
        NonVolatileStorageDevice,
        BSCTimeout,
        BSCModbusConnectionRedundancy,
        BSCModbusCommunicationRedundancy,
        BSCRedundancyTimeout,
        ECSModbusConnectionIntermittent,
        BSCModbusConnectionIntermittent,
        BSCModbusConnectionRedundancyIntermittent,
        Number,
    };

    const char* ToString(ESIUControlInterfaceFaultFlagID myESIUControlInterfaceFaultFlagID, bool abbreviated = false);
    ESIUControlInterfaceFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::ESIUControlInterfaceFaultFlagID fallback);
    static constexpr uint8_t ESIUControlInterfaceFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class FFCUConsoleFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        ApplicationEnvironment,
        LoadedApplication,
        InvalidHardwareTable,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        SystemConstraintsExceeded,
        ParameterKey,
        SourceFunctionality,
        LeaderCommunication,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal3V3,
        PowerMonitorCalibration,
        CANCrossBus,
        Axis0,
        ActivateButton,
        IdleThrottleButton,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(FFCUConsoleFaultFlagID myFFCUConsoleFaultFlagID, bool abbreviated = false);
    FFCUConsoleFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::FFCUConsoleFaultFlagID fallback);
    static constexpr uint8_t FFCUConsoleFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class HRIURemoteInterfaceFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANCrossBus,
        CANHandheldRemoteBus,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        SourceFunctionality,
        Axis0,
        Axis1,
        Axis2,
        TakeControlButton,
        VirtualAnchorButton,
        StationKeepingButton,
        InvalidHardwareTable,
        FailsafeDisconnected,
        InControlFailsafeDisconnected,
        RemoteJoystickComms,
        InControlRemoteJoystick,
        PowerInternal3V3,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(HRIURemoteInterfaceFaultFlagID myHRIURemoteInterfaceFaultFlagID, bool abbreviated = false);
    HRIURemoteInterfaceFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::HRIURemoteInterfaceFaultFlagID fallback);
    static constexpr uint8_t HRIURemoteInterfaceFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class JCUControlFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerOutputPosition5V,
        PowerOutputSensor5V,
        PowerOutputJHPU5V,
        PowerOutputFlex12V,
        PowerOutputRPM12V,
        PowerInternal5V,
        PowerInternal13V6,
        PowerInternal12V,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANPropulsionLineBus,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SteeringAxisMeasurements,
        ReverseAxisMeasurements,
        CurrentController,
        SteeringPositionController,
        ReversePositionController,
        ShaftSpeedSensor,
        HydraulicOilPumpTemperatureSensor,
        HydraulicOilPumpLevelSensor,
        HydraulicOilPumpTemperature,
        HydraulicOilPumpLevel,
        NonVolatileFileSystem,
        SourceFunctionality,
        HydraulicOilPumpPressureSensor,
        HydraulicOilPumpPressureLow,
        HydraulicOilPumpPressureHigh,
        BearingOilTemperatureSensor,
        BearingOilLevelSensor,
        BearingOilTemperature,
        BearingOilLevel,
        BearingOilPressureSensor,
        BearingOilPressureCritical,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        NetworkIntegrity,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(JCUControlFaultFlagID myJCUControlFaultFlagID, bool abbreviated = false);
    JCUControlFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::JCUControlFaultFlagID fallback);
    static constexpr uint8_t JCUControlFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class MBUConsoleFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal5VHandle,
        PowerInternal5VSensor,
        PowerInternal5VBase,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANBus,
        MBUConsolePeerLink,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        Axis0,
        Axis1,
        Axis2,
        TakeControlButton,
        VirtualAnchorButton,
        StationKeepingButton,
        HoldButton,
        GainMinusButton,
        GainPlusButton,
        HandleLEDI2CBus,
        SourceFunctionality,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        NetworkIntegrity,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(MBUConsoleFaultFlagID myMBUConsoleFaultFlagID, bool abbreviated = false);
    MBUConsoleFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::MBUConsoleFaultFlagID fallback);
    static constexpr uint8_t MBUConsoleFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class NTUMonitorFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInputCrossBus48V,
        PowerOutputCrossBus48V,
        PowerInternal5V,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANExtensionBus,
        CANCrossBus,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        CrossBusInputVoltageDevice,
        CrossBusOutputVoltageDevice,
        ExpectedNodeMissing,
        UnexpectedUnitSeen,
        NonVolatileFileSystem,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(NTUMonitorFaultFlagID myNTUMonitorFaultFlagID, bool abbreviated = false);
    NTUMonitorFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::NTUMonitorFaultFlagID fallback);
    static constexpr uint8_t NTUMonitorFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class PCUBackupControlFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerOutputBackupBus48V,
        PowerInternal5V,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANBackupBus,
        PCUPropulsionLine0Link,
        PCUPropulsionLine1Link,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SourceRedundancy,
        SourceFunctionality,
        BackupBusVoltageDevice,
        ExpectedNodeMissing,
        UnexpectedUnitSeen,
        NonVolatileFileSystem,
        PowerInternal5VIA,
        PowerInternal5VIB,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(PCUBackupControlFaultFlagID myPCUBackupControlFaultFlagID, bool abbreviated = false);
    PCUBackupControlFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::PCUBackupControlFaultFlagID fallback);
    static constexpr uint8_t PCUBackupControlFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class PCUPropulsionLineFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInputA24V,
        PowerInputB24V,
        PowerOutputPropulsionLineBusA24V,
        PowerOutputPropulsionLineBusB24V,
        PowerOutputPropulsionLineBusA48V,
        PowerOutputPropulsionLineBusB48V,
        PowerOutputSystemRingBus24V,
        PowerOutputSystemRingBus48V,
        PowerOutputGearboxExternal24V,
        PowerOutputGearboxInternal24V,
        PowerInternal5V,
        PowerInternal5VS,
        PowerInternal5VIA,
        PowerInternal5VIB,
        PowerInternal5VM,
        PowerInternal3V3M,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        PropulsionControllerPeer,
        CANPropulsionBus,
        CANSystemRingBus,
        PCUPropulsionLinePeerLink,
        PCUBackupLink,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SourceRedundancy,
        SourceFunctionality,
        PowerInputAVoltageDevice,
        PowerInputBVoltageDevice,
        SystemRingBusVoltageDevice,
        PropulsionLineBusAVoltageDevice,
        PropulsionLineBusBVoltageDevice,
        GearboxOutputVoltageDevice,
        DriveOutputVoltageDevice,
        NeutralOutputVoltageDevice,
        BackflushOutputVoltageDevice,
        ExpectedNodeMissing,
        PropulsionLineLocation,
        PrimaryThrottleActuator,
        SecondaryThrottleActuator,
        InvalidHardwareTable,
        GearboxActuator,
        SystemConstraintsExceeded,
        UnexpectedUnitSeen,
        NonVolatileFileSystem,
        ShaftNotRotating,
        ThrustVectorControl,
        ThrottleControl,
        EngineStartInhibit,
        LCULocalControlLink,
        PowerCommonThrottle3V3,
        PowerGearboxControl5V,
        PowerGearboxControl3V3,
        PowerGearboxInputDrive3V8,
        PowerGearboxInputNeutral3V8,
        PowerGearboxInputBackflush3V8,
        PowerOutputPropulsionLineBusA5V,
        PowerOutputPropulsionLineBusB5V,
        PowerInputA3V8,
        PowerInputB3V8,
        PrimaryThrottleBias,
        SecondaryThrottleBias,
        ParameterKey,
        GearboxFeedback,
        AuxiliaryClutchFeedback,
        HighRatioFeedback,
        ShaftBrakeOutput,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(PCUPropulsionLineFaultFlagID myPCUPropulsionLineFaultFlagID, bool abbreviated = false);
    PCUPropulsionLineFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::PCUPropulsionLineFaultFlagID fallback);
    static constexpr uint8_t PCUPropulsionLineFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class PCXUInputOutputFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        ApplicationEnvironment,
        LoadedApplication,
        InvalidHardwareTable,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        SystemConstraintsExceeded,
        ParameterKey,
        SourceFunctionality,
        LeaderCommunication,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal3V3,
        PowerInternal3V3M,
        PowerAnalogue5VA,
        PowerAnalogue14V7A,
        PowerAnalogueVREFA,
        PowerAnalogue5VB,
        PowerAnalogue14V7B,
        PowerAnalogueVREFB,
        PowerMonitorCalibration,
        CANPropulsionLineBus,
        DigitalOutputDevice,
        DigitalInputDevice,
        AnalogIOControlA,
        AnalogDeviceA,
        AnalogIOControlB,
        AnalogDeviceB,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(PCXUInputOutputFaultFlagID myPCXUInputOutputFaultFlagID, bool abbreviated = false);
    PCXUInputOutputFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::PCXUInputOutputFaultFlagID fallback);
    static constexpr uint8_t PCXUInputOutputFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class SDUAPIFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        SDUConsole0Link,
        SDUConsole1Link,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SourceRedundancy,
        SourceFunctionality,
        AutopilotInterface,
        AutopilotFeedbackOutput,
        NonVolatileFileSystem,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(SDUAPIFaultFlagID mySDUAPIFaultFlagID, bool abbreviated = false);
    SDUAPIFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::SDUAPIFaultFlagID fallback);
    static constexpr uint8_t SDUAPIFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class SDUConsoleFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal5VS,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANBus,
        SDUAPILink,
        SDUCOMLink,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SoftButton0,
        SoftButton1,
        SoftButton2,
        SoftButton3,
        SoftButton4,
        UpButton,
        SelectButton,
        DownButton,
        AlarmAckOrSilenceButton,
        NonVolatileFileSystem,
        SourceFunctionality,
        DisplayLost,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        NetworkIntegrity,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(SDUConsoleFaultFlagID mySDUConsoleFaultFlagID, bool abbreviated = false);
    SDUConsoleFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::SDUConsoleFaultFlagID fallback);
    static constexpr uint8_t SDUConsoleFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class SDUDisplayFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        LeaderCommunication,
        SDUConsole0Link,
        SDUConsole1Link,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SourceRedundancy,
        SourceFunctionality,
        NonVolatileFileSystem,
        PowerInput48V,
        PowerBacklight24V,
        PowerInternal3V3,
        TimeNotSet,
        SystemConstraintsExceeded,
        InvalidUnitReplacementData,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(SDUDisplayFaultFlagID mySDUDisplayFaultFlagID, bool abbreviated = false);
    SDUDisplayFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::SDUDisplayFaultFlagID fallback);
    static constexpr uint8_t SDUDisplayFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class VCUControlFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerOutputSystemRingBus48V,
        PowerOutputExtensionBus48V,
        PowerInternal5V,
        // VCU Rev. C boards and newer do not raise this fault as the monitoring has been removed
        PowerInternalSystemRingBus5V,
        PowerInternal3V3,
        PowerMonitorCalibration,
        RemoteControllerPeer,
        CANExtensionBus,
        CANSystemRingBus,
        VCUGateKeeperLink,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SourceRedundancy,
        SourceFunctionality,
        ExtensionBusOutputVoltageDevice,
        SystemRingBusOutputVoltageDevice,
        ExpectedNodeMissing,
        UnexpectedUnitSeen,
        NonVolatileFileSystem,
        NoRemoteControlSetInControl,
        ThrustVectorControl,
        RegistrationRequired,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(VCUControlFaultFlagID myVCUControlFaultFlagID, bool abbreviated = false);
    VCUControlFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::VCUControlFaultFlagID fallback);
    static constexpr uint8_t VCUControlFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class VCUGateKeeperFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANSystemRingBus,
        VCUControlLink,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        SystemRingBusBroken,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(VCUGateKeeperFaultFlagID myVCUGateKeeperFaultFlagID, bool abbreviated = false);
    VCUGateKeeperFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::VCUGateKeeperFaultFlagID fallback);
    static constexpr uint8_t VCUGateKeeperFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class XCIUBusGuardianFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal3V3,
        PowerInternal3V3E,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANBus,
        XCIUControlInterfaceLink,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(XCIUBusGuardianFaultFlagID myXCIUBusGuardianFaultFlagID, bool abbreviated = false);
    XCIUBusGuardianFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::XCIUBusGuardianFaultFlagID fallback);
    static constexpr uint8_t XCIUBusGuardianFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class XCIUControlInterfaceFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInternal5V,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CAN1ExternalBus,
        XCIUBusGuardian0Link,
        XCIUBusGuardian1Link,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SourceRedundancy,
        NonVolatileFileSystem,
        SourceFunctionality,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ExternalAddressClaimFailed,
        ExternalDemandTimeout,
        ParameterKey,
        TransfluidSourceFunctionality,
        CAN2ExternalBus,
        NonVolatileStorageDevice,
        TimeNotSet,
        Number,
    };

    const char* ToString(XCIUControlInterfaceFaultFlagID myXCIUControlInterfaceFaultFlagID, bool abbreviated = false);
    XCIUControlInterfaceFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::XCIUControlInterfaceFaultFlagID fallback);
    static constexpr uint8_t XCIUControlInterfaceFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class XIUBusGuardianFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal5VX,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANBus,
        XIUExternalInterfaceLink,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(XIUBusGuardianFaultFlagID myXIUBusGuardianFaultFlagID, bool abbreviated = false);
    XIUBusGuardianFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::XIUBusGuardianFaultFlagID fallback);
    static constexpr uint8_t XIUBusGuardianFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class XIUExternalInterfaceFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInternal5VX,
        PowerInternal5VA,
        PowerInternal5VB,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANExternalBus,
        XIUBusGuardian0Link,
        XIUBusGuardian1Link,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SourceRedundancy,
        SourceFunctionality,
        IlluminationControlInterface,
        IlluminationControlVoltageDevice,
        NonVolatileFileSystem,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(XIUExternalInterfaceFaultFlagID myXIUExternalInterfaceFaultFlagID, bool abbreviated = false);
    XIUExternalInterfaceFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::XIUExternalInterfaceFaultFlagID fallback);
    static constexpr uint8_t XIUExternalInterfaceFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class LCULocalControlFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInternal3V3,
        PowerInternal5V,
        PowerInput24V,
        PowerBacklight20V,
        PowerMonitorCalibration,
        LeaderCommunication,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SourceRedundancy,
        SourceFunctionality,
        NonVolatileFileSystem,
        PCUPropulsionLine0Link,
        PCUPropulsionLine1Link,
        OnOffButton,
        RPMPlusButton,
        RPMMinusButton,
        GearboxButton,
        SteeringPlusButton,
        SteeringMinusButton,
        ReversePlusButton,
        ReverseMinusButton,
        AlarmSilenceButton,
        UpButton,
        DownButton,
        EnterButton,
        EscButton,
        DisplayControl,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(LCULocalControlFaultFlagID myLCULocalControlFaultFlagID, bool abbreviated = false);
    LCULocalControlFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::LCULocalControlFaultFlagID fallback);
    static constexpr uint8_t LCULocalControlFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class VDRIUBusGuardianFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANBus,
        VDRIUExternalInterfaceLink,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(VDRIUBusGuardianFaultFlagID myVDRIUBusGuardianFaultFlagID, bool abbreviated = false);
    VDRIUBusGuardianFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::VDRIUBusGuardianFaultFlagID fallback);
    static constexpr uint8_t VDRIUBusGuardianFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class VDRIUExternalInterfaceFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInternal5V,
        PowerInternal3V3,
        PowerMonitorCalibration,
        LeaderCommunication,
        VDRIUBusGuardian0Link,
        VDRIUBusGuardian1Link,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        SourceRedundancy,
        NonVolatileFileSystem,
        SourceFunctionality,
        PowerOutputSerial,
        TimeNotSet,
        InvalidHardwareTable,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(VDRIUExternalInterfaceFaultFlagID myVDRIUExternalInterfaceFaultFlagID, bool abbreviated = false);
    VDRIUExternalInterfaceFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::VDRIUExternalInterfaceFaultFlagID fallback);
    static constexpr uint8_t VDRIUExternalInterfaceFaultFlagIDWidth = 6;

    // Abbreviations must be used for a fault name greater than 29 characters
    enum class xJUConsoleFaultFlagID : uint8_t
    {
        // 0x0
        UnitMaturity = 0,
        PowerInput48V,
        PowerInternal5V,
        PowerMonitorCalibration,
        LeaderCommunication,
        CANCrossBus,
        ApplicationEnvironment,
        LoadedApplication,
        NodeRecordVersion,
        NodeRecordContent,
        NonVolatileFileSystem,
        Axis0,
        Axis1,
        Axis2,
        TakeControlButton,
        VirtualAnchorButton,
        StationKeepingButton,
        InvalidHardwareTable,
        FailsafeDisconnected,
        SourceFunctionality,
        PowerInternal3V3,
        SystemConstraintsExceeded,
        ParameterKey,
        NonVolatileStorageDevice,
        Number,
    };

    const char* ToString(xJUConsoleFaultFlagID myxJUConsoleFaultFlagID, bool abbreviated = false);
    xJUConsoleFaultFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::xJUConsoleFaultFlagID fallback);
    static constexpr uint8_t xJUConsoleFaultFlagIDWidth = 6;

    enum class ErrorState : uint8_t
    {
        // 0x0
        None = 0,
        Active,
        Healed,
        Reactivated,
        Error,
    };

    const char* ToString(ErrorState myErrorState, bool abbreviated = false);
    ErrorState StringTo(const char* pinput, HamJet::Types::AVX3Types::ErrorState fallback);
    static constexpr uint8_t ErrorStateWidth = 3;

    enum class RemoteErrorID : uint8_t
    {
        // 0x0
        None = 0,
        TooManyErrors,
        SourceRedundancy,
        Power,
        DisplayNavigationInput,
        AlarmAcknowledgeInput,
        ForeignNodes,
        PropulsionLineLocation,
        LeaderRedundancy,
        MissingNodes,
        NoRemoteControlSetInControl,
        LostPropulsionSystemFunctionality,
        ThrustVectorControl,
        AdvancedControlsGPSLossOfComms,
        AdvancedControlsGPSPowerFault,
        AdvancedControlsGPSDegraded,
        AdvancedControlsDifferentialGPS,
        AdvancedControlsMaximumThrust,
        AdvancedControlsMotionSensorFault,
        DisallowedGPSSoftwareVersion,
        AdvancedControlsMeasurements,
        DisplayLost,
        TimeNotSet,
        RegistrationRequired,
        VoyageDataRecorderInterfacePower,
        VoyageDataRecorderInterfaceMissing,
        AdvancedControlsPrecluded,
        HandHeldRemoteDisconnected,
        SystemConstraintsExceeded,
        FailsafeDisconnected,
        DEPRECATEDEnergyStorageSystemStatusLost,
        NetworkIntegrity,
        JETlinkAddressClaimFailure,
        JETlinkDemandTimeout,
        BowThrusterRPMSensorLost,
        BowThrusterFaultInput,
        BowThrusterFaultInputSwitch,
        BowThrusterHydraulicOilLevelLow,
        BowThrusterHydraulicOilTemperatureHigh,
        BowThrusterHydraulicOilLevelSensor,
        BowThrusterHydraulicOilTemperatureSensor,
        BowThrusterHydraulicOilPressureLow,
        BowThrusterHydraulicOilPressureHigh,
        BowThrusterHydraulicOilPressureSensor,
        ParameterKey,
        AdvancedControlsControlInput,
        LostElectricalSystemInterfaceRedundancy,
        LostElectricalSystemInterfaceFunctionality,
        LostElectricControlSystemRedundancy,
        LostElectricControlSystem,
        LostBatterySystemControllerRedundancy,
        LostBatterySystemController,
        Count,
    };

    const char* ToString(RemoteErrorID myRemoteErrorID, bool abbreviated = false);
    RemoteErrorID StringTo(const char* pinput, HamJet::Types::AVX3Types::RemoteErrorID fallback);
    static constexpr uint8_t RemoteErrorIDWidth = 6;

    enum class DEPRECATEDPropulsionLineErrorID : uint8_t
    {
        // 0x0
        None = 0,
        TooManyErrors,
        SourceRedundancy,
        ExternalPower,
        RemoteSupplyPower,
        InternalPower,
        HydraulicOilLevelLow,
        HydraulicOilTemperatureHigh,
        HydraulicOilLevelSensor,
        HydraulicOilTemperatureSensor,
        JetSteeringPosition,
        JetReverseDuctPosition,
        JetSteeringFeedback,
        JetReverseDuctFeedback,
        BackflushThrottleExceeded,
        BackflushTimeExceeded,
        LostJetFunctionality,
        RemoteGearboxDemand,
        RemoteThrottleDemand,
        LostBackupControlFunctionality,
        LostRemoteControl,
        LostShaftRPM,
        ForeignNodes,
        NodeRecord,
        LeaderRedundancy,
        MissingNodes,
        ShaftNotRotating,
        ThrottleControl,
        PowerRedundancy,
        ThrustVectorControl,
        RemoteSteeringDemand,
        RemoteReverseDemand,
        ThrottleActuatorRedundancy,
        HydraulicOilPressureLow,
        HydraulicOilPressureHigh,
        HydraulicOilPressureSensor,
        BearingOilLevelLow,
        BearingOilTemperatureHigh,
        BearingOilPressureCritical,
        BearingOilLevelSensor,
        BearingOilTemperatureSensor,
        BearingOilPressureSensor,
        GearboxControl,
        SolenoidControlRedundancy,
        LocalOnOffInput,
        LocalThrottleInput,
        LocalGearboxInput,
        LocalSteeringInput,
        LocalReverseInput,
        LocalNavigationInput,
        LocalAlarmSilenceInput,
        LocalDisplayControl,
        LocalInputLost,
        BackupPrecludedByLocal,
        SystemConstraintsExceeded,
        ElectricMachineFeedback,
        NetworkIntegrity,
        InternalCombustionAndElectricMachineRPMControlConflict,
        HybridTransitionFailedToEngageGearbox,
        HybridTransitionFailedToDisengageGearbox,
        HybridTransitionFailedToEngageAuxiliaryClutch,
        HybridTransitionFailedToDisengageAuxiliaryClutch,
        UncommandedGearChange,
        UncommandedAuxiliaryClutchChange,
        Count,
    };

    const char* ToString(DEPRECATEDPropulsionLineErrorID myDEPRECATEDPropulsionLineErrorID, bool abbreviated = false);
    DEPRECATEDPropulsionLineErrorID StringTo(const char* pinput, HamJet::Types::AVX3Types::DEPRECATEDPropulsionLineErrorID fallback);
    static constexpr uint8_t DEPRECATEDPropulsionLineErrorIDWidth = 6;

    enum class PropulsionLineErrorID : uint8_t
    {
        // 0x0
        None = 0,
        TooManyErrors,
        SourceRedundancy,
        ExternalPower,
        RemoteSupplyPower,
        InternalPower,
        HydraulicOilLevelLow,
        HydraulicOilTemperatureHigh,
        HydraulicOilLevelSensor,
        HydraulicOilTemperatureSensor,
        JetSteeringPosition,
        JetReverseDuctPosition,
        JetSteeringFeedback,
        JetReverseDuctFeedback,
        BackflushThrottleExceeded,
        BackflushTimeExceeded,
        LostJetFunctionality,
        RemoteGearboxDemand,
        RemoteThrottleDemand,
        LostBackupControlFunctionality,
        LostRemoteControl,
        LostShaftRPM,
        ForeignNodes,
        NodeRecord,
        LeaderRedundancy,
        MissingNodes,
        ShaftNotRotating,
        ThrottleControl,
        PowerRedundancy,
        ThrustVectorControl,
        RemoteSteeringDemand,
        RemoteReverseDemand,
        ThrottleActuatorRedundancy,
        HydraulicOilPressureLow,
        HydraulicOilPressureHigh,
        HydraulicOilPressureSensor,
        BearingOilLevelLow,
        BearingOilTemperatureHigh,
        BearingOilPressureCritical,
        BearingOilLevelSensor,
        BearingOilTemperatureSensor,
        BearingOilPressureSensor,
        GearboxControl,
        SolenoidControlRedundancy,
        LocalOnOffInput,
        LocalThrottleInput,
        LocalGearboxInput,
        LocalSteeringInput,
        LocalReverseInput,
        LocalNavigationInput,
        LocalAlarmSilenceInput,
        LocalDisplayControl,
        LocalInputLost,
        BackupPrecludedByLocal,
        SystemConstraintsExceeded,
        ElectricMachineFeedback,
        NetworkIntegrity,
        InternalCombustionAndElectricMachineRPMControlConflict,
        HybridTransitionFailedToEngageGearbox,
        HybridTransitionFailedToDisengageGearbox,
        HybridTransitionFailedToEngageAuxiliaryClutch,
        HybridTransitionFailedToDisengageAuxiliaryClutch,
        UncommandedGearChange,
        UncommandedAuxiliaryClutchChange,
        UncommandedHighRatioChange,
        HighRatioControlFailure,
        JETFighterExternalThrottleDemandTooHigh,
        JETFighterExternalThrottleDemandTooLow,
        JETFighterPumpClutchActive,
        JETFighterExternalFaultInput,
        ExtendedIO,
        JetShaftFreewheeling,
        ShaftBrakeActivated,
        ShaftBrakeInhibited,
        ShaftBrakeEngaged,
        ShaftBrakeFollowup,
        ShaftBrakeFailure,
        ShaftBrakeOutput,
        ElectricMachineInterface,
        ElectricMachineControlComms,
        DPxDeniedByLocal,
        DPxDeniedByBackup,
        DPxDeniedByRemoteOverride,
        DPxDeniedByDirect1,
        DPxDeniedByDirect2,
        DPxDeniedEmergencyDisengage,
        DPxDeniedEngineLocal,
        DPxDeniedGearboxNotInDrive,
        DPxDeniedNoGearboxControl,
        DPxDeniedNoEngineControl,
        DPxDeniedNoJetControl,
        DPxDeniedInvalidDemand,
        NoDPxControl,
        DPRedundancy,
        Count,
    };

    const char* ToString(PropulsionLineErrorID myPropulsionLineErrorID, bool abbreviated = false);
    PropulsionLineErrorID StringTo(const char* pinput, HamJet::Types::AVX3Types::PropulsionLineErrorID fallback);
    static constexpr uint8_t PropulsionLineErrorIDWidth = 8;

    enum class BackupErrorID : uint8_t
    {
        // 0x0
        None = 0,
        TooManyErrors,
        SourceRedundancy,
        Power,
        OnOffInput,
        ThrottleInput,
        GearboxInput,
        SteeringInput,
        ReverseInput,
        MissingSomeBackup,
        MissingAllBackup,
        ForeignNodes,
        SystemConstraintsExceeded,
        ParameterKey,
        Count,
    };

    const char* ToString(BackupErrorID myBackupErrorID, bool abbreviated = false);
    BackupErrorID StringTo(const char* pinput, HamJet::Types::AVX3Types::BackupErrorID fallback);
    static constexpr uint8_t BackupErrorIDWidth = 6;

    // Where the same underlying Error condition, usually mapped to the same Notification, can be detected at multiple levels of components,
    // (i.e. may be subcoded differently) the convention is to append the Error name with something to disambiguate the component in parentheses.
    // E.G. (String), (String Group), (ECS). This makes the enum codename a little harder to read, but increases consistency
    // and reduces confusion when dealing with these sorts of Errors at the xml level.
    // This is not done where components just so happen to have the same types of Errors, only when the underlying Error condition is actually the same or similar enough.
    // It is also not done where the same underlying Error condition is detected by multiple systems, but refer to the same component.
    // Otherwise, a single condition can cause multiple Errors without actually adding any extra information, which can saturate the limited number of Errors able to be reported.
    enum class ElectricalSystemErrorID : uint16_t
    {
        // 0x0
        None = 0,
        TooManyErrors,
        InternalPower,
        LeaderRedundancy,
        SourceRedundancy,
        DEPRECATEDElectricalControlSystemConnection,
        DEPRECATEDElectricalControlSystemComms,
        DEPRECATEDElectricalControlSystemTimeout,
        DEPRECATEDBatterySystemControllerConnection,
        DEPRECATEDBatterySystemControllerComms,
        LostElectricMachineOutput,
        ElectricMachineRPMChangedUnexpectedly,
        ElectricMachineRPMNotFollowingUp,
        ElectricMachineRPMUnknown,
        ElectricMachinePowerChangedUnexpectedly,
        ElectricMachinePowerNotFollowingUp,
        ElectricMachinePowerUnknown,
        ElectricMachineTorqueChangedUnexpectedly,
        ElectricMachineTorqueNotFollowingUp,
        ElectricMachineTorqueUnknown,
        ElectricMachineModeUnknown,
        ElectricMachineEnteredOffUnexpectedly,
        ElectricMachineEnteredRPMUnexpectedly,
        ElectricMachineEnteredPowerUnexpectedly,
        ElectricMachineEnteredTorqueUnexpectedly,
        ElectricMachineFailedToEnterOff,
        ElectricMachineFailedToEnterRPM,
        ElectricMachineFailedToEnterPower,
        ElectricMachineFailedToEnterTorque,
        ACIsolatorsOpen,
        BatteryCellTemperatureCriticallyHigh,
        BatteryCellTemperatureLow,
        BatteryCellVoltageHigh,
        BatteryChargeCurrentDeviation,
        BatteryControlSystem,
        BatteryConverter24VSupplyRedundancy,
        BatteryConverterComms,
        BatteryConverterCooling,
        BatteryConverterCurrentHigh,
        BatteryConverterEmergencyStop,
        BatteryConverterFault,
        BatteryConverterIGBT,
        BatteryConverterLocalControl,
        BatteryConverterShortCircuit,
        BatteryConverterSoftware,
        BatteryConverterTemperatureHigh,
        BatteryConverterTemperatureHighWarning,
        BatteryConverterVoltageHigh,
        BatteryCooling,
        BatteryCurrentHigh,
        BatteryCurrentHighWarning,
        BatteryEmergencyStopActivated,
        BatteryExtractorFanFailure,
        BatteryFault,
        BatteryFilterCoilPackTemperatureHigh,
        BatteryFilterCoilPackTemperatureHighWarning,
        BatteryConverterFuse,
        BatteryGroundFault,
        BatteryHVCabinetDoorOpen,
        BatteryHVILHVMainCabinet,
        BatteryHVILStringConnector,
        BatteryInitialisation,
        BatteryInterlocked,
        BatteryIOUnitModbusCommsLost,
        BatteryLocalControlActivated,
        BatteryLowStateOfCharge,
        BatteryMaintenanceChargeWarning,
        BatteryMissingStringCurrentSensor,
        BatteryNoDriveReadyFeedback,
        BatteryProtectionChargeOvercurrent,
        BatteryProtectionDischargeOvercurrent,
        BatteryProtectionHVIL,
        BatteryProtectionNoComms,
        BatteryProtectionOverheat,
        BatteryProtectionOvervoltage,
        BatteryProtectionUndervoltage,
        BatterySpaceDoorOpen,
        BatterySpaceFireDetected,
        BatterySpaceFireDetection,
        BatterySpaceGasDetectedStringGroup,
        BatterySpaceGasDetection,
        BatterySpaceAmbientTemperatureHigh,
        BatterySpaceCO2High,
        BatteryContactorFault,
        BatteryCurrentDeviation,
        BatteryServiceSwitchActivated,
        BatteryInternalCommsLost,
        BatteryTemperatureHigh,
        BatteryTemperatureHighWarning,
        BatteryTemperatureLow,
        BatteryVoltageHigh,
        BatteryVoltageLow,
        BatteryVoltageLowWarning,
        CoolerFuse,
        DCLink24VSupplyRedundancy,
        DCLinkCapacitorOverpressure,
        DCLinkFault,
        DCLinkInsulation,
        DCLinkVoltageHigh,
        DCLinkVoltageHighWarning,
        DCLinkVoltageLow,
        DCLinkVoltageLowWarning,
        DCLinkVoltageMeasurement,
        ElectricMachineDBearingTemperatureSensor,
        ElectricMachineDEndTemperature,
        ElectricMachineDEndTemperatureWarning,
        ElectricMachineFault,
        ElectricMachineInitialisation,
        ElectricMachineNBearingTemperatureSensor,
        ElectricMachineNEndTemperature,
        ElectricMachineNEndTemperatureWarning,
        ElectricMachineTemperatureHigh,
        ElectricMachineTemperatureHighWarning,
        ElectricMachineWindingTemperature,
        ElectricMachineWindingTemperatureWarning,
        ElectricPropulsionCooling,
        ElectricalControlSystem24VSupplyRedundancy,
        ElectricalControlSystemBatteryComms,
        ElectricalControlSystemFault,
        PropulsionInverter24VSupplyRedundancy,
        PropulsionInverterComms,
        PropulsionInverterCurrentHigh,
        PropulsionInverterDCLinkVoltageLow,
        PropulsionInverterEmergencyStop,
        PropulsionInverterFault,
        PropulsionInverterFrequency,
        PropulsionInverterFuse,
        PropulsionInverterIGBT,
        PropulsionInverterInLocalControl,
        PropulsionInverterInitialisation,
        PropulsionInverterPowerLimit,
        PropulsionInverterShortCircuit,
        PropulsionInverterSoftware,
        PropulsionInverterSpeed,
        PropulsionInverterTemperatureHigh,
        PropulsionInverterTemperatureHighWarning,
        PropulsionInverterVoltageHigh,
        GeneratorEngineControllerTripped,
        GeneratorEngineEmergencyStop,
        GeneratorElectricMachineUWindingTemperatureWarning,
        GeneratorElectricMachineVWindingTemperatureWarning,
        GeneratorElectricMachineWWindingTemperatureWarning,
        GeneratorElectricMachineUWindingTemperature,
        GeneratorElectricMachineVWindingTemperature,
        GeneratorElectricMachineWWindingTemperature,
        GeneratorElectricMachineUWindingTemperatureSensor,
        GeneratorElectricMachineVWindingTemperatureSensor,
        GeneratorElectricMachineWWindingTemperatureSensor,
        GeneratorInverterFuse,
        GeneratorInverterStartTimeout,
        GeneratorInverterHardware,
        GeneratorInverterCurrentHigh,
        GeneratorInverterVoltageHigh,
        GeneratorInverterDCVoltageLow,
        GeneratorInverterShortCircuit,
        GeneratorInverterOverSpeed,
        GeneratorInverterOverFrequency,
        GeneratorInverterTripped,
        GeneratorInverterSoftware,
        GeneratorInverterPhaseLoss,
        GeneratorInverterCommunicationTimeout,
        GeneratorInverterEmergencyStop,
        GeneratorInverterBaseplateTemperatureHighWarning,
        GeneratorInverterJunctionTemperatureHighWarning,
        GeneratorInverterTemperatureHigh,
        GeneratorInverterPowerLimit,
        GeneratorInverterResolver,
        GeneratorInverterEarth,
        GeneratorInverterLocalControlCommunicationTimeout,
        PropulsionInverterHardware,
        PropulsionInverterTripped,
        PropulsionInverterPhaseLoss,
        PropulsionInverterResolver,
        PropulsionInverterEarth,
        PropulsionInverterBaseplateTemperatureHighWarning,
        PropulsionInverterJunctionTemperatureHighWarning,
        PropulsionInverterLocalControlCommunicationTimeout,
        ElectricMachineUWindingTemperatureWarning,
        ElectricMachineVWindingTemperatureWarning,
        ElectricMachineWWindingTemperatureWarning,
        ElectricMachineUWindingTemperature,
        ElectricMachineVWindingTemperature,
        ElectricMachineWWindingTemperature,
        ElectricMachineUWindingTemperatureSensor,
        ElectricMachineVWindingTemperatureSensor,
        ElectricMachineWWindingTemperatureSensor,
        HouseLoadFilterTemperatureHighWarning,
        HouseLoadTransformerUWindingTemperatureHighWarning,
        HouseLoadTransformerVWindingTemperatureHighWarning,
        HouseLoadTransformerWWindingTemperatureHighWarning,
        HouseLoadFilterTemperatureSensor,
        HouseLoadTransformerUWindingTemperatureSensor,
        HouseLoadTransformerVWindingTemperatureSensor,
        HouseLoadTransformerWWindingTemperatureSensor,
        HouseLoadFilterTemperatureHigh,
        HouseLoadTransformerUWindingTemperatureHigh,
        HouseLoadTransformerVWindingTemperatureHigh,
        HouseLoadTransformerWWindingTemperatureHigh,
        HouseLoadInverterTripped,
        HouseLoadInverterInLocalControl,
        HouseLoadInverterCurrentHigh,
        HouseLoadInverterVoltageHigh,
        HouseLoadInverterDCLinkVoltageLow,
        HouseLoadInverterTemperatureHigh,
        HouseLoadInverterEmergencyStop,
        HouseLoadInverterFrequencyLow,
        HouseLoadInverterFrequencyHigh,
        HouseLoadInverterShortCircuitFault,
        HouseLoadInverterHardware,
        HouseLoadInverterSoftware,
        HouseLoadInverterIGBT,
        HouseLoadInverterInitialisation,
        HouseLoadInverterFuse,
        HouseLoadInverterFailedToEstablishLocalGrid,
        HouseLoadInverterComms,
        HouseLoadInverterBaseplateTemperatureHighWarning,
        HouseLoadInverterJunctionTemperatureHighWarning,
        HouseLoadInverterPowerLimit,
        HouseLoadInverterLocalControlComms,
        BatteryConverterTripped,
        BatteryConverterDCLinkVoltageLow,
        BatteryConverterHardware,
        BatteryConverterUnexpectedStop,
        BatteryConverterUWindingTemperatureHigh,
        BatteryConverterVWindingTemperatureHigh,
        BatteryConverterWWindingTemperatureHigh,
        BatteryConverterBaseplateTemperatureHighWarning,
        BatteryConverterJunctionTemperatureHighWarning,
        BatteryConverterUWindingTemperatureHighWarning,
        BatteryConverterVWindingTemperatureHighWarning,
        BatteryConverterWWindingTemperatureHighWarning,
        BatteryConverterUWindingTemperatureSensor,
        BatteryConverterVWindingTemperatureSensor,
        BatteryConverterWWindingTemperatureSensor,
        ElectricalControlSystemToBatteryControlSystemComms,
        BatteryCellTemperatureHigh,
        BatteryCellVoltageHighWarning,
        BatteryCellVoltageLowWarning,
        BatteryCellVoltageLow,
        BatteryLowTemperatureChargeCurrentHigh,
        BatterySafetyShutdown,
        BatteryCellTemperatureCriticallyHighString,
        BatteryCellTemperatureHighString,
        BatteryCellVoltageHighString,
        BatteryCellVoltageHighWarningString,
        BatteryCellVoltageLowString,
        BatteryCellVoltageLowWarningString,
        BatteryContactorFaultString,
        BatteryCurrentHighWarningString,
        BatteryEmergencyStopActivatedString,
        BatteryGroundFaultString,
        BatteryInternalCommsLostString,
        BatteryLowTemperatureChargeCurrentHighString,
        BatteryStringCellsOutOfBalance,
        BatterySafetyShutdownString,
        BatteryTemperatureHighString,
        BatteryTemperatureHighWarningString,
        BatteryCoolantLeak,
        BatteryCoolantInletTemperatureHigh,
        BatteryCoolantOutletTemperatureHigh,
        BatteryCoolantTemperatureSensor,
        VesselModeCommandToOffNotAccepted,
        VesselModeCommandToOffTimedOut,
        DCLinkFailedToGoOffline,
        VesselModeResetToOffNotAccepted,
        VesselModeResetToOffTimedOut,
        DEPRECATEDVesselModeResetToOffFailed,
        VesselModeUnexpectedlyChangedToOff,
        VesselModeCommandToElectricNotAccepted,
        VesselModeCommandToElectricTimedOut,
        DEPRECATEDVesselModeCommandToElectricFailed,
        VesselModeResetToElectricNotAccepted,
        VesselModeResetToElectricTimedOut,
        DEPRECATEDVesselModeResetToElectricFailed,
        VesselModeUnexpectedlyChangedToElectric,
        VesselModeCommandToHybridNotAccepted,
        VesselModeCommandToHybridTimedOut,
        DEPRECATEDVesselModeCommandToHybridFailed,
        VesselModeResetToHybridNotAccepted,
        VesselModeResetToHybridTimedOut,
        DEPRECATEDVesselModeResetToHybridFailed,
        VesselModeUnexpectedlyChangedToHybrid,
        VesselModeCommandToDieselElectricNotAccepted,
        VesselModeCommandToDieselElectricTimedOut,
        DEPRECATEDVesselModeCommandToDieselElectricFailed,
        VesselModeResetToDieselElectricNotAccepted,
        VesselModeResetToDieselElectricTimedOut,
        DEPRECATEDVesselModeResetToDieselElectricFailed,
        VesselModeUnexpectedlyChangedToDieselElectric,
        GeneratorStartedUnexpectedly,
        BatteryHVILOpenString,
        BatteryControllerRedundancyLost,
        BatteryStringRedundancyLost,
        BatteryServiceRequired,
        BatteryPreChargeTimedOut,
        BatteryPreChargeFailedOverEnergyLimit,
        BatteryPreChargeFailedOverTemperatureLimit,
        BatteryControlSystemCommsRedundancy,
        BatteryConverterVoltageSensor,
        BatterySpaceGasDetectedECS,
        DCLinkShoreChargingDiodeTemperatureSensor,
        DCLinkTemperatureHighWarning,
        DCLinkTemperatureHigh,
        DCLinkVoltageSensor,
        ElectricalControlSystem24VSupply,
        ElectricalControlSystemIOTerminal,
        GeneratorDCCurrentSensor,
        GeneratorEngineRPMFeedbackSensor,
        GeneratorInverter24VSupplyRedundancy,
        HouseLoadInverter24VSupplyRedundancy,
        PropulsionInverterEmergencyStopInput,
        BatteryLowStateOfChargeAndGeneratorStarted,
        GeneratorStartedDueToBatteryFault,
        GeneratorEngineStartFailed,
        GeneratorEngineNoLongerReadyWarning,
        GeneratorEngineNoLongerReady,
        GeneratorEngineNotFollowingReferenceWarning,
        GeneratorEngineNotFollowingReference,
        GeneratorInverterHighTemperaturePowerLimit,
        DEPRECATEDPropulsionInverterLowVoltagePowerLimit,
        PropulsionInverterHighTemperaturePowerLimit,
        BatteryTripped,
        BatteryUnexpectedStop,
        BatteryStatusLost,
        ShoreChargeController24VSupplyRedundancy,
        ShoreChargeControllerSoftware,
        ShoreChargeControllerToVehicleCommunicationsLost,
        ShoreChargerCommunicationFault,
        ShoreChargerDeniedRestartRequest,
        ShoreChargerIncompatible,
        ShoreChargerIncompatibleMaximumVoltage,
        ShoreChargerIncompatibleMinimumCurrent,
        ShoreChargerIncompatibleMinimumVoltage,
        ShoreChargerInitiatedShutdown,
        ShoreChargerIsolationTimeout,
        ShoreChargerReportsFault,
        ShoreChargerReportsIsolationFault,
        ShoreChargingACTemperatureSensor,
        ShoreChargingCurrentSensor,
        ShoreChargingDCTemperatureSensor,
        ShoreChargingDCLinkVoltageSensor,
        ShoreChargingEmergencyStopActivated,
        ShoreChargingFailedToEstablishDCOnlyHighLevelCommunication,
        ShoreChargingHighVoltageContactorFault,
        ShoreChargingHighVoltageContactorFeedback,
        ShoreChargingHighVoltageContactorNotOpen,
        ShoreChargingHighVoltageContactorOpenedWhileCharging,
        ShoreChargingHighVoltageSystemNotReady,
        ShoreChargingHighLevelCommunicationFault,
        ShoreChargingHighLevelCommunicationIncompatible,
        ShoreChargingInappropriateACUnlockPermisson,
        ShoreChargingInletVoltageSensor,
        ShoreChargingLockFault,
        ShoreChargingLockFeedbackMeasurement,
        ShoreChargingLockOpenedWhileLocked,
        ShoreChargingLowLevelCommunicationFault,
        ShoreChargingMissingLockPermission,
        ShoreChargingMissingShoreChargerLimits,
        ShoreChargingMissingVehicleParameters,
        ShoreChargingNormalShutdownTimeout,
        ShoreChargingPermissionRevokedWhileClosingHighVoltageContactors,
        ShoreChargingPlugFault,
        ShoreChargingPlugRemovedWhileCharging,
        ShoreChargingPlugTemperatureHigh,
        ShoreChargingProximityPilotInvalid,
        ShoreChargingReverseCurrent,
        ShoreChargingSafetyShutdownUnspecified,
        ShoreChargingSafetyShutdownChargePilot,
        ShoreChargingSafetyShutdownControllerCurrentDraw,
        ShoreChargingSafetyShutdownControllerPowerSupplyVoltageHigh,
        ShoreChargingSafetyShutdownControllerPowerSupplyVoltageLow,
        ShoreChargingSafetyShutdownControllerSetup,
        ShoreChargingSafetyShutdownControllerSoftware,
        ShoreChargingSafetyShutdownControllerTemperatureHigh,
        ShoreChargingSafetyShutdownDCTemperatureSensor,
        ShoreChargingSafetyShutdownEmergencyStopActivated,
        ShoreChargingSafetyShutdownHardwareInterlock,
        ShoreChargingSafetyShutdownHighVoltageContactor,
        ShoreChargingSafetyShutdownLock,
        ShoreChargingSafetyShutdownPlugRemoved,
        ShoreChargingSafetyShutdownPotentiallyUnlockedPlugWithHighVoltageContactorsClosed,
        ShoreChargingSafetyShutdownReverseCurrent,
        ShoreChargingSafetyShutdownTemperatureHigh,
        ShoreChargingSafetyShutdownVesselControllerComms,
        ShoreChargingUnexpectedError,
        ShoreChargingWeldingDetectionSequenceFailed,
        ShoreChargingHighVoltageContactorsUnderconnected,
        GeneratorStoppedUnexpectedly,
        GeneratorInverterInLocalControl,
        BatteryLowStateOfChargeWarning,
        HouseLoadInverterBreakerOpen,
        VesselModeCommandToShoreChargingNotAccepted,
        VesselModeCommandToShoreChargingTimedOut,
        BatteryFailedToConnect,
        VesselModeResetToShoreChargingNotAccepted,
        VesselModeResetToShoreChargingTimedOut,
        BatteryFailedToFullyConnect,
        VesselModeUnexpectedlyChangedToShoreCharging,
        DCLinkShoreChargingDiodeTemperatureHighWarning,
        DCLinkShoreChargingDiodeTemperatureHigh,
        GeneratorStartFailed,
        DCLinkInsulationMonitorDisabledUnexpectedly,
        GeneratorControlModuleTripped,
        HouseLoadControlModuleTripped,
        BatteryControlModuleTripped,
        PropulsionControlModuleTripped,
        Count,
    };

    const char* ToString(ElectricalSystemErrorID myElectricalSystemErrorID, bool abbreviated = false);
    ElectricalSystemErrorID StringTo(const char* pinput, HamJet::Types::AVX3Types::ElectricalSystemErrorID fallback);
    static constexpr uint8_t ElectricalSystemErrorIDWidth = 9;

    enum class NotificationState : uint8_t
    {
        // 0x0
        None = 0,
        Active,
        Healed,
        Reactivated,
        Error,
    };

    const char* ToString(NotificationState myNotificationState, bool abbreviated = false);
    NotificationState StringTo(const char* pinput, HamJet::Types::AVX3Types::NotificationState fallback);
    static constexpr uint8_t NotificationStateWidth = 3;

    // Diagnostic Code - Identifies a diagnostic entry. Analogous to SPN (Suspect
    // Parameter Number) in SAE-J1939.
    enum class DiagnosticCode : uint16_t
    {
        // 0x0
        None = 0,
        // 0xffff
        Invalid = 65535,
        // 0xb000
        FirstElectricalSystemDiagnosticCode = 45056,
        // 0xb0ff
        LastElectricalSystemDiagnosticCode = 45311,
        // 0xb100
        ReservedForTransfluidSystemDiagnosticCodes,
        // 0xb1ff
        EndofTransfluidSystemDiagnosticCodes = 45567,
        // 0xb300
        XCPElectricalSystemFaults = 45824,
        XCPElectricPropulsionLineFaults,
        XCPElectricMachineRPMFeedback,
        XCPElectricMachineModeFeedback,
        XCPElectricMachinePTIModeIsActive,
        XCPElectricMachinePTOModeIsActive,
        XCPElectricMachinePTIModeIsAvailable,
        XCPElectricMachinePTOModeIsAvailable,
        XCPElectricMachineGearboxInterlock,
        XCPEnergyStorageSystemStatus,
        XCPEnergyStorageSystemStateOfCharge,
        XCPEnergyStorageSystemDischargePower,
        // 0xc000
        BatteryStateOfCharge = 49152,
        BatteryStateOfHealth,
        BatteryNumberOfActiveStrings,
        BatteryAvailableChargeEnergy,
        BatteryAvailableDischargeEnergy,
        ECSModbusTCPClientHasConnectionFault,
        ECSModbusTCPClientHasInternalFault,
        ECSModbusTCPClientLastCycleRequestErrors,
        ECSModbusTCPClientUnexpectedADUs,
        ECSModbusTCPClientExceptionCount,
        ECSModbusTCPClientLastException,
        ECSModbusTCPClientCycleTime,
        ECSModbusTCPClientServerIPAddress,
        ECSModbusTCPClientServerPort,
        BSCModbusTCPClientHasConnectionFault,
        BSCModbusTCPClientHasInternalFault,
        BSCModbusTCPClientLastCycleRequestErrors,
        BSCModbusTCPClientUnexpectedADUs,
        BSCModbusTCPClientExceptionCount,
        BSCModbusTCPClientLastException,
        BSCModbusTCPClientCycleTime,
        BSCModbusTCPClientServerIPAddress,
        BSCModbusTCPClientServerPort,
        ModuleManualEnableRequestCount,
        ModuleManualDisableRequestCount,
        EthernetMuxHolderUnitGUID,
        EthernetMuxHolderIPAddress,
        EthernetMuxIsFitted,
        HasEthernetMux,
        WantsEthernetMux,
        TotalSeenRedundantPeerCount,
        CurrentlySeenRedundantPeerCount,
        ECSModbusTCPClientCycleReadCount,
        ECSModbusTCPClientInterReadDelay,
        BSCModbusTCPClientCycleReadCount,
        BSCModbusTCPClientInterReadDelay,
        TCPStatistics,
        UDPStatistics,
        ICMPStatistics,
        IPStatistics,
        IPFRAGStatistics,
        ARPStatistics,
        InternetLinkStatistics,
        InternetHeapStatistics,
        RawPCBMemoryStatistics,
        UDPPCBMemoryStatistics,
        TCPPCBMemoryStatistics,
        TCPPCBListenMemoryStatistics,
        TCPSegmentationMemoryStatistics,
        TCPReassemblyMemoryStatistics,
        FragmentedPBUFMemoryStatistics,
        TimeoutMemoryStatistics,
        PBUFMemoryStatistics,
        PBUFPoolStatistics,
        // 0xd000
        SystemNetworkFetchedPDUs = 53248,
        SystemNetworkSentPDUs,
        SystemNetworkUnfetchedPDUs,
        SystemNetworkUnsentPDUs,
        SystemNetwork0FetchedPDUs,
        SystemNetwork0SentPDUs,
        SystemNetwork0UnfetchedPDUs,
        SystemNetwork0UnsentPDUs,
        SystemNetwork1FetchedPDUs,
        SystemNetwork1SentPDUs,
        SystemNetwork1UnfetchedPDUs,
        SystemNetwork1UnsentPDUs,
        BackupNetworkFetchedPDUs,
        BackupNetworkSentPDUs,
        BackupNetworkUnfetchedPDUs,
        BackupNetworkUnsentPDUs,
        ExternalNetworkFetchedPDUs,
        ExternalNetworkSentPDUs,
        ExternalNetworkUnfetchedPDUs,
        ExternalNetworkUnsentPDUs,
        SystemRingBusFetchedFrames,
        SystemRingBusSentFrames,
        SystemRingBusUnfetchedFrames,
        SystemRingBusUnsentFrames,
        SystemRingBusSendQueueCount,
        SystemRingBusSendQueueMax,
        PropulsionLineBusFetchedFrames,
        PropulsionLineBusSentFrames,
        PropulsionLineBusUnfetchedFrames,
        PropulsionLineBusUnsentFrames,
        PropulsionLineBusSendQueueCount,
        PropulsionLineBusSendQueueMax,
        CrossBusFetchedFrames,
        CrossBusSentFrames,
        CrossBusUnfetchedFrames,
        CrossBusUnsentFrames,
        CrossBusSendQueueCount,
        CrossBusSendQueueMax,
        BackupBusFetchedFrames,
        BackupBusSentFrames,
        BackupBusUnfetchedFrames,
        BackupBusUnsentFrames,
        BackupBusSendQueueCount,
        BackupBusSendQueueMax,
        ExtensionBusFetchedFrames,
        ExtensionBusSentFrames,
        ExtensionBusUnfetchedFrames,
        ExtensionBusUnsentFrames,
        ExtensionBusSendQueueCount,
        ExtensionBusSendQueueMax,
        NMEA2000BusFetchedFrames,
        NMEA2000BusSentFrames,
        NMEA2000BusUnfetchedFrames,
        NMEA2000BusUnsentFrames,
        NMEA2000BusSendQueueCount,
        NMEA2000BusSendQueueMax,
        MainMicroBusFetchedFrames,
        MainMicroBusSentFrames,
        MainMicroBusUnfetchedFrames,
        MainMicroBusUnsentFrames,
        MainMicroBusSendQueueCount,
        MainMicroBusSendQueueMax,
        MainAMicroBusFetchedFrames,
        MainAMicroBusSentFrames,
        MainAMicroBusUnfetchedFrames,
        MainAMicroBusUnsentFrames,
        MainAMicroBusSendQueueCount,
        MainAMicroBusSendQueueMax,
        MainBMicroBusFetchedFrames,
        MainBMicroBusSentFrames,
        MainBMicroBusUnfetchedFrames,
        MainBMicroBusUnsentFrames,
        MainBMicroBusSendQueueCount,
        MainBMicroBusSendQueueMax,
        PeerMicroTunnel0BusFetchedFrames,
        PeerMicroTunnel0BusSentFrames,
        PeerMicroTunnel0BusUnfetchedFrames,
        PeerMicroTunnel0BusUnsentFrames,
        PeerMicroTunnel0BusSendQueueCount,
        PeerMicroTunnel0BusSendQueueMax,
        PeerMicroTunnel1BusFetchedFrames,
        PeerMicroTunnel1BusSentFrames,
        PeerMicroTunnel1BusUnfetchedFrames,
        PeerMicroTunnel1BusUnsentFrames,
        PeerMicroTunnel1BusSendQueueCount,
        PeerMicroTunnel1BusSendQueueMax,
        BackupMicroBusFetchedFrames,
        BackupMicroBusSentFrames,
        BackupMicroBusUnfetchedFrames,
        BackupMicroBusUnsentFrames,
        BackupMicroBusSendQueueCount,
        BackupMicroBusSendQueueMax,
        APIMicroBusFetchedFrames,
        APIMicroBusSentFrames,
        APIMicroBusUnfetchedFrames,
        APIMicroBusUnsentFrames,
        APIMicroBusSendQueueCount,
        APIMicroBusSendQueueMax,
        COMMicroBusFetchedFrames,
        COMMicroBusSentFrames,
        COMMicroBusUnfetchedFrames,
        COMMicroBusUnsentFrames,
        COMMicroBusSendQueueCount,
        COMMicroBusSendQueueMax,
        GateMicroBusFetchedFrames,
        GateMicroBusSentFrames,
        GateMicroBusUnfetchedFrames,
        GateMicroBusUnsentFrames,
        GateMicroBusSendQueueCount,
        GateMicroBusSendQueueMax,
        XIMicroBusFetchedFrames,
        XIMicroBusSentFrames,
        XIMicroBusUnfetchedFrames,
        XIMicroBusUnsentFrames,
        XIMicroBusSendQueueCount,
        XIMicroBusSendQueueMax,
        BusBridgeFetchedFrames,
        BusBridgeSentFrames,
        BusBridgeUnfetchedFrames,
        BusBridgeUnsentFrames,
        BusBridgeBridgedFrames,
        BusBridgeUnbridgedFrames,
        SystemRingCANReceivedFrameCount,
        SystemRingCANTransmittedFrameCount,
        SystemRingCANTransmitErrorCount,
        SystemRingCANReceiveOverrunCount,
        SystemRingCANBusOffCount,
        SystemRingCANModeChangeCount,
        SystemRingCANHasFault,
        SystemRingCANDeviceReceiveErrorCount,
        SystemRingCANDeviceTransmitErrorCount,
        PropulsionLineCANReceivedFrameCount,
        PropulsionLineCANTransmittedFrameCount,
        PropulsionLineCANTransmitErrorCount,
        PropulsionLineCANReceiveOverrunCount,
        PropulsionLineCANBusOffCount,
        PropulsionLineCANModeChangeCount,
        PropulsionLineCANHasFault,
        PropulsionLineCANDeviceReceiveErrorCount,
        PropulsionLineCANDeviceTransmitErrorCount,
        CrossCANReceivedFrameCount,
        CrossCANTransmittedFrameCount,
        CrossCANTransmitErrorCount,
        CrossCANReceiveOverrunCount,
        CrossCANBusOffCount,
        CrossCANModeChangeCount,
        CrossCANHasFault,
        CrossCANDeviceReceiveErrorCount,
        CrossCANDeviceTransmitErrorCount,
        BackupCANReceivedFrameCount,
        BackupCANTransmittedFrameCount,
        BackupCANTransmitErrorCount,
        BackupCANReceiveOverrunCount,
        BackupCANBusOffCount,
        BackupCANModeChangeCount,
        BackupCANHasFault,
        BackupCANDeviceReceiveErrorCount,
        BackupCANDeviceTransmitErrorCount,
        ExtensionCANReceivedFrameCount,
        ExtensionCANTransmittedFrameCount,
        ExtensionCANTransmitErrorCount,
        ExtensionCANReceiveOverrunCount,
        ExtensionCANBusOffCount,
        ExtensionCANModeChangeCount,
        ExtensionCANHasFault,
        ExtensionCANDeviceReceiveErrorCount,
        ExtensionCANDeviceTransmitErrorCount,
        NMEA2000CANReceivedFrameCount,
        NMEA2000CANTransmittedFrameCount,
        NMEA2000CANTransmitErrorCount,
        NMEA2000CANReceiveOverrunCount,
        NMEA2000CANBusOffCount,
        NMEA2000CANModeChangeCount,
        NMEA2000CANHasFault,
        NMEA2000CANDeviceReceiveErrorCount,
        NMEA2000CANDeviceTransmitErrorCount,
        MainMicroLinkCANReceivedFrameCount,
        MainMicroLinkCANTransmittedFrameCount,
        MainMicroLinkCANReceiveErrorCount,
        MainMicroLinkCANTransmitErrorCount,
        MainAMicroLinkCANReceivedFrameCount,
        MainAMicroLinkCANTransmittedFrameCount,
        MainAMicroLinkCANReceiveErrorCount,
        MainAMicroLinkCANTransmitErrorCount,
        MainBMicroLinkCANReceivedFrameCount,
        MainBMicroLinkCANTransmittedFrameCount,
        MainBMicroLinkCANReceiveErrorCount,
        MainBMicroLinkCANTransmitErrorCount,
        PeerMicroLinkTunnelACANReceivedFrameCount,
        PeerMicroLinkTunnelACANTransmittedFrameCount,
        PeerMicroLinkTunnelACANReceiveErrorCount,
        PeerMicroLinkTunnelACANTransmitErrorCount,
        PeerMicroLinkTunnelBCANReceivedFrameCount,
        PeerMicroLinkTunnelBCANTransmittedFrameCount,
        PeerMicroLinkTunnelBCANReceiveErrorCount,
        PeerMicroLinkTunnelBCANTransmitErrorCount,
        BackupMicroLinkCANReceivedFrameCount,
        BackupMicroLinkCANTransmittedFrameCount,
        BackupMicroLinkCANReceiveErrorCount,
        BackupMicroLinkCANTransmitErrorCount,
        COMMicroLinkCANReceivedFrameCount,
        COMMicroLinkCANTransmittedFrameCount,
        COMMicroLinkCANReceiveErrorCount,
        COMMicroLinkCANTransmitErrorCount,
        APIMicroLinkCANReceivedFrameCount,
        APIMicroLinkCANTransmittedFrameCount,
        APIMicroLinkCANReceiveErrorCount,
        APIMicroLinkCANTransmitErrorCount,
        GateMicroLinkCANReceivedFrameCount,
        GateMicroLinkCANTransmittedFrameCount,
        GateMicroLinkCANReceiveErrorCount,
        GateMicroLinkCANTransmitErrorCount,
        XIMicroLinkCANReceivedFrameCount,
        XIMicroLinkCANTransmittedFrameCount,
        XIMicroLinkCANReceiveErrorCount,
        XIMicroLinkCANTransmitErrorCount,
        MainMicroLinkNILReceivedFrameCount,
        MainMicroLinkNILSentFrameCount,
        MainMicroLinkNILReceiveErrorCount,
        MainMicroLinkNILSendErrorCount,
        MainAMicroLinkNILReceivedFrameCount,
        MainAMicroLinkNILSentFrameCount,
        MainAMicroLinkNILReceiveErrorCount,
        MainAMicroLinkNILSendErrorCount,
        MainBMicroLinkNILReceivedFrameCount,
        MainBMicroLinkNILSentFrameCount,
        MainBMicroLinkNILReceiveErrorCount,
        MainBMicroLinkNILSendErrorCount,
        PeerMicroLinkNILReceivedFrameCount,
        PeerMicroLinkNILSentFrameCount,
        PeerMicroLinkNILReceiveErrorCount,
        PeerMicroLinkNILSendErrorCount,
        BackupMicroLinkNILReceivedFrameCount,
        BackupMicroLinkNILSentFrameCount,
        BackupMicroLinkNILReceiveErrorCount,
        BackupMicroLinkNILSendErrorCount,
        APIMicroLinkNILReceivedFrameCount,
        APIMicroLinkNILSentFrameCount,
        APIMicroLinkNILReceiveErrorCount,
        APIMicroLinkNILSendErrorCount,
        COMMicroLinkNILReceivedFrameCount,
        COMMicroLinkNILSentFrameCount,
        COMMicroLinkNILReceiveErrorCount,
        COMMicroLinkNILSendErrorCount,
        GateMicroLinkNILReceivedFrameCount,
        GateMicroLinkNILSentFrameCount,
        GateMicroLinkNILReceiveErrorCount,
        GateMicroLinkNILSendErrorCount,
        XIMicroLinkNILReceivedFrameCount,
        XIMicroLinkNILSentFrameCount,
        XIMicroLinkNILReceiveErrorCount,
        XIMicroLinkNILSendErrorCount,
        MainMicroLinkUSARTSentByteCount,
        MainMicroLinkUSARTReceivedByteCount,
        MainMicroLinkUSARTReceiveErrorCount,
        MainMicroLinkUSARTReceiveOverrunCount,
        MainMicroLinkUSARTTransmitOverrunCount,
        MainAMicroLinkUSARTSentByteCount,
        MainAMicroLinkUSARTReceivedByteCount,
        MainAMicroLinkUSARTReceiveErrorCount,
        MainAMicroLinkUSARTReceiveOverrunCount,
        MainAMicroLinkUSARTTransmitOverrunCount,
        MainBMicroLinkUSARTSentByteCount,
        MainBMicroLinkUSARTReceivedByteCount,
        MainBMicroLinkUSARTReceiveErrorCount,
        MainBMicroLinkUSARTReceiveOverrunCount,
        MainBMicroLinkUSARTTransmitOverrunCount,
        PeerMicroLinkUSARTSentByteCount,
        PeerMicroLinkUSARTReceivedByteCount,
        PeerMicroLinkUSARTReceiveErrorCount,
        PeerMicroLinkUSARTReceiveOverrunCount,
        PeerMicroLinkUSARTTransmitOverrunCount,
        BackupMicroLinkUSARTSentByteCount,
        BackupMicroLinkUSARTReceivedByteCount,
        BackupMicroLinkUSARTReceiveErrorCount,
        BackupMicroLinkUSARTReceiveOverrunCount,
        BackupMicroLinkUSARTTransmitOverrunCount,
        APIMicroLinkUSARTSentByteCount,
        APIMicroLinkUSARTReceivedByteCount,
        APIMicroLinkUSARTReceiveErrorCount,
        APIMicroLinkUSARTReceiveOverrunCount,
        APIMicroLinkUSARTTransmitOverrunCount,
        COMMicroLinkUSARTSentByteCount,
        COMMicroLinkUSARTReceivedByteCount,
        COMMicroLinkUSARTReceiveErrorCount,
        COMMicroLinkUSARTReceiveOverrunCount,
        COMMicroLinkUSARTTransmitOverrunCount,
        GateMicroLinkUSARTSentByteCount,
        GateMicroLinkUSARTReceivedByteCount,
        GateMicroLinkUSARTReceiveErrorCount,
        GateMicroLinkUSARTReceiveOverrunCount,
        GateMicroLinkUSARTTransmitOverrunCount,
        XIMicroLinkUSARTSentByteCount,
        XIMicroLinkUSARTReceivedByteCount,
        XIMicroLinkUSARTReceiveErrorCount,
        XIMicroLinkUSARTReceiveOverrunCount,
        XIMicroLinkUSARTTransmitOverrunCount,
        // 0xd129
        MaxClaimedRXCANFrames,
        MaxClaimedTXCANFrames,
        MaxClaimedPDUs,
        MaxClaimedFastPacketDatablocks,
        RejectedRXCANFrameClaims,
        RejectedTXCANFrameClaims,
        RejectedPDUClaims,
        RejectedFastPacketDatablockClaims,
        HeapMemoryFree,
        MaxClaimedConnectedModeDatablocks,
        RejectedConnectedModeDatablockClaims,
        IdleThreadStackFree,
        ProcessStackFree,
        MainThreadStackFree,
        CommandThreadStackFree,
        PriorityTxMaxClaimedPDUs,
        PriorityTxRejectedPDUClaims,
        // 0xd1a0
        ACMicroBusFetchedFrames = 53664,
        ACMicroBusSentFrames,
        ACMicroBusUnfetchedFrames,
        ACMicroBusUnsentFrames,
        ACMicroBusSendQueueCount,
        ACMicroBusSendQueueMax,
        ACMicroLinkCANReceivedFrameCount,
        ACMicroLinkCANTransmittedFrameCount,
        ACMicroLinkCANReceiveErrorCount,
        ACMicroLinkCANTransmitErrorCount,
        ACMicroLinkNILReceivedFrameCount,
        ACMicroLinkNILSentFrameCount,
        ACMicroLinkNILReceiveErrorCount,
        ACMicroLinkNILSendErrorCount,
        ACMicroLinkUSARTSentByteCount,
        ACMicroLinkUSARTReceivedByteCount,
        ACMicroLinkUSARTReceiveErrorCount,
        ACMicroLinkUSARTReceiveOverrunCount,
        ACMicroLinkUSARTTransmitOverrunCount,
        LocalMicroBusFetchedFrames,
        LocalMicroBusSentFrames,
        LocalMicroBusUnfetchedFrames,
        LocalMicroBusUnsentFrames,
        LocalMicroBusSendQueueCount,
        LocalMicroBusSendQueueMax,
        LocalMicroLinkCANReceivedFrameCount,
        LocalMicroLinkCANTransmittedFrameCount,
        LocalMicroLinkCANReceiveErrorCount,
        LocalMicroLinkCANTransmitErrorCount,
        LocalMicroLinkNILReceivedFrameCount,
        LocalMicroLinkNILSentFrameCount,
        LocalMicroLinkNILReceiveErrorCount,
        LocalMicroLinkNILSendErrorCount,
        LocalMicroLinkUSARTSentByteCount,
        LocalMicroLinkUSARTReceivedByteCount,
        LocalMicroLinkUSARTReceiveErrorCount,
        LocalMicroLinkUSARTReceiveOverrunCount,
        LocalMicroLinkUSARTTransmitOverrunCount,
        ExternalSerial1USARTSentByteCount,
        ExternalSerial1USARTReceivedByteCount,
        ExternalSerial1USARTReceiveErrorCount,
        ExternalSerial1USARTReceiveOverrunCount,
        ExternalSerial1USARTTransmitOverrunCount,
        ExternalSerial2USARTSentByteCount,
        ExternalSerial2USARTReceivedByteCount,
        ExternalSerial2USARTReceiveErrorCount,
        ExternalSerial2USARTReceiveOverrunCount,
        ExternalSerial2USARTTransmitOverrunCount,
        HandheldRemoteNetworkFetchedPDUs,
        HandheldRemoteNetworkSentPDUs,
        HandheldRemoteNetworkUnfetchedPDUs,
        HandheldRemoteNetworkUnsentPDUs,
        HandheldRemoteBusFetchedFrames,
        HandheldRemoteBusSentFrames,
        HandheldRemoteBusUnfetchedFrames,
        HandheldRemoteBusUnsentFrames,
        HandheldRemoteBusSendQueueCount,
        HandheldRemoteBusSendQueueMax,
        EthMicroBusFetchedFrames,
        EthMicroBusSentFrames,
        EthMicroBusUnfetchedFrames,
        EthMicroBusUnsentFrames,
        EthMicroBusSendQueueCount,
        EthMicroBusSendQueueMax,
        EthMicroLinkCANReceivedFrameCount,
        EthMicroLinkCANTransmittedFrameCount,
        EthMicroLinkCANReceiveErrorCount,
        EthMicroLinkCANTransmitErrorCount,
        EthMicroLinkNILReceivedFrameCount,
        EthMicroLinkNILSentFrameCount,
        EthMicroLinkNILReceiveErrorCount,
        EthMicroLinkNILSendErrorCount,
        EthMicroLinkUSARTSentByteCount,
        EthMicroLinkUSARTReceivedByteCount,
        EthMicroLinkUSARTReceiveErrorCount,
        EthMicroLinkUSARTReceiveOverrunCount,
        EthMicroLinkUSARTTransmitOverrunCount,
        NMEA2000ACANReceivedFrameCount,
        NMEA2000ACANTransmittedFrameCount,
        NMEA2000ACANTransmitErrorCount,
        NMEA2000ACANReceiveOverrunCount,
        NMEA2000ACANBusOffCount,
        NMEA2000ACANModeChangeCount,
        NMEA2000ACANHasFault,
        NMEA2000ACANDeviceReceiveErrorCount,
        NMEA2000ACANDeviceTransmitErrorCount,
        NMEA2000BCANReceivedFrameCount,
        NMEA2000BCANTransmittedFrameCount,
        NMEA2000BCANTransmitErrorCount,
        NMEA2000BCANReceiveOverrunCount,
        NMEA2000BCANBusOffCount,
        NMEA2000BCANModeChangeCount,
        NMEA2000BCANHasFault,
        NMEA2000BCANDeviceReceiveErrorCount,
        NMEA2000BCANDeviceTransmitErrorCount,
        ETHReceivedFrameCount,
        ETHReceivedWithErrors,
        ETHTransmittedFrameCount,
        ETHTransmitErrorCount,
        ETHReceiveOverrunCount,
        ETHBusErrors,
        ETHLinkUps,
        ETHRemoteFaults,
        ETHPHYCommsErrors,
        ETHStatus,
        ETHMACAddressHigh,
        ETHMACAddressLow,
        ETHAutoNegotiationAdvertismentRegister,
        ETHAutoNegotiationLinkPartnerAbilityRegister,
        EthernetInterfaceFetchedFrames,
        EthernetInterfaceSentFrames,
        EthernetInterfaceUnfetchedFrames,
        EthernetInterfaceUnsentFrames,
        EthernetInterfaceGatewayIPAddress,
        EthernetInterfaceIPAddress,
        EthernetInterfaceNetworkMask,
        ExternalNetwork0FetchedPDUs,
        ExternalNetwork0SentPDUs,
        ExternalNetwork0UnfetchedPDUs,
        ExternalNetwork0UnsentPDUs,
        ExternalNetwork1FetchedPDUs,
        ExternalNetwork1SentPDUs,
        ExternalNetwork1UnfetchedPDUs,
        ExternalNetwork1UnsentPDUs,
        ExternalNetwork0CANTermination,
        ExternalNetwork1CANTermination,
        ACMicroBusSendQueueDiscarded,
        APIMicroBusSendQueueDiscarded,
        BackupBusSendQueueDiscarded,
        BackupMicroBusSendQueueDiscarded,
        COMMicroBusSendQueueDiscarded,
        CrossBusSendQueueDiscarded,
        EthMicroBusSendQueueDiscarded,
        ExtensionBusSendQueueDiscarded,
        GateMicroBusSendQueueDiscarded,
        HandheldRemoteBusSendQueueDiscarded,
        LocalMicroBusSendQueueDiscarded,
        MainMicroBusSendQueueDiscarded,
        MainAMicroBusSendQueueDiscarded,
        MainBMicroBusSendQueueDiscarded,
        NMEA2000BusSendQueueDiscarded,
        PeerMicroTunnel0BusSendQueueDiscarded,
        PeerMicroTunnel1BusSendQueueDiscarded,
        PropulsionLineBusSendQueueDiscarded,
        SystemRingBusSendQueueDiscarded,
        XIMicroBusSendQueueDiscarded,
        ExternalNetwork0SendQueueCount,
        ExternalNetwork0SendQueueMax,
        ExternalNetwork0SendQueueDiscarded,
        ExternalNetwork1SendQueueCount,
        ExternalNetwork1SendQueueMax,
        ExternalNetwork1SendQueueDiscarded,
        // 0xd300
        ADC1FSD = 54016,
        ADC1Status,
        ADC2FSD,
        ADC2Status,
        ADC3FSD,
        ADC3Status,
        MON_SERFSD,
        MON_SERStatus,
        MON_NMEA2KFSD,
        MON_NMEA2KStatus,
        MON_STN_BUSFSD,
        MON_STN_BUSStatus,
        MON_EXT_BUSFSD,
        MON_EXT_BUSStatus,
        MagADCFSD,
        MagADCStatus,
        PWRStationAFSD,
        PWRStationAStatus,
        PWRStationBFSD,
        PWRStationBStatus,
        SNSFSD,
        SNSStatus,
        AIO_A_ADCFSD,
        AIO_A_ADCStatus,
        AIO_B_ADCFSD,
        AIO_B_ADCStatus,
        // 0xd380
        ADC1_VTSLastReadValue = 54144,
        ADC1_VREFINTLastReadValue,
        ADC1_VBATLastReadValue,
        ADCMON_48VLastReadValue,
        ADCMON_5VLastReadValue,
        // 0xd3a0
        ADCMON_48V_CLastReadValue = 54176,
        ADCMON_5V_CLastReadValue,
        ADCMON_NMEA2K_VBUS_12V_N2LastReadValue,
        ADCMON_NMEA2K_VSENSE_12V_N2LastReadValue,
        ADCMON_NMEA2K_VBUS_12V_NLastReadValue,
        ADCMON_NMEA2K_VBUS_5V_NLastReadValue,
        ADCMON_NMEA2K_TEMPLastReadValue,
        ADCMON_SER_VBUS_12V_S2LastReadValue,
        ADCMON_SER_VSENSE_12V_S2LastReadValue,
        ADCMON_SER_VBUS_12V_SLastReadValue,
        ADCMON_SER_VBUS_5V_SLastReadValue,
        ADCMON_SER_TEMPLastReadValue,
        // 0xd3c0
        ADCBTN_VALastReadValue = 54208,
        ADCBTN_TCLastReadValue,
        ADCBTN_SKLastReadValue,
        ADCMON_5V_MBLastReadValue,
        ADCMON_5V_MHLastReadValue,
        ADCMAG_RLastReadValue,
        ADCMAG_XLastReadValue,
        ADCMAG_YLastReadValue,
        ADCMON_5V_MSLastReadValue,
        ADCMON_5V_MSFSDLastReadValue,
        // 0xd3e0
        ADCMON_STN_BUS_VBUS_48V_SM2LastReadValue = 54240,
        ADCMON_STN_BUS_VSENSE_48V_SM2LastReadValue,
        ADCMON_STN_BUS_VBUS_MON_5V_SMLastReadValue,
        ADCMON_STN_BUS_TEMPLastReadValue,
        ADCMON_EXT_BUS_VBUS_48V_E2LastReadValue,
        ADCMON_EXT_BUS_VSENSE_48V_E2LastReadValue,
        ADCMON_EXT_BUS_TEMPLastReadValue,
        // 0xd400
        ADCMON_13V6LastReadValue = 54272,
        ADCMON_12VLastReadValue,
        ADCMON_SNS_5VLastReadValue,
        ADCMON_JHPU_5VLastReadValue,
        ADCMON_FLEX_12VLastReadValue,
        ADCMON_RPM_12VLastReadValue,
        ADCFLEX_RESLastReadValue,
        ADCJHPU_TEMPLastReadValue,
        ADCJHPU_LVLLastReadValue,
        ADCBRNG_LVLLastReadValue,
        ADCFLEX_4TO20MALastReadValue,
        ADCMON_POS_5VLastReadValue,
        ADCSTRLastReadValue,
        ADCREVLastReadValue,
        // 0xd420
        ADCMON_BKLIGHTLastReadValue = 54304,
        ADCMON_24VLastReadValue,
        // 0xd440
        ADCMON_VOUTLastReadValue = 54336,
        // 0xd460
        ADCDM_SWLastReadValue = 54368,
        ADCBUF_RLastReadValue,
        ADCBUF_XLastReadValue,
        ADCBUF_YLastReadValue,
        ADCBUF_5VCLastReadValue,
        ADCMAG_0LastReadValue,
        ADCMAG_1LastReadValue,
        ADCMAG_2LastReadValue,
        // 0xd480
        ADCMON_3V3_ELastReadValue = 54400,
        ADCMON_5V_ELastReadValue,
        // 0xd4a0
        ADCMON_3V3_MLastReadValue = 54432,
        ADCMON_5V_MLastReadValue,
        ADCAIO_A_MON_REFLastReadValue,
        ADCAIO_A_MON_14V7LastReadValue,
        ADCAIO_A_MON_5VLastReadValue,
        ADCAIO_A_MON_OUT_LLastReadValue,
        ADCAIO_A_MON_OUT_HLastReadValue,
        ADCAIO_A_MON_IN1LastReadValue,
        ADCAIO_A_MON_IN2LastReadValue,
        ADCAIO_B_MON_REFLastReadValue,
        ADCAIO_B_MON_14V7LastReadValue,
        ADCAIO_B_MON_5VLastReadValue,
        ADCAIO_B_MON_OUT_LLastReadValue,
        ADCAIO_B_MON_OUT_HLastReadValue,
        ADCAIO_B_MON_IN1LastReadValue,
        ADCAIO_B_MON_IN2LastReadValue,
        // 0xd500
        ADCMON_13V2_JLastReadValue = 54528,
        ADCMON_9V_STRLastReadValue,
        ADCMON_9V_REVLastReadValue,
        ADCMON_5V_JLastReadValue,
        ADCMON_3V3_JLastReadValue,
        ADCMON_3V3_EGLastReadValue,
        ADCSNS_VOUTLastReadValue,
        ADCMON_POS_PWRLastReadValue,
        ADCPWR_STATION_A_VBUS_48V_SSLastReadValue,
        ADCPWR_STATION_A_VSENSE_48V_SSLastReadValue,
        ADCPWR_STATION_A_VBUS_5V_SSLastReadValue,
        ADCPWR_STATION_A_TEMPLastReadValue,
        ADCPWR_STATION_B_VBUS_48V_SSLastReadValue,
        ADCPWR_STATION_B_VSENSE_48V_SSLastReadValue,
        ADCPWR_STATION_B_VBUS_5V_SSLastReadValue,
        ADCPWR_STATION_B_TEMPLastReadValue,
        ADCSNS_PWR_MON_ALastReadValue,
        ADCSNS_FILT_ALastReadValue,
        ADCSNS_PWR_MON_BLastReadValue,
        ADCSNS_FILT_BLastReadValue,
        ADCSNS_PWR_MON_CLastReadValue,
        ADCSNS_FILT_CLastReadValue,
        ADCSNS_PWR_MON_DLastReadValue,
        ADCSNS_FILT_DLastReadValue,
        ADCSNS_PT100_BLastReadValue,
        ADCSNS_PT100_ALastReadValue,
        ADCT_P_MON_REFLastReadValue,
        ADCT_S_MON_REFLastReadValue,
        // 0xe200
        ElectricMachineModeFeedback = 57856,
        BatterySOC,
        BatteryDischargePower,
        BatteryTemperature,
        ElectricalSystemErrorList,
        ElectricMachineOffModeIsAvailable,
        ElectricMachineRPMModeIsAvailable,
        ElectricMachinePowerModeIsAvailable,
        ElectricMachineTorqueModeIsAvailable,
        ElectricMachineGearboxInterlock,
        BatteryStatus,
        BatteryVoltage,
        BatteryDischargeCurrent,
        ElectricMachineInLocal,
        ElectricMachineRPMFeedback,
        ElectricMachinePowerFeedback,
        ElectricMachineTorqueFeedback,
        TimeRemainingAtCurrentDischargePower,
        TimeToFullCharge,
        ShoreChargingChargePower,
        UserFacingStateOfCharge,
        ChargeLevel,
        InletStatusFlags,
        DCLinkStatus,
        SwitchboardAvailability,
        GensetAvailability,
        ElectricalSystemStartStopStatus,
        ElectricalSystemPowerMode,
        LockPermission,
        ChargePermission,
        InletVoltageDemand,
        ChargeCurrentDemand,
        TotalChargePower,
        ChargeState,
        PreChargeState,
        DisconnectorState,
        ActualInletVoltage,
        ActualChargeCurrent,
        InletTemperatureHighSide,
        InletTemperatureLowSide,
        GensetWarmUpStatus,
        EnergyStorageSystemHasFault,
        ShoreChargingState,
        ElectricMachinePowerLimitIsActive,
        ShoreChargingPlugLockCount,
        // 0xe300
        SetpointErrorSurge = 58112,
        SetpointErrorSway,
        SetpointErrorYaw,
        SetpointDeltaYaw,
        SetpointType,
        PositionFixStatus,
        SatelliteCount,
        HDOP,
        HeadingMode,
        ControlInputAllocationMethod,
        SwayAllocationMethod,
        // 0xe400
        BackupOnOff = 58368,
        BackupGearboxInput,
        BackupRPMIncrement,
        BackupRPMDecrement,
        BackupSteeringIncrement,
        BackupSteeringDecrement,
        BackupReverseIncrement,
        BackupReverseDecrement,
        // 0xe480
        FiFiOnOff = 58496,
        FiFiThrottleIdleInput,
        FiFiThrottleInput,
        // 0xe500
        TakeControlInput = 58624,
        SteeringInput,
        DEPRECATEDSteeringJoystickInput,
        ThrottleInput,
        ReverseInput,
        CombinedInput,
        MixedInput,
        // 0xe600
        JetSteeringFeedback = 58880,
        JetReverseFeedback,
        JetShaftSpeed,
        HydraulicOilLevel,
        HydraulicOilPressure,
        HydraulicOilTemperature,
        HydraulicOilLevelOK,
        HydraulicOilPressureOK,
        HydraulicOilTemperatureOK,
        BearingOilLevel,
        BearingOilPressure,
        BearingOilTemperature,
        BearingOilLevelOK,
        BearingOilPressureOK,
        BearingOilTemperatureOK,
        OpenLoopSteeringFeedback,
        OpenLoopReverseFeedback,
        LinearJetSteeringFeedback,
        LinearJetReverseFeedback,
        SteeringClosedLoopControlIsOK,
        ReverseClosedLoopControlIsOK,
        // 0xe700
        ReservedForFirstNTUSourceDiagnostic = 59136,
        // 0xe800
        BackupSteeringIncDecDemand = 59392,
        BackupReverseIncDecDemand,
        BackupThrottleIncDecDemand,
        BackupGearboxDemand,
        RequestingBackup,
        SteeringOutput,
        ApplySteeringRamp,
        ReverseOutput,
        ApplyReverseRamp,
        PhysicalGearboxOutput,
        ThrottleOutput,
        ApplyThrottleRamp,
        PropulsionLineMode,
        EmergencyDisengageActive,
        ControlGearboxFeedback,
        ControlSteeringFeedback,
        ControlReverseFeedback,
        ControlThrottleFeedback,
        ControlGearShiftInhibited,
        ControlForcedNeutral,
        DEPRECATEDIndicationGearboxFeedback,
        IndicationSteeringFeedback,
        IndicationReverseFeedback,
        IndicationShaftSpeedFeedback,
        SupplyAVoltage,
        SupplyBVoltage,
        PropulsionLineErrorList,
        BackupErrorList,
        // This is not a valid Source anymore, so the Source ID is deprecated.
        DEPRECATEDGearboxFeedback,
        ControlStationSharedGearboxInput,
        SupplyAStatus,
        SupplyBStatus,
        ControlXFeedback,
        ControlYFeedback,
        SteeringIncDecOutput,
        ReverseIncDecOutput,
        ForceOpenLoop,
        IndicationOpenLoopSteeringFeedback,
        IndicationOpenLoopReverseFeedback,
        BackupThrottleIncrementDemand,
        BackupThrottleDecrementDemand,
        LocalThrottleIncrementDemand,
        LocalThrottleDecrementDemand,
        ThrottleIncrementOutput,
        ThrottleDecrementOutput,
        InterlocksOverridden,
        HydraulicPowerIsPresent,
        JetSetupInProgress,
        RemoteGearboxControlAvailable,
        BackupGearboxControlAvailable,
        LocalGearboxControlAvailable,
        PropulsionLinePowerMode,
        ElectricMachineModeOutput,
        ElectricMachineRPMOutput,
        ElectricMachinePowerOutput,
        ElectricMachineTorqueOutput,
        IndicationElectricThrottleContributionFeedback,
        HybridElectricOutputIsAvailable,
        HybridBoostOutputIsAvailable,
        HybridDieselOutputIsAvailable,
        HybridGenerationOutputIsAvailable,
        PropulsionLinePowerModeIsLocked,
        PropulsionLineRPM,
        EngineState,
        EngineStartIsAllowed,
        ShiftInhibitPinState,
        ShiftIsInhibited,
        ShaftEngagementOutput,
        ControlShaftEngagementFeedback,
        LinearSteeringOutput,
        LinearReverseOutput,
        ForceOpenLoopSteeringInBackup,
        ForceOpenLoopReverseInBackup,
        ZeroThrustElectricStopIsActive,
        UpcomingPropulsionLineEvent,
        UpcomingPropulsionLineEventCountdown,
        AuxiliaryClutchOutput,
        DEPRECATEDRemoteGearboxControlStatus,
        PropulsionLineIndicationIsEnabled,
        VectorRampIsAtPosition,
        KeySwitchState,
        LinearThrottleOutput,
        ExtendedDigitalOutputState,
        ExtendedRelayOutputState,
        ExtendedAnalogOutput,
        GearboxHighRatioOutput,
        GearboxHighRatioIsEngaged,
        FiFiState,
        FiFiRequestDenied,
        ExternalFiFiRequestInput,
        FFSClutchEngaged,
        RequestingPumpStationMode,
        PumpStationThrottleDemand,
        DPInControlPriority,
        DPControlAzimuthFeedback,
        DPControlMagnitudeFeedback,
        DPIsAvailable,
        DPIsOverridden,
        DPxIsAllowedFlags,
        DPControlAvailableOutputIsOn,
        DPControlReadyOutputIsOn,
        DPControlAllowedOutputIsOn,
        EmergencyDisengageIsInProgress,
        ShaftBrakeStatus,
        JetShaftSpeedOutput,
        NextMode,
        NextDirectPropulsionPriority,
        RemoteGearboxControlStatus,
        PropulsionPowerLimitIsActive,
        JetOperatingTime,
        // 0xe900
        NavigationUpInput = 59648,
        NavigationSelectInput,
        NavigationDownInput,
        OperatingPositionGearboxInput,
        SoftButtonInput,
        IlluminationInput,
        AlarmAcknowledgementOrSilenceInput,
        NavigationUpAvailability,
        NavigationDownAvailability,
        NavigationSelectAvailability,
        SoftButtonAvailability,
        IndicatedNotification,
        NotificationSequenceNumber,
        AlarmAcknowledgement,
        WifiAccessPoint,
        AutopilotActivated,
        AutopilotSteeringInput,
        HybridAutomaticInput,
        HybridElectricInput,
        HybridBoostInput,
        HybridDieselInput,
        HybridGenerationInput,
        ClearElectricalSystemFaultsSequence,
        RemoteBackupOnOffPort,
        RemoteBackupOnOffStarboard,
        RemoteBackupOnOffAll,
        RemoteBackupZeroSpeed,
        RemoteBackupIdle,
        RemoteBackupRPMIncrement,
        RemoteBackupRPMDecrement,
        RemoteBackupSteeringIncrement,
        RemoteBackupSteeringDecrement,
        RemoteBackupReverseIncrement,
        RemoteBackupReverseDecrement,
        ClearElectricalSystemFaultsInput1,
        ClearElectricalSystemFaultsInput2,
        IndicatedNotificationSubCode,
        SeriesHybridGensetNominalInput,
        SeriesHybridGensetMaximumInput,
        ShoreChargingStartInput,
        ShoreChargingStopInput,
        ElectricalSystemStopInput1,
        ElectricalSystemStopInput2,
        ElectricalSystemSwitchboardStartInput1,
        ElectricalSystemSwitchboardStartInput2,
        ElectricalSystemGensetStartInput1,
        ElectricalSystemGensetStartInput2,
        VesselExtendedDigitalInputState,
        BeginGensetWarmUpInput1,
        BeginGensetWarmUpInput2,
        CancelGensetWarmUpInput1,
        CancelGensetWarmUpInput2,
        RemoteBackupPortGearboxControl,
        RemoteBackupCentreGearboxControl,
        RemoteBackupStarboardGearboxControl,
        // 0xea00
        RemoteSteeringDemand = 59904,
        RemoteReverseDemand,
        RemoteGearboxDemand,
        RemoteThrottleDemand,
        RemoteApplySteeringRamp,
        RemoteApplyReverseRamp,
        RemoteApplyThrottleRamp,
        RemoteBackupControllerIsActive,
        SyncCount,
        AlarmPresent,
        WarningPresent,
        CautionPresent,
        InControlSetContext,
        TakeControlAvailable,
        AreaIlluminationLevel,
        ErrorList,
        NotificationList,
        AutopilotState,
        AutopilotSteeringFeedback,
        ControlMode,
        ControlAction,
        ControlMethod,
        RemoteXDemand,
        RemoteYDemand,
        ThrustScalingFactor,
        Gain,
        RemoteMinimumThrottleDemand,
        ControlTransferLocked,
        StationKeepingIsAvailable,
        VirtualAnchorIsAvailable,
        RegistrationStatus,
        RemoteSteeringInput,
        ControlInputAtZeroSpeedPosition,
        PowerMode,
        InHybridAutomatic,
        HybridAutomaticIsAvailable,
        HybridElectricIsAvailable,
        HybridBoostIsAvailable,
        HybridDieselIsAvailable,
        HybridGenerationIsAvailable,
        RemoteBackupSteeringInOpenLoop,
        RemoteBackupReverseInOpenLoop,
        HeadingAndVelocityIsAvailable,
        PropulsionLinesAreAvailable,
        VesselIndicationIsEnabled,
        NightVisionModeIsAvailable,
        RemoteApplyVectorRamp,
        BackupSteeringDemand,
        BackupReverseDemand,
        BackupThrottleDemand,
        RemoteBackupApplySteeringRamp,
        RemoteBackupApplyReverseRamp,
        RemoteBackupApplyThrottleRamp,
        BowThrustIsAllocatable,
        RemoteMaximumThrottle,
        SurgeAheadEnvelopeScalingFactor,
        SurgeAsternEnvelopeScalingFactor,
        SwayEnvelopeScalingFactor,
        YawEnvelopeScalingFactor,
        FiFiAllowed,
        RequestingFiFi,
        FiFiControlSetThrottleDemand,
        AutomaticShaftEngagementEnabled,
        ExtendedDigitalInputState,
        ExtendedAnalogInput,
        DPControlEnableInput,
        DPControlAzimuthDemand,
        DPControlMagnitudeDemand,
        DigitalInput1,
        DigitalInput2,
        DigitalInput3,
        DigitalInput4,
        DigitalInput5,
        DigitalInput6,
        DigitalInput7,
        DigitalInput8,
        DigitalInput9,
        DigitalInput10,
        DigitalOutput1,
        DigitalOutput2,
        DigitalOutput3,
        DigitalOutput4,
        DigitalOutput5,
        DigitalOutput6,
        DigitalOutput7,
        DigitalOutput8,
        DigitalOutput9,
        DigitalOutput10,
        AnalogInput1,
        AnalogInput2,
        AnalogInput3,
        AnalogInput4,
        AnalogOutput1,
        AnalogOutput2,
        Relay1,
        Relay2,
        BatteryDischargeIsAllowed,
        GensetContributionDemand,
        ShoreChargingStartIsAvailable,
        ShoreChargingStopIsAvailable,
        ElectricalSystemResetComponent,
        ElectricalSystemResetScope,
        ElectricalSystemResetInstance,
        ElectricalSystemResetSystemInstance,
        ElectricalSystemResetSubSystemInstance,
        ShoreChargingInletLockIsAllowed,
        ElectricalSystemOperation,
        ElectricalSystemOperationComponent,
        ElectricalSystemOperationScope,
        ElectricalSystemOperationInstance,
        ElectricalSystemOperationSystemInstance,
        ElectricalSystemOperationSubSystemInstance,
        ElectricalSystemStopIsAvailable1,
        ElectricalSystemStopIsAvailable2,
        ElectricalSystemSwitchboardStartIsAvailable1,
        ElectricalSystemSwitchboardStartIsAvailable2,
        ElectricalSystemGensetStartIsAvailable1,
        ElectricalSystemGensetStartIsAvailable2,
        BeginGensetWarmUpIsAvailable1,
        BeginGensetWarmUpIsAvailable2,
        CancelGensetWarmUpIsAvailable1,
        CancelGensetWarmUpIsAvailable2,
        RemoteBackupGearboxDemand,
        VectoredControlIsAvailable,
        // 0xeb00
        ReservedForFirstXIUSourceDiagnostic = 60160,
        // 0xec00
        SurgeInput = 60416,
        SwayInput,
        YawInput,
        VirtualAnchorInput,
        StationKeepingInput,
        HoldInput,
        GainDecrementInput,
        GainIncrementInput,
        SurgeInputAtMaximum,
        SwayInputAtMaximum,
        YawInputAtMaximum,
        // 0xed00
        LocalSteeringIncDecDemand = 60672,
        LocalReverseIncDecDemand,
        LocalThrottleIncDecDemand,
        LocalGearboxDemand,
        RequestingLocal,
        // 0xee00
        IdleAdjustmentOverride = 60928,
        ThreeAxisGainOverride,
        AutopilotIsAllowedOverride,
        HeadingInput,
        VelocityInput,
        SurgeThrustInput,
        YawThrustInput,
        RateOfTurnLimitInput,
        ControlModeInput,
        ExternalHybridPowerModeOutput,
        ExternalHybridPowerModeSequenceOutput,
        ExternalHybridThrottleOutput,
        ExternalHybridPowerModeFeedback,
        ExternalHybridDieselModeAvailable,
        ExternalHybridElectricModeAvailable,
        ExternalHybridBoostModeAvailable,
        ExternalHybridGenerationModeAvailable,
        ExternalHybridPropulsionLineRPMFeedback,
        ExternalHybridThrottleLimit,
        ExternalHybridThrottleAttenuation,
        AssociatedAlarmAcknowledgementOrSilenceInput,
        // 0xef00
        BowThrusterThrustXDemand = 61184,
        BowThrusterThrustYDemand,
        BowThrusterActivateDemand,
        // 0xf000
        MainTaskRunTime = 61440,
        CommandTaskRunTime,
        AssertionLine,
        LastResetType,
        AssertionReference,
        // 0xf005
        PowerExternal5V,
        PowerInput48V,
        PowerInputA24V,
        PowerInputB24V,
        PowerInputCrossBus48V,
        PowerInternal3V3,
        PowerInternal3V3M,
        PowerInternal5V,
        PowerInternal5VA,
        PowerInternal5VB,
        PowerInternal5VIA,
        PowerInternal5VIB,
        PowerInternal5VM,
        PowerInternal5VS,
        PowerInternal5VX,
        PowerInternal12V,
        PowerInternal13V6,
        // Not fitted for VCU Rev. C boards and newer
        PowerInternalSystemRingBus5V,
        PowerOutputBackupBus48V,
        PowerOutputCrossBus48V,
        PowerOutputExtensionBus48V,
        PowerOutputFlex12V,
        PowerOutputGearboxExternal24V,
        PowerOutputGearboxInternal24V,
        PowerOutputJHPU5V,
        PowerOutputPosition5V,
        PowerOutputPropulsionLineBusA24V,
        PowerOutputPropulsionLineBusB24V,
        PowerOutputPropulsionLineBusA48V,
        PowerOutputPropulsionLineBusB48V,
        PowerOutputRPM12V,
        PowerOutputSensor5V,
        PowerOutputSystemRingBus24V,
        PowerOutputSystemRingBus48V,
        PowerInternal5VSensor,
        PowerInternal5VHandle,
        PowerInternal5VBase,
        PowerExternalCAN12V,
        PowerExternalCAN12VI,
        PowerExternalCAN5V,
        PowerExternalSerial12V,
        PowerExternalSerial12VI,
        PowerExternalSerial5V,
        PowerBacklight20V,
        PowerInput24V,
        PowerCommonThrottle3V3,
        PowerGearboxControl5V,
        PowerGearboxControl3V3,
        PowerGearboxInputDrive3V8,
        PowerGearboxInputNeutral3V8,
        PowerGearboxInputBackflush3V8,
        PowerOutputPropulsionLineBusA5V,
        PowerOutputPropulsionLineBusB5V,
        PowerInputA24VRaw,
        PowerInputA3V8,
        PowerInputB24VRaw,
        PowerInputB3V8,
        PowerBacklight24V,
        MicroprocessorTemperature,
        PowerInputAV,
        PowerInputBV,
        PowerInternal24V,
        PowerInternal3V3E,
        PowerOutputSensorA,
        PowerOutputSensorB,
        PowerOutputSensorC,
        PowerOutputSensorD,
        PowerStationA48V,
        PowerStationB48V,
        PowerPosition,
        PowerSteering9V,
        PowerReverse9V,
        PowerPrimaryThrottleRef,
        PowerSecondaryThrottleRef,
        PowerAnalogue5VA,
        PowerAnalogue14V7A,
        PowerAnalogueVREFA,
        PowerAnalogue5VB,
        PowerAnalogue14V7B,
        PowerAnalogueVREFB,
        // 0xf100
        FileSaveTime = 61696,
        NodeRecordContent,
        CANTermination,
        ConfigurableFaultStatusRegister,
        MainJobSlowestRunTime,
        MainJobSlowestDescription,
        CommandJobSlowestRunTime,
        CommandJobSlowestDescription,
        PerformanceMonitor0Description,
        PerformanceMonitor0,
        PerformanceMonitor1Description,
        PerformanceMonitor1,
        PerformanceMonitor2Description,
        PerformanceMonitor2,
        PerformanceMonitor3Description,
        PerformanceMonitor3,
        PerformanceMonitor4Description,
        PerformanceMonitor4,
        PerformanceMonitor5Description,
        PerformanceMonitor5,
        PerformanceMonitor6Description,
        PerformanceMonitor6,
        PerformanceMonitor7Description,
        PerformanceMonitor7,
        PerformanceMonitor8Description,
        PerformanceMonitor8,
        PerformanceMonitor9Description,
        PerformanceMonitor9,
        ErrorPollTime,
        FaultPollTime,
        FileSystemBlockCapacity,
        FileSystemUnallocatedBlocks,
        FileSystemBlockByteSize,
        FileSystemDeviceFailureCount,
        AbortLinkReference,
        // 0xf300
        GPSLatitude = 62208,
        GPSLongitude,
        GPSHeading,
        Northings,
        Eastings,
        SurgeVelocity,
        SwayVelocity,
        HeaveVelocity,
        NorthingsError,
        EastingsError,
        SurgeVelocityError,
        SwayVelocityError,
        HeaveVelocityError,
        RollVelocity,
        PitchVelocity,
        YawVelocity,
        AntennaOffsetX,
        AntennaOffsetY,
        AntennaOffsetZ,
        PitchAngle,
        RollAngle,
        YawAngle,
        SetPointHeadingDelta,
        SetPointHeadingError,
        SetPointSurgeError,
        SetPointSwayError,
        AdvancedControlMode,
        PositionFixStatusTime,
        SurgeAcceleration,
        SwayAcceleration,
        HeaveAcceleration,
        VRUOrientationQw,
        VRUOrientationQx,
        VRUOrientationQy,
        VRUOrientationQz,
        IMUStatus,
        GPSSoftwareVersion,
        VRUSoftwareVersionMajor,
        VRUSoftwareVersionMinor,
        VRUSoftwareVersionRevision,
        VRUSoftwareVersionBuildNumber,
        VRUSoftwareVersionSvnRevision,
        GPSNorthVelocity,
        GPSEastVelocity,
        IMUUpdatesPerSecond,
        // 0xf400
        ReservedForFirstBIUDiagnostic = 62464,
        // 0xf500
        ReservedForFirstCIUDiagnostic = 62720,
        // 0xf600
        SteeringSensor = 62976,
        ReverseSensor,
        ReverseFailedFlags,
        ReverseDegradedFlags,
        SteeringFailedFlags,
        SteeringDegradedFlags,
        SteeringControllerOutput,
        ReverseControllerOutput,
        LinearSteeringControllerOutput,
        LinearReverseControllerOutput,
        // 0xf700
        UnexpectedCrossBusUnitGUID = 63232,
        MissingExpectedCrossBusUnitGUID,
        // 0xf800
        GearboxFeedback = 63488,
        UnexpectedPropulsionLineBusUnitGUID,
        MissingExpectedPropulsionLineBusUnitGUID,
        UnexpectedBackupBusUnitGUID,
        MissingExpectedBackupBusUnitGUID,
        GearboxDriveOutputCurrent,
        GearboxNeutralOutputCurrent,
        GearboxBackflushOutputCurrent,
        UnexpectedLocalBusUnitGUID,
        MissingExpectedLocalBusUnitGUID,
        ThrottleIdleSwitch,
        SelectedThrottleSurface,
        PrimaryThrottleVoltageInternal,
        SecondaryThrottleVoltageInternal,
        PrimaryThrottleCurrentInternal,
        SecondaryThrottleCurrentInternal,
        PrimaryThrottleFrequencyFeedback,
        SecondaryThrottleFrequencyFeedback,
        PrimaryThrottleDutyCycleFeedback,
        SecondaryThrottleDutyCycleFeedback,
        AuxiliaryRelay1,
        AuxiliaryRelay2,
        IdleSwitch1,
        IdleSwitch2,
        EngineInLocal,
        BatteryAHasFault,
        BatteryBHasFault,
        BatteryAIsSelected,
        BatteryAIsPreferred,
        BatteryAFaultCount,
        BatteryBFaultCount,
        // 0xf81f
        AutopilotRudderInputVoltage,
        // 0xf820
        AutopilotRudderOutputVoltage,
        GearboxDriveFeedback,
        GearboxNeutralFeedback,
        GearboxBackflushFeedback,
        ShiftInhibit1,
        ShiftInhibit2,
        JetSetupShaftEngagementState,
        JetSetupShaftEngagementLastError,
        HybridMaximumElectricRPM,
        HybridMaximumDieselRPM,
        HybridMaximumGenerationRPM,
        HybridMaximumBoostRPM,
        IdleRPM,
        MaximumRPM,
        MaximumGenerationPowerRPM,
        ElectricMachineForcedNeutral,
        // 0xf900
        ReservedForFirstSDUDiagnostic = 63744,
        // 0xfa00
        RingBusBroken = 64000,
        RingBusBrokenCount,
        UnexpectedSystemRingBusUnitGUID,
        MissingExpectedSystemRingBusUnitGUID,
        UnexpectedExtensionBusUnitGUID,
        MissingExpectedExtensionBusUnitGUID,
        RingBusStatus,
        RingBusMessageOrbitTime,
        // 0xff00
        BowThrusterFaultInput = 65280,
        BowThrusterFaultInputOK,
        BowThrusterState,
        BowThrusterThrustXFeedback,
        BowThrusterThrustYFeedback,
        BowThrusterRPM,
        BowThrusterIsAvailableInput,
        BowThrusterIsAvailableInputOK,
        BowThrusterDeployOutput,
    };

    const char* ToString(DiagnosticCode myDiagnosticCode, bool abbreviated = false);
    DiagnosticCode StringTo(const char* pinput, HamJet::Types::AVX3Types::DiagnosticCode fallback);
    static constexpr uint8_t DiagnosticCodeWidth = 16;

    enum class SupplyID : uint8_t
    {
        // 0x0
        Invalid = 0,
        SupplyA,
        SupplyB,
    };

    const char* ToString(SupplyID mySupplyID, bool abbreviated = false);
    SupplyID StringTo(const char* pinput, HamJet::Types::AVX3Types::SupplyID fallback);
    static constexpr uint8_t SupplyIDWidth = 2;

    enum class AxisSupervisorFailedFlagID : uint8_t
    {
        // 0x0: The controller is in the 'Error' state
        ControllerError = 0,
        // PV is 'bad' through being lost or in error
        PVBad,
        // PV is in error
        PVError,
        // SP is 'bad' through being lost or in error
        SPBad,
        // SP is in error
        SPError,
        // Follow-up failure where the controller failed to move when it was expected to do so requested
        Stuck,
        Number,
    };

    const char* ToString(AxisSupervisorFailedFlagID myAxisSupervisorFailedFlagID, bool abbreviated = false);
    AxisSupervisorFailedFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::AxisSupervisorFailedFlagID fallback);
    static constexpr uint8_t AxisSupervisorFailedFlagIDWidth = 6;

    enum class AxisSupervisorDegradedFlagID : uint8_t
    {
        // 0x0: Position was disturbed and couldn't be recovered
        Disturbed = 0,
        // Gave up controlling after not reaching the SP
        GaveUp,
        // Valve supply is bad. PENDING:(NE) - Not currently checked or set
        Supply,
        // X valve current sense is bad. PENDING:(NE) - Not currently checked or set
        XCurrentSense,
        // Y valve current sense is bad. PENDING:(NE) - Not currently checked or set
        YCurrentSense,
        // X valve solenoid voltage is bad. PENDING:(NE) - Not currently checked or set
        XSolenoidV,
        // Y valve solenoid voltage is bad. PENDING:(NE) - Not currently checked or set
        YSolenoidV,
        Number,
    };

    const char* ToString(AxisSupervisorDegradedFlagID myAxisSupervisorDegradedFlagID, bool abbreviated = false);
    AxisSupervisorDegradedFlagID StringTo(const char* pinput, HamJet::Types::AVX3Types::AxisSupervisorDegradedFlagID fallback);
    static constexpr uint8_t AxisSupervisorDegradedFlagIDWidth = 6;

    enum class JetSetupMeasurement : uint8_t
    {
        Cancel = 0,
        EndStops,
        IDeadband,
    };

    const char* ToString(JetSetupMeasurement myJetSetupMeasurement, bool abbreviated = false);
    JetSetupMeasurement StringTo(const char* pinput, HamJet::Types::AVX3Types::JetSetupMeasurement fallback);
    static constexpr uint8_t JetSetupMeasurementWidth = 3;

    enum class JetSetupStep : uint8_t
    {
        Cancel = 0,
        Finish,
        FindMovement,
        FindEndStop,
        CaptureEndStop,
        ReturnToMiddle,
        GoToPosition,
    };

    const char* ToString(JetSetupStep myJetSetupStep, bool abbreviated = false);
    JetSetupStep StringTo(const char* pinput, HamJet::Types::AVX3Types::JetSetupStep fallback);
    static constexpr uint8_t JetSetupStepWidth = 3;

    // Has an SDUGUIType that must remain aligned with this type
    enum class JetSetupResult : uint8_t
    {
        Measuring = 0,
        Succeed,
        WrongDirection,
        InvalidMeasurement,
        TooFarFromMiddle,
        FailedCommanding,
        MaximumCurrentReached,
    };

    const char* ToString(JetSetupResult myJetSetupResult, bool abbreviated = false);
    JetSetupResult StringTo(const char* pinput, HamJet::Types::AVX3Types::JetSetupResult fallback);
    static constexpr uint8_t JetSetupResultWidth = 4;

    enum class JetSetupShaftEngagementState : uint8_t
    {
        Unknown = 0,
        Neutral,
        Engaging,
        Drive,
    };

    const char* ToString(JetSetupShaftEngagementState myJetSetupShaftEngagementState, bool abbreviated = false);
    JetSetupShaftEngagementState StringTo(const char* pinput, HamJet::Types::AVX3Types::JetSetupShaftEngagementState fallback);
    static constexpr uint8_t JetSetupShaftEngagementStateWidth = 8;

    enum class JetSetupShaftEngagementError : uint8_t
    {
        OK = 0,
        ErrorGearChangeTimeout,
        ErrorElectricMachine,
        ErrorGearCommand,
        ErrorShiftInhibited,
    };

    const char* ToString(JetSetupShaftEngagementError myJetSetupShaftEngagementError, bool abbreviated = false);
    JetSetupShaftEngagementError StringTo(const char* pinput, HamJet::Types::AVX3Types::JetSetupShaftEngagementError fallback);
    static constexpr uint8_t JetSetupShaftEngagementErrorWidth = 8;

    enum class InstanceCode : uint16_t
    {
        // 0x1
        RemoteControllerMask = 1,
        // 0x1
        DisplayControllerMask = 1,
        // 0x3
        ControlSetMask = 3,
        // 0xc
        ControlSetTypeMask = 12,
        // 0x30
        OperatingPositionMask = 48,
        // 0x40
        ControlStationMask = 64,
        // 0x380
        LocationMask = 896,
        // 0x380
        AreaMask = 896,
        // 0xf000
        IndexMask = 61440,
    };

    const char* ToString(InstanceCode myInstanceCode, bool abbreviated = false);
    InstanceCode StringTo(const char* pinput, HamJet::Types::AVX3Types::InstanceCode fallback);
    static constexpr uint8_t InstanceCodeWidth = 16;

    enum class XCPElectricalSystemInstanceCode : uint16_t
    {
        // 0xf000
        SystemFunctionMask = 61440,
        // 0xe00
        SystemIndexMask = 3584,
        // 0x1c0
        SubSystemIndexMask = 448,
        // 0x38
        IndexMask = 56,
        // 0x3
        SystemModelMask = 3,
    };

    const char* ToString(XCPElectricalSystemInstanceCode myXCPElectricalSystemInstanceCode, bool abbreviated = false);
    XCPElectricalSystemInstanceCode StringTo(const char* pinput, HamJet::Types::AVX3Types::XCPElectricalSystemInstanceCode fallback);
    static constexpr uint8_t XCPElectricalSystemInstanceCodeWidth = 16;

    enum class ElectricalSystemInstanceCode : uint16_t
    {
        // 0xe000
        SystemModelMask = 57344,
        // 0x1ff8
        IndexMask = 8184,
        // 0x7
        SubSectionMask = 7,
    };

    const char* ToString(ElectricalSystemInstanceCode myElectricalSystemInstanceCode, bool abbreviated = false);
    ElectricalSystemInstanceCode StringTo(const char* pinput, HamJet::Types::AVX3Types::ElectricalSystemInstanceCode fallback);
    static constexpr uint8_t ElectricalSystemInstanceCodeWidth = 16;

    enum class NotificationLevel : uint8_t
    {
        Confirmation = 0,
        Guidance,
        Warning,
        Alarm,
    };

    const char* ToString(NotificationLevel myNotificationLevel, bool abbreviated = false);
    NotificationLevel StringTo(const char* pinput, HamJet::Types::AVX3Types::NotificationLevel fallback);
    static constexpr uint8_t NotificationLevelWidth = 3;

    enum class JetSensorInput : uint8_t
    {
        JHPU_TEMP = 0,
        JHPU_LVL,
        BRNG_LVL,
        FLEX_RES,
        FLEX_4TO20MA,
        RPM_PRSR,
        STR,
        REV,
        FILT_A,
        FILT_B,
        FILT_C,
        FILT_D,
        PT100_A,
        PT100_B,
        // 0xe
        Invalid,
        // 0xf
        NotFitted,
    };

    const char* ToString(JetSensorInput myJetSensorInput, bool abbreviated = false);
    JetSensorInput StringTo(const char* pinput, HamJet::Types::AVX3Types::JetSensorInput fallback);
    static constexpr uint8_t JetSensorInputWidth = 4;

    enum class VoyageDataReportMode : uint8_t
    {
        NMEA0 = 0,
        NMEA1,
        Both,
        Split,
    };

    const char* ToString(VoyageDataReportMode myVoyageDataReportMode, bool abbreviated = false);
    VoyageDataReportMode StringTo(const char* pinput, HamJet::Types::AVX3Types::VoyageDataReportMode fallback);
    static constexpr uint8_t VoyageDataReportModeWidth = 3;

    enum class VoyageDataSentenceRate : uint8_t
    {
        Off = 0,
        // 1Hz
        OneHertz,
        // 2Hz
        TwoHertz,
        // 4Hz
        FourHertz,
        Hourly,
    };

    const char* ToString(VoyageDataSentenceRate myVoyageDataSentenceRate, bool abbreviated = false);
    VoyageDataSentenceRate StringTo(const char* pinput, HamJet::Types::AVX3Types::VoyageDataSentenceRate fallback);
    static constexpr uint8_t VoyageDataSentenceRateWidth = 3;

    enum class RegistrationStatus : uint8_t
    {
        Unknown = 0,
        UpToDate,
        RegistrationRequired,
        UpdateRequired,
        Mismatch,
        // 0x7
        NotFitted = 7,
    };

    const char* ToString(RegistrationStatus myRegistrationStatus, bool abbreviated = false);
    RegistrationStatus StringTo(const char* pinput, HamJet::Types::AVX3Types::RegistrationStatus fallback);
    static constexpr uint8_t RegistrationStatusWidth = 3;

    enum class SupportOperation : uint8_t
    {
        None = 0,
        OverrideSystem,
        StopSystem,
        WaitForSystemCredentialSynchronisation,
        ReplaceUnit,
        CheckAndCorrectVesselIdentifier,
        ScanProgramImages,
        DoResetOnNetwork0,
        DoResetOnNetwork1,
        DoResetOnNetwork0ExceptLocalConsoleNode,
        DoResetOnNetwork1ExceptLocalConsoleNode,
        IdentifyAndProgramNodeOnNetwork0,
        IdentifyAndProgramNodeOnNetwork1,
        WaitForNetworkExitBoot,
        ReformatNVFileSystem,
        RetrieveNodeRecordsAndMemberMap,
        RetrieveVesselIdentifier,
        // Unit Replacement Data Backup and Parameters Restore
        WaitForBackupAndRestoreCompletion,
        // 0xfd: When demanded, keeps the Support Node in the current state. The Support Node does not go to None by itself, so that the User can decide when to complete the Operation
        ReportSuccess = 253,
        // 0xfe: When demanded, keeps the Support Node in the current state. The Support Node does not go to None by itself, so that the User can decide when to cancel the Operation
        ReportFailure,
        // 0xff
        Error,
    };

    const char* ToString(SupportOperation mySupportOperation, bool abbreviated = false);
    SupportOperation StringTo(const char* pinput, HamJet::Types::AVX3Types::SupportOperation fallback);
    static constexpr uint8_t SupportOperationWidth = 8;

    // Describes the ordering of levers at an Operating Position on the console, as the
    // operator would view them, looking left to right. Only relevant for separate levers;
    // for any other lever type use "Not Fitted".
    enum class LeverOrdering : uint8_t
    {
        ReverseThrottle = 0,
        ThrottleReverse,
        // 0x6
        Unknown = 6,
        // 0x7
        NotFitted,
    };

    const char* ToString(LeverOrdering myLeverOrdering, bool abbreviated = false);
    LeverOrdering StringTo(const char* pinput, HamJet::Types::AVX3Types::LeverOrdering fallback);
    static constexpr uint8_t LeverOrderingWidth = 8;

    enum class UnitStatus : uint8_t
    {
        OK = 0,
        // A Node is Missing or Not Operational, but there is still evidence of this unit - it cannot have been replaced.
        NotOK,
        // There is no evidence at all of this unit - it may have been Moved or Replaced.
        Missing,
        // This unit is not Expected on this Bus. It may have been moved from another Bus, or have replaced a Missing Unit.
        Unexpected,
        // This unit type is not Expected on this Bus. It may have been moved from another Bus, but cannot possibly have replaced a Missing Unit.
        UnexpectedType,
        // 0xf
        Error = 15,
    };

    const char* ToString(UnitStatus myUnitStatus, bool abbreviated = false);
    UnitStatus StringTo(const char* pinput, HamJet::Types::AVX3Types::UnitStatus fallback);
    static constexpr uint8_t UnitStatusWidth = 4;

    enum class NetworkContext : uint8_t
    {
        Unknown = 0,
        Cross0,
        Cross1,
        Cross2,
        Cross3,
        Cross4,
        PortOuter,
        PortInner,
        CentrePort,
        Centre,
        CentreStarboard,
        StarboardInner,
        StarboardOuter,
        Extension,
        Ring,
        // 0x1f
        Error = 31,
    };

    const char* ToString(NetworkContext myNetworkContext, bool abbreviated = false);
    NetworkContext StringTo(const char* pinput, HamJet::Types::AVX3Types::NetworkContext fallback);
    static constexpr uint8_t NetworkContextWidth = 5;

    // Note that a Propulsion-Line System Context may refer to a Propulsion-Line Location,
    // OR an Engineering Station Role, depending on the Unit Type.
    enum class SystemContext : uint8_t
    {
        ControlStation0 = 0,
        ControlStation1,
        ControlStation2,
        ControlStation3,
        ControlStation4,
        ControlStation5,
        PortOuter,
        PortInner,
        CentrePort,
        Centre,
        CentreStarboard,
        StarboardInner,
        StarboardOuter,
        // 0xd
        None,
        // 0xe
        Hybrid,
        Vessel,
        // 0x1e
        NotFitted = 30,
        // 0x1f
        Error,
    };

    const char* ToString(SystemContext mySystemContext, bool abbreviated = false);
    SystemContext StringTo(const char* pinput, HamJet::Types::AVX3Types::SystemContext fallback);
    static constexpr uint8_t SystemContextWidth = 5;

    enum class MeasurementsFunction : uint8_t
    {
        None = 0,
        VCUControl,
        ACUControl,
        PCUPropulsionLine,
        JCUControl,
        JCUControlR,
        JCUControlS,
        CCUControl,
        // The DP Interface with Priority 1
        DPI1,
        // The DP Interface with Priority 2
        DPI2,
        // The DP Interface with Priority 3
        DPI3,
        // 0xf
        Invalid = 15,
    };

    const char* ToString(MeasurementsFunction myMeasurementsFunction, bool abbreviated = false);
    MeasurementsFunction StringTo(const char* pinput, HamJet::Types::AVX3Types::MeasurementsFunction fallback);
    static constexpr uint8_t MeasurementsFunctionWidth = 4;

    // The unit-type-specific Function of a Unit.
    // Not all Functions are applicable to all Units.
    enum class UnitFunction : uint8_t
    {
        // 0x0
        None = 0,
        // 0x1
        Reverse,
        // 0x2
        Throttle,
        // 0x3
        Combined,
        // 0x4
        Mixed,
        // 0x5
        Steering,
        // 0xf
        Error = 15,
    };

    const char* ToString(UnitFunction myUnitFunction, bool abbreviated = false);
    UnitFunction StringTo(const char* pinput, HamJet::Types::AVX3Types::UnitFunction fallback);
    static constexpr uint8_t UnitFunctionWidth = 4;

    enum class VesselPowerMode : uint8_t
    {
        // Diesel-Only/Parallel/Series Hybrid
        Diesel = 0,
        // Electric-Only/Parallel/Series Hybrid
        Electric,
        // Parallel Hybrid
        Generation,
        // Parallel Hybrid
        Boost,
        // Parallel Hybrid (Automatic)
        ElectricOrDieselOrBoost,
        // Parallel Hybrid (Automatic)
        ElectricOrGenerationOrBoost,
        // Series Hybrid
        GensetNominal,
        // Series Hybrid
        GensetMaximum,
        // Series Hybrid (for now)
        Off,
        // 0xe: Parallel Hybrid
        Failsafe = 14,
        // 0xf
        Invalid,
    };

    const char* ToString(VesselPowerMode myVesselPowerMode, bool abbreviated = false);
    VesselPowerMode StringTo(const char* pinput, HamJet::Types::AVX3Types::VesselPowerMode fallback);
    static constexpr uint8_t VesselPowerModeWidth = 4;

    enum class PropulsionLinePowerMode : uint8_t
    {
        Diesel = 0,
        Electric,
        Generation,
        Boost,
        EngagingDiesel,
        EngagingElectric,
        EngagingGeneration,
        EngagingBoost,
        // 0xd
        EngagingFailsafe = 13,
        // 0xe
        Failsafe,
        // 0xf
        Invalid,
    };

    const char* ToString(PropulsionLinePowerMode myPropulsionLinePowerMode, bool abbreviated = false);
    PropulsionLinePowerMode StringTo(const char* pinput, HamJet::Types::AVX3Types::PropulsionLinePowerMode fallback);
    static constexpr uint8_t PropulsionLinePowerModeWidth = 4;

    enum class ElectricalSystemPowerMode : uint8_t
    {
        Off = 0,
        Electric,
        GensetNominal,
        GensetMaximum,
        DieselElectric,
        EngagingOff,
        EngagingElectric,
        EngagingGensetNominal,
        EngagingGensetMaximum,
        EngagingDieselElectric,
        // 0xe
        Invalid = 14,
        // 0xf
        NotFitted,
    };

    const char* ToString(ElectricalSystemPowerMode myElectricalSystemPowerMode, bool abbreviated = false);
    ElectricalSystemPowerMode StringTo(const char* pinput, HamJet::Types::AVX3Types::ElectricalSystemPowerMode fallback);
    static constexpr uint8_t ElectricalSystemPowerModeWidth = 4;

    enum class PropulsionLinePowerModeLock : uint8_t
    {
        None = 0,
        Diesel,
        Electric,
        Generation,
        Boost,
        // 0xf
        Error = 15,
    };

    const char* ToString(PropulsionLinePowerModeLock myPropulsionLinePowerModeLock, bool abbreviated = false);
    PropulsionLinePowerModeLock StringTo(const char* pinput, HamJet::Types::AVX3Types::PropulsionLinePowerModeLock fallback);
    static constexpr uint8_t PropulsionLinePowerModeLockWidth = 4;

    enum class VirtualAnchorMode : uint8_t
    {
        Standard = 0,
        Chain,
        // 0xff
        Error = 255,
    };

    const char* ToString(VirtualAnchorMode myVirtualAnchorMode, bool abbreviated = false);
    VirtualAnchorMode StringTo(const char* pinput, HamJet::Types::AVX3Types::VirtualAnchorMode fallback);
    static constexpr uint8_t VirtualAnchorModeWidth = 8;

    enum class FrameReference : uint8_t
    {
        // 0x0
        None = 0,
        // 0x1
        ControlledVesselOrigin,
        // 0x2
        VesselOrigin,
        // 0x3
        GPS,
        // 0x4
        GPSToVesselOrigin,
        // 0xf
        Error = 15,
    };

    const char* ToString(FrameReference myFrameReference, bool abbreviated = false);
    FrameReference StringTo(const char* pinput, HamJet::Types::AVX3Types::FrameReference fallback);
    static constexpr uint8_t FrameReferenceWidth = 4;

    // Multiple SDUs at the same Operating Position must be assigned different Roles
    enum class OperatorHMIRole : uint8_t
    {
        // The AVX Status Quo. Soft-keys are assigned to Gearbox Control.
        Primary = 0,
        // via XCP. Provides Gearbox Control and Station Overrides.
        External,
        // The EHX replacement to the Primary Standard Operator HMI. Soft-keys are assigned to Hybrid Mode Control.  The main HMI is otherwise similar to the Primary HMI.
        PrimaryHybrid,
        // An Operator HMI external to AVX3, which is associated with an AVX Control Station
        ExternalAssociated,
    };

    const char* ToString(OperatorHMIRole myOperatorHMIRole, bool abbreviated = false);
    OperatorHMIRole StringTo(const char* pinput, HamJet::Types::AVX3Types::OperatorHMIRole fallback);
    static constexpr uint8_t OperatorHMIRoleWidth = 4;

    enum class DEPRECATEDGearboxControlStatus : uint8_t
    {
        // 0x0
        Available = 0,
        NotInRemote,
        EngineInLocal,
        NotInDieselMode,
        ElectricMachineInLocal,
        Unavailable,
        ShaftBrakeEngaged,
        // 0x7
        Error,
    };

    const char* ToString(DEPRECATEDGearboxControlStatus myDEPRECATEDGearboxControlStatus, bool abbreviated = false);
    DEPRECATEDGearboxControlStatus StringTo(const char* pinput, HamJet::Types::AVX3Types::DEPRECATEDGearboxControlStatus fallback);
    static constexpr uint8_t DEPRECATEDGearboxControlStatusWidth = 3;

    enum class GearboxControlStatus : uint8_t
    {
        // 0x0
        Available = 0,
        NotInRemote,
        EngineInLocal,
        NotInDieselMode,
        ElectricMachineInLocal,
        ProhibitedByFiFi,
        AutoEngageDisabled,
        ShaftBrakeEngaged,
        NoElectricMachineControl,
        // 0x1e
        Error = 30,
        // 0x1f
        NotFitted,
    };

    const char* ToString(GearboxControlStatus myGearboxControlStatus, bool abbreviated = false);
    GearboxControlStatus StringTo(const char* pinput, HamJet::Types::AVX3Types::GearboxControlStatus fallback);
    static constexpr uint8_t GearboxControlStatusWidth = 5;

    enum class PropulsionLineEvent : uint8_t
    {
        // 0x0
        None = 0,
        // 0x1
        EngineStop,
        // 0x2
        EngineStart,
        // 0x3
        ZeroThrustElectricStop,
        // 0xf
        Error = 15,
    };

    const char* ToString(PropulsionLineEvent myPropulsionLineEvent, bool abbreviated = false);
    PropulsionLineEvent StringTo(const char* pinput, HamJet::Types::AVX3Types::PropulsionLineEvent fallback);
    static constexpr uint8_t PropulsionLineEventWidth = 4;

    enum class ElectricalSystemControlStrategy : uint8_t
    {
        ParallelHybrid = 0,
        SeriesHybrid,
        ElectricMachineOnly,
        // 0xf
        Invalid = 15,
    };

    const char* ToString(ElectricalSystemControlStrategy myElectricalSystemControlStrategy, bool abbreviated = false);
    ElectricalSystemControlStrategy StringTo(const char* pinput, HamJet::Types::AVX3Types::ElectricalSystemControlStrategy fallback);
    static constexpr uint8_t ElectricalSystemControlStrategyWidth = 4;

    enum class ElectricalSystemOperation : uint8_t
    {
        // 0x0
        None = 0,
        Reset,
        Stop,
        SwitchboardStart,
        GensetStart,
        BeginGensetWarmUp,
        CancelGensetWarmUp,
        // 0xf
        NotFitted = 15,
    };

    const char* ToString(ElectricalSystemOperation myElectricalSystemOperation, bool abbreviated = false);
    ElectricalSystemOperation StringTo(const char* pinput, HamJet::Types::AVX3Types::ElectricalSystemOperation fallback);
    static constexpr uint8_t ElectricalSystemOperationWidth = 4;

    enum class ElectricalSystemStartStopStatus : uint8_t
    {
        // 0x0
        None = 0,
        SwitchboardStartInitiated,
        GensetStartInitiated,
        GensetStartGensetWarmingUp,
        GensetStartGensetReadyToLoad,
        GensetStartGensetOnline,
        GensetStartHotelStarting,
        GensetStartHotelOnline,
        StopInProgress,
        SwitchboardStartBatteriesOnline,
        SwitchboardStartHotelStarting,
        SwitchboardStartHotelOnline,
        // 0xe
        Error = 14,
        // 0xf
        NotFitted,
    };

    const char* ToString(ElectricalSystemStartStopStatus myElectricalSystemStartStopStatus, bool abbreviated = false);
    ElectricalSystemStartStopStatus StringTo(const char* pinput, HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus fallback);
    static constexpr uint8_t ElectricalSystemStartStopStatusWidth = 4;


    // Types

    // ****************TRACKBAR AXIS FEEDBACK******************

    class TrackbarAxisFeedback
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int8_t;
        enum Values : BaseT
        {
            // 0x7
            NotFitted = 7,
            // 0x6
            Error = 6,
        };

        static constexpr Values Minimum{ -4 };
        static constexpr Values Maximum{ 4 };
        static constexpr Values NominalMinimum{ -4 };
        static constexpr Values NominalMaximum{ 4 };

        static constexpr auto Span = 8u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(TrackbarAxisFeedback myTrackbarAxisFeedback);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TrackbarAxisFeedback FromConstant( T value )
        {
            return TrackbarAxisFeedback{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TrackbarAxisFeedback() : _value( TrackbarAxisFeedback::Values::Error ) { }

        explicit TrackbarAxisFeedback( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TrackbarAxisFeedback(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TrackbarAxisFeedback::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SOFTKEY INSTANCE******************

    class SoftkeyInstance
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x7
            NotFitted = 7,
            // 0x6
            Invalid = 6,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4u };

        static constexpr auto Span = 4u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(SoftkeyInstance mySoftkeyInstance);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SoftkeyInstance FromConstant( T value )
        {
            return SoftkeyInstance{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Invalid
        constexpr SoftkeyInstance() : _value( SoftkeyInstance::Values::Invalid ) { }

        explicit SoftkeyInstance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr SoftkeyInstance(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SoftkeyInstance::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************DESIGN REFERENCE******************

    class DesignReference
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            None = 0,
            // 0xff
            Invalid = 255,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 254u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 254u };

        static constexpr auto Span = 253u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(DesignReference myDesignReference);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DesignReference FromConstant( T value )
        {
            return DesignReference{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Invalid
        constexpr DesignReference() : _value( DesignReference::Values::Invalid ) { }

        explicit DesignReference( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DesignReference(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case DesignReference::None:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************NOTIFICATION SUB-CODE KEY******************

    // Sub-code giving more information about a Notification. See AVX3SystemModel ListSourceItems.h for bit definitions
    class NotificationSubCodeKey
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0x0
            None = 0,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 4294967295u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 4294967295u };

        static constexpr auto Span = 4294967294u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(NotificationSubCodeKey myNotificationSubCodeKey);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr NotificationSubCodeKey FromConstant( T value )
        {
            return NotificationSubCodeKey{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr NotificationSubCodeKey() : _value( NotificationSubCodeKey::Values::None ) { }

        explicit NotificationSubCodeKey( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit NotificationSubCodeKey( BaseT value ) : _value( value ) { }
        constexpr NotificationSubCodeKey( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        NotificationSubCodeKey operator+( const NotificationSubCodeKey& other ) const
        {
            return NotificationSubCodeKey( _value + other._value );
        }

        NotificationSubCodeKey operator-( const NotificationSubCodeKey& other ) const
        {
            return NotificationSubCodeKey( _value - other._value );
        }

        // Pre-increment
        NotificationSubCodeKey& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        NotificationSubCodeKey operator++(int)
        {
            NotificationSubCodeKey original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        NotificationSubCodeKey& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        NotificationSubCodeKey operator--(int)
        {
            NotificationSubCodeKey original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case NotificationSubCodeKey::None:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ERROR SUB-CODE KEY******************

    // Generic Error Sub-code used in all Error messages apart from Electrical System Errors.
    // See AVX3SystemModel ListSource for bit definitions
    class ErrorSubCodeKey
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Invalid = 0,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 255u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 255u };

        static constexpr auto Span = 254u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ErrorSubCodeKey myErrorSubCodeKey);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ErrorSubCodeKey FromConstant( T value )
        {
            return ErrorSubCodeKey{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Invalid
        constexpr ErrorSubCodeKey() : _value( ErrorSubCodeKey::Values::Invalid ) { }

        explicit ErrorSubCodeKey( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit ErrorSubCodeKey( BaseT value ) : _value( value ) { }
        constexpr ErrorSubCodeKey( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        ErrorSubCodeKey operator+( const ErrorSubCodeKey& other ) const
        {
            return ErrorSubCodeKey( _value + other._value );
        }

        ErrorSubCodeKey operator-( const ErrorSubCodeKey& other ) const
        {
            return ErrorSubCodeKey( _value - other._value );
        }

        // Pre-increment
        ErrorSubCodeKey& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        ErrorSubCodeKey operator++(int)
        {
            ErrorSubCodeKey original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        ErrorSubCodeKey& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        ErrorSubCodeKey operator--(int)
        {
            ErrorSubCodeKey original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ELECTRICAL SYSTEM SUB-CODE KEY******************

    // Sub-code giving more information about an Electrical System related Error or Notification.
    // Bit definitions are defined by the "Electrical System Sub-Code Instance Based" and
    // "Electrical System Sub-Code System Based" structs
    class ElectricalSystemSubCodeKey
    {
    public:
        static constexpr uint8_t Width = 11;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x7ff
            Invalid = 2047,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 2046u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 2046u };

        static constexpr auto Span = 2046u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ElectricalSystemSubCodeKey myElectricalSystemSubCodeKey);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ElectricalSystemSubCodeKey FromConstant( T value )
        {
            return ElectricalSystemSubCodeKey{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Invalid
        constexpr ElectricalSystemSubCodeKey() : _value( ElectricalSystemSubCodeKey::Values::Invalid ) { }

        explicit ElectricalSystemSubCodeKey( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit ElectricalSystemSubCodeKey( BaseT value ) : _value( value ) { }
        constexpr ElectricalSystemSubCodeKey( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        ElectricalSystemSubCodeKey operator+( const ElectricalSystemSubCodeKey& other ) const
        {
            return ElectricalSystemSubCodeKey( _value + other._value );
        }

        ElectricalSystemSubCodeKey operator-( const ElectricalSystemSubCodeKey& other ) const
        {
            return ElectricalSystemSubCodeKey( _value - other._value );
        }

        // Pre-increment
        ElectricalSystemSubCodeKey& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        ElectricalSystemSubCodeKey operator++(int)
        {
            ElectricalSystemSubCodeKey original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        ElectricalSystemSubCodeKey& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        ElectricalSystemSubCodeKey operator--(int)
        {
            ElectricalSystemSubCodeKey original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************GENSET CONTRIBUTION STRATEGY******************

    // An index into a set of pre-defined Genset Contribution Strategies.
    // Each Strategy determines when and how much Power will be demanded from Gensets.
    // Note that there are enough bits here for a range of 0 to 13, these bits are reserved to allow
    // future range extension in-place. For the current implementation, only two In Range Strategies are
    // able to be specified. It is up to the Application code to define the meaning of each value, to allow
    // flexibility of future implementations.
    class GensetContributionStrategy
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xe
            Error = 14,
            // 0xf: Represents 'Off' as well as the no Genset case
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 1u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 1u };

        static constexpr auto Span = 1u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(GensetContributionStrategy myGensetContributionStrategy);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GensetContributionStrategy FromConstant( T value )
        {
            return GensetContributionStrategy{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GensetContributionStrategy() : _value( GensetContributionStrategy::Values::Error ) { }

        explicit GensetContributionStrategy( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit GensetContributionStrategy( BaseT value ) : _value( value ) { }
        constexpr GensetContributionStrategy( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        GensetContributionStrategy operator+( const GensetContributionStrategy& other ) const
        {
            return GensetContributionStrategy( _value + other._value );
        }

        GensetContributionStrategy operator-( const GensetContributionStrategy& other ) const
        {
            return GensetContributionStrategy( _value - other._value );
        }

        // Pre-increment
        GensetContributionStrategy& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        GensetContributionStrategy operator++(int)
        {
            GensetContributionStrategy original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        GensetContributionStrategy& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        GensetContributionStrategy operator--(int)
        {
            GensetContributionStrategy original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case GensetContributionStrategy::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

}

namespace HamJet::Types
{
    // Enums cannot have a default constructor (although they may be zero-initialised) so Default<T>() must be used to provide a proper default
    template <>
    constexpr inline AVX3Types::AlertState Default<AVX3Types::AlertState>()
    {
        return AVX3Types::AlertState::Inactive;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::AlertState>()
    {
        return AVX3Types::AlertStateWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::AlertState value )
    {
        switch ( value )
        {
        case AVX3Types::AlertState::Inactive:
        case AVX3Types::AlertState::Active:
        case AVX3Types::AlertState::ActiveSilenced:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::DEPRECATEDNotificationID Default<AVX3Types::DEPRECATEDNotificationID>()
    {
        return AVX3Types::DEPRECATEDNotificationID::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::DEPRECATEDNotificationID>()
    {
        return AVX3Types::DEPRECATEDNotificationIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::DEPRECATEDNotificationID value )
    {
        switch ( value )
        {
        case AVX3Types::DEPRECATEDNotificationID::None:
        case AVX3Types::DEPRECATEDNotificationID::DynamicAutopilotAlign:
        case AVX3Types::DEPRECATEDNotificationID::DynamicControlSetAlign:
        case AVX3Types::DEPRECATEDNotificationID::DynamicZeroSpeedIdleAlign:
        case AVX3Types::DEPRECATEDNotificationID::DynamicReduceThrottles:
        case AVX3Types::DEPRECATEDNotificationID::DynamicThrottleShutdown:
        case AVX3Types::DEPRECATEDNotificationID::ConfirmAndInstructToDeactivateBackup:
        case AVX3Types::DEPRECATEDNotificationID::ConfirmAndInstructToEngageAutopilot:
        case AVX3Types::DEPRECATEDNotificationID::ConfirmTransferSuccess:
        case AVX3Types::DEPRECATEDNotificationID::ConfirmAutopilotEngaged:
        case AVX3Types::DEPRECATEDNotificationID::ConfirmBackflushEngaged:
        case AVX3Types::DEPRECATEDNotificationID::WarnTransferDenied:
        case AVX3Types::DEPRECATEDNotificationID::WarnGearShiftInhibited:
        case AVX3Types::DEPRECATEDNotificationID::WarnThrottleShutdown:
        case AVX3Types::DEPRECATEDNotificationID::WarnAutopilotEngaged:
        case AVX3Types::DEPRECATEDNotificationID::WarnAutopilotDisengaged:
        case AVX3Types::DEPRECATEDNotificationID::WarnAutopilotEngagementDenied:
        case AVX3Types::DEPRECATEDNotificationID::WarnAutopilotEngagementDeniedAlignment:
        case AVX3Types::DEPRECATEDNotificationID::WarnBackflushThrottleTooHigh:
        case AVX3Types::DEPRECATEDNotificationID::WarnBackflushEngagedTooLong:
        case AVX3Types::DEPRECATEDNotificationID::WarnSystemRedundancyLost:
        case AVX3Types::DEPRECATEDNotificationID::WarnPropulsionSystemRedundancyLost:
        case AVX3Types::DEPRECATEDNotificationID::WarnControlStationRedundancyLost:
        case AVX3Types::DEPRECATEDNotificationID::WarnDisplayAcknowledgeInputFault:
        case AVX3Types::DEPRECATEDNotificationID::WarnEmergencyAllJetsDisengaged:
        case AVX3Types::DEPRECATEDNotificationID::WarnNetworkError:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBackupOnOffInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBackupThrottleInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBackupGearboxInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBackupSteeringInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBackupReverseInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBackupInputSomeLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBackupInputAllLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBackupLampControlFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteTakeControlInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteThrottleInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteGearboxInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteSteeringInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteReverseInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteThrottleDemandLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteGearboxDemandLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteSteeringDemandLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteReverseDemandLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteLampControlFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmDisplayNavigationInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmDisplayLampControlFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmDisplaySounderControlFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJetSteeringControlFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJetReverseControlFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmThrottleFeedbackFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmGearboxFeedbackFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJetSteeringFeedbackFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJetReverseFeedbackFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmThrottleControl:
        case AVX3Types::DEPRECATEDNotificationID::AlarmGearboxControl:
        case AVX3Types::DEPRECATEDNotificationID::AlarmGearboxUncommandedChange:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteHelmLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteReverseLeverLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteThrottleLeverLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteControlStationLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJetControlLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionSystemLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmDisplayLeaderLost:
        case AVX3Types::DEPRECATEDNotificationID::DEPRECATEDAlarmRemotePowerFaultAtStation:
        case AVX3Types::DEPRECATEDNotificationID::DEPRECATEDAlarmRemotePowerFault:
        case AVX3Types::DEPRECATEDNotificationID::DEPRECATEDAlarmPropulsionSystemPowerFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmControlSystemPowerFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmHydraulicOilLevelLow:
        case AVX3Types::DEPRECATEDNotificationID::AlarmHydraulicOilTempHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmHydraulicSensorLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJetFreewheeling:
        case AVX3Types::DEPRECATEDNotificationID::AlarmShaftRPMSensorLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmEngineRPMSensorLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmEngineTempHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBackupActivated:
        case AVX3Types::DEPRECATEDNotificationID::AlarmAutopilotControlError:
        case AVX3Types::DEPRECATEDNotificationID::AlarmSystemBindingError:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionBindingError:
        case AVX3Types::DEPRECATEDNotificationID::AlarmSystemRedundancyLost:
        case AVX3Types::DEPRECATEDNotificationID::TooManyNotifications:
        case AVX3Types::DEPRECATEDNotificationID::WarnNoRemoteControlSetInControl:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJetShaftNotRotating:
        case AVX3Types::DEPRECATEDNotificationID::GuideToRecentreController:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteVirtualAnchorInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteStationKeepingInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteMouseBoatButtonError:
        case AVX3Types::DEPRECATEDNotificationID::WarnControlModeAndActionActivated:
        case AVX3Types::DEPRECATEDNotificationID::WarnControlModeAndActionDeactivated:
        case AVX3Types::DEPRECATEDNotificationID::WarnControlModeAndActionChangeDenied:
        case AVX3Types::DEPRECATEDNotificationID::DEPRECATEDWarnJETanchorSetPointApplied:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJETanchorFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJETanchorPoorGPSQuality:
        case AVX3Types::DEPRECATEDNotificationID::WarnJETanchorNoDifferentialGPS:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJETanchorMaximumThrust:
        case AVX3Types::DEPRECATEDNotificationID::WarnJETanchorMaximumThrust:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJETanchorCannotHoldPosition:
        case AVX3Types::DEPRECATEDNotificationID::WarnJETanchorCannotHoldPosition:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJETanchorCannotHoldHeading:
        case AVX3Types::DEPRECATEDNotificationID::WarnJETanchorCannotHoldHeading:
        case AVX3Types::DEPRECATEDNotificationID::WarnVirtualAnchorSwing:
        case AVX3Types::DEPRECATEDNotificationID::WarnJETanchorFunctionNotAvailable:
        case AVX3Types::DEPRECATEDNotificationID::WarnTransferDeniedNeedsUnlock:
        case AVX3Types::DEPRECATEDNotificationID::WarnControlTransferLocked:
        case AVX3Types::DEPRECATEDNotificationID::WarnControlTransferUnlocked:
        case AVX3Types::DEPRECATEDNotificationID::AlarmHydraulicOilPressureLow:
        case AVX3Types::DEPRECATEDNotificationID::AlarmHydraulicOilPressureHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBearingOilLevelLow:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBearingOilTempHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBearingOilPressureCritical:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBearingOilSensorLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteCombinedInputFault:
        case AVX3Types::DEPRECATEDNotificationID::ConfirmCheckBackupControl:
        case AVX3Types::DEPRECATEDNotificationID::WarnEngineStartInhibited:
        case AVX3Types::DEPRECATEDNotificationID::AlarmDisallowedGPSSoftwareVersion:
        case AVX3Types::DEPRECATEDNotificationID::AlarmLocalActivated:
        case AVX3Types::DEPRECATEDNotificationID::AlarmDisplayLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmLocalOnOffInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmLocalThrottleInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmLocalGearboxInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmLocalSteeringInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmLocalReverseInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmLocalNavigationInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmLocalAlarmSilenceInputFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmLocalDisplayControlFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmLocalInputLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmInterlocksOverridden:
        case AVX3Types::DEPRECATEDNotificationID::WarnSystemTimeNotSet:
        case AVX3Types::DEPRECATEDNotificationID::AlarmVoyageDataRecorderInterfaceFault:
        case AVX3Types::DEPRECATEDNotificationID::ConfirmRegistrationRequired:
        case AVX3Types::DEPRECATEDNotificationID::ConfirmAndInstructToDeactivateLocal:
        case AVX3Types::DEPRECATEDNotificationID::ConfirmAndInstructPropulsionLinesNotRemoteControllable:
        case AVX3Types::DEPRECATEDNotificationID::ConfirmAndInstructBackupPrecludedByLocal:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJETanchorPrecludedFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmHandHeldRemoteDisconnected:
        case AVX3Types::DEPRECATEDNotificationID::AlarmSystemConstraintsExceeded:
        case AVX3Types::DEPRECATEDNotificationID::AlarmFailsafeDisconnected:
        case AVX3Types::DEPRECATEDNotificationID::AlarmEngineLocalControlActive:
        case AVX3Types::DEPRECATEDNotificationID::WarnPropulsionLineNetworkError:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJETlinkAddressClaimFailure:
        case AVX3Types::DEPRECATEDNotificationID::AlarmJETlinkDemandTimeout:
        case AVX3Types::DEPRECATEDNotificationID::AlarmRemoteBackupActivated:
        case AVX3Types::DEPRECATEDNotificationID::AlarmCannotControlHeadingAndVelocity:
        case AVX3Types::DEPRECATEDNotificationID::AlarmElectricMachineControl:
        case AVX3Types::DEPRECATEDNotificationID::AlarmElectricMachineFeedback:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryStatusLost:
        case AVX3Types::DEPRECATEDNotificationID::WarnElectricMachineForcedNeutral:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryControllerComms:
        case AVX3Types::DEPRECATEDNotificationID::AlarmElectricalControlSystemComms:
        case AVX3Types::DEPRECATEDNotificationID::AlarmACIsolatorsOpen:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryCellTemperatureCriticallyHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryCellTemperatureLow:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryCellVoltageHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryControllerFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryConverterComms:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryConverterCooling:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryConverterCurrentHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryConverterEmergencyStop:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryConverterFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryConverterLocalControl:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryConverterTemperatureHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryConverterVoltageHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryCooling:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryCurrentHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryEmergencyStop:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryFilterCoilPackTemperatureHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryFuse:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryInterlocked:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryLocalControl:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryLowStateOfCharge:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryMaintenanceChargeNeeded:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatterySpaceDoorOpen:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatterySpaceFireDetected:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatterySpaceFireDetection:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatterySpaceGasDetected:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatterySpaceGasDetection:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatterySpaceAmbientTemperatureHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryTemperatureHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryTemperatureLow:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryVoltageHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBatteryVoltageLow:
        case AVX3Types::DEPRECATEDNotificationID::AlarmCoolerFuse:
        case AVX3Types::DEPRECATEDNotificationID::AlarmDCLinkFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmDCLinkVoltageHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmDCLinkVoltageLow:
        case AVX3Types::DEPRECATEDNotificationID::AlarmDCLinkVoltageMeasurement:
        case AVX3Types::DEPRECATEDNotificationID::AlarmElectricMachineFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmElectricMachineTemperatureHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmElectricMachineTemperatureSensor:
        case AVX3Types::DEPRECATEDNotificationID::AlarmElectricPropulsionCooling:
        case AVX3Types::DEPRECATEDNotificationID::AlarmElectricalControlSystemFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmElectricalSystem24VSupplyRedundancy:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionInverterComms:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionInverterCurrentHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionInverterEmergencyStop:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionInverterFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionInverterFuse:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionInverterLocalControl:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionInverterPowerLimit:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionInverterTemperatureHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionInverterVoltageHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmPropulsionInverterDCLinkVoltageLow:
        case AVX3Types::DEPRECATEDNotificationID::WarnBatteryConverterTemperatureHigh:
        case AVX3Types::DEPRECATEDNotificationID::WarnBatteryCurrentHigh:
        case AVX3Types::DEPRECATEDNotificationID::WarnBatteryFilterCoilPackTemperatureHigh:
        case AVX3Types::DEPRECATEDNotificationID::WarnBatteryTemperatureHigh:
        case AVX3Types::DEPRECATEDNotificationID::WarnBatteryVoltageLow:
        case AVX3Types::DEPRECATEDNotificationID::WarnDCLinkVoltageHigh:
        case AVX3Types::DEPRECATEDNotificationID::WarnDCLinkVoltageLow:
        case AVX3Types::DEPRECATEDNotificationID::WarnElectricMachineTemperatureHigh:
        case AVX3Types::DEPRECATEDNotificationID::WarnPropulsionInverterTemperatureHigh:
        case AVX3Types::DEPRECATEDNotificationID::WarnHybridTransitionFailedToEngageGearbox:
        case AVX3Types::DEPRECATEDNotificationID::WarnHybridTransitionFailedToDisengageGearbox:
        case AVX3Types::DEPRECATEDNotificationID::WarnBackflushUnavailable:
        case AVX3Types::DEPRECATEDNotificationID::WarnTransferDeniedNeedsNeutralIdle:
        case AVX3Types::DEPRECATEDNotificationID::WarnTransferDeniedNeedsNeutralCentredController:
        case AVX3Types::DEPRECATEDNotificationID::WarnGearboxControlUnavailableNotInRemote:
        case AVX3Types::DEPRECATEDNotificationID::WarnGearboxControlUnavailableEngineInLocal:
        case AVX3Types::DEPRECATEDNotificationID::WarnGearboxControlUnavailableNotInDiesel:
        case AVX3Types::DEPRECATEDNotificationID::WarnHybridTransitionFailedToEngageAuxiliaryClutch:
        case AVX3Types::DEPRECATEDNotificationID::WarnHybridTransitionFailedToDisengageAuxiliaryClutch:
        case AVX3Types::DEPRECATEDNotificationID::AlarmAuxiliaryClutchUncommandedChange:
        case AVX3Types::DEPRECATEDNotificationID::AlarmInternalCombustionAndElectricMachineRPMControlConflict:
        case AVX3Types::DEPRECATEDNotificationID::AlarmExternalHybridFeedbackLost:
        case AVX3Types::DEPRECATEDNotificationID::WarnBowThrusterActivated:
        case AVX3Types::DEPRECATEDNotificationID::WarnBowThrusterDeactivated:
        case AVX3Types::DEPRECATEDNotificationID::WarnBowThrusterActivationDenied:
        case AVX3Types::DEPRECATEDNotificationID::WarnBowThrusterOperationPausedForRecovery:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterHydraulicOilPressureTooLow:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterHydraulicOilPressureTooHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterHydraulicOilLevelTooLow:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterHydraulicSensorLost:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterHydraulicOilTemperatureTooHigh:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterFaultInputActive:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterNotDeployed:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterDeployed:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterActive:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterPortSolenoidCurrentFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterStarboardSolenoidCurrentFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterRPMFollowUpFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmBowThrusterRPMSensorLost:
        case AVX3Types::DEPRECATEDNotificationID::WarnBowThrusterRecoveryCompleted:
        case AVX3Types::DEPRECATEDNotificationID::AlarmElectricMachineLocalControlActive:
        case AVX3Types::DEPRECATEDNotificationID::WarnGearboxControlUnavailableElectricMachineInLocal:
        case AVX3Types::DEPRECATEDNotificationID::WarnDriveEngagementInhibited:
        case AVX3Types::DEPRECATEDNotificationID::WarnDriveDisengagementInhibited:
        case AVX3Types::DEPRECATEDNotificationID::WarnShaftBrakeActivated:
        case AVX3Types::DEPRECATEDNotificationID::WarnShaftBrakeInhibited:
        case AVX3Types::DEPRECATEDNotificationID::AlarmShaftBrakeEngagedFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmShaftBrakeFollowupFault:
        case AVX3Types::DEPRECATEDNotificationID::AlarmShaftBrakeFailure:
        case AVX3Types::DEPRECATEDNotificationID::AlarmShaftBrakeOutputFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::NotificationID Default<AVX3Types::NotificationID>()
    {
        return AVX3Types::NotificationID::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::NotificationID>()
    {
        return AVX3Types::NotificationIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::NotificationID value )
    {
        switch ( value )
        {
        case AVX3Types::NotificationID::None:
        case AVX3Types::NotificationID::DynamicAutopilotAlign:
        case AVX3Types::NotificationID::DynamicControlSetAlign:
        case AVX3Types::NotificationID::DynamicZeroSpeedIdleAlign:
        case AVX3Types::NotificationID::DynamicReduceThrottles:
        case AVX3Types::NotificationID::DynamicThrottleShutdown:
        case AVX3Types::NotificationID::ConfirmAndInstructToDeactivateBackup:
        case AVX3Types::NotificationID::ConfirmAndInstructToEngageAutopilot:
        case AVX3Types::NotificationID::ConfirmTransferSuccess:
        case AVX3Types::NotificationID::ConfirmAutopilotEngaged:
        case AVX3Types::NotificationID::ConfirmBackflushEngaged:
        case AVX3Types::NotificationID::WarnTransferDenied:
        case AVX3Types::NotificationID::WarnGearShiftInhibited:
        case AVX3Types::NotificationID::WarnThrottleShutdown:
        case AVX3Types::NotificationID::WarnAutopilotEngaged:
        case AVX3Types::NotificationID::WarnAutopilotDisengaged:
        case AVX3Types::NotificationID::WarnAutopilotEngagementDenied:
        case AVX3Types::NotificationID::WarnAutopilotEngagementDeniedAlignment:
        case AVX3Types::NotificationID::WarnBackflushThrottleTooHigh:
        case AVX3Types::NotificationID::WarnBackflushEngagedTooLong:
        case AVX3Types::NotificationID::WarnSystemRedundancyLost:
        case AVX3Types::NotificationID::WarnPropulsionSystemRedundancyLost:
        case AVX3Types::NotificationID::WarnControlStationRedundancyLost:
        case AVX3Types::NotificationID::WarnDisplayAcknowledgeInputFault:
        case AVX3Types::NotificationID::WarnEmergencyAllJetsDisengaged:
        case AVX3Types::NotificationID::WarnNetworkError:
        case AVX3Types::NotificationID::AlarmBackupOnOffInputFault:
        case AVX3Types::NotificationID::AlarmBackupThrottleInputFault:
        case AVX3Types::NotificationID::AlarmBackupGearboxInputFault:
        case AVX3Types::NotificationID::AlarmBackupSteeringInputFault:
        case AVX3Types::NotificationID::AlarmBackupReverseInputFault:
        case AVX3Types::NotificationID::AlarmBackupInputSomeLost:
        case AVX3Types::NotificationID::AlarmBackupInputAllLost:
        case AVX3Types::NotificationID::AlarmBackupLampControlFault:
        case AVX3Types::NotificationID::AlarmRemoteTakeControlInputFault:
        case AVX3Types::NotificationID::AlarmRemoteThrottleInputFault:
        case AVX3Types::NotificationID::AlarmRemoteGearboxInputFault:
        case AVX3Types::NotificationID::AlarmRemoteSteeringInputFault:
        case AVX3Types::NotificationID::AlarmRemoteReverseInputFault:
        case AVX3Types::NotificationID::AlarmRemoteThrottleDemandLost:
        case AVX3Types::NotificationID::AlarmRemoteGearboxDemandLost:
        case AVX3Types::NotificationID::AlarmRemoteSteeringDemandLost:
        case AVX3Types::NotificationID::AlarmRemoteReverseDemandLost:
        case AVX3Types::NotificationID::AlarmRemoteLampControlFault:
        case AVX3Types::NotificationID::AlarmDisplayNavigationInputFault:
        case AVX3Types::NotificationID::AlarmDisplayLampControlFault:
        case AVX3Types::NotificationID::AlarmDisplaySounderControlFault:
        case AVX3Types::NotificationID::AlarmJetSteeringControlFault:
        case AVX3Types::NotificationID::AlarmJetReverseControlFault:
        case AVX3Types::NotificationID::AlarmThrottleFeedbackFault:
        case AVX3Types::NotificationID::AlarmGearboxFeedbackFault:
        case AVX3Types::NotificationID::AlarmJetSteeringFeedbackFault:
        case AVX3Types::NotificationID::AlarmJetReverseFeedbackFault:
        case AVX3Types::NotificationID::AlarmThrottleControl:
        case AVX3Types::NotificationID::AlarmGearboxControl:
        case AVX3Types::NotificationID::AlarmGearboxUncommandedChange:
        case AVX3Types::NotificationID::AlarmRemoteHelmLost:
        case AVX3Types::NotificationID::AlarmRemoteReverseLeverLost:
        case AVX3Types::NotificationID::AlarmRemoteThrottleLeverLost:
        case AVX3Types::NotificationID::AlarmRemoteControlStationLost:
        case AVX3Types::NotificationID::AlarmJetControlLost:
        case AVX3Types::NotificationID::AlarmPropulsionSystemLost:
        case AVX3Types::NotificationID::AlarmDisplayLeaderLost:
        case AVX3Types::NotificationID::DEPRECATEDAlarmRemotePowerFaultAtStation:
        case AVX3Types::NotificationID::DEPRECATEDAlarmRemotePowerFault:
        case AVX3Types::NotificationID::DEPRECATEDAlarmPropulsionSystemPowerFault:
        case AVX3Types::NotificationID::AlarmControlSystemPowerFault:
        case AVX3Types::NotificationID::AlarmHydraulicOilLevelLow:
        case AVX3Types::NotificationID::AlarmHydraulicOilTempHigh:
        case AVX3Types::NotificationID::AlarmHydraulicSensorLost:
        case AVX3Types::NotificationID::AlarmJetFreewheeling:
        case AVX3Types::NotificationID::AlarmShaftRPMSensorLost:
        case AVX3Types::NotificationID::AlarmEngineRPMSensorLost:
        case AVX3Types::NotificationID::AlarmEngineTempHigh:
        case AVX3Types::NotificationID::AlarmBackupActivated:
        case AVX3Types::NotificationID::AlarmAutopilotControlError:
        case AVX3Types::NotificationID::AlarmSystemBindingError:
        case AVX3Types::NotificationID::AlarmPropulsionBindingError:
        case AVX3Types::NotificationID::AlarmSystemRedundancyLost:
        case AVX3Types::NotificationID::TooManyNotifications:
        case AVX3Types::NotificationID::WarnNoRemoteControlSetInControl:
        case AVX3Types::NotificationID::AlarmJetShaftNotRotating:
        case AVX3Types::NotificationID::GuideToRecentreController:
        case AVX3Types::NotificationID::AlarmRemoteVirtualAnchorInputFault:
        case AVX3Types::NotificationID::AlarmRemoteStationKeepingInputFault:
        case AVX3Types::NotificationID::AlarmRemoteMouseBoatButtonError:
        case AVX3Types::NotificationID::WarnControlModeAndActionActivated:
        case AVX3Types::NotificationID::WarnControlModeAndActionDeactivated:
        case AVX3Types::NotificationID::WarnControlModeAndActionChangeDenied:
        case AVX3Types::NotificationID::DEPRECATEDWarnJETanchorSetPointApplied:
        case AVX3Types::NotificationID::AlarmJETanchorFault:
        case AVX3Types::NotificationID::AlarmJETanchorPoorGPSQuality:
        case AVX3Types::NotificationID::WarnJETanchorNoDifferentialGPS:
        case AVX3Types::NotificationID::AlarmJETanchorMaximumThrust:
        case AVX3Types::NotificationID::WarnJETanchorMaximumThrust:
        case AVX3Types::NotificationID::AlarmJETanchorCannotHoldPosition:
        case AVX3Types::NotificationID::WarnJETanchorCannotHoldPosition:
        case AVX3Types::NotificationID::AlarmJETanchorCannotHoldHeading:
        case AVX3Types::NotificationID::WarnJETanchorCannotHoldHeading:
        case AVX3Types::NotificationID::WarnVirtualAnchorSwing:
        case AVX3Types::NotificationID::WarnJETanchorFunctionNotAvailable:
        case AVX3Types::NotificationID::WarnTransferDeniedNeedsUnlock:
        case AVX3Types::NotificationID::WarnControlTransferLocked:
        case AVX3Types::NotificationID::WarnControlTransferUnlocked:
        case AVX3Types::NotificationID::AlarmHydraulicOilPressureLow:
        case AVX3Types::NotificationID::AlarmHydraulicOilPressureHigh:
        case AVX3Types::NotificationID::AlarmBearingOilLevelLow:
        case AVX3Types::NotificationID::AlarmBearingOilTempHigh:
        case AVX3Types::NotificationID::AlarmBearingOilPressureCritical:
        case AVX3Types::NotificationID::AlarmBearingOilSensorLost:
        case AVX3Types::NotificationID::AlarmRemoteCombinedInputFault:
        case AVX3Types::NotificationID::ConfirmCheckBackupControl:
        case AVX3Types::NotificationID::WarnEngineStartInhibited:
        case AVX3Types::NotificationID::AlarmDisallowedGPSSoftwareVersion:
        case AVX3Types::NotificationID::AlarmLocalActivated:
        case AVX3Types::NotificationID::AlarmDisplayLost:
        case AVX3Types::NotificationID::AlarmLocalOnOffInputFault:
        case AVX3Types::NotificationID::AlarmLocalThrottleInputFault:
        case AVX3Types::NotificationID::AlarmLocalGearboxInputFault:
        case AVX3Types::NotificationID::AlarmLocalSteeringInputFault:
        case AVX3Types::NotificationID::AlarmLocalReverseInputFault:
        case AVX3Types::NotificationID::AlarmLocalNavigationInputFault:
        case AVX3Types::NotificationID::AlarmLocalAlarmSilenceInputFault:
        case AVX3Types::NotificationID::AlarmLocalDisplayControlFault:
        case AVX3Types::NotificationID::AlarmLocalInputLost:
        case AVX3Types::NotificationID::AlarmInterlocksOverridden:
        case AVX3Types::NotificationID::WarnSystemTimeNotSet:
        case AVX3Types::NotificationID::AlarmVoyageDataRecorderInterfaceFault:
        case AVX3Types::NotificationID::ConfirmRegistrationRequired:
        case AVX3Types::NotificationID::ConfirmAndInstructToDeactivateLocal:
        case AVX3Types::NotificationID::ConfirmAndInstructPropulsionLinesNotRemoteControllable:
        case AVX3Types::NotificationID::ConfirmAndInstructBackupPrecludedByLocal:
        case AVX3Types::NotificationID::AlarmJETanchorPrecludedFault:
        case AVX3Types::NotificationID::AlarmHandHeldRemoteDisconnected:
        case AVX3Types::NotificationID::AlarmSystemConstraintsExceeded:
        case AVX3Types::NotificationID::AlarmFailsafeDisconnected:
        case AVX3Types::NotificationID::AlarmEngineLocalControlActive:
        case AVX3Types::NotificationID::WarnPropulsionLineNetworkError:
        case AVX3Types::NotificationID::AlarmJETlinkAddressClaimFailure:
        case AVX3Types::NotificationID::AlarmJETlinkDemandTimeout:
        case AVX3Types::NotificationID::AlarmRemoteBackupActivated:
        case AVX3Types::NotificationID::AlarmCannotControlHeadingAndVelocity:
        case AVX3Types::NotificationID::AlarmElectricMachineControl:
        case AVX3Types::NotificationID::AlarmElectricMachineFeedback:
        case AVX3Types::NotificationID::AlarmBatteryStatusLost:
        case AVX3Types::NotificationID::WarnElectricMachineForcedNeutral:
        case AVX3Types::NotificationID::AlarmBatteryControllerComms:
        case AVX3Types::NotificationID::AlarmElectricalControlSystemComms:
        case AVX3Types::NotificationID::AlarmACIsolatorsOpen:
        case AVX3Types::NotificationID::AlarmBatteryCellTemperatureCriticallyHigh:
        case AVX3Types::NotificationID::AlarmBatteryCellTemperatureLow:
        case AVX3Types::NotificationID::AlarmBatteryCellVoltageHigh:
        case AVX3Types::NotificationID::AlarmBatteryControllerFault:
        case AVX3Types::NotificationID::AlarmBatteryConverterComms:
        case AVX3Types::NotificationID::AlarmBatteryConverterCooling:
        case AVX3Types::NotificationID::AlarmBatteryConverterCurrentHigh:
        case AVX3Types::NotificationID::AlarmBatteryConverterEmergencyStop:
        case AVX3Types::NotificationID::AlarmBatteryConverterFault:
        case AVX3Types::NotificationID::AlarmBatteryConverterLocalControl:
        case AVX3Types::NotificationID::AlarmBatteryConverterTemperatureHigh:
        case AVX3Types::NotificationID::AlarmBatteryConverterVoltageHigh:
        case AVX3Types::NotificationID::AlarmBatteryCooling:
        case AVX3Types::NotificationID::AlarmBatteryCurrentHigh:
        case AVX3Types::NotificationID::AlarmBatteryEmergencyStop:
        case AVX3Types::NotificationID::AlarmBatteryFault:
        case AVX3Types::NotificationID::AlarmBatteryFilterCoilPackTemperatureHigh:
        case AVX3Types::NotificationID::AlarmBatteryFuse:
        case AVX3Types::NotificationID::AlarmBatteryInterlocked:
        case AVX3Types::NotificationID::AlarmBatteryLocalControl:
        case AVX3Types::NotificationID::AlarmBatteryLowStateOfCharge:
        case AVX3Types::NotificationID::AlarmBatteryMaintenanceChargeNeeded:
        case AVX3Types::NotificationID::AlarmBatterySpaceDoorOpen:
        case AVX3Types::NotificationID::AlarmBatterySpaceFireDetected:
        case AVX3Types::NotificationID::AlarmBatterySpaceFireDetection:
        case AVX3Types::NotificationID::AlarmBatterySpaceGasDetected:
        case AVX3Types::NotificationID::AlarmBatterySpaceGasDetection:
        case AVX3Types::NotificationID::AlarmBatterySpaceAmbientTemperatureHigh:
        case AVX3Types::NotificationID::AlarmBatteryTemperatureHigh:
        case AVX3Types::NotificationID::AlarmBatteryTemperatureLow:
        case AVX3Types::NotificationID::AlarmBatteryVoltageHigh:
        case AVX3Types::NotificationID::AlarmBatteryVoltageLow:
        case AVX3Types::NotificationID::AlarmCoolerFuse:
        case AVX3Types::NotificationID::AlarmDCLinkFault:
        case AVX3Types::NotificationID::AlarmDCLinkVoltageHigh:
        case AVX3Types::NotificationID::AlarmDCLinkVoltageLow:
        case AVX3Types::NotificationID::AlarmDCLinkVoltageMeasurement:
        case AVX3Types::NotificationID::AlarmElectricMachineFault:
        case AVX3Types::NotificationID::AlarmElectricMachineTemperatureHigh:
        case AVX3Types::NotificationID::AlarmElectricMachineTemperatureSensor:
        case AVX3Types::NotificationID::AlarmElectricPropulsionCooling:
        case AVX3Types::NotificationID::AlarmElectricalControlSystemFault:
        case AVX3Types::NotificationID::AlarmElectricalSystem24VSupplyRedundancy:
        case AVX3Types::NotificationID::AlarmPropulsionInverterComms:
        case AVX3Types::NotificationID::AlarmPropulsionInverterCurrentHigh:
        case AVX3Types::NotificationID::AlarmPropulsionInverterEmergencyStop:
        case AVX3Types::NotificationID::AlarmPropulsionInverterFault:
        case AVX3Types::NotificationID::AlarmPropulsionInverterFuse:
        case AVX3Types::NotificationID::AlarmPropulsionInverterLocalControl:
        case AVX3Types::NotificationID::AlarmPropulsionInverterPowerLimit:
        case AVX3Types::NotificationID::AlarmPropulsionInverterTemperatureHigh:
        case AVX3Types::NotificationID::AlarmPropulsionInverterVoltageHigh:
        case AVX3Types::NotificationID::AlarmPropulsionInverterDCLinkVoltageLow:
        case AVX3Types::NotificationID::WarnBatteryConverterTemperatureHigh:
        case AVX3Types::NotificationID::WarnBatteryCurrentHigh:
        case AVX3Types::NotificationID::WarnBatteryFilterCoilPackTemperatureHigh:
        case AVX3Types::NotificationID::WarnBatteryTemperatureHigh:
        case AVX3Types::NotificationID::WarnBatteryVoltageLow:
        case AVX3Types::NotificationID::WarnDCLinkVoltageHigh:
        case AVX3Types::NotificationID::WarnDCLinkVoltageLow:
        case AVX3Types::NotificationID::WarnElectricMachineTemperatureHigh:
        case AVX3Types::NotificationID::WarnPropulsionInverterTemperatureHigh:
        case AVX3Types::NotificationID::WarnHybridTransitionFailedToEngageGearbox:
        case AVX3Types::NotificationID::WarnHybridTransitionFailedToDisengageGearbox:
        case AVX3Types::NotificationID::WarnBackflushUnavailable:
        case AVX3Types::NotificationID::WarnTransferDeniedNeedsNeutralIdle:
        case AVX3Types::NotificationID::WarnTransferDeniedNeedsNeutralCentredController:
        case AVX3Types::NotificationID::WarnGearboxControlUnavailableNotInRemote:
        case AVX3Types::NotificationID::WarnGearboxControlUnavailableEngineInLocal:
        case AVX3Types::NotificationID::WarnGearboxControlUnavailableNotInDiesel:
        case AVX3Types::NotificationID::WarnHybridTransitionFailedToEngageAuxiliaryClutch:
        case AVX3Types::NotificationID::WarnHybridTransitionFailedToDisengageAuxiliaryClutch:
        case AVX3Types::NotificationID::AlarmAuxiliaryClutchUncommandedChange:
        case AVX3Types::NotificationID::AlarmInternalCombustionAndElectricMachineRPMControlConflict:
        case AVX3Types::NotificationID::AlarmExternalHybridFeedbackLost:
        case AVX3Types::NotificationID::WarnBowThrusterActivated:
        case AVX3Types::NotificationID::WarnBowThrusterDeactivated:
        case AVX3Types::NotificationID::WarnBowThrusterActivationDenied:
        case AVX3Types::NotificationID::WarnBowThrusterOperationPausedForRecovery:
        case AVX3Types::NotificationID::AlarmBowThrusterHydraulicOilPressureTooLow:
        case AVX3Types::NotificationID::AlarmBowThrusterHydraulicOilPressureTooHigh:
        case AVX3Types::NotificationID::AlarmBowThrusterHydraulicOilLevelTooLow:
        case AVX3Types::NotificationID::AlarmBowThrusterHydraulicSensorLost:
        case AVX3Types::NotificationID::AlarmBowThrusterHydraulicOilTemperatureTooHigh:
        case AVX3Types::NotificationID::AlarmBowThrusterFaultInputActive:
        case AVX3Types::NotificationID::AlarmBowThrusterNotDeployed:
        case AVX3Types::NotificationID::AlarmBowThrusterDeployed:
        case AVX3Types::NotificationID::AlarmBowThrusterActive:
        case AVX3Types::NotificationID::AlarmBowThrusterPortSolenoidCurrentFault:
        case AVX3Types::NotificationID::AlarmBowThrusterStarboardSolenoidCurrentFault:
        case AVX3Types::NotificationID::AlarmBowThrusterRPMFollowUpFault:
        case AVX3Types::NotificationID::AlarmBowThrusterRPMSensorLost:
        case AVX3Types::NotificationID::WarnBowThrusterRecoveryCompleted:
        case AVX3Types::NotificationID::AlarmElectricMachineLocalControlActive:
        case AVX3Types::NotificationID::WarnGearboxControlUnavailableElectricMachineInLocal:
        case AVX3Types::NotificationID::WarnDriveEngagementInhibited:
        case AVX3Types::NotificationID::WarnDriveDisengagementInhibited:
        case AVX3Types::NotificationID::WarnShaftBrakeActivated:
        case AVX3Types::NotificationID::WarnShaftBrakeInhibited:
        case AVX3Types::NotificationID::AlarmShaftBrakeEngagedFault:
        case AVX3Types::NotificationID::AlarmShaftBrakeFollowupFault:
        case AVX3Types::NotificationID::AlarmShaftBrakeFailure:
        case AVX3Types::NotificationID::AlarmShaftBrakeOutputFault:
        case AVX3Types::NotificationID::WarnAutomaticGearboxActivationDenied:
        case AVX3Types::NotificationID::WarnGearChangeDenied:
        case AVX3Types::NotificationID::AlarmJETfighterOnOffInputFault:
        case AVX3Types::NotificationID::AlarmJETfighterThrottleIdleInputFault:
        case AVX3Types::NotificationID::AlarmJETfighterThrottleInputFault:
        case AVX3Types::NotificationID::WarnJETfighterPriming:
        case AVX3Types::NotificationID::WarnJETfighterActive:
        case AVX3Types::NotificationID::WarnJETfighterPumpStationActive:
        case AVX3Types::NotificationID::WarnJETfighterDeactivated:
        case AVX3Types::NotificationID::WarnJETfighterDeniedOperatingPosition:
        case AVX3Types::NotificationID::WarnJETfighterDeniedThrottleTooHigh:
        case AVX3Types::NotificationID::WarnJETfighterDeniedGearboxEngaged:
        case AVX3Types::NotificationID::WarnJETfighterDeniedCriteriaNotMet:
        case AVX3Types::NotificationID::WarnJETfighterDeniedThreeAxisInControl:
        case AVX3Types::NotificationID::WarnJETfighterExternalFaultInput:
        case AVX3Types::NotificationID::AlarmJETfighterExternalThrottleDemandTooLow:
        case AVX3Types::NotificationID::AlarmJETfighterExternalThrottleDemandTooHigh:
        case AVX3Types::NotificationID::AlarmJETfighterPumpClutchActive:
        case AVX3Types::NotificationID::AlarmJETfighterGearboxRatioControlFault:
        case AVX3Types::NotificationID::AlarmPropulsionLineExtendedIOFault:
        case AVX3Types::NotificationID::AlarmElectricMachineInterfaceFaultPropulsionUnavailable:
        case AVX3Types::NotificationID::AlarmElectricMachineInterfaceFaultHybridUnavailable:
        case AVX3Types::NotificationID::AlarmElectricMachineControlCommsPropulsionUnavailable:
        case AVX3Types::NotificationID::AlarmElectricMachineControlCommsHybridUnavailable:
        case AVX3Types::NotificationID::WarnGearboxControlUnavailableShaftBrakeEngaged:
        case AVX3Types::NotificationID::WarnGearboxControlUnavailableNoElectricMachineControl:
        case AVX3Types::NotificationID::WarnDPxActivated:
        case AVX3Types::NotificationID::ConfirmDPDeactivated:
        case AVX3Types::NotificationID::ConfirmDPxDeniedByLocal:
        case AVX3Types::NotificationID::ConfirmDPxDeniedByBackup:
        case AVX3Types::NotificationID::ConfirmDPxDeniedByRemoteOverride:
        case AVX3Types::NotificationID::ConfirmDPxDeniedByDirect1:
        case AVX3Types::NotificationID::ConfirmDPxDeniedByDirect2:
        case AVX3Types::NotificationID::AlarmDPxDeniedEmergencyDisengage:
        case AVX3Types::NotificationID::AlarmDPxDeniedEngineLocal:
        case AVX3Types::NotificationID::AlarmDPxDeniedGearboxNotInDrive:
        case AVX3Types::NotificationID::AlarmDPxDeniedNoGearboxControl:
        case AVX3Types::NotificationID::AlarmDPxDeniedNoEngineControl:
        case AVX3Types::NotificationID::AlarmDPxDeniedNoJetControl:
        case AVX3Types::NotificationID::AlarmDPxDeniedInvalidDemand:
        case AVX3Types::NotificationID::AlarmNoDPxControl:
        case AVX3Types::NotificationID::AlarmExternalDisplayPowerRedundancyLost:
        case AVX3Types::NotificationID::AlarmEHDUCommunicationsFromAVXLost:
        case AVX3Types::NotificationID::AlarmEHDUPropulsionCommunicationsFromAVXLost:
        case AVX3Types::NotificationID::AlarmEHDUXCICommunicationsFromAVXLost:
        case AVX3Types::NotificationID::AlarmLostElectricalSystemInterface:
        case AVX3Types::NotificationID::AlarmLostElectricalSystemInterfaceRedundancy:
        case AVX3Types::NotificationID::AlarmBatteryControllerRedundancy:
        case AVX3Types::NotificationID::AlarmElectricalControlSystemRedundancy:
        case AVX3Types::NotificationID::AlarmGeneratorEngineFault:
        case AVX3Types::NotificationID::AlarmGeneratorEngineEmergencyStopActivated:
        case AVX3Types::NotificationID::WarnGeneratorElectricMachineTemperatureTooHigh:
        case AVX3Types::NotificationID::AlarmGeneratorElectricMachineTemperatureTooHigh:
        case AVX3Types::NotificationID::AlarmGeneratorElectricMachineTemperatureSensor:
        case AVX3Types::NotificationID::AlarmGeneratorInverterFault:
        case AVX3Types::NotificationID::AlarmGeneratorInverterEmergencyStopActivated:
        case AVX3Types::NotificationID::AlarmGeneratorInverterCommsFault:
        case AVX3Types::NotificationID::WarnGeneratorInverterTemperatureTooHigh:
        case AVX3Types::NotificationID::AlarmGeneratorInverterTemperatureTooHigh:
        case AVX3Types::NotificationID::AlarmGeneratorInverterPowerLimit:
        case AVX3Types::NotificationID::AlarmGeneratorInverterResolverFault:
        case AVX3Types::NotificationID::AlarmGeneratorInverterEarthFault:
        case AVX3Types::NotificationID::AlarmGeneratorInverterLocalControlComms:
        case AVX3Types::NotificationID::WarnElectricMachineBearingTemperatureHigh:
        case AVX3Types::NotificationID::AlarmElectricMachineBearingTemperatureHigh:
        case AVX3Types::NotificationID::WarnElectricMachineWindingTemperatureHigh:
        case AVX3Types::NotificationID::AlarmElectricMachineWindingTemperatureHigh:
        case AVX3Types::NotificationID::AlarmPropulsionInverterResolverFault:
        case AVX3Types::NotificationID::AlarmPropulsionInverterEarthFault:
        case AVX3Types::NotificationID::AlarmPropulsionInverterLocalControlComms:
        case AVX3Types::NotificationID::WarnHouseLoadFilterTemperatureHigh:
        case AVX3Types::NotificationID::WarnHouseLoadTransformerTemperatureHigh:
        case AVX3Types::NotificationID::AlarmHouseLoadTemperatureSensor:
        case AVX3Types::NotificationID::AlarmHouseLoadFilterTemperatureHigh:
        case AVX3Types::NotificationID::AlarmHouseLoadTransformerTemperatureHigh:
        case AVX3Types::NotificationID::AlarmHouseLoadInverterFault:
        case AVX3Types::NotificationID::AlarmHouseLoadInverterLocalControl:
        case AVX3Types::NotificationID::AlarmHouseLoadInverterDCLinkVoltageLow:
        case AVX3Types::NotificationID::AlarmHouseLoadInverterTemperatureHigh:
        case AVX3Types::NotificationID::AlarmHouseLoadInverterEmergencyStop:
        case AVX3Types::NotificationID::AlarmHouseLoadInverterComms:
        case AVX3Types::NotificationID::AlarmHouseLoadInverterPowerLimit:
        case AVX3Types::NotificationID::AlarmHouseLoadInverterLocalControlComms:
        case AVX3Types::NotificationID::WarnHouseLoadInverterTemperatureHigh:
        case AVX3Types::NotificationID::AlarmBatteryFilterCoilPackTemperatureSensor:
        case AVX3Types::NotificationID::AlarmElectricalControlSystemToBatteryStringControllerComms:
        case AVX3Types::NotificationID::AlarmElectricPropulsion24VSupplyRedundancy:
        case AVX3Types::NotificationID::AlarmBatteryConverter24VSupplyRedundancy:
        case AVX3Types::NotificationID::AlarmDCLink24VSupplyRedundancy:
        case AVX3Types::NotificationID::AlarmBatteryCellTemperatureHigh:
        case AVX3Types::NotificationID::WarnBatteryCellVoltageHigh:
        case AVX3Types::NotificationID::WarnBatteryCellVoltageLow:
        case AVX3Types::NotificationID::AlarmBatteryCellVoltageLow:
        case AVX3Types::NotificationID::AlarmBatterySafetyShutdown:
        case AVX3Types::NotificationID::AlarmBatteryGroundFault:
        case AVX3Types::NotificationID::AlarmBatteryContactorFault:
        case AVX3Types::NotificationID::AlarmBatteryLowTemperatureChargeCurrentHigh:
        case AVX3Types::NotificationID::WarnBatteryInternalComms:
        case AVX3Types::NotificationID::AlarmBatteryCoolantLeak:
        case AVX3Types::NotificationID::AlarmBatteryCoolantTemperatureHigh:
        case AVX3Types::NotificationID::AlarmBatteryCoolantTemperatureSensor:
        case AVX3Types::NotificationID::AlarmExternalElectricAndHybridInputFault:
        case AVX3Types::NotificationID::AlarmElectricalSystemModeControlFault:
        case AVX3Types::NotificationID::AlarmGeneratorStartedUnexpectedly:
        case AVX3Types::NotificationID::AlarmBatteryHVILFault:
        case AVX3Types::NotificationID::WarnBatteryInternalCommsRedundancy:
        case AVX3Types::NotificationID::WarnBatteryServiceRequired:
        case AVX3Types::NotificationID::WarnBatteryPreChargeFailed:
        case AVX3Types::NotificationID::AlarmBatteryControllerCommsRedundancy:
        case AVX3Types::NotificationID::WarnDCLinkTemperatureHigh:
        case AVX3Types::NotificationID::AlarmDCLinkTemperatureHigh:
        case AVX3Types::NotificationID::AlarmElectricalControlSystemHardwareFault:
        case AVX3Types::NotificationID::AlarmGeneratorInverter24VSupplyRedundancy:
        case AVX3Types::NotificationID::AlarmHouseLoadInverter24VSupplyRedundancy:
        case AVX3Types::NotificationID::AlarmPropulsionInverterEmergencyStopInput:
        case AVX3Types::NotificationID::WarnElectricalControlSystemHardwareFault:
        case AVX3Types::NotificationID::AlarmGeneratorEngineStartFailed:
        case AVX3Types::NotificationID::WarnGeneratorEngineNoLongerReady:
        case AVX3Types::NotificationID::AlarmGeneratorEngineNoLongerReady:
        case AVX3Types::NotificationID::AlarmGeneratorEmergencyStart:
        case AVX3Types::NotificationID::WarnGeneratorEngineFault:
        case AVX3Types::NotificationID::AlarmShoreChargingSequenceFailed:
        case AVX3Types::NotificationID::AlarmShoreChargingFault:
        case AVX3Types::NotificationID::AlarmShoreChargingChargerIncompatible:
        case AVX3Types::NotificationID::AlarmShoreChargingChargerFault:
        case AVX3Types::NotificationID::AlarmShoreChargingControllerFault:
        case AVX3Types::NotificationID::AlarmShoreChargingControllerComms:
        case AVX3Types::NotificationID::AlarmShoreChargingSafetyShutdown:
        case AVX3Types::NotificationID::AlarmShoreChargeController24VSupplyRedundancy:
        case AVX3Types::NotificationID::AlarmGeneratorStoppedUnexpectedly:
        case AVX3Types::NotificationID::AlarmBatteryCellsOutOfBalance:
        case AVX3Types::NotificationID::AlarmGeneratorInverterLocalControl:
        case AVX3Types::NotificationID::AlarmDCLinkInsulation:
        case AVX3Types::NotificationID::WarnBowThrusterAvailable:
        case AVX3Types::NotificationID::WarnBowThrusterUnavailable:
        case AVX3Types::NotificationID::WarnBatteryLowStateOfCharge:
        case AVX3Types::NotificationID::AlarmBatteryLowStateOfChargeAndGeneratorStarted:
        case AVX3Types::NotificationID::AlarmHouseLoadInverterBreakerOpen:
        case AVX3Types::NotificationID::WarnShoreChargingTemperatureHigh:
        case AVX3Types::NotificationID::AlarmShoreChargingTemperatureSensor:
        case AVX3Types::NotificationID::AlarmShoreChargingTemperatureHigh:
        case AVX3Types::NotificationID::AlarmBatteryConnectionFailed:
        case AVX3Types::NotificationID::AlarmGeneratorControlFault:
        case AVX3Types::NotificationID::AlarmDCLinkInsulationMonitorDisabledUnexpectedly:
        case AVX3Types::NotificationID::AlarmHouseLoadControlFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::NotificationSound Default<AVX3Types::NotificationSound>()
    {
        return AVX3Types::NotificationSound::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::NotificationSound>()
    {
        return AVX3Types::NotificationSoundWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::NotificationSound value )
    {
        switch ( value )
        {
        case AVX3Types::NotificationSound::Silence:
        case AVX3Types::NotificationSound::ThreeVeryShortBeeps:
        case AVX3Types::NotificationSound::OneShortBeep:
        case AVX3Types::NotificationSound::TwoShortBeeps:
        case AVX3Types::NotificationSound::OneLongBeep:
        case AVX3Types::NotificationSound::TwoLongBeeps:
        case AVX3Types::NotificationSound::Continuous:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::PropulsionLineMode Default<AVX3Types::PropulsionLineMode>()
    {
        return AVX3Types::PropulsionLineMode::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::PropulsionLineMode>()
    {
        return AVX3Types::PropulsionLineModeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::PropulsionLineMode value )
    {
        switch ( value )
        {
        case AVX3Types::PropulsionLineMode::Initial:
        case AVX3Types::PropulsionLineMode::ThrottleShutdown:
        case AVX3Types::PropulsionLineMode::Local:
        case AVX3Types::PropulsionLineMode::Backup:
        case AVX3Types::PropulsionLineMode::Remote:
        case AVX3Types::PropulsionLineMode::Direct:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::OperatingCondition Default<AVX3Types::OperatingCondition>()
    {
        return AVX3Types::OperatingCondition::NonFunctional;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::OperatingCondition>()
    {
        return AVX3Types::OperatingConditionWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::OperatingCondition value )
    {
        switch ( value )
        {
        case AVX3Types::OperatingCondition::NonFunctional:
        case AVX3Types::OperatingCondition::NonParticipating:
        case AVX3Types::OperatingCondition::FullyOperational:
        case AVX3Types::OperatingCondition::OperationalWithNonCriticalFaults:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::BoundButtonFunction Default<AVX3Types::BoundButtonFunction>()
    {
        return AVX3Types::BoundButtonFunction::NoFunction;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::BoundButtonFunction>()
    {
        return AVX3Types::BoundButtonFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::BoundButtonFunction value )
    {
        switch ( value )
        {
        case AVX3Types::BoundButtonFunction::NoFunction:
        case AVX3Types::BoundButtonFunction::PortOuterGearboxControl:
        case AVX3Types::BoundButtonFunction::PortInnerGearboxControl:
        case AVX3Types::BoundButtonFunction::CentrePortGearboxControl:
        case AVX3Types::BoundButtonFunction::CentreStarboardGearboxControl:
        case AVX3Types::BoundButtonFunction::CentreGearboxControl:
        case AVX3Types::BoundButtonFunction::StarboardInnerGearboxControl:
        case AVX3Types::BoundButtonFunction::StarboardOuterGearboxControl:
        case AVX3Types::BoundButtonFunction::DisplaySoftButton:
        case AVX3Types::BoundButtonFunction::VirtualAnchor:
        case AVX3Types::BoundButtonFunction::StationKeeping:
        case AVX3Types::BoundButtonFunction::HybridAutomatic:
        case AVX3Types::BoundButtonFunction::HybridElectric:
        case AVX3Types::BoundButtonFunction::HybridBoost:
        case AVX3Types::BoundButtonFunction::HybridDiesel:
        case AVX3Types::BoundButtonFunction::HybridGeneration:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::SDUConsoleButtonIndex Default<AVX3Types::SDUConsoleButtonIndex>()
    {
        return AVX3Types::SDUConsoleButtonIndex{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::SDUConsoleButtonIndex>()
    {
        return AVX3Types::SDUConsoleButtonIndexWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::SDUConsoleButtonIndex value )
    {
        switch ( value )
        {
        case AVX3Types::SDUConsoleButtonIndex::NavigateUp:
        case AVX3Types::SDUConsoleButtonIndex::NavigateSelect:
        case AVX3Types::SDUConsoleButtonIndex::NavigateDown:
        case AVX3Types::SDUConsoleButtonIndex::AlarmAckOrSilence:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::PCUBackupButtonIndex Default<AVX3Types::PCUBackupButtonIndex>()
    {
        return AVX3Types::PCUBackupButtonIndex{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::PCUBackupButtonIndex>()
    {
        return AVX3Types::PCUBackupButtonIndexWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::PCUBackupButtonIndex value )
    {
        switch ( value )
        {
        case AVX3Types::PCUBackupButtonIndex::SharedGearbox:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::MBUConsoleButtonIndex Default<AVX3Types::MBUConsoleButtonIndex>()
    {
        return AVX3Types::MBUConsoleButtonIndex{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::MBUConsoleButtonIndex>()
    {
        return AVX3Types::MBUConsoleButtonIndexWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::MBUConsoleButtonIndex value )
    {
        switch ( value )
        {
        case AVX3Types::MBUConsoleButtonIndex::Hold:
        case AVX3Types::MBUConsoleButtonIndex::GainDecrement:
        case AVX3Types::MBUConsoleButtonIndex::GainIncrement:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::XCIUControlInterfaceButtonIndex Default<AVX3Types::XCIUControlInterfaceButtonIndex>()
    {
        return AVX3Types::XCIUControlInterfaceButtonIndex{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::XCIUControlInterfaceButtonIndex>()
    {
        return AVX3Types::XCIUControlInterfaceButtonIndexWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::XCIUControlInterfaceButtonIndex value )
    {
        switch ( value )
        {
        case AVX3Types::XCIUControlInterfaceButtonIndex::PortOuterGearboxControl:
        case AVX3Types::XCIUControlInterfaceButtonIndex::PortInnerGearboxControl:
        case AVX3Types::XCIUControlInterfaceButtonIndex::StbdInnerGearboxControl:
        case AVX3Types::XCIUControlInterfaceButtonIndex::StbdOuterGearboxControl:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::EnvironmentDescriptor Default<AVX3Types::EnvironmentDescriptor>()
    {
        return AVX3Types::EnvironmentDescriptor::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::EnvironmentDescriptor>()
    {
        return AVX3Types::EnvironmentDescriptorWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::EnvironmentDescriptor value )
    {
        switch ( value )
        {
        case AVX3Types::EnvironmentDescriptor::Invalid:
        case AVX3Types::EnvironmentDescriptor::E1_CIUmainF303:
        case AVX3Types::EnvironmentDescriptor::E2_NTUmainF405:
        case AVX3Types::EnvironmentDescriptor::E3_VCUmainF405:
        case AVX3Types::EnvironmentDescriptor::E4_VCUgateF405:
        case AVX3Types::EnvironmentDescriptor::E5_SDUmainF405:
        case AVX3Types::EnvironmentDescriptor::E6_SDUapiF405:
        case AVX3Types::EnvironmentDescriptor::E7_SDUcomColibriiMX6:
        case AVX3Types::EnvironmentDescriptor::E8_CIUmainF303_v1:
        case AVX3Types::EnvironmentDescriptor::E9_NTUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::E10_VCUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::E11_VCUgateF405_v1:
        case AVX3Types::EnvironmentDescriptor::E12_SDUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::E13_SDUapiF405_v1:
        case AVX3Types::EnvironmentDescriptor::E14_SDUcomColibriiMX6_v1:
        case AVX3Types::EnvironmentDescriptor::E15_JCUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::Reserved0:
        case AVX3Types::EnvironmentDescriptor::E17_XIUmainF303:
        case AVX3Types::EnvironmentDescriptor::E18_XIUxiF303:
        case AVX3Types::EnvironmentDescriptor::E19_XIUmainF303_v1:
        case AVX3Types::EnvironmentDescriptor::E20_XIUxiF303_v1:
        case AVX3Types::EnvironmentDescriptor::E21_PCUmainF405:
        case AVX3Types::EnvironmentDescriptor::E22_PCUbackupF405:
        case AVX3Types::EnvironmentDescriptor::E23_PCUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::E24_PCUbackupF405_v1:
        case AVX3Types::EnvironmentDescriptor::E25_BIUmainF303:
        case AVX3Types::EnvironmentDescriptor::E26_BIUmainF303_v1:
        case AVX3Types::EnvironmentDescriptor::E27_JCUmainF405:
        case AVX3Types::EnvironmentDescriptor::E28_MBUmainF405:
        case AVX3Types::EnvironmentDescriptor::E29_MBUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::E30_ACUmainF405:
        case AVX3Types::EnvironmentDescriptor::Reserved1:
        case AVX3Types::EnvironmentDescriptor::E32_ACUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::E33_ACUacF405:
        case AVX3Types::EnvironmentDescriptor::E34_ACUacF405_v1:
        case AVX3Types::EnvironmentDescriptor::E35_LCUmainF405:
        case AVX3Types::EnvironmentDescriptor::E36_LCUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::E37_SDUcomColibriiMX6_v2:
        case AVX3Types::EnvironmentDescriptor::E38_PCUmainF405_v2:
        case AVX3Types::EnvironmentDescriptor::E39_PCUbackupF405_v2:
        case AVX3Types::EnvironmentDescriptor::E40_GXIUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::E41_GXIUxiF405_v1:
        case AVX3Types::EnvironmentDescriptor::E42_GPIUmainF405:
        case AVX3Types::EnvironmentDescriptor::E43_GPIUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::E44_xJUmainF405:
        case AVX3Types::EnvironmentDescriptor::E45_xJUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::E46_HRIUmainF405:
        case AVX3Types::EnvironmentDescriptor::E47_HRIUmainF405_v1:
        case AVX3Types::EnvironmentDescriptor::E48_EIUmainF303:
        case AVX3Types::EnvironmentDescriptor::E49_EIUmainF303_v1:
        case AVX3Types::EnvironmentDescriptor::E50_EIUethF469:
        case AVX3Types::EnvironmentDescriptor::E51_EIUethF469_v1:
        case AVX3Types::EnvironmentDescriptor::E52_CCUmainF469:
        case AVX3Types::EnvironmentDescriptor::E53_CCUmainF469_v1:
        case AVX3Types::EnvironmentDescriptor::E54_LCUmainF405_v2:
        case AVX3Types::EnvironmentDescriptor::E55_SDUcomColibriiMX6_v3:
        case AVX3Types::EnvironmentDescriptor::Reserved2:
        case AVX3Types::EnvironmentDescriptor::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::UnitType Default<AVX3Types::UnitType>()
    {
        return AVX3Types::UnitType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::UnitType>()
    {
        return AVX3Types::UnitTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::UnitType value )
    {
        switch ( value )
        {
        case AVX3Types::UnitType::HWU:
        case AVX3Types::UnitType::HJU:
        case AVX3Types::UnitType::DLU:
        case AVX3Types::UnitType::BIU:
        case AVX3Types::UnitType::SDU:
        case AVX3Types::UnitType::VCU:
        case AVX3Types::UnitType::NTU:
        case AVX3Types::UnitType::JCU:
        case AVX3Types::UnitType::PCU:
        case AVX3Types::UnitType::XIU:
        case AVX3Types::UnitType::STU:
        case AVX3Types::UnitType::MBU:
        case AVX3Types::UnitType::ACU:
        case AVX3Types::UnitType::LCU:
        case AVX3Types::UnitType::XCIU:
        case AVX3Types::UnitType::VDRIU:
        case AVX3Types::UnitType::HTU:
        case AVX3Types::UnitType::HRIU:
        case AVX3Types::UnitType::HRJU:
        case AVX3Types::UnitType::MJU:
        case AVX3Types::UnitType::SJU:
        case AVX3Types::UnitType::DPIU:
        case AVX3Types::UnitType::ESIU:
        case AVX3Types::UnitType::EIU:
        case AVX3Types::UnitType::CCU:
        case AVX3Types::UnitType::SMJU:
        case AVX3Types::UnitType::BTCU:
        case AVX3Types::UnitType::BTIU:
        case AVX3Types::UnitType::BTJU:
        case AVX3Types::UnitType::FFCU:
        case AVX3Types::UnitType::PCXU:
        case AVX3Types::UnitType::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::AppType Default<AVX3Types::AppType>()
    {
        return AVX3Types::AppType::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::AppType>()
    {
        return AVX3Types::AppTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::AppType value )
    {
        switch ( value )
        {
        case AVX3Types::AppType::CIUmainBootloader:
        case AVX3Types::AppType::NTUmainBootloader:
        case AVX3Types::AppType::VCUmainBootloader:
        case AVX3Types::AppType::VCUgateBootloader:
        case AVX3Types::AppType::CIUmainHWV:
        case AVX3Types::AppType::NTUmainHWV:
        case AVX3Types::AppType::VCUmainHWV:
        case AVX3Types::AppType::VCUgateHWV:
        case AVX3Types::AppType::CIUConsoleNode:
        case AVX3Types::AppType::NTUMonitorNode:
        case AVX3Types::AppType::VCUControlNode:
        case AVX3Types::AppType::VCUGateKeeperNode:
        case AVX3Types::AppType::SDUmainBootloader:
        case AVX3Types::AppType::SDUapiBootloader:
        case AVX3Types::AppType::SDUmainHWV:
        case AVX3Types::AppType::SDUapiHWV:
        case AVX3Types::AppType::SDUConsoleNode:
        case AVX3Types::AppType::SDUAPINode:
        case AVX3Types::AppType::JCUControlNode:
        case AVX3Types::AppType::JCUmainHWV:
        case AVX3Types::AppType::JCUmainBootloader:
        case AVX3Types::AppType::XIUmainBootloader:
        case AVX3Types::AppType::XIUmainHWV:
        case AVX3Types::AppType::XIUBusGuardianNode:
        case AVX3Types::AppType::XIUxiBootloader:
        case AVX3Types::AppType::XIUxiHWV:
        case AVX3Types::AppType::XIUExternalInterfaceNode:
        case AVX3Types::AppType::PCUmainBootloader:
        case AVX3Types::AppType::PCUbackupBootloader:
        case AVX3Types::AppType::PCUmainHWV:
        case AVX3Types::AppType::PCUbackupHWV:
        case AVX3Types::AppType::PCUPropulsionLineNode:
        case AVX3Types::AppType::PCUBackupControlNode:
        case AVX3Types::AppType::BIUConsoleNode:
        case AVX3Types::AppType::BIUmainBootloader:
        case AVX3Types::AppType::BIUmainHWV:
        case AVX3Types::AppType::SDUDisplayNode:
        case AVX3Types::AppType::SDUcomHWV:
        case AVX3Types::AppType::ExternalSupportNode:
        case AVX3Types::AppType::RemoteSupportNode:
        case AVX3Types::AppType::MBUmainBootloader:
        case AVX3Types::AppType::MBUmainHWV:
        case AVX3Types::AppType::MBUConsoleNode:
        case AVX3Types::AppType::ACUmainBootloader:
        case AVX3Types::AppType::ACUacBootloader:
        case AVX3Types::AppType::ACUmainHWV:
        case AVX3Types::AppType::ACUacHWV:
        case AVX3Types::AppType::ACUBusGuardianNode:
        case AVX3Types::AppType::ACUControlNode:
        case AVX3Types::AppType::LCUmainBootloader:
        case AVX3Types::AppType::LCUmainHWV:
        case AVX3Types::AppType::LCULocalControlNode:
        case AVX3Types::AppType::XCIUBusGuardianNode:
        case AVX3Types::AppType::XCIUControlInterfaceNode:
        case AVX3Types::AppType::VDRIUBusGuardianNode:
        case AVX3Types::AppType::VDRIUExternalInterfaceNode:
        case AVX3Types::AppType::GPIUmainBootloader:
        case AVX3Types::AppType::GPIUmainHWV:
        case AVX3Types::AppType::xJUmainBootloader:
        case AVX3Types::AppType::xJUmainHWV:
        case AVX3Types::AppType::HRIUmainBootloader:
        case AVX3Types::AppType::HRIUmainHWV:
        case AVX3Types::AppType::HRIURemoteInterfaceNode:
        case AVX3Types::AppType::HRJUConsoleNode:
        case AVX3Types::AppType::DPIUExternalInterfaceNode:
        case AVX3Types::AppType::ESIUBusGuardianNode:
        case AVX3Types::AppType::ESIUControlInterfaceNode:
        case AVX3Types::AppType::xJUConsoleNode:
        case AVX3Types::AppType::EIUmainBootloader:
        case AVX3Types::AppType::EIUethBootloader:
        case AVX3Types::AppType::EIUmainHWV:
        case AVX3Types::AppType::EIUethHWV:
        case AVX3Types::AppType::CCUmainBootloader:
        case AVX3Types::AppType::CCUmainHWV:
        case AVX3Types::AppType::CCUControlNode:
        case AVX3Types::AppType::BTCUControlNode:
        case AVX3Types::AppType::BTIUExternalInterfaceNode:
        case AVX3Types::AppType::BTJUConsoleNode:
        case AVX3Types::AppType::FFCUConsoleNode:
        case AVX3Types::AppType::PCXUInputOutputNode:
        case AVX3Types::AppType::Experiment:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::NodeType Default<AVX3Types::NodeType>()
    {
        return AVX3Types::NodeType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::NodeType>()
    {
        return AVX3Types::NodeTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::NodeType value )
    {
        switch ( value )
        {
        case AVX3Types::NodeType::Support:
        case AVX3Types::NodeType::HWUConsole:
        case AVX3Types::NodeType::HJUConsole:
        case AVX3Types::NodeType::DLUConsole:
        case AVX3Types::NodeType::SDUConsole:
        case AVX3Types::NodeType::SDUDisplay:
        case AVX3Types::NodeType::SDUAPI:
        case AVX3Types::NodeType::BIUConsole:
        case AVX3Types::NodeType::XIUBusGuardian:
        case AVX3Types::NodeType::XIUExternalInterface:
        case AVX3Types::NodeType::VCUControl:
        case AVX3Types::NodeType::VCUGateKeeper:
        case AVX3Types::NodeType::NTUMonitor:
        case AVX3Types::NodeType::PCUPropulsionLine:
        case AVX3Types::NodeType::PCUBackupControl:
        case AVX3Types::NodeType::JCUControl:
        case AVX3Types::NodeType::MBUConsole:
        case AVX3Types::NodeType::ACUBusGuardian:
        case AVX3Types::NodeType::ACUControl:
        case AVX3Types::NodeType::LCULocalControl:
        case AVX3Types::NodeType::XCIUControlInterface:
        case AVX3Types::NodeType::XCIUBusGuardian:
        case AVX3Types::NodeType::VDRIUExternalInterface:
        case AVX3Types::NodeType::VDRIUBusGuardian:
        case AVX3Types::NodeType::HTUConsole:
        case AVX3Types::NodeType::SDUSupport:
        case AVX3Types::NodeType::HRIURemoteInterface:
        case AVX3Types::NodeType::HRJUConsole:
        case AVX3Types::NodeType::MJUConsole:
        case AVX3Types::NodeType::SJUConsole:
        case AVX3Types::NodeType::DPIUExternalInterface:
        case AVX3Types::NodeType::ESIUControlInterface:
        case AVX3Types::NodeType::ESIUBusGuardian:
        case AVX3Types::NodeType::CCUControl:
        case AVX3Types::NodeType::SMJUConsole:
        case AVX3Types::NodeType::BTCUControl:
        case AVX3Types::NodeType::BTIUExternalInterface:
        case AVX3Types::NodeType::BTJUConsole:
        case AVX3Types::NodeType::FFCUConsole:
        case AVX3Types::NodeType::PCXUInputOutput:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::LeadershipState Default<AVX3Types::LeadershipState>()
    {
        return AVX3Types::LeadershipState::Uninitialised;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::LeadershipState>()
    {
        return AVX3Types::LeadershipStateWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::LeadershipState value )
    {
        switch ( value )
        {
        case AVX3Types::LeadershipState::Uninitialised:
        case AVX3Types::LeadershipState::LocalInitialised:
        case AVX3Types::LeadershipState::Activating:
        case AVX3Types::LeadershipState::StandDown:
        case AVX3Types::LeadershipState::Standby:
        case AVX3Types::LeadershipState::Active:
        case AVX3Types::LeadershipState::StandDownReserve:
        case AVX3Types::LeadershipState::Reserve:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::Group Default<AVX3Types::Group>()
    {
        return AVX3Types::Group::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::Group>()
    {
        return AVX3Types::GroupWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::Group value )
    {
        switch ( value )
        {
        case AVX3Types::Group::None:
        case AVX3Types::Group::Backup:
        case AVX3Types::Group::Vessel:
        case AVX3Types::Group::PropulsionLine:
        case AVX3Types::Group::Support:
        case AVX3Types::Group::Private:
        case AVX3Types::Group::VesselOrPropulsionLine:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::DirectoryID Default<AVX3Types::DirectoryID>()
    {
        return AVX3Types::DirectoryID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::DirectoryID>()
    {
        return AVX3Types::DirectoryIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::DirectoryID value )
    {
        switch ( value )
        {
        case AVX3Types::DirectoryID::Root:
        case AVX3Types::DirectoryID::NodeRecordStore0:
        case AVX3Types::DirectoryID::MemberMapStore0:
        case AVX3Types::DirectoryID::NodeRecordStore1:
        case AVX3Types::DirectoryID::MemberMapStore1:
        case AVX3Types::DirectoryID::PersistentVariables:
        case AVX3Types::DirectoryID::Adjustments:
        case AVX3Types::DirectoryID::RegistrationStore0:
        case AVX3Types::DirectoryID::RegistrationStore1:
        case AVX3Types::DirectoryID::Backup:
        case AVX3Types::DirectoryID::ParametersStore0:
        case AVX3Types::DirectoryID::ParametersStore1:
        case AVX3Types::DirectoryID::Last:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::RootFileID Default<AVX3Types::RootFileID>()
    {
        return AVX3Types::RootFileID::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::RootFileID>()
    {
        return AVX3Types::RootFileIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::RootFileID value )
    {
        switch ( value )
        {
        case AVX3Types::RootFileID::None:
        case AVX3Types::RootFileID::ActiveSetFlag:
        case AVX3Types::RootFileID::VesselActiveParameterKey:
        case AVX3Types::RootFileID::StoreParameterKey:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::AdjustmentsRecordID Default<AVX3Types::AdjustmentsRecordID>()
    {
        return AVX3Types::AdjustmentsRecordID::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::AdjustmentsRecordID>()
    {
        return AVX3Types::AdjustmentsRecordIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::AdjustmentsRecordID value )
    {
        switch ( value )
        {
        case AVX3Types::AdjustmentsRecordID::None:
        case AVX3Types::AdjustmentsRecordID::VesselAdjustments:
        case AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustments:
        // case AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsPortOuter: // Duplicate case value
        case AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsStarboardOuter:
        case AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsPortInner:
        case AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsStarboardInner:
        case AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsCentre:
        case AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsCentrePort:
        case AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsCentreStarboard:
        case AVX3Types::AdjustmentsRecordID::Cache:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::AdjustmentItemID Default<AVX3Types::AdjustmentItemID>()
    {
        return AVX3Types::AdjustmentItemID::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::AdjustmentItemID>()
    {
        return AVX3Types::AdjustmentItemIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::AdjustmentItemID value )
    {
        switch ( value )
        {
        case AVX3Types::AdjustmentItemID::None:
        case AVX3Types::AdjustmentItemID::IlluminationLevelArea0:
        case AVX3Types::AdjustmentItemID::IlluminationLevelArea1:
        case AVX3Types::AdjustmentItemID::IlluminationLevelArea2:
        case AVX3Types::AdjustmentItemID::IlluminationLevelArea3:
        case AVX3Types::AdjustmentItemID::IlluminationLevelArea4:
        case AVX3Types::AdjustmentItemID::IlluminationLevelArea5:
        case AVX3Types::AdjustmentItemID::ThreeAxisGain:
        case AVX3Types::AdjustmentItemID::VesselIdleThrottle:
        case AVX3Types::AdjustmentItemID::VesselZeroSpeed:
        case AVX3Types::AdjustmentItemID::VesselDeadAhead:
        case AVX3Types::AdjustmentItemID::VesselSwayRotationCompensation:
        case AVX3Types::AdjustmentItemID::EngineSync:
        case AVX3Types::AdjustmentItemID::JetAnchorThrowLength:
        case AVX3Types::AdjustmentItemID::HelmCurve:
        case AVX3Types::AdjustmentItemID::VolumeControlArea0:
        case AVX3Types::AdjustmentItemID::VolumeControlArea1:
        case AVX3Types::AdjustmentItemID::VolumeControlArea2:
        case AVX3Types::AdjustmentItemID::VolumeControlArea3:
        case AVX3Types::AdjustmentItemID::VolumeControlArea4:
        case AVX3Types::AdjustmentItemID::VolumeControlArea5:
        case AVX3Types::AdjustmentItemID::Language:
        case AVX3Types::AdjustmentItemID::NightVisionMode:
        case AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea0:
        case AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea1:
        case AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea2:
        case AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea3:
        case AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea4:
        case AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea5:
        case AVX3Types::AdjustmentItemID::BowThrusterMode:
        case AVX3Types::AdjustmentItemID::VirtualAnchorMode:
        case AVX3Types::AdjustmentItemID::MinimumThrottleOutput:
        case AVX3Types::AdjustmentItemID::MaximumThrottleOutput:
        case AVX3Types::AdjustmentItemID::SteeringOpenLoopCurrent:
        case AVX3Types::AdjustmentItemID::SteeringOpenLoopPulseTime:
        case AVX3Types::AdjustmentItemID::ReverseOpenLoopCurrent:
        case AVX3Types::AdjustmentItemID::ReverseOpenLoopPulseTime:
        case AVX3Types::AdjustmentItemID::ForceOpenLoopBackup:
        case AVX3Types::AdjustmentItemID::PowerModeLock:
        case AVX3Types::AdjustmentItemID::DPOverride:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::ACUBusGuardianFaultFlagID Default<AVX3Types::ACUBusGuardianFaultFlagID>()
    {
        return AVX3Types::ACUBusGuardianFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::ACUBusGuardianFaultFlagID>()
    {
        return AVX3Types::ACUBusGuardianFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::ACUBusGuardianFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::ACUBusGuardianFaultFlagID::UnitMaturity:
        case AVX3Types::ACUBusGuardianFaultFlagID::PowerInput48V:
        case AVX3Types::ACUBusGuardianFaultFlagID::PowerInternal5V:
        case AVX3Types::ACUBusGuardianFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::ACUBusGuardianFaultFlagID::LeaderCommunication:
        case AVX3Types::ACUBusGuardianFaultFlagID::CANBus:
        case AVX3Types::ACUBusGuardianFaultFlagID::ACUControlLink:
        case AVX3Types::ACUBusGuardianFaultFlagID::ApplicationEnvironment:
        case AVX3Types::ACUBusGuardianFaultFlagID::LoadedApplication:
        case AVX3Types::ACUBusGuardianFaultFlagID::NodeRecordVersion:
        case AVX3Types::ACUBusGuardianFaultFlagID::NodeRecordContent:
        case AVX3Types::ACUBusGuardianFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::ACUBusGuardianFaultFlagID::PowerInternal3V3:
        case AVX3Types::ACUBusGuardianFaultFlagID::InvalidHardwareTable:
        case AVX3Types::ACUBusGuardianFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::ACUBusGuardianFaultFlagID::ParameterKey:
        case AVX3Types::ACUBusGuardianFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::ACUBusGuardianFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::GenericFaultFlagID Default<AVX3Types::GenericFaultFlagID>()
    {
        return AVX3Types::GenericFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::GenericFaultFlagID>()
    {
        return AVX3Types::GenericFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::GenericFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::GenericFaultFlagID::Count:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::ACUControlFaultFlagID Default<AVX3Types::ACUControlFaultFlagID>()
    {
        return AVX3Types::ACUControlFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::ACUControlFaultFlagID>()
    {
        return AVX3Types::ACUControlFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::ACUControlFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::ACUControlFaultFlagID::UnitMaturity:
        case AVX3Types::ACUControlFaultFlagID::PowerInput48V:
        case AVX3Types::ACUControlFaultFlagID::PowerInternal5V:
        case AVX3Types::ACUControlFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::ACUControlFaultFlagID::LeaderCommunication:
        case AVX3Types::ACUControlFaultFlagID::CANExternalBus:
        case AVX3Types::ACUControlFaultFlagID::ACUBusGuardian0Link:
        case AVX3Types::ACUControlFaultFlagID::ACUBusGuardian1Link:
        case AVX3Types::ACUControlFaultFlagID::ApplicationEnvironment:
        case AVX3Types::ACUControlFaultFlagID::LoadedApplication:
        case AVX3Types::ACUControlFaultFlagID::NodeRecordVersion:
        case AVX3Types::ACUControlFaultFlagID::NodeRecordContent:
        case AVX3Types::ACUControlFaultFlagID::SourceRedundancy:
        case AVX3Types::ACUControlFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::ACUControlFaultFlagID::SourceFunctionality:
        case AVX3Types::ACUControlFaultFlagID::PowerInternal3V3:
        case AVX3Types::ACUControlFaultFlagID::PowerOutputCAN:
        case AVX3Types::ACUControlFaultFlagID::PowerOutputSerial:
        case AVX3Types::ACUControlFaultFlagID::GPSInput:
        case AVX3Types::ACUControlFaultFlagID::NoGPS:
        case AVX3Types::ACUControlFaultFlagID::DegradedGPS:
        case AVX3Types::ACUControlFaultFlagID::DifferentialGPSInput:
        case AVX3Types::ACUControlFaultFlagID::NoDifferentialGPS:
        case AVX3Types::ACUControlFaultFlagID::MaximumThrust:
        case AVX3Types::ACUControlFaultFlagID::MotionSensorInput:
        case AVX3Types::ACUControlFaultFlagID::DegradedMotionSensor:
        case AVX3Types::ACUControlFaultFlagID::DisallowedGPSSoftwareVersion:
        case AVX3Types::ACUControlFaultFlagID::AdvancedControlsSetup:
        case AVX3Types::ACUControlFaultFlagID::AdvancedControlsMeasurements:
        case AVX3Types::ACUControlFaultFlagID::InvalidHardwareTable:
        case AVX3Types::ACUControlFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::ACUControlFaultFlagID::ParameterKey:
        case AVX3Types::ACUControlFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::ACUControlFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::BIUConsoleFaultFlagID Default<AVX3Types::BIUConsoleFaultFlagID>()
    {
        return AVX3Types::BIUConsoleFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::BIUConsoleFaultFlagID>()
    {
        return AVX3Types::BIUConsoleFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::BIUConsoleFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::BIUConsoleFaultFlagID::UnitMaturity:
        case AVX3Types::BIUConsoleFaultFlagID::PowerInput48V:
        case AVX3Types::BIUConsoleFaultFlagID::PowerInternal5V:
        case AVX3Types::BIUConsoleFaultFlagID::PowerInternal5VExternal:
        case AVX3Types::BIUConsoleFaultFlagID::PowerInternal3V3:
        case AVX3Types::BIUConsoleFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::BIUConsoleFaultFlagID::LeaderCommunication:
        case AVX3Types::BIUConsoleFaultFlagID::CANBackupBus:
        case AVX3Types::BIUConsoleFaultFlagID::ApplicationEnvironment:
        case AVX3Types::BIUConsoleFaultFlagID::LoadedApplication:
        case AVX3Types::BIUConsoleFaultFlagID::NodeRecordVersion:
        case AVX3Types::BIUConsoleFaultFlagID::NodeRecordContent:
        case AVX3Types::BIUConsoleFaultFlagID::OnOffButton:
        case AVX3Types::BIUConsoleFaultFlagID::RPMPlusButton:
        case AVX3Types::BIUConsoleFaultFlagID::RPMMinusButton:
        case AVX3Types::BIUConsoleFaultFlagID::GearboxButton:
        case AVX3Types::BIUConsoleFaultFlagID::SteeringPlusButton:
        case AVX3Types::BIUConsoleFaultFlagID::SteeringMinusButton:
        case AVX3Types::BIUConsoleFaultFlagID::ReversePlusButton:
        case AVX3Types::BIUConsoleFaultFlagID::ReverseMinusButton:
        case AVX3Types::BIUConsoleFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::BIUConsoleFaultFlagID::InvalidHardwareTable:
        case AVX3Types::BIUConsoleFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::BIUConsoleFaultFlagID::ParameterKey:
        case AVX3Types::BIUConsoleFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::BIUConsoleFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::BTCUControlFaultFlagID Default<AVX3Types::BTCUControlFaultFlagID>()
    {
        return AVX3Types::BTCUControlFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::BTCUControlFaultFlagID>()
    {
        return AVX3Types::BTCUControlFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::BTCUControlFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::BTCUControlFaultFlagID::UnitMaturity:
        case AVX3Types::BTCUControlFaultFlagID::ApplicationEnvironment:
        case AVX3Types::BTCUControlFaultFlagID::LoadedApplication:
        case AVX3Types::BTCUControlFaultFlagID::InvalidHardwareTable:
        case AVX3Types::BTCUControlFaultFlagID::NodeRecordVersion:
        case AVX3Types::BTCUControlFaultFlagID::NodeRecordContent:
        case AVX3Types::BTCUControlFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::BTCUControlFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::BTCUControlFaultFlagID::ParameterKey:
        case AVX3Types::BTCUControlFaultFlagID::PowerInput48V:
        case AVX3Types::BTCUControlFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::BTCUControlFaultFlagID::PowerOutputSensor5V:
        case AVX3Types::BTCUControlFaultFlagID::PowerOutputJHPU5V:
        case AVX3Types::BTCUControlFaultFlagID::PowerOutputFlex12V:
        case AVX3Types::BTCUControlFaultFlagID::PowerOutputRPM12V:
        case AVX3Types::BTCUControlFaultFlagID::PowerInternal5V:
        case AVX3Types::BTCUControlFaultFlagID::PowerInternal13V6:
        case AVX3Types::BTCUControlFaultFlagID::PowerInternal12V:
        case AVX3Types::BTCUControlFaultFlagID::PowerInternal3V3:
        case AVX3Types::BTCUControlFaultFlagID::CANBus:
        case AVX3Types::BTCUControlFaultFlagID::SourceFunctionality:
        case AVX3Types::BTCUControlFaultFlagID::LeaderCommunication:
        case AVX3Types::BTCUControlFaultFlagID::CurrentController:
        case AVX3Types::BTCUControlFaultFlagID::ShaftSpeedSensor:
        case AVX3Types::BTCUControlFaultFlagID::HydraulicOilPumpTemperatureSensor:
        case AVX3Types::BTCUControlFaultFlagID::HydraulicOilPumpLevelSensor:
        case AVX3Types::BTCUControlFaultFlagID::HydraulicOilPumpTemperature:
        case AVX3Types::BTCUControlFaultFlagID::HydraulicOilPumpLevel:
        case AVX3Types::BTCUControlFaultFlagID::HydraulicOilPumpPressureSensor:
        case AVX3Types::BTCUControlFaultFlagID::HydraulicOilPumpPressureLow:
        case AVX3Types::BTCUControlFaultFlagID::HydraulicOilPumpPressureHigh:
        case AVX3Types::BTCUControlFaultFlagID::BowThrusterFaultInput:
        case AVX3Types::BTCUControlFaultFlagID::BowThrusterFaultInputSwitch:
        case AVX3Types::BTCUControlFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::BTCUControlFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::BTIUExternalInterfaceFaultFlagID Default<AVX3Types::BTIUExternalInterfaceFaultFlagID>()
    {
        return AVX3Types::BTIUExternalInterfaceFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::BTIUExternalInterfaceFaultFlagID>()
    {
        return AVX3Types::BTIUExternalInterfaceFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::BTIUExternalInterfaceFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::UnitMaturity:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::ApplicationEnvironment:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::LoadedApplication:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::InvalidHardwareTable:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::NodeRecordVersion:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::NodeRecordContent:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::ParameterKey:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::PowerInput48V:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::CANBus:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::SourceFunctionality:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::BTIUExternalInterfaceFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::BTJUConsoleFaultFlagID Default<AVX3Types::BTJUConsoleFaultFlagID>()
    {
        return AVX3Types::BTJUConsoleFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::BTJUConsoleFaultFlagID>()
    {
        return AVX3Types::BTJUConsoleFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::BTJUConsoleFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::BTJUConsoleFaultFlagID::UnitMaturity:
        case AVX3Types::BTJUConsoleFaultFlagID::ApplicationEnvironment:
        case AVX3Types::BTJUConsoleFaultFlagID::LoadedApplication:
        case AVX3Types::BTJUConsoleFaultFlagID::InvalidHardwareTable:
        case AVX3Types::BTJUConsoleFaultFlagID::NodeRecordVersion:
        case AVX3Types::BTJUConsoleFaultFlagID::NodeRecordContent:
        case AVX3Types::BTJUConsoleFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::BTJUConsoleFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::BTJUConsoleFaultFlagID::ParameterKey:
        case AVX3Types::BTJUConsoleFaultFlagID::PowerInput48V:
        case AVX3Types::BTJUConsoleFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::BTJUConsoleFaultFlagID::CANBus:
        case AVX3Types::BTJUConsoleFaultFlagID::SourceFunctionality:
        case AVX3Types::BTJUConsoleFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::BTJUConsoleFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::CCUControlFaultFlagID Default<AVX3Types::CCUControlFaultFlagID>()
    {
        return AVX3Types::CCUControlFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::CCUControlFaultFlagID>()
    {
        return AVX3Types::CCUControlFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::CCUControlFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::CCUControlFaultFlagID::UnitMaturity:
        case AVX3Types::CCUControlFaultFlagID::PowerInputAV:
        case AVX3Types::CCUControlFaultFlagID::PowerInputBV:
        case AVX3Types::CCUControlFaultFlagID::PowerGearboxInputDrive3V8:
        case AVX3Types::CCUControlFaultFlagID::PowerGearboxInputNeutral3V8:
        case AVX3Types::CCUControlFaultFlagID::PowerGearboxInputBackflush3V8:
        case AVX3Types::CCUControlFaultFlagID::PowerInternal24V:
        case AVX3Types::CCUControlFaultFlagID::PowerInternal5V:
        case AVX3Types::CCUControlFaultFlagID::PowerInternal5VJ:
        case AVX3Types::CCUControlFaultFlagID::PowerInternal3V3:
        case AVX3Types::CCUControlFaultFlagID::PowerInternal3V3EG:
        case AVX3Types::CCUControlFaultFlagID::PowerInternal3V3J:
        case AVX3Types::CCUControlFaultFlagID::PowerInternal13V2:
        case AVX3Types::CCUControlFaultFlagID::PowerStationA48V:
        case AVX3Types::CCUControlFaultFlagID::PowerStationB48V:
        case AVX3Types::CCUControlFaultFlagID::PowerOutputPosition:
        case AVX3Types::CCUControlFaultFlagID::PowerOutputSteering9V:
        case AVX3Types::CCUControlFaultFlagID::PowerOutputReverse9V:
        case AVX3Types::CCUControlFaultFlagID::PowerOutputSensorA:
        case AVX3Types::CCUControlFaultFlagID::PowerOutputSensorB:
        case AVX3Types::CCUControlFaultFlagID::PowerOutputSensorC:
        case AVX3Types::CCUControlFaultFlagID::PowerOutputSensorD:
        case AVX3Types::CCUControlFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::CCUControlFaultFlagID::RemoteControllerPeer:
        case AVX3Types::CCUControlFaultFlagID::PropulsionControllerPeer:
        case AVX3Types::CCUControlFaultFlagID::CANRingCrossBus:
        case AVX3Types::CCUControlFaultFlagID::CANStationBusEnd:
        case AVX3Types::CCUControlFaultFlagID::PeerLink:
        case AVX3Types::CCUControlFaultFlagID::ApplicationEnvironment:
        case AVX3Types::CCUControlFaultFlagID::LoadedApplication:
        case AVX3Types::CCUControlFaultFlagID::NodeRecordVersion:
        case AVX3Types::CCUControlFaultFlagID::NodeRecordContent:
        case AVX3Types::CCUControlFaultFlagID::InvalidHardwareTable:
        case AVX3Types::CCUControlFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::CCUControlFaultFlagID::SourceRedundancy:
        case AVX3Types::CCUControlFaultFlagID::SourceFunctionality:
        case AVX3Types::CCUControlFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::CCUControlFaultFlagID::SteeringAxisMeasurements:
        case AVX3Types::CCUControlFaultFlagID::ReverseAxisMeasurements:
        case AVX3Types::CCUControlFaultFlagID::CurrentController:
        case AVX3Types::CCUControlFaultFlagID::SteeringPositionController:
        case AVX3Types::CCUControlFaultFlagID::ReversePositionController:
        case AVX3Types::CCUControlFaultFlagID::ShaftSpeedSensor:
        case AVX3Types::CCUControlFaultFlagID::NoRemoteControlSetInControl:
        case AVX3Types::CCUControlFaultFlagID::ThrustVectorControl:
        case AVX3Types::CCUControlFaultFlagID::RegistrationRequired:
        case AVX3Types::CCUControlFaultFlagID::ExpectedNodeMissing:
        case AVX3Types::CCUControlFaultFlagID::UnexpectedUnitSeen:
        case AVX3Types::CCUControlFaultFlagID::JetPositionSwitchMismatch:
        case AVX3Types::CCUControlFaultFlagID::PrimaryThrottleActuator:
        case AVX3Types::CCUControlFaultFlagID::SecondaryThrottleActuator:
        case AVX3Types::CCUControlFaultFlagID::ThrottleControl:
        case AVX3Types::CCUControlFaultFlagID::GearboxActuator:
        case AVX3Types::CCUControlFaultFlagID::HydraulicOilPumpTemperatureSensor:
        case AVX3Types::CCUControlFaultFlagID::HydraulicOilPumpLevelSensor:
        case AVX3Types::CCUControlFaultFlagID::HydraulicOilPumpTemperature:
        case AVX3Types::CCUControlFaultFlagID::HydraulicOilPumpLevel:
        case AVX3Types::CCUControlFaultFlagID::HydraulicOilPumpPressureSensor:
        case AVX3Types::CCUControlFaultFlagID::HydraulicOilPumpPressureLow:
        case AVX3Types::CCUControlFaultFlagID::HydraulicOilPumpPressureHigh:
        case AVX3Types::CCUControlFaultFlagID::BearingOilTemperatureSensor:
        case AVX3Types::CCUControlFaultFlagID::BearingOilLevelSensor:
        case AVX3Types::CCUControlFaultFlagID::BearingOilTemperature:
        case AVX3Types::CCUControlFaultFlagID::BearingOilLevel:
        case AVX3Types::CCUControlFaultFlagID::BearingOilPressureSensor:
        case AVX3Types::CCUControlFaultFlagID::BearingOilPressureCritical:
        case AVX3Types::CCUControlFaultFlagID::ShaftNotRotating:
        case AVX3Types::CCUControlFaultFlagID::EngineStartInhibit:
        case AVX3Types::CCUControlFaultFlagID::PrimaryThrottleRef:
        case AVX3Types::CCUControlFaultFlagID::SecondaryThrottleRef:
        case AVX3Types::CCUControlFaultFlagID::PrimaryThrottleBias:
        case AVX3Types::CCUControlFaultFlagID::SecondaryThrottleBias:
        case AVX3Types::CCUControlFaultFlagID::ParameterKey:
        case AVX3Types::CCUControlFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::CCUControlFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::CIUConsoleFaultFlagID Default<AVX3Types::CIUConsoleFaultFlagID>()
    {
        return AVX3Types::CIUConsoleFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::CIUConsoleFaultFlagID>()
    {
        return AVX3Types::CIUConsoleFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::CIUConsoleFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::CIUConsoleFaultFlagID::UnitMaturity:
        case AVX3Types::CIUConsoleFaultFlagID::PowerInput48V:
        case AVX3Types::CIUConsoleFaultFlagID::PowerInternal5V:
        case AVX3Types::CIUConsoleFaultFlagID::PowerInternal5VS:
        case AVX3Types::CIUConsoleFaultFlagID::PowerInternal3V3:
        case AVX3Types::CIUConsoleFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::CIUConsoleFaultFlagID::LeaderCommunication:
        case AVX3Types::CIUConsoleFaultFlagID::CANBus:
        case AVX3Types::CIUConsoleFaultFlagID::ApplicationEnvironment:
        case AVX3Types::CIUConsoleFaultFlagID::LoadedApplication:
        case AVX3Types::CIUConsoleFaultFlagID::NodeRecordVersion:
        case AVX3Types::CIUConsoleFaultFlagID::NodeRecordContent:
        case AVX3Types::CIUConsoleFaultFlagID::Axis0:
        case AVX3Types::CIUConsoleFaultFlagID::Axis1:
        case AVX3Types::CIUConsoleFaultFlagID::Axis2:
        case AVX3Types::CIUConsoleFaultFlagID::TakeControlButton:
        case AVX3Types::CIUConsoleFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::CIUConsoleFaultFlagID::SourceFunctionality:
        case AVX3Types::CIUConsoleFaultFlagID::InvalidHardwareTable:
        case AVX3Types::CIUConsoleFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::CIUConsoleFaultFlagID::NetworkIntegrity:
        case AVX3Types::CIUConsoleFaultFlagID::ParameterKey:
        case AVX3Types::CIUConsoleFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::CIUConsoleFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::DPIUExternalInterfaceFaultFlagID Default<AVX3Types::DPIUExternalInterfaceFaultFlagID>()
    {
        return AVX3Types::DPIUExternalInterfaceFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::DPIUExternalInterfaceFaultFlagID>()
    {
        return AVX3Types::DPIUExternalInterfaceFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::DPIUExternalInterfaceFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::UnitMaturity:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::ApplicationEnvironment:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::LoadedApplication:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::InvalidHardwareTable:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::NodeRecordVersion:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::NodeRecordContent:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::ParameterKey:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::SourceFunctionality:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::LeaderCommunication:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerInput48V:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerInternal5V:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerInternal3V3:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerInternal3V3M:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::CANPropulsionLineBus:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogue5VA:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogue14V7A:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogueVREFA:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogue5VB:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogue14V7B:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogueVREFB:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::AnalogIOControlA:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::AnalogDeviceA:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::AnalogIOControlB:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::AnalogDeviceB:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::DigitalOutputDevice:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::DigitalInputDevice:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::AzimuthDemandInput:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::MagnitudeDemandInput:
        case AVX3Types::DPIUExternalInterfaceFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::ESIUBusGuardianFaultFlagID Default<AVX3Types::ESIUBusGuardianFaultFlagID>()
    {
        return AVX3Types::ESIUBusGuardianFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::ESIUBusGuardianFaultFlagID>()
    {
        return AVX3Types::ESIUBusGuardianFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::ESIUBusGuardianFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::ESIUBusGuardianFaultFlagID::UnitMaturity:
        case AVX3Types::ESIUBusGuardianFaultFlagID::PowerInput48V:
        case AVX3Types::ESIUBusGuardianFaultFlagID::PowerInternal5V:
        case AVX3Types::ESIUBusGuardianFaultFlagID::PowerInternal3V3:
        case AVX3Types::ESIUBusGuardianFaultFlagID::PowerInternal3V3E:
        case AVX3Types::ESIUBusGuardianFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::ESIUBusGuardianFaultFlagID::LeaderCommunication:
        case AVX3Types::ESIUBusGuardianFaultFlagID::CANBus:
        case AVX3Types::ESIUBusGuardianFaultFlagID::ESIUControlInterfaceLink:
        case AVX3Types::ESIUBusGuardianFaultFlagID::ApplicationEnvironment:
        case AVX3Types::ESIUBusGuardianFaultFlagID::LoadedApplication:
        case AVX3Types::ESIUBusGuardianFaultFlagID::NodeRecordVersion:
        case AVX3Types::ESIUBusGuardianFaultFlagID::NodeRecordContent:
        case AVX3Types::ESIUBusGuardianFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::ESIUBusGuardianFaultFlagID::InvalidHardwareTable:
        case AVX3Types::ESIUBusGuardianFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::ESIUBusGuardianFaultFlagID::ParameterKey:
        case AVX3Types::ESIUBusGuardianFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::ESIUBusGuardianFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::ESIUControlInterfaceFaultFlagID Default<AVX3Types::ESIUControlInterfaceFaultFlagID>()
    {
        return AVX3Types::ESIUControlInterfaceFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::ESIUControlInterfaceFaultFlagID>()
    {
        return AVX3Types::ESIUControlInterfaceFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::ESIUControlInterfaceFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::ESIUControlInterfaceFaultFlagID::UnitMaturity:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::PowerInternal5V:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::PowerInternal3V3:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::LeaderCommunication:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::ControlInterfacePeer:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::CANNMEAABus:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::CANNMEABBus:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::ESIUBusGuardian0Link:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::ESIUBusGuardian1Link:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::ApplicationEnvironment:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::LoadedApplication:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::NodeRecordVersion:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::NodeRecordContent:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::SourceRedundancy:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::SourceFunctionality:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::InvalidHardwareTable:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::EthernetDevice:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::EthernetLink:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::EthernetCommunication:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSModbusConnection:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSModbusCommunication:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSTimeout:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusConnection:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusCommunication:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::DCLinkVoltageMeasurement:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::DCLinkVoltageLowWarning:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::DCLinkVoltageLow:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::DCLinkVoltageHighWarning:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::DCLinkVoltageHigh:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::ParameterKey:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSDataConnection:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCDataConnection:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSEthernetCommunication:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCEthernetCommunication:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCTimeout:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusConnectionRedundancy:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusCommunicationRedundancy:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCRedundancyTimeout:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSModbusConnectionIntermittent:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusConnectionIntermittent:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusConnectionRedundancyIntermittent:
        case AVX3Types::ESIUControlInterfaceFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::FFCUConsoleFaultFlagID Default<AVX3Types::FFCUConsoleFaultFlagID>()
    {
        return AVX3Types::FFCUConsoleFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::FFCUConsoleFaultFlagID>()
    {
        return AVX3Types::FFCUConsoleFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::FFCUConsoleFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::FFCUConsoleFaultFlagID::UnitMaturity:
        case AVX3Types::FFCUConsoleFaultFlagID::ApplicationEnvironment:
        case AVX3Types::FFCUConsoleFaultFlagID::LoadedApplication:
        case AVX3Types::FFCUConsoleFaultFlagID::InvalidHardwareTable:
        case AVX3Types::FFCUConsoleFaultFlagID::NodeRecordVersion:
        case AVX3Types::FFCUConsoleFaultFlagID::NodeRecordContent:
        case AVX3Types::FFCUConsoleFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::FFCUConsoleFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::FFCUConsoleFaultFlagID::ParameterKey:
        case AVX3Types::FFCUConsoleFaultFlagID::SourceFunctionality:
        case AVX3Types::FFCUConsoleFaultFlagID::LeaderCommunication:
        case AVX3Types::FFCUConsoleFaultFlagID::PowerInput48V:
        case AVX3Types::FFCUConsoleFaultFlagID::PowerInternal5V:
        case AVX3Types::FFCUConsoleFaultFlagID::PowerInternal3V3:
        case AVX3Types::FFCUConsoleFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::FFCUConsoleFaultFlagID::CANCrossBus:
        case AVX3Types::FFCUConsoleFaultFlagID::Axis0:
        case AVX3Types::FFCUConsoleFaultFlagID::ActivateButton:
        case AVX3Types::FFCUConsoleFaultFlagID::IdleThrottleButton:
        case AVX3Types::FFCUConsoleFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::FFCUConsoleFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::HRIURemoteInterfaceFaultFlagID Default<AVX3Types::HRIURemoteInterfaceFaultFlagID>()
    {
        return AVX3Types::HRIURemoteInterfaceFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::HRIURemoteInterfaceFaultFlagID>()
    {
        return AVX3Types::HRIURemoteInterfaceFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::HRIURemoteInterfaceFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::UnitMaturity:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::PowerInput48V:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::PowerInternal5V:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::LeaderCommunication:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::CANCrossBus:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::CANHandheldRemoteBus:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::ApplicationEnvironment:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::LoadedApplication:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::NodeRecordVersion:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::NodeRecordContent:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::SourceFunctionality:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::Axis0:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::Axis1:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::Axis2:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::TakeControlButton:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::VirtualAnchorButton:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::StationKeepingButton:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::InvalidHardwareTable:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::FailsafeDisconnected:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::InControlFailsafeDisconnected:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::RemoteJoystickComms:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::InControlRemoteJoystick:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::PowerInternal3V3:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::ParameterKey:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::HRIURemoteInterfaceFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::JCUControlFaultFlagID Default<AVX3Types::JCUControlFaultFlagID>()
    {
        return AVX3Types::JCUControlFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::JCUControlFaultFlagID>()
    {
        return AVX3Types::JCUControlFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::JCUControlFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::JCUControlFaultFlagID::UnitMaturity:
        case AVX3Types::JCUControlFaultFlagID::PowerInput48V:
        case AVX3Types::JCUControlFaultFlagID::PowerOutputPosition5V:
        case AVX3Types::JCUControlFaultFlagID::PowerOutputSensor5V:
        case AVX3Types::JCUControlFaultFlagID::PowerOutputJHPU5V:
        case AVX3Types::JCUControlFaultFlagID::PowerOutputFlex12V:
        case AVX3Types::JCUControlFaultFlagID::PowerOutputRPM12V:
        case AVX3Types::JCUControlFaultFlagID::PowerInternal5V:
        case AVX3Types::JCUControlFaultFlagID::PowerInternal13V6:
        case AVX3Types::JCUControlFaultFlagID::PowerInternal12V:
        case AVX3Types::JCUControlFaultFlagID::PowerInternal3V3:
        case AVX3Types::JCUControlFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::JCUControlFaultFlagID::LeaderCommunication:
        case AVX3Types::JCUControlFaultFlagID::CANPropulsionLineBus:
        case AVX3Types::JCUControlFaultFlagID::ApplicationEnvironment:
        case AVX3Types::JCUControlFaultFlagID::LoadedApplication:
        case AVX3Types::JCUControlFaultFlagID::NodeRecordVersion:
        case AVX3Types::JCUControlFaultFlagID::NodeRecordContent:
        case AVX3Types::JCUControlFaultFlagID::SteeringAxisMeasurements:
        case AVX3Types::JCUControlFaultFlagID::ReverseAxisMeasurements:
        case AVX3Types::JCUControlFaultFlagID::CurrentController:
        case AVX3Types::JCUControlFaultFlagID::SteeringPositionController:
        case AVX3Types::JCUControlFaultFlagID::ReversePositionController:
        case AVX3Types::JCUControlFaultFlagID::ShaftSpeedSensor:
        case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpTemperatureSensor:
        case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpLevelSensor:
        case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpTemperature:
        case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpLevel:
        case AVX3Types::JCUControlFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::JCUControlFaultFlagID::SourceFunctionality:
        case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpPressureSensor:
        case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpPressureLow:
        case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpPressureHigh:
        case AVX3Types::JCUControlFaultFlagID::BearingOilTemperatureSensor:
        case AVX3Types::JCUControlFaultFlagID::BearingOilLevelSensor:
        case AVX3Types::JCUControlFaultFlagID::BearingOilTemperature:
        case AVX3Types::JCUControlFaultFlagID::BearingOilLevel:
        case AVX3Types::JCUControlFaultFlagID::BearingOilPressureSensor:
        case AVX3Types::JCUControlFaultFlagID::BearingOilPressureCritical:
        case AVX3Types::JCUControlFaultFlagID::InvalidHardwareTable:
        case AVX3Types::JCUControlFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::JCUControlFaultFlagID::NetworkIntegrity:
        case AVX3Types::JCUControlFaultFlagID::ParameterKey:
        case AVX3Types::JCUControlFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::JCUControlFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::MBUConsoleFaultFlagID Default<AVX3Types::MBUConsoleFaultFlagID>()
    {
        return AVX3Types::MBUConsoleFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::MBUConsoleFaultFlagID>()
    {
        return AVX3Types::MBUConsoleFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::MBUConsoleFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::MBUConsoleFaultFlagID::UnitMaturity:
        case AVX3Types::MBUConsoleFaultFlagID::PowerInput48V:
        case AVX3Types::MBUConsoleFaultFlagID::PowerInternal5V:
        case AVX3Types::MBUConsoleFaultFlagID::PowerInternal5VHandle:
        case AVX3Types::MBUConsoleFaultFlagID::PowerInternal5VSensor:
        case AVX3Types::MBUConsoleFaultFlagID::PowerInternal5VBase:
        case AVX3Types::MBUConsoleFaultFlagID::PowerInternal3V3:
        case AVX3Types::MBUConsoleFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::MBUConsoleFaultFlagID::LeaderCommunication:
        case AVX3Types::MBUConsoleFaultFlagID::CANBus:
        case AVX3Types::MBUConsoleFaultFlagID::MBUConsolePeerLink:
        case AVX3Types::MBUConsoleFaultFlagID::ApplicationEnvironment:
        case AVX3Types::MBUConsoleFaultFlagID::LoadedApplication:
        case AVX3Types::MBUConsoleFaultFlagID::NodeRecordVersion:
        case AVX3Types::MBUConsoleFaultFlagID::NodeRecordContent:
        case AVX3Types::MBUConsoleFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::MBUConsoleFaultFlagID::Axis0:
        case AVX3Types::MBUConsoleFaultFlagID::Axis1:
        case AVX3Types::MBUConsoleFaultFlagID::Axis2:
        case AVX3Types::MBUConsoleFaultFlagID::TakeControlButton:
        case AVX3Types::MBUConsoleFaultFlagID::VirtualAnchorButton:
        case AVX3Types::MBUConsoleFaultFlagID::StationKeepingButton:
        case AVX3Types::MBUConsoleFaultFlagID::HoldButton:
        case AVX3Types::MBUConsoleFaultFlagID::GainMinusButton:
        case AVX3Types::MBUConsoleFaultFlagID::GainPlusButton:
        case AVX3Types::MBUConsoleFaultFlagID::HandleLEDI2CBus:
        case AVX3Types::MBUConsoleFaultFlagID::SourceFunctionality:
        case AVX3Types::MBUConsoleFaultFlagID::InvalidHardwareTable:
        case AVX3Types::MBUConsoleFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::MBUConsoleFaultFlagID::NetworkIntegrity:
        case AVX3Types::MBUConsoleFaultFlagID::ParameterKey:
        case AVX3Types::MBUConsoleFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::MBUConsoleFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::NTUMonitorFaultFlagID Default<AVX3Types::NTUMonitorFaultFlagID>()
    {
        return AVX3Types::NTUMonitorFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::NTUMonitorFaultFlagID>()
    {
        return AVX3Types::NTUMonitorFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::NTUMonitorFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::NTUMonitorFaultFlagID::UnitMaturity:
        case AVX3Types::NTUMonitorFaultFlagID::PowerInput48V:
        case AVX3Types::NTUMonitorFaultFlagID::PowerInputCrossBus48V:
        case AVX3Types::NTUMonitorFaultFlagID::PowerOutputCrossBus48V:
        case AVX3Types::NTUMonitorFaultFlagID::PowerInternal5V:
        case AVX3Types::NTUMonitorFaultFlagID::PowerInternal3V3:
        case AVX3Types::NTUMonitorFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::NTUMonitorFaultFlagID::LeaderCommunication:
        case AVX3Types::NTUMonitorFaultFlagID::CANExtensionBus:
        case AVX3Types::NTUMonitorFaultFlagID::CANCrossBus:
        case AVX3Types::NTUMonitorFaultFlagID::ApplicationEnvironment:
        case AVX3Types::NTUMonitorFaultFlagID::LoadedApplication:
        case AVX3Types::NTUMonitorFaultFlagID::NodeRecordVersion:
        case AVX3Types::NTUMonitorFaultFlagID::NodeRecordContent:
        case AVX3Types::NTUMonitorFaultFlagID::CrossBusInputVoltageDevice:
        case AVX3Types::NTUMonitorFaultFlagID::CrossBusOutputVoltageDevice:
        case AVX3Types::NTUMonitorFaultFlagID::ExpectedNodeMissing:
        case AVX3Types::NTUMonitorFaultFlagID::UnexpectedUnitSeen:
        case AVX3Types::NTUMonitorFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::NTUMonitorFaultFlagID::InvalidHardwareTable:
        case AVX3Types::NTUMonitorFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::NTUMonitorFaultFlagID::ParameterKey:
        case AVX3Types::NTUMonitorFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::NTUMonitorFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::PCUBackupControlFaultFlagID Default<AVX3Types::PCUBackupControlFaultFlagID>()
    {
        return AVX3Types::PCUBackupControlFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::PCUBackupControlFaultFlagID>()
    {
        return AVX3Types::PCUBackupControlFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::PCUBackupControlFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::PCUBackupControlFaultFlagID::UnitMaturity:
        case AVX3Types::PCUBackupControlFaultFlagID::PowerInput48V:
        case AVX3Types::PCUBackupControlFaultFlagID::PowerOutputBackupBus48V:
        case AVX3Types::PCUBackupControlFaultFlagID::PowerInternal5V:
        case AVX3Types::PCUBackupControlFaultFlagID::PowerInternal3V3:
        case AVX3Types::PCUBackupControlFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::PCUBackupControlFaultFlagID::LeaderCommunication:
        case AVX3Types::PCUBackupControlFaultFlagID::CANBackupBus:
        case AVX3Types::PCUBackupControlFaultFlagID::PCUPropulsionLine0Link:
        case AVX3Types::PCUBackupControlFaultFlagID::PCUPropulsionLine1Link:
        case AVX3Types::PCUBackupControlFaultFlagID::ApplicationEnvironment:
        case AVX3Types::PCUBackupControlFaultFlagID::LoadedApplication:
        case AVX3Types::PCUBackupControlFaultFlagID::NodeRecordVersion:
        case AVX3Types::PCUBackupControlFaultFlagID::NodeRecordContent:
        case AVX3Types::PCUBackupControlFaultFlagID::SourceRedundancy:
        case AVX3Types::PCUBackupControlFaultFlagID::SourceFunctionality:
        case AVX3Types::PCUBackupControlFaultFlagID::BackupBusVoltageDevice:
        case AVX3Types::PCUBackupControlFaultFlagID::ExpectedNodeMissing:
        case AVX3Types::PCUBackupControlFaultFlagID::UnexpectedUnitSeen:
        case AVX3Types::PCUBackupControlFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::PCUBackupControlFaultFlagID::PowerInternal5VIA:
        case AVX3Types::PCUBackupControlFaultFlagID::PowerInternal5VIB:
        case AVX3Types::PCUBackupControlFaultFlagID::InvalidHardwareTable:
        case AVX3Types::PCUBackupControlFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::PCUBackupControlFaultFlagID::ParameterKey:
        case AVX3Types::PCUBackupControlFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::PCUBackupControlFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::PCUPropulsionLineFaultFlagID Default<AVX3Types::PCUPropulsionLineFaultFlagID>()
    {
        return AVX3Types::PCUPropulsionLineFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::PCUPropulsionLineFaultFlagID>()
    {
        return AVX3Types::PCUPropulsionLineFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::PCUPropulsionLineFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::PCUPropulsionLineFaultFlagID::UnitMaturity:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputA24V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputB24V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusA24V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusB24V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusA48V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusB48V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputSystemRingBus24V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputSystemRingBus48V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputGearboxExternal24V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputGearboxInternal24V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal5V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal5VS:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal5VIA:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal5VIB:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal5VM:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal3V3M:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal3V3:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::PCUPropulsionLineFaultFlagID::LeaderCommunication:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PropulsionControllerPeer:
        case AVX3Types::PCUPropulsionLineFaultFlagID::CANPropulsionBus:
        case AVX3Types::PCUPropulsionLineFaultFlagID::CANSystemRingBus:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PCUPropulsionLinePeerLink:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PCUBackupLink:
        case AVX3Types::PCUPropulsionLineFaultFlagID::ApplicationEnvironment:
        case AVX3Types::PCUPropulsionLineFaultFlagID::LoadedApplication:
        case AVX3Types::PCUPropulsionLineFaultFlagID::NodeRecordVersion:
        case AVX3Types::PCUPropulsionLineFaultFlagID::NodeRecordContent:
        case AVX3Types::PCUPropulsionLineFaultFlagID::SourceRedundancy:
        case AVX3Types::PCUPropulsionLineFaultFlagID::SourceFunctionality:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputAVoltageDevice:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputBVoltageDevice:
        case AVX3Types::PCUPropulsionLineFaultFlagID::SystemRingBusVoltageDevice:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PropulsionLineBusAVoltageDevice:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PropulsionLineBusBVoltageDevice:
        case AVX3Types::PCUPropulsionLineFaultFlagID::GearboxOutputVoltageDevice:
        case AVX3Types::PCUPropulsionLineFaultFlagID::DriveOutputVoltageDevice:
        case AVX3Types::PCUPropulsionLineFaultFlagID::NeutralOutputVoltageDevice:
        case AVX3Types::PCUPropulsionLineFaultFlagID::BackflushOutputVoltageDevice:
        case AVX3Types::PCUPropulsionLineFaultFlagID::ExpectedNodeMissing:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PropulsionLineLocation:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PrimaryThrottleActuator:
        case AVX3Types::PCUPropulsionLineFaultFlagID::SecondaryThrottleActuator:
        case AVX3Types::PCUPropulsionLineFaultFlagID::InvalidHardwareTable:
        case AVX3Types::PCUPropulsionLineFaultFlagID::GearboxActuator:
        case AVX3Types::PCUPropulsionLineFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::PCUPropulsionLineFaultFlagID::UnexpectedUnitSeen:
        case AVX3Types::PCUPropulsionLineFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::PCUPropulsionLineFaultFlagID::ShaftNotRotating:
        case AVX3Types::PCUPropulsionLineFaultFlagID::ThrustVectorControl:
        case AVX3Types::PCUPropulsionLineFaultFlagID::ThrottleControl:
        case AVX3Types::PCUPropulsionLineFaultFlagID::EngineStartInhibit:
        case AVX3Types::PCUPropulsionLineFaultFlagID::LCULocalControlLink:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerCommonThrottle3V3:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerGearboxControl5V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerGearboxControl3V3:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerGearboxInputDrive3V8:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerGearboxInputNeutral3V8:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerGearboxInputBackflush3V8:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusA5V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusB5V:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputA3V8:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputB3V8:
        case AVX3Types::PCUPropulsionLineFaultFlagID::PrimaryThrottleBias:
        case AVX3Types::PCUPropulsionLineFaultFlagID::SecondaryThrottleBias:
        case AVX3Types::PCUPropulsionLineFaultFlagID::ParameterKey:
        case AVX3Types::PCUPropulsionLineFaultFlagID::GearboxFeedback:
        case AVX3Types::PCUPropulsionLineFaultFlagID::AuxiliaryClutchFeedback:
        case AVX3Types::PCUPropulsionLineFaultFlagID::HighRatioFeedback:
        case AVX3Types::PCUPropulsionLineFaultFlagID::ShaftBrakeOutput:
        case AVX3Types::PCUPropulsionLineFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::PCUPropulsionLineFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::PCXUInputOutputFaultFlagID Default<AVX3Types::PCXUInputOutputFaultFlagID>()
    {
        return AVX3Types::PCXUInputOutputFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::PCXUInputOutputFaultFlagID>()
    {
        return AVX3Types::PCXUInputOutputFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::PCXUInputOutputFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::PCXUInputOutputFaultFlagID::UnitMaturity:
        case AVX3Types::PCXUInputOutputFaultFlagID::ApplicationEnvironment:
        case AVX3Types::PCXUInputOutputFaultFlagID::LoadedApplication:
        case AVX3Types::PCXUInputOutputFaultFlagID::InvalidHardwareTable:
        case AVX3Types::PCXUInputOutputFaultFlagID::NodeRecordVersion:
        case AVX3Types::PCXUInputOutputFaultFlagID::NodeRecordContent:
        case AVX3Types::PCXUInputOutputFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::PCXUInputOutputFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::PCXUInputOutputFaultFlagID::ParameterKey:
        case AVX3Types::PCXUInputOutputFaultFlagID::SourceFunctionality:
        case AVX3Types::PCXUInputOutputFaultFlagID::LeaderCommunication:
        case AVX3Types::PCXUInputOutputFaultFlagID::PowerInput48V:
        case AVX3Types::PCXUInputOutputFaultFlagID::PowerInternal5V:
        case AVX3Types::PCXUInputOutputFaultFlagID::PowerInternal3V3:
        case AVX3Types::PCXUInputOutputFaultFlagID::PowerInternal3V3M:
        case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue5VA:
        case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue14V7A:
        case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogueVREFA:
        case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue5VB:
        case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue14V7B:
        case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogueVREFB:
        case AVX3Types::PCXUInputOutputFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::PCXUInputOutputFaultFlagID::CANPropulsionLineBus:
        case AVX3Types::PCXUInputOutputFaultFlagID::DigitalOutputDevice:
        case AVX3Types::PCXUInputOutputFaultFlagID::DigitalInputDevice:
        case AVX3Types::PCXUInputOutputFaultFlagID::AnalogIOControlA:
        case AVX3Types::PCXUInputOutputFaultFlagID::AnalogDeviceA:
        case AVX3Types::PCXUInputOutputFaultFlagID::AnalogIOControlB:
        case AVX3Types::PCXUInputOutputFaultFlagID::AnalogDeviceB:
        case AVX3Types::PCXUInputOutputFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::PCXUInputOutputFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::SDUAPIFaultFlagID Default<AVX3Types::SDUAPIFaultFlagID>()
    {
        return AVX3Types::SDUAPIFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::SDUAPIFaultFlagID>()
    {
        return AVX3Types::SDUAPIFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::SDUAPIFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::SDUAPIFaultFlagID::UnitMaturity:
        case AVX3Types::SDUAPIFaultFlagID::PowerInput48V:
        case AVX3Types::SDUAPIFaultFlagID::PowerInternal5V:
        case AVX3Types::SDUAPIFaultFlagID::PowerInternal3V3:
        case AVX3Types::SDUAPIFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::SDUAPIFaultFlagID::LeaderCommunication:
        case AVX3Types::SDUAPIFaultFlagID::SDUConsole0Link:
        case AVX3Types::SDUAPIFaultFlagID::SDUConsole1Link:
        case AVX3Types::SDUAPIFaultFlagID::ApplicationEnvironment:
        case AVX3Types::SDUAPIFaultFlagID::LoadedApplication:
        case AVX3Types::SDUAPIFaultFlagID::NodeRecordVersion:
        case AVX3Types::SDUAPIFaultFlagID::NodeRecordContent:
        case AVX3Types::SDUAPIFaultFlagID::SourceRedundancy:
        case AVX3Types::SDUAPIFaultFlagID::SourceFunctionality:
        case AVX3Types::SDUAPIFaultFlagID::AutopilotInterface:
        case AVX3Types::SDUAPIFaultFlagID::AutopilotFeedbackOutput:
        case AVX3Types::SDUAPIFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::SDUAPIFaultFlagID::InvalidHardwareTable:
        case AVX3Types::SDUAPIFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::SDUAPIFaultFlagID::ParameterKey:
        case AVX3Types::SDUAPIFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::SDUAPIFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::SDUConsoleFaultFlagID Default<AVX3Types::SDUConsoleFaultFlagID>()
    {
        return AVX3Types::SDUConsoleFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::SDUConsoleFaultFlagID>()
    {
        return AVX3Types::SDUConsoleFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::SDUConsoleFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::SDUConsoleFaultFlagID::UnitMaturity:
        case AVX3Types::SDUConsoleFaultFlagID::PowerInput48V:
        case AVX3Types::SDUConsoleFaultFlagID::PowerInternal5V:
        case AVX3Types::SDUConsoleFaultFlagID::PowerInternal5VS:
        case AVX3Types::SDUConsoleFaultFlagID::PowerInternal3V3:
        case AVX3Types::SDUConsoleFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::SDUConsoleFaultFlagID::LeaderCommunication:
        case AVX3Types::SDUConsoleFaultFlagID::CANBus:
        case AVX3Types::SDUConsoleFaultFlagID::SDUAPILink:
        case AVX3Types::SDUConsoleFaultFlagID::SDUCOMLink:
        case AVX3Types::SDUConsoleFaultFlagID::ApplicationEnvironment:
        case AVX3Types::SDUConsoleFaultFlagID::LoadedApplication:
        case AVX3Types::SDUConsoleFaultFlagID::NodeRecordVersion:
        case AVX3Types::SDUConsoleFaultFlagID::NodeRecordContent:
        case AVX3Types::SDUConsoleFaultFlagID::SoftButton0:
        case AVX3Types::SDUConsoleFaultFlagID::SoftButton1:
        case AVX3Types::SDUConsoleFaultFlagID::SoftButton2:
        case AVX3Types::SDUConsoleFaultFlagID::SoftButton3:
        case AVX3Types::SDUConsoleFaultFlagID::SoftButton4:
        case AVX3Types::SDUConsoleFaultFlagID::UpButton:
        case AVX3Types::SDUConsoleFaultFlagID::SelectButton:
        case AVX3Types::SDUConsoleFaultFlagID::DownButton:
        case AVX3Types::SDUConsoleFaultFlagID::AlarmAckOrSilenceButton:
        case AVX3Types::SDUConsoleFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::SDUConsoleFaultFlagID::SourceFunctionality:
        case AVX3Types::SDUConsoleFaultFlagID::DisplayLost:
        case AVX3Types::SDUConsoleFaultFlagID::InvalidHardwareTable:
        case AVX3Types::SDUConsoleFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::SDUConsoleFaultFlagID::NetworkIntegrity:
        case AVX3Types::SDUConsoleFaultFlagID::ParameterKey:
        case AVX3Types::SDUConsoleFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::SDUConsoleFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::SDUDisplayFaultFlagID Default<AVX3Types::SDUDisplayFaultFlagID>()
    {
        return AVX3Types::SDUDisplayFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::SDUDisplayFaultFlagID>()
    {
        return AVX3Types::SDUDisplayFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::SDUDisplayFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::SDUDisplayFaultFlagID::UnitMaturity:
        case AVX3Types::SDUDisplayFaultFlagID::LeaderCommunication:
        case AVX3Types::SDUDisplayFaultFlagID::SDUConsole0Link:
        case AVX3Types::SDUDisplayFaultFlagID::SDUConsole1Link:
        case AVX3Types::SDUDisplayFaultFlagID::ApplicationEnvironment:
        case AVX3Types::SDUDisplayFaultFlagID::LoadedApplication:
        case AVX3Types::SDUDisplayFaultFlagID::NodeRecordVersion:
        case AVX3Types::SDUDisplayFaultFlagID::NodeRecordContent:
        case AVX3Types::SDUDisplayFaultFlagID::SourceRedundancy:
        case AVX3Types::SDUDisplayFaultFlagID::SourceFunctionality:
        case AVX3Types::SDUDisplayFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::SDUDisplayFaultFlagID::PowerInput48V:
        case AVX3Types::SDUDisplayFaultFlagID::PowerBacklight24V:
        case AVX3Types::SDUDisplayFaultFlagID::PowerInternal3V3:
        case AVX3Types::SDUDisplayFaultFlagID::TimeNotSet:
        case AVX3Types::SDUDisplayFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::SDUDisplayFaultFlagID::InvalidUnitReplacementData:
        case AVX3Types::SDUDisplayFaultFlagID::ParameterKey:
        case AVX3Types::SDUDisplayFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::SDUDisplayFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::VCUControlFaultFlagID Default<AVX3Types::VCUControlFaultFlagID>()
    {
        return AVX3Types::VCUControlFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::VCUControlFaultFlagID>()
    {
        return AVX3Types::VCUControlFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::VCUControlFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::VCUControlFaultFlagID::UnitMaturity:
        case AVX3Types::VCUControlFaultFlagID::PowerInput48V:
        case AVX3Types::VCUControlFaultFlagID::PowerOutputSystemRingBus48V:
        case AVX3Types::VCUControlFaultFlagID::PowerOutputExtensionBus48V:
        case AVX3Types::VCUControlFaultFlagID::PowerInternal5V:
        case AVX3Types::VCUControlFaultFlagID::PowerInternalSystemRingBus5V:
        case AVX3Types::VCUControlFaultFlagID::PowerInternal3V3:
        case AVX3Types::VCUControlFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::VCUControlFaultFlagID::RemoteControllerPeer:
        case AVX3Types::VCUControlFaultFlagID::CANExtensionBus:
        case AVX3Types::VCUControlFaultFlagID::CANSystemRingBus:
        case AVX3Types::VCUControlFaultFlagID::VCUGateKeeperLink:
        case AVX3Types::VCUControlFaultFlagID::ApplicationEnvironment:
        case AVX3Types::VCUControlFaultFlagID::LoadedApplication:
        case AVX3Types::VCUControlFaultFlagID::NodeRecordVersion:
        case AVX3Types::VCUControlFaultFlagID::NodeRecordContent:
        case AVX3Types::VCUControlFaultFlagID::SourceRedundancy:
        case AVX3Types::VCUControlFaultFlagID::SourceFunctionality:
        case AVX3Types::VCUControlFaultFlagID::ExtensionBusOutputVoltageDevice:
        case AVX3Types::VCUControlFaultFlagID::SystemRingBusOutputVoltageDevice:
        case AVX3Types::VCUControlFaultFlagID::ExpectedNodeMissing:
        case AVX3Types::VCUControlFaultFlagID::UnexpectedUnitSeen:
        case AVX3Types::VCUControlFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::VCUControlFaultFlagID::NoRemoteControlSetInControl:
        case AVX3Types::VCUControlFaultFlagID::ThrustVectorControl:
        case AVX3Types::VCUControlFaultFlagID::RegistrationRequired:
        case AVX3Types::VCUControlFaultFlagID::InvalidHardwareTable:
        case AVX3Types::VCUControlFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::VCUControlFaultFlagID::ParameterKey:
        case AVX3Types::VCUControlFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::VCUControlFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::VCUGateKeeperFaultFlagID Default<AVX3Types::VCUGateKeeperFaultFlagID>()
    {
        return AVX3Types::VCUGateKeeperFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::VCUGateKeeperFaultFlagID>()
    {
        return AVX3Types::VCUGateKeeperFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::VCUGateKeeperFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::VCUGateKeeperFaultFlagID::UnitMaturity:
        case AVX3Types::VCUGateKeeperFaultFlagID::PowerInput48V:
        case AVX3Types::VCUGateKeeperFaultFlagID::PowerInternal5V:
        case AVX3Types::VCUGateKeeperFaultFlagID::PowerInternal3V3:
        case AVX3Types::VCUGateKeeperFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::VCUGateKeeperFaultFlagID::LeaderCommunication:
        case AVX3Types::VCUGateKeeperFaultFlagID::CANSystemRingBus:
        case AVX3Types::VCUGateKeeperFaultFlagID::VCUControlLink:
        case AVX3Types::VCUGateKeeperFaultFlagID::ApplicationEnvironment:
        case AVX3Types::VCUGateKeeperFaultFlagID::LoadedApplication:
        case AVX3Types::VCUGateKeeperFaultFlagID::NodeRecordVersion:
        case AVX3Types::VCUGateKeeperFaultFlagID::NodeRecordContent:
        case AVX3Types::VCUGateKeeperFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::VCUGateKeeperFaultFlagID::SystemRingBusBroken:
        case AVX3Types::VCUGateKeeperFaultFlagID::InvalidHardwareTable:
        case AVX3Types::VCUGateKeeperFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::VCUGateKeeperFaultFlagID::ParameterKey:
        case AVX3Types::VCUGateKeeperFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::VCUGateKeeperFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::XCIUBusGuardianFaultFlagID Default<AVX3Types::XCIUBusGuardianFaultFlagID>()
    {
        return AVX3Types::XCIUBusGuardianFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::XCIUBusGuardianFaultFlagID>()
    {
        return AVX3Types::XCIUBusGuardianFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::XCIUBusGuardianFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::XCIUBusGuardianFaultFlagID::UnitMaturity:
        case AVX3Types::XCIUBusGuardianFaultFlagID::PowerInput48V:
        case AVX3Types::XCIUBusGuardianFaultFlagID::PowerInternal5V:
        case AVX3Types::XCIUBusGuardianFaultFlagID::PowerInternal3V3:
        case AVX3Types::XCIUBusGuardianFaultFlagID::PowerInternal3V3E:
        case AVX3Types::XCIUBusGuardianFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::XCIUBusGuardianFaultFlagID::LeaderCommunication:
        case AVX3Types::XCIUBusGuardianFaultFlagID::CANBus:
        case AVX3Types::XCIUBusGuardianFaultFlagID::XCIUControlInterfaceLink:
        case AVX3Types::XCIUBusGuardianFaultFlagID::ApplicationEnvironment:
        case AVX3Types::XCIUBusGuardianFaultFlagID::LoadedApplication:
        case AVX3Types::XCIUBusGuardianFaultFlagID::NodeRecordVersion:
        case AVX3Types::XCIUBusGuardianFaultFlagID::NodeRecordContent:
        case AVX3Types::XCIUBusGuardianFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::XCIUBusGuardianFaultFlagID::InvalidHardwareTable:
        case AVX3Types::XCIUBusGuardianFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::XCIUBusGuardianFaultFlagID::ParameterKey:
        case AVX3Types::XCIUBusGuardianFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::XCIUBusGuardianFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::XCIUControlInterfaceFaultFlagID Default<AVX3Types::XCIUControlInterfaceFaultFlagID>()
    {
        return AVX3Types::XCIUControlInterfaceFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::XCIUControlInterfaceFaultFlagID>()
    {
        return AVX3Types::XCIUControlInterfaceFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::XCIUControlInterfaceFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::XCIUControlInterfaceFaultFlagID::UnitMaturity:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::PowerInternal5V:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::PowerInternal3V3:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::LeaderCommunication:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::CAN1ExternalBus:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::XCIUBusGuardian0Link:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::XCIUBusGuardian1Link:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::ApplicationEnvironment:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::LoadedApplication:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::NodeRecordVersion:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::NodeRecordContent:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::SourceRedundancy:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::SourceFunctionality:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::InvalidHardwareTable:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::ExternalAddressClaimFailed:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::ExternalDemandTimeout:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::ParameterKey:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::TransfluidSourceFunctionality:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::CAN2ExternalBus:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::TimeNotSet:
        case AVX3Types::XCIUControlInterfaceFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::XIUBusGuardianFaultFlagID Default<AVX3Types::XIUBusGuardianFaultFlagID>()
    {
        return AVX3Types::XIUBusGuardianFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::XIUBusGuardianFaultFlagID>()
    {
        return AVX3Types::XIUBusGuardianFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::XIUBusGuardianFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::XIUBusGuardianFaultFlagID::UnitMaturity:
        case AVX3Types::XIUBusGuardianFaultFlagID::PowerInput48V:
        case AVX3Types::XIUBusGuardianFaultFlagID::PowerInternal5V:
        case AVX3Types::XIUBusGuardianFaultFlagID::PowerInternal5VX:
        case AVX3Types::XIUBusGuardianFaultFlagID::PowerInternal3V3:
        case AVX3Types::XIUBusGuardianFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::XIUBusGuardianFaultFlagID::LeaderCommunication:
        case AVX3Types::XIUBusGuardianFaultFlagID::CANBus:
        case AVX3Types::XIUBusGuardianFaultFlagID::XIUExternalInterfaceLink:
        case AVX3Types::XIUBusGuardianFaultFlagID::ApplicationEnvironment:
        case AVX3Types::XIUBusGuardianFaultFlagID::LoadedApplication:
        case AVX3Types::XIUBusGuardianFaultFlagID::NodeRecordVersion:
        case AVX3Types::XIUBusGuardianFaultFlagID::NodeRecordContent:
        case AVX3Types::XIUBusGuardianFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::XIUBusGuardianFaultFlagID::InvalidHardwareTable:
        case AVX3Types::XIUBusGuardianFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::XIUBusGuardianFaultFlagID::ParameterKey:
        case AVX3Types::XIUBusGuardianFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::XIUBusGuardianFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::XIUExternalInterfaceFaultFlagID Default<AVX3Types::XIUExternalInterfaceFaultFlagID>()
    {
        return AVX3Types::XIUExternalInterfaceFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::XIUExternalInterfaceFaultFlagID>()
    {
        return AVX3Types::XIUExternalInterfaceFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::XIUExternalInterfaceFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::XIUExternalInterfaceFaultFlagID::UnitMaturity:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::PowerInternal5VX:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::PowerInternal5VA:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::PowerInternal5VB:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::PowerInternal3V3:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::LeaderCommunication:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::CANExternalBus:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::XIUBusGuardian0Link:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::XIUBusGuardian1Link:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::ApplicationEnvironment:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::LoadedApplication:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::NodeRecordVersion:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::NodeRecordContent:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::SourceRedundancy:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::SourceFunctionality:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::IlluminationControlInterface:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::IlluminationControlVoltageDevice:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::InvalidHardwareTable:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::ParameterKey:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::XIUExternalInterfaceFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::LCULocalControlFaultFlagID Default<AVX3Types::LCULocalControlFaultFlagID>()
    {
        return AVX3Types::LCULocalControlFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::LCULocalControlFaultFlagID>()
    {
        return AVX3Types::LCULocalControlFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::LCULocalControlFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::LCULocalControlFaultFlagID::UnitMaturity:
        case AVX3Types::LCULocalControlFaultFlagID::PowerInternal3V3:
        case AVX3Types::LCULocalControlFaultFlagID::PowerInternal5V:
        case AVX3Types::LCULocalControlFaultFlagID::PowerInput24V:
        case AVX3Types::LCULocalControlFaultFlagID::PowerBacklight20V:
        case AVX3Types::LCULocalControlFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::LCULocalControlFaultFlagID::LeaderCommunication:
        case AVX3Types::LCULocalControlFaultFlagID::ApplicationEnvironment:
        case AVX3Types::LCULocalControlFaultFlagID::LoadedApplication:
        case AVX3Types::LCULocalControlFaultFlagID::NodeRecordVersion:
        case AVX3Types::LCULocalControlFaultFlagID::NodeRecordContent:
        case AVX3Types::LCULocalControlFaultFlagID::SourceRedundancy:
        case AVX3Types::LCULocalControlFaultFlagID::SourceFunctionality:
        case AVX3Types::LCULocalControlFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::LCULocalControlFaultFlagID::PCUPropulsionLine0Link:
        case AVX3Types::LCULocalControlFaultFlagID::PCUPropulsionLine1Link:
        case AVX3Types::LCULocalControlFaultFlagID::OnOffButton:
        case AVX3Types::LCULocalControlFaultFlagID::RPMPlusButton:
        case AVX3Types::LCULocalControlFaultFlagID::RPMMinusButton:
        case AVX3Types::LCULocalControlFaultFlagID::GearboxButton:
        case AVX3Types::LCULocalControlFaultFlagID::SteeringPlusButton:
        case AVX3Types::LCULocalControlFaultFlagID::SteeringMinusButton:
        case AVX3Types::LCULocalControlFaultFlagID::ReversePlusButton:
        case AVX3Types::LCULocalControlFaultFlagID::ReverseMinusButton:
        case AVX3Types::LCULocalControlFaultFlagID::AlarmSilenceButton:
        case AVX3Types::LCULocalControlFaultFlagID::UpButton:
        case AVX3Types::LCULocalControlFaultFlagID::DownButton:
        case AVX3Types::LCULocalControlFaultFlagID::EnterButton:
        case AVX3Types::LCULocalControlFaultFlagID::EscButton:
        case AVX3Types::LCULocalControlFaultFlagID::DisplayControl:
        case AVX3Types::LCULocalControlFaultFlagID::InvalidHardwareTable:
        case AVX3Types::LCULocalControlFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::LCULocalControlFaultFlagID::ParameterKey:
        case AVX3Types::LCULocalControlFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::LCULocalControlFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::VDRIUBusGuardianFaultFlagID Default<AVX3Types::VDRIUBusGuardianFaultFlagID>()
    {
        return AVX3Types::VDRIUBusGuardianFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::VDRIUBusGuardianFaultFlagID>()
    {
        return AVX3Types::VDRIUBusGuardianFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::VDRIUBusGuardianFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::VDRIUBusGuardianFaultFlagID::UnitMaturity:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::PowerInput48V:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::PowerInternal5V:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::PowerInternal3V3:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::LeaderCommunication:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::CANBus:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::VDRIUExternalInterfaceLink:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::ApplicationEnvironment:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::LoadedApplication:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::NodeRecordVersion:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::NodeRecordContent:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::InvalidHardwareTable:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::ParameterKey:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::VDRIUBusGuardianFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::VDRIUExternalInterfaceFaultFlagID Default<AVX3Types::VDRIUExternalInterfaceFaultFlagID>()
    {
        return AVX3Types::VDRIUExternalInterfaceFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::VDRIUExternalInterfaceFaultFlagID>()
    {
        return AVX3Types::VDRIUExternalInterfaceFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::VDRIUExternalInterfaceFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::UnitMaturity:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::PowerInternal5V:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::PowerInternal3V3:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::LeaderCommunication:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::VDRIUBusGuardian0Link:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::VDRIUBusGuardian1Link:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::ApplicationEnvironment:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::LoadedApplication:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::NodeRecordVersion:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::NodeRecordContent:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::SourceRedundancy:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::SourceFunctionality:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::PowerOutputSerial:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::TimeNotSet:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::InvalidHardwareTable:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::ParameterKey:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::VDRIUExternalInterfaceFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::xJUConsoleFaultFlagID Default<AVX3Types::xJUConsoleFaultFlagID>()
    {
        return AVX3Types::xJUConsoleFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::xJUConsoleFaultFlagID>()
    {
        return AVX3Types::xJUConsoleFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::xJUConsoleFaultFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::xJUConsoleFaultFlagID::UnitMaturity:
        case AVX3Types::xJUConsoleFaultFlagID::PowerInput48V:
        case AVX3Types::xJUConsoleFaultFlagID::PowerInternal5V:
        case AVX3Types::xJUConsoleFaultFlagID::PowerMonitorCalibration:
        case AVX3Types::xJUConsoleFaultFlagID::LeaderCommunication:
        case AVX3Types::xJUConsoleFaultFlagID::CANCrossBus:
        case AVX3Types::xJUConsoleFaultFlagID::ApplicationEnvironment:
        case AVX3Types::xJUConsoleFaultFlagID::LoadedApplication:
        case AVX3Types::xJUConsoleFaultFlagID::NodeRecordVersion:
        case AVX3Types::xJUConsoleFaultFlagID::NodeRecordContent:
        case AVX3Types::xJUConsoleFaultFlagID::NonVolatileFileSystem:
        case AVX3Types::xJUConsoleFaultFlagID::Axis0:
        case AVX3Types::xJUConsoleFaultFlagID::Axis1:
        case AVX3Types::xJUConsoleFaultFlagID::Axis2:
        case AVX3Types::xJUConsoleFaultFlagID::TakeControlButton:
        case AVX3Types::xJUConsoleFaultFlagID::VirtualAnchorButton:
        case AVX3Types::xJUConsoleFaultFlagID::StationKeepingButton:
        case AVX3Types::xJUConsoleFaultFlagID::InvalidHardwareTable:
        case AVX3Types::xJUConsoleFaultFlagID::FailsafeDisconnected:
        case AVX3Types::xJUConsoleFaultFlagID::SourceFunctionality:
        case AVX3Types::xJUConsoleFaultFlagID::PowerInternal3V3:
        case AVX3Types::xJUConsoleFaultFlagID::SystemConstraintsExceeded:
        case AVX3Types::xJUConsoleFaultFlagID::ParameterKey:
        case AVX3Types::xJUConsoleFaultFlagID::NonVolatileStorageDevice:
        case AVX3Types::xJUConsoleFaultFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::ErrorState Default<AVX3Types::ErrorState>()
    {
        return AVX3Types::ErrorState::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::ErrorState>()
    {
        return AVX3Types::ErrorStateWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::ErrorState value )
    {
        switch ( value )
        {
        case AVX3Types::ErrorState::None:
        case AVX3Types::ErrorState::Active:
        case AVX3Types::ErrorState::Healed:
        case AVX3Types::ErrorState::Reactivated:
        case AVX3Types::ErrorState::Error:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::RemoteErrorID Default<AVX3Types::RemoteErrorID>()
    {
        return AVX3Types::RemoteErrorID::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::RemoteErrorID>()
    {
        return AVX3Types::RemoteErrorIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::RemoteErrorID value )
    {
        switch ( value )
        {
        case AVX3Types::RemoteErrorID::None:
        case AVX3Types::RemoteErrorID::TooManyErrors:
        case AVX3Types::RemoteErrorID::SourceRedundancy:
        case AVX3Types::RemoteErrorID::Power:
        case AVX3Types::RemoteErrorID::DisplayNavigationInput:
        case AVX3Types::RemoteErrorID::AlarmAcknowledgeInput:
        case AVX3Types::RemoteErrorID::ForeignNodes:
        case AVX3Types::RemoteErrorID::PropulsionLineLocation:
        case AVX3Types::RemoteErrorID::LeaderRedundancy:
        case AVX3Types::RemoteErrorID::MissingNodes:
        case AVX3Types::RemoteErrorID::NoRemoteControlSetInControl:
        case AVX3Types::RemoteErrorID::LostPropulsionSystemFunctionality:
        case AVX3Types::RemoteErrorID::ThrustVectorControl:
        case AVX3Types::RemoteErrorID::AdvancedControlsGPSLossOfComms:
        case AVX3Types::RemoteErrorID::AdvancedControlsGPSPowerFault:
        case AVX3Types::RemoteErrorID::AdvancedControlsGPSDegraded:
        case AVX3Types::RemoteErrorID::AdvancedControlsDifferentialGPS:
        case AVX3Types::RemoteErrorID::AdvancedControlsMaximumThrust:
        case AVX3Types::RemoteErrorID::AdvancedControlsMotionSensorFault:
        case AVX3Types::RemoteErrorID::DisallowedGPSSoftwareVersion:
        case AVX3Types::RemoteErrorID::AdvancedControlsMeasurements:
        case AVX3Types::RemoteErrorID::DisplayLost:
        case AVX3Types::RemoteErrorID::TimeNotSet:
        case AVX3Types::RemoteErrorID::RegistrationRequired:
        case AVX3Types::RemoteErrorID::VoyageDataRecorderInterfacePower:
        case AVX3Types::RemoteErrorID::VoyageDataRecorderInterfaceMissing:
        case AVX3Types::RemoteErrorID::AdvancedControlsPrecluded:
        case AVX3Types::RemoteErrorID::HandHeldRemoteDisconnected:
        case AVX3Types::RemoteErrorID::SystemConstraintsExceeded:
        case AVX3Types::RemoteErrorID::FailsafeDisconnected:
        case AVX3Types::RemoteErrorID::DEPRECATEDEnergyStorageSystemStatusLost:
        case AVX3Types::RemoteErrorID::NetworkIntegrity:
        case AVX3Types::RemoteErrorID::JETlinkAddressClaimFailure:
        case AVX3Types::RemoteErrorID::JETlinkDemandTimeout:
        case AVX3Types::RemoteErrorID::BowThrusterRPMSensorLost:
        case AVX3Types::RemoteErrorID::BowThrusterFaultInput:
        case AVX3Types::RemoteErrorID::BowThrusterFaultInputSwitch:
        case AVX3Types::RemoteErrorID::BowThrusterHydraulicOilLevelLow:
        case AVX3Types::RemoteErrorID::BowThrusterHydraulicOilTemperatureHigh:
        case AVX3Types::RemoteErrorID::BowThrusterHydraulicOilLevelSensor:
        case AVX3Types::RemoteErrorID::BowThrusterHydraulicOilTemperatureSensor:
        case AVX3Types::RemoteErrorID::BowThrusterHydraulicOilPressureLow:
        case AVX3Types::RemoteErrorID::BowThrusterHydraulicOilPressureHigh:
        case AVX3Types::RemoteErrorID::BowThrusterHydraulicOilPressureSensor:
        case AVX3Types::RemoteErrorID::ParameterKey:
        case AVX3Types::RemoteErrorID::AdvancedControlsControlInput:
        case AVX3Types::RemoteErrorID::LostElectricalSystemInterfaceRedundancy:
        case AVX3Types::RemoteErrorID::LostElectricalSystemInterfaceFunctionality:
        case AVX3Types::RemoteErrorID::LostElectricControlSystemRedundancy:
        case AVX3Types::RemoteErrorID::LostElectricControlSystem:
        case AVX3Types::RemoteErrorID::LostBatterySystemControllerRedundancy:
        case AVX3Types::RemoteErrorID::LostBatterySystemController:
        case AVX3Types::RemoteErrorID::Count:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::DEPRECATEDPropulsionLineErrorID Default<AVX3Types::DEPRECATEDPropulsionLineErrorID>()
    {
        return AVX3Types::DEPRECATEDPropulsionLineErrorID::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::DEPRECATEDPropulsionLineErrorID>()
    {
        return AVX3Types::DEPRECATEDPropulsionLineErrorIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::DEPRECATEDPropulsionLineErrorID value )
    {
        switch ( value )
        {
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::None:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::TooManyErrors:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::SourceRedundancy:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::ExternalPower:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::RemoteSupplyPower:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::InternalPower:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::HydraulicOilLevelLow:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::HydraulicOilTemperatureHigh:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::HydraulicOilLevelSensor:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::HydraulicOilTemperatureSensor:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::JetSteeringPosition:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::JetReverseDuctPosition:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::JetSteeringFeedback:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::JetReverseDuctFeedback:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::BackflushThrottleExceeded:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::BackflushTimeExceeded:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LostJetFunctionality:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::RemoteGearboxDemand:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::RemoteThrottleDemand:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LostBackupControlFunctionality:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LostRemoteControl:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LostShaftRPM:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::ForeignNodes:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::NodeRecord:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LeaderRedundancy:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::MissingNodes:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::ShaftNotRotating:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::ThrottleControl:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::PowerRedundancy:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::ThrustVectorControl:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::RemoteSteeringDemand:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::RemoteReverseDemand:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::ThrottleActuatorRedundancy:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::HydraulicOilPressureLow:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::HydraulicOilPressureHigh:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::HydraulicOilPressureSensor:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::BearingOilLevelLow:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::BearingOilTemperatureHigh:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::BearingOilPressureCritical:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::BearingOilLevelSensor:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::BearingOilTemperatureSensor:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::BearingOilPressureSensor:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::GearboxControl:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::SolenoidControlRedundancy:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LocalOnOffInput:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LocalThrottleInput:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LocalGearboxInput:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LocalSteeringInput:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LocalReverseInput:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LocalNavigationInput:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LocalAlarmSilenceInput:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LocalDisplayControl:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::LocalInputLost:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::BackupPrecludedByLocal:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::SystemConstraintsExceeded:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::ElectricMachineFeedback:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::NetworkIntegrity:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::InternalCombustionAndElectricMachineRPMControlConflict:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::HybridTransitionFailedToEngageGearbox:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::HybridTransitionFailedToDisengageGearbox:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::HybridTransitionFailedToEngageAuxiliaryClutch:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::HybridTransitionFailedToDisengageAuxiliaryClutch:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::UncommandedGearChange:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::UncommandedAuxiliaryClutchChange:
        case AVX3Types::DEPRECATEDPropulsionLineErrorID::Count:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::PropulsionLineErrorID Default<AVX3Types::PropulsionLineErrorID>()
    {
        return AVX3Types::PropulsionLineErrorID::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::PropulsionLineErrorID>()
    {
        return AVX3Types::PropulsionLineErrorIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::PropulsionLineErrorID value )
    {
        switch ( value )
        {
        case AVX3Types::PropulsionLineErrorID::None:
        case AVX3Types::PropulsionLineErrorID::TooManyErrors:
        case AVX3Types::PropulsionLineErrorID::SourceRedundancy:
        case AVX3Types::PropulsionLineErrorID::ExternalPower:
        case AVX3Types::PropulsionLineErrorID::RemoteSupplyPower:
        case AVX3Types::PropulsionLineErrorID::InternalPower:
        case AVX3Types::PropulsionLineErrorID::HydraulicOilLevelLow:
        case AVX3Types::PropulsionLineErrorID::HydraulicOilTemperatureHigh:
        case AVX3Types::PropulsionLineErrorID::HydraulicOilLevelSensor:
        case AVX3Types::PropulsionLineErrorID::HydraulicOilTemperatureSensor:
        case AVX3Types::PropulsionLineErrorID::JetSteeringPosition:
        case AVX3Types::PropulsionLineErrorID::JetReverseDuctPosition:
        case AVX3Types::PropulsionLineErrorID::JetSteeringFeedback:
        case AVX3Types::PropulsionLineErrorID::JetReverseDuctFeedback:
        case AVX3Types::PropulsionLineErrorID::BackflushThrottleExceeded:
        case AVX3Types::PropulsionLineErrorID::BackflushTimeExceeded:
        case AVX3Types::PropulsionLineErrorID::LostJetFunctionality:
        case AVX3Types::PropulsionLineErrorID::RemoteGearboxDemand:
        case AVX3Types::PropulsionLineErrorID::RemoteThrottleDemand:
        case AVX3Types::PropulsionLineErrorID::LostBackupControlFunctionality:
        case AVX3Types::PropulsionLineErrorID::LostRemoteControl:
        case AVX3Types::PropulsionLineErrorID::LostShaftRPM:
        case AVX3Types::PropulsionLineErrorID::ForeignNodes:
        case AVX3Types::PropulsionLineErrorID::NodeRecord:
        case AVX3Types::PropulsionLineErrorID::LeaderRedundancy:
        case AVX3Types::PropulsionLineErrorID::MissingNodes:
        case AVX3Types::PropulsionLineErrorID::ShaftNotRotating:
        case AVX3Types::PropulsionLineErrorID::ThrottleControl:
        case AVX3Types::PropulsionLineErrorID::PowerRedundancy:
        case AVX3Types::PropulsionLineErrorID::ThrustVectorControl:
        case AVX3Types::PropulsionLineErrorID::RemoteSteeringDemand:
        case AVX3Types::PropulsionLineErrorID::RemoteReverseDemand:
        case AVX3Types::PropulsionLineErrorID::ThrottleActuatorRedundancy:
        case AVX3Types::PropulsionLineErrorID::HydraulicOilPressureLow:
        case AVX3Types::PropulsionLineErrorID::HydraulicOilPressureHigh:
        case AVX3Types::PropulsionLineErrorID::HydraulicOilPressureSensor:
        case AVX3Types::PropulsionLineErrorID::BearingOilLevelLow:
        case AVX3Types::PropulsionLineErrorID::BearingOilTemperatureHigh:
        case AVX3Types::PropulsionLineErrorID::BearingOilPressureCritical:
        case AVX3Types::PropulsionLineErrorID::BearingOilLevelSensor:
        case AVX3Types::PropulsionLineErrorID::BearingOilTemperatureSensor:
        case AVX3Types::PropulsionLineErrorID::BearingOilPressureSensor:
        case AVX3Types::PropulsionLineErrorID::GearboxControl:
        case AVX3Types::PropulsionLineErrorID::SolenoidControlRedundancy:
        case AVX3Types::PropulsionLineErrorID::LocalOnOffInput:
        case AVX3Types::PropulsionLineErrorID::LocalThrottleInput:
        case AVX3Types::PropulsionLineErrorID::LocalGearboxInput:
        case AVX3Types::PropulsionLineErrorID::LocalSteeringInput:
        case AVX3Types::PropulsionLineErrorID::LocalReverseInput:
        case AVX3Types::PropulsionLineErrorID::LocalNavigationInput:
        case AVX3Types::PropulsionLineErrorID::LocalAlarmSilenceInput:
        case AVX3Types::PropulsionLineErrorID::LocalDisplayControl:
        case AVX3Types::PropulsionLineErrorID::LocalInputLost:
        case AVX3Types::PropulsionLineErrorID::BackupPrecludedByLocal:
        case AVX3Types::PropulsionLineErrorID::SystemConstraintsExceeded:
        case AVX3Types::PropulsionLineErrorID::ElectricMachineFeedback:
        case AVX3Types::PropulsionLineErrorID::NetworkIntegrity:
        case AVX3Types::PropulsionLineErrorID::InternalCombustionAndElectricMachineRPMControlConflict:
        case AVX3Types::PropulsionLineErrorID::HybridTransitionFailedToEngageGearbox:
        case AVX3Types::PropulsionLineErrorID::HybridTransitionFailedToDisengageGearbox:
        case AVX3Types::PropulsionLineErrorID::HybridTransitionFailedToEngageAuxiliaryClutch:
        case AVX3Types::PropulsionLineErrorID::HybridTransitionFailedToDisengageAuxiliaryClutch:
        case AVX3Types::PropulsionLineErrorID::UncommandedGearChange:
        case AVX3Types::PropulsionLineErrorID::UncommandedAuxiliaryClutchChange:
        case AVX3Types::PropulsionLineErrorID::UncommandedHighRatioChange:
        case AVX3Types::PropulsionLineErrorID::HighRatioControlFailure:
        case AVX3Types::PropulsionLineErrorID::JETFighterExternalThrottleDemandTooHigh:
        case AVX3Types::PropulsionLineErrorID::JETFighterExternalThrottleDemandTooLow:
        case AVX3Types::PropulsionLineErrorID::JETFighterPumpClutchActive:
        case AVX3Types::PropulsionLineErrorID::JETFighterExternalFaultInput:
        case AVX3Types::PropulsionLineErrorID::ExtendedIO:
        case AVX3Types::PropulsionLineErrorID::JetShaftFreewheeling:
        case AVX3Types::PropulsionLineErrorID::ShaftBrakeActivated:
        case AVX3Types::PropulsionLineErrorID::ShaftBrakeInhibited:
        case AVX3Types::PropulsionLineErrorID::ShaftBrakeEngaged:
        case AVX3Types::PropulsionLineErrorID::ShaftBrakeFollowup:
        case AVX3Types::PropulsionLineErrorID::ShaftBrakeFailure:
        case AVX3Types::PropulsionLineErrorID::ShaftBrakeOutput:
        case AVX3Types::PropulsionLineErrorID::ElectricMachineInterface:
        case AVX3Types::PropulsionLineErrorID::ElectricMachineControlComms:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedByLocal:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedByBackup:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedByRemoteOverride:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedByDirect1:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedByDirect2:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedEmergencyDisengage:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedEngineLocal:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedGearboxNotInDrive:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedNoGearboxControl:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedNoEngineControl:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedNoJetControl:
        case AVX3Types::PropulsionLineErrorID::DPxDeniedInvalidDemand:
        case AVX3Types::PropulsionLineErrorID::NoDPxControl:
        case AVX3Types::PropulsionLineErrorID::DPRedundancy:
        case AVX3Types::PropulsionLineErrorID::Count:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::BackupErrorID Default<AVX3Types::BackupErrorID>()
    {
        return AVX3Types::BackupErrorID::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::BackupErrorID>()
    {
        return AVX3Types::BackupErrorIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::BackupErrorID value )
    {
        switch ( value )
        {
        case AVX3Types::BackupErrorID::None:
        case AVX3Types::BackupErrorID::TooManyErrors:
        case AVX3Types::BackupErrorID::SourceRedundancy:
        case AVX3Types::BackupErrorID::Power:
        case AVX3Types::BackupErrorID::OnOffInput:
        case AVX3Types::BackupErrorID::ThrottleInput:
        case AVX3Types::BackupErrorID::GearboxInput:
        case AVX3Types::BackupErrorID::SteeringInput:
        case AVX3Types::BackupErrorID::ReverseInput:
        case AVX3Types::BackupErrorID::MissingSomeBackup:
        case AVX3Types::BackupErrorID::MissingAllBackup:
        case AVX3Types::BackupErrorID::ForeignNodes:
        case AVX3Types::BackupErrorID::SystemConstraintsExceeded:
        case AVX3Types::BackupErrorID::ParameterKey:
        case AVX3Types::BackupErrorID::Count:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::ElectricalSystemErrorID Default<AVX3Types::ElectricalSystemErrorID>()
    {
        return AVX3Types::ElectricalSystemErrorID::None;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::ElectricalSystemErrorID>()
    {
        return AVX3Types::ElectricalSystemErrorIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::ElectricalSystemErrorID value )
    {
        switch ( value )
        {
        case AVX3Types::ElectricalSystemErrorID::None:
        case AVX3Types::ElectricalSystemErrorID::TooManyErrors:
        case AVX3Types::ElectricalSystemErrorID::InternalPower:
        case AVX3Types::ElectricalSystemErrorID::LeaderRedundancy:
        case AVX3Types::ElectricalSystemErrorID::SourceRedundancy:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDElectricalControlSystemConnection:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDElectricalControlSystemComms:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDElectricalControlSystemTimeout:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDBatterySystemControllerConnection:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDBatterySystemControllerComms:
        case AVX3Types::ElectricalSystemErrorID::LostElectricMachineOutput:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineRPMChangedUnexpectedly:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineRPMNotFollowingUp:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineRPMUnknown:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachinePowerChangedUnexpectedly:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachinePowerNotFollowingUp:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachinePowerUnknown:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineTorqueChangedUnexpectedly:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineTorqueNotFollowingUp:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineTorqueUnknown:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineModeUnknown:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineEnteredOffUnexpectedly:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineEnteredRPMUnexpectedly:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineEnteredPowerUnexpectedly:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineEnteredTorqueUnexpectedly:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineFailedToEnterOff:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineFailedToEnterRPM:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineFailedToEnterPower:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineFailedToEnterTorque:
        case AVX3Types::ElectricalSystemErrorID::ACIsolatorsOpen:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellTemperatureCriticallyHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellTemperatureLow:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellVoltageHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryChargeCurrentDeviation:
        case AVX3Types::ElectricalSystemErrorID::BatteryControlSystem:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverter24VSupplyRedundancy:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterComms:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterCooling:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterCurrentHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterEmergencyStop:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterFault:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterIGBT:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterLocalControl:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterShortCircuit:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterSoftware:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterVoltageHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryCooling:
        case AVX3Types::ElectricalSystemErrorID::BatteryCurrentHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryCurrentHighWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryEmergencyStopActivated:
        case AVX3Types::ElectricalSystemErrorID::BatteryExtractorFanFailure:
        case AVX3Types::ElectricalSystemErrorID::BatteryFault:
        case AVX3Types::ElectricalSystemErrorID::BatteryFilterCoilPackTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryFilterCoilPackTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterFuse:
        case AVX3Types::ElectricalSystemErrorID::BatteryGroundFault:
        case AVX3Types::ElectricalSystemErrorID::BatteryHVCabinetDoorOpen:
        case AVX3Types::ElectricalSystemErrorID::BatteryHVILHVMainCabinet:
        case AVX3Types::ElectricalSystemErrorID::BatteryHVILStringConnector:
        case AVX3Types::ElectricalSystemErrorID::BatteryInitialisation:
        case AVX3Types::ElectricalSystemErrorID::BatteryInterlocked:
        case AVX3Types::ElectricalSystemErrorID::BatteryIOUnitModbusCommsLost:
        case AVX3Types::ElectricalSystemErrorID::BatteryLocalControlActivated:
        case AVX3Types::ElectricalSystemErrorID::BatteryLowStateOfCharge:
        case AVX3Types::ElectricalSystemErrorID::BatteryMaintenanceChargeWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryMissingStringCurrentSensor:
        case AVX3Types::ElectricalSystemErrorID::BatteryNoDriveReadyFeedback:
        case AVX3Types::ElectricalSystemErrorID::BatteryProtectionChargeOvercurrent:
        case AVX3Types::ElectricalSystemErrorID::BatteryProtectionDischargeOvercurrent:
        case AVX3Types::ElectricalSystemErrorID::BatteryProtectionHVIL:
        case AVX3Types::ElectricalSystemErrorID::BatteryProtectionNoComms:
        case AVX3Types::ElectricalSystemErrorID::BatteryProtectionOverheat:
        case AVX3Types::ElectricalSystemErrorID::BatteryProtectionOvervoltage:
        case AVX3Types::ElectricalSystemErrorID::BatteryProtectionUndervoltage:
        case AVX3Types::ElectricalSystemErrorID::BatterySpaceDoorOpen:
        case AVX3Types::ElectricalSystemErrorID::BatterySpaceFireDetected:
        case AVX3Types::ElectricalSystemErrorID::BatterySpaceFireDetection:
        case AVX3Types::ElectricalSystemErrorID::BatterySpaceGasDetectedStringGroup:
        case AVX3Types::ElectricalSystemErrorID::BatterySpaceGasDetection:
        case AVX3Types::ElectricalSystemErrorID::BatterySpaceAmbientTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::BatterySpaceCO2High:
        case AVX3Types::ElectricalSystemErrorID::BatteryContactorFault:
        case AVX3Types::ElectricalSystemErrorID::BatteryCurrentDeviation:
        case AVX3Types::ElectricalSystemErrorID::BatteryServiceSwitchActivated:
        case AVX3Types::ElectricalSystemErrorID::BatteryInternalCommsLost:
        case AVX3Types::ElectricalSystemErrorID::BatteryTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryTemperatureLow:
        case AVX3Types::ElectricalSystemErrorID::BatteryVoltageHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryVoltageLow:
        case AVX3Types::ElectricalSystemErrorID::BatteryVoltageLowWarning:
        case AVX3Types::ElectricalSystemErrorID::CoolerFuse:
        case AVX3Types::ElectricalSystemErrorID::DCLink24VSupplyRedundancy:
        case AVX3Types::ElectricalSystemErrorID::DCLinkCapacitorOverpressure:
        case AVX3Types::ElectricalSystemErrorID::DCLinkFault:
        case AVX3Types::ElectricalSystemErrorID::DCLinkInsulation:
        case AVX3Types::ElectricalSystemErrorID::DCLinkVoltageHigh:
        case AVX3Types::ElectricalSystemErrorID::DCLinkVoltageHighWarning:
        case AVX3Types::ElectricalSystemErrorID::DCLinkVoltageLow:
        case AVX3Types::ElectricalSystemErrorID::DCLinkVoltageLowWarning:
        case AVX3Types::ElectricalSystemErrorID::DCLinkVoltageMeasurement:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineDBearingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineDEndTemperature:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineDEndTemperatureWarning:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineFault:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineInitialisation:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineNBearingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineNEndTemperature:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineNEndTemperatureWarning:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineWindingTemperature:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineWindingTemperatureWarning:
        case AVX3Types::ElectricalSystemErrorID::ElectricPropulsionCooling:
        case AVX3Types::ElectricalSystemErrorID::ElectricalControlSystem24VSupplyRedundancy:
        case AVX3Types::ElectricalSystemErrorID::ElectricalControlSystemBatteryComms:
        case AVX3Types::ElectricalSystemErrorID::ElectricalControlSystemFault:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverter24VSupplyRedundancy:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterComms:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterCurrentHigh:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterDCLinkVoltageLow:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterEmergencyStop:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterFault:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterFrequency:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterFuse:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterIGBT:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterInLocalControl:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterInitialisation:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterPowerLimit:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterShortCircuit:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterSoftware:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterSpeed:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterVoltageHigh:
        case AVX3Types::ElectricalSystemErrorID::GeneratorEngineControllerTripped:
        case AVX3Types::ElectricalSystemErrorID::GeneratorEngineEmergencyStop:
        case AVX3Types::ElectricalSystemErrorID::GeneratorElectricMachineUWindingTemperatureWarning:
        case AVX3Types::ElectricalSystemErrorID::GeneratorElectricMachineVWindingTemperatureWarning:
        case AVX3Types::ElectricalSystemErrorID::GeneratorElectricMachineWWindingTemperatureWarning:
        case AVX3Types::ElectricalSystemErrorID::GeneratorElectricMachineUWindingTemperature:
        case AVX3Types::ElectricalSystemErrorID::GeneratorElectricMachineVWindingTemperature:
        case AVX3Types::ElectricalSystemErrorID::GeneratorElectricMachineWWindingTemperature:
        case AVX3Types::ElectricalSystemErrorID::GeneratorElectricMachineUWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::GeneratorElectricMachineVWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::GeneratorElectricMachineWWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterFuse:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterStartTimeout:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterHardware:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterCurrentHigh:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterVoltageHigh:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterDCVoltageLow:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterShortCircuit:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterOverSpeed:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterOverFrequency:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterTripped:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterSoftware:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterPhaseLoss:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterCommunicationTimeout:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterEmergencyStop:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterBaseplateTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterJunctionTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterPowerLimit:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterResolver:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterEarth:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterLocalControlCommunicationTimeout:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterHardware:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterTripped:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterPhaseLoss:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterResolver:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterEarth:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterBaseplateTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterJunctionTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterLocalControlCommunicationTimeout:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineUWindingTemperatureWarning:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineVWindingTemperatureWarning:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineWWindingTemperatureWarning:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineUWindingTemperature:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineVWindingTemperature:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineWWindingTemperature:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineUWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineVWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::ElectricMachineWWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadFilterTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadTransformerUWindingTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadTransformerVWindingTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadTransformerWWindingTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadFilterTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadTransformerUWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadTransformerVWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadTransformerWWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadFilterTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadTransformerUWindingTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadTransformerVWindingTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadTransformerWWindingTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterTripped:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterInLocalControl:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterCurrentHigh:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterVoltageHigh:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterDCLinkVoltageLow:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterEmergencyStop:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterFrequencyLow:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterFrequencyHigh:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterShortCircuitFault:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterHardware:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterSoftware:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterIGBT:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterInitialisation:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterFuse:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterFailedToEstablishLocalGrid:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterComms:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterBaseplateTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterJunctionTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterPowerLimit:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterLocalControlComms:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterTripped:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterDCLinkVoltageLow:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterHardware:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterUnexpectedStop:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterUWindingTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterVWindingTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterWWindingTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterBaseplateTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterJunctionTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterUWindingTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterVWindingTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterWWindingTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterUWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterVWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterWWindingTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::ElectricalControlSystemToBatteryControlSystemComms:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellVoltageHighWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellVoltageLowWarning:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellVoltageLow:
        case AVX3Types::ElectricalSystemErrorID::BatteryLowTemperatureChargeCurrentHigh:
        case AVX3Types::ElectricalSystemErrorID::BatterySafetyShutdown:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellTemperatureCriticallyHighString:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellTemperatureHighString:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellVoltageHighString:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellVoltageHighWarningString:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellVoltageLowString:
        case AVX3Types::ElectricalSystemErrorID::BatteryCellVoltageLowWarningString:
        case AVX3Types::ElectricalSystemErrorID::BatteryContactorFaultString:
        case AVX3Types::ElectricalSystemErrorID::BatteryCurrentHighWarningString:
        case AVX3Types::ElectricalSystemErrorID::BatteryEmergencyStopActivatedString:
        case AVX3Types::ElectricalSystemErrorID::BatteryGroundFaultString:
        case AVX3Types::ElectricalSystemErrorID::BatteryInternalCommsLostString:
        case AVX3Types::ElectricalSystemErrorID::BatteryLowTemperatureChargeCurrentHighString:
        case AVX3Types::ElectricalSystemErrorID::BatteryStringCellsOutOfBalance:
        case AVX3Types::ElectricalSystemErrorID::BatterySafetyShutdownString:
        case AVX3Types::ElectricalSystemErrorID::BatteryTemperatureHighString:
        case AVX3Types::ElectricalSystemErrorID::BatteryTemperatureHighWarningString:
        case AVX3Types::ElectricalSystemErrorID::BatteryCoolantLeak:
        case AVX3Types::ElectricalSystemErrorID::BatteryCoolantInletTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryCoolantOutletTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::BatteryCoolantTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::VesselModeCommandToOffNotAccepted:
        case AVX3Types::ElectricalSystemErrorID::VesselModeCommandToOffTimedOut:
        case AVX3Types::ElectricalSystemErrorID::DCLinkFailedToGoOffline:
        case AVX3Types::ElectricalSystemErrorID::VesselModeResetToOffNotAccepted:
        case AVX3Types::ElectricalSystemErrorID::VesselModeResetToOffTimedOut:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDVesselModeResetToOffFailed:
        case AVX3Types::ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToOff:
        case AVX3Types::ElectricalSystemErrorID::VesselModeCommandToElectricNotAccepted:
        case AVX3Types::ElectricalSystemErrorID::VesselModeCommandToElectricTimedOut:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDVesselModeCommandToElectricFailed:
        case AVX3Types::ElectricalSystemErrorID::VesselModeResetToElectricNotAccepted:
        case AVX3Types::ElectricalSystemErrorID::VesselModeResetToElectricTimedOut:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDVesselModeResetToElectricFailed:
        case AVX3Types::ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToElectric:
        case AVX3Types::ElectricalSystemErrorID::VesselModeCommandToHybridNotAccepted:
        case AVX3Types::ElectricalSystemErrorID::VesselModeCommandToHybridTimedOut:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDVesselModeCommandToHybridFailed:
        case AVX3Types::ElectricalSystemErrorID::VesselModeResetToHybridNotAccepted:
        case AVX3Types::ElectricalSystemErrorID::VesselModeResetToHybridTimedOut:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDVesselModeResetToHybridFailed:
        case AVX3Types::ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToHybrid:
        case AVX3Types::ElectricalSystemErrorID::VesselModeCommandToDieselElectricNotAccepted:
        case AVX3Types::ElectricalSystemErrorID::VesselModeCommandToDieselElectricTimedOut:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDVesselModeCommandToDieselElectricFailed:
        case AVX3Types::ElectricalSystemErrorID::VesselModeResetToDieselElectricNotAccepted:
        case AVX3Types::ElectricalSystemErrorID::VesselModeResetToDieselElectricTimedOut:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDVesselModeResetToDieselElectricFailed:
        case AVX3Types::ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToDieselElectric:
        case AVX3Types::ElectricalSystemErrorID::GeneratorStartedUnexpectedly:
        case AVX3Types::ElectricalSystemErrorID::BatteryHVILOpenString:
        case AVX3Types::ElectricalSystemErrorID::BatteryControllerRedundancyLost:
        case AVX3Types::ElectricalSystemErrorID::BatteryStringRedundancyLost:
        case AVX3Types::ElectricalSystemErrorID::BatteryServiceRequired:
        case AVX3Types::ElectricalSystemErrorID::BatteryPreChargeTimedOut:
        case AVX3Types::ElectricalSystemErrorID::BatteryPreChargeFailedOverEnergyLimit:
        case AVX3Types::ElectricalSystemErrorID::BatteryPreChargeFailedOverTemperatureLimit:
        case AVX3Types::ElectricalSystemErrorID::BatteryControlSystemCommsRedundancy:
        case AVX3Types::ElectricalSystemErrorID::BatteryConverterVoltageSensor:
        case AVX3Types::ElectricalSystemErrorID::BatterySpaceGasDetectedECS:
        case AVX3Types::ElectricalSystemErrorID::DCLinkShoreChargingDiodeTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::DCLinkTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::DCLinkTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::DCLinkVoltageSensor:
        case AVX3Types::ElectricalSystemErrorID::ElectricalControlSystem24VSupply:
        case AVX3Types::ElectricalSystemErrorID::ElectricalControlSystemIOTerminal:
        case AVX3Types::ElectricalSystemErrorID::GeneratorDCCurrentSensor:
        case AVX3Types::ElectricalSystemErrorID::GeneratorEngineRPMFeedbackSensor:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverter24VSupplyRedundancy:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverter24VSupplyRedundancy:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterEmergencyStopInput:
        case AVX3Types::ElectricalSystemErrorID::BatteryLowStateOfChargeAndGeneratorStarted:
        case AVX3Types::ElectricalSystemErrorID::GeneratorStartedDueToBatteryFault:
        case AVX3Types::ElectricalSystemErrorID::GeneratorEngineStartFailed:
        case AVX3Types::ElectricalSystemErrorID::GeneratorEngineNoLongerReadyWarning:
        case AVX3Types::ElectricalSystemErrorID::GeneratorEngineNoLongerReady:
        case AVX3Types::ElectricalSystemErrorID::GeneratorEngineNotFollowingReferenceWarning:
        case AVX3Types::ElectricalSystemErrorID::GeneratorEngineNotFollowingReference:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterHighTemperaturePowerLimit:
        case AVX3Types::ElectricalSystemErrorID::DEPRECATEDPropulsionInverterLowVoltagePowerLimit:
        case AVX3Types::ElectricalSystemErrorID::PropulsionInverterHighTemperaturePowerLimit:
        case AVX3Types::ElectricalSystemErrorID::BatteryTripped:
        case AVX3Types::ElectricalSystemErrorID::BatteryUnexpectedStop:
        case AVX3Types::ElectricalSystemErrorID::BatteryStatusLost:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargeController24VSupplyRedundancy:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargeControllerSoftware:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargeControllerToVehicleCommunicationsLost:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargerCommunicationFault:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargerDeniedRestartRequest:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargerIncompatible:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargerIncompatibleMaximumVoltage:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargerIncompatibleMinimumCurrent:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargerIncompatibleMinimumVoltage:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargerInitiatedShutdown:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargerIsolationTimeout:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargerReportsFault:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargerReportsIsolationFault:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingACTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingCurrentSensor:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingDCTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingDCLinkVoltageSensor:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingEmergencyStopActivated:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingFailedToEstablishDCOnlyHighLevelCommunication:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingHighVoltageContactorFault:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingHighVoltageContactorFeedback:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingHighVoltageContactorNotOpen:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingHighVoltageContactorOpenedWhileCharging:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingHighVoltageSystemNotReady:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingHighLevelCommunicationFault:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingHighLevelCommunicationIncompatible:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingInappropriateACUnlockPermisson:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingInletVoltageSensor:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingLockFault:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingLockFeedbackMeasurement:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingLockOpenedWhileLocked:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingLowLevelCommunicationFault:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingMissingLockPermission:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingMissingShoreChargerLimits:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingMissingVehicleParameters:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingNormalShutdownTimeout:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingPermissionRevokedWhileClosingHighVoltageContactors:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingPlugFault:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingPlugRemovedWhileCharging:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingPlugTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingProximityPilotInvalid:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingReverseCurrent:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownUnspecified:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownChargePilot:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerCurrentDraw:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerPowerSupplyVoltageHigh:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerPowerSupplyVoltageLow:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerSetup:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerSoftware:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownDCTemperatureSensor:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownEmergencyStopActivated:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownHardwareInterlock:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownHighVoltageContactor:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownLock:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownPlugRemoved:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownPotentiallyUnlockedPlugWithHighVoltageContactorsClosed:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownReverseCurrent:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingSafetyShutdownVesselControllerComms:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingUnexpectedError:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingWeldingDetectionSequenceFailed:
        case AVX3Types::ElectricalSystemErrorID::ShoreChargingHighVoltageContactorsUnderconnected:
        case AVX3Types::ElectricalSystemErrorID::GeneratorStoppedUnexpectedly:
        case AVX3Types::ElectricalSystemErrorID::GeneratorInverterInLocalControl:
        case AVX3Types::ElectricalSystemErrorID::BatteryLowStateOfChargeWarning:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadInverterBreakerOpen:
        case AVX3Types::ElectricalSystemErrorID::VesselModeCommandToShoreChargingNotAccepted:
        case AVX3Types::ElectricalSystemErrorID::VesselModeCommandToShoreChargingTimedOut:
        case AVX3Types::ElectricalSystemErrorID::BatteryFailedToConnect:
        case AVX3Types::ElectricalSystemErrorID::VesselModeResetToShoreChargingNotAccepted:
        case AVX3Types::ElectricalSystemErrorID::VesselModeResetToShoreChargingTimedOut:
        case AVX3Types::ElectricalSystemErrorID::BatteryFailedToFullyConnect:
        case AVX3Types::ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToShoreCharging:
        case AVX3Types::ElectricalSystemErrorID::DCLinkShoreChargingDiodeTemperatureHighWarning:
        case AVX3Types::ElectricalSystemErrorID::DCLinkShoreChargingDiodeTemperatureHigh:
        case AVX3Types::ElectricalSystemErrorID::GeneratorStartFailed:
        case AVX3Types::ElectricalSystemErrorID::DCLinkInsulationMonitorDisabledUnexpectedly:
        case AVX3Types::ElectricalSystemErrorID::GeneratorControlModuleTripped:
        case AVX3Types::ElectricalSystemErrorID::HouseLoadControlModuleTripped:
        case AVX3Types::ElectricalSystemErrorID::BatteryControlModuleTripped:
        case AVX3Types::ElectricalSystemErrorID::PropulsionControlModuleTripped:
        case AVX3Types::ElectricalSystemErrorID::Count:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::NotificationState Default<AVX3Types::NotificationState>()
    {
        return AVX3Types::NotificationState::Error;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::NotificationState>()
    {
        return AVX3Types::NotificationStateWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::NotificationState value )
    {
        switch ( value )
        {
        case AVX3Types::NotificationState::None:
        case AVX3Types::NotificationState::Active:
        case AVX3Types::NotificationState::Healed:
        case AVX3Types::NotificationState::Reactivated:
        case AVX3Types::NotificationState::Error:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::DiagnosticCode Default<AVX3Types::DiagnosticCode>()
    {
        return AVX3Types::DiagnosticCode::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::DiagnosticCode>()
    {
        return AVX3Types::DiagnosticCodeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::DiagnosticCode value )
    {
        switch ( value )
        {
        case AVX3Types::DiagnosticCode::None:
        case AVX3Types::DiagnosticCode::FirstElectricalSystemDiagnosticCode:
        case AVX3Types::DiagnosticCode::LastElectricalSystemDiagnosticCode:
        case AVX3Types::DiagnosticCode::ReservedForTransfluidSystemDiagnosticCodes:
        case AVX3Types::DiagnosticCode::EndofTransfluidSystemDiagnosticCodes:
        case AVX3Types::DiagnosticCode::XCPElectricalSystemFaults:
        case AVX3Types::DiagnosticCode::XCPElectricPropulsionLineFaults:
        case AVX3Types::DiagnosticCode::XCPElectricMachineRPMFeedback:
        case AVX3Types::DiagnosticCode::XCPElectricMachineModeFeedback:
        case AVX3Types::DiagnosticCode::XCPElectricMachinePTIModeIsActive:
        case AVX3Types::DiagnosticCode::XCPElectricMachinePTOModeIsActive:
        case AVX3Types::DiagnosticCode::XCPElectricMachinePTIModeIsAvailable:
        case AVX3Types::DiagnosticCode::XCPElectricMachinePTOModeIsAvailable:
        case AVX3Types::DiagnosticCode::XCPElectricMachineGearboxInterlock:
        case AVX3Types::DiagnosticCode::XCPEnergyStorageSystemStatus:
        case AVX3Types::DiagnosticCode::XCPEnergyStorageSystemStateOfCharge:
        case AVX3Types::DiagnosticCode::XCPEnergyStorageSystemDischargePower:
        case AVX3Types::DiagnosticCode::BatteryStateOfCharge:
        case AVX3Types::DiagnosticCode::BatteryStateOfHealth:
        case AVX3Types::DiagnosticCode::BatteryNumberOfActiveStrings:
        case AVX3Types::DiagnosticCode::BatteryAvailableChargeEnergy:
        case AVX3Types::DiagnosticCode::BatteryAvailableDischargeEnergy:
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientHasConnectionFault:
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientHasInternalFault:
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientLastCycleRequestErrors:
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientUnexpectedADUs:
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientExceptionCount:
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientLastException:
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientCycleTime:
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientServerIPAddress:
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientServerPort:
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientHasConnectionFault:
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientHasInternalFault:
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientLastCycleRequestErrors:
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientUnexpectedADUs:
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientExceptionCount:
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientLastException:
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientCycleTime:
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientServerIPAddress:
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientServerPort:
        case AVX3Types::DiagnosticCode::ModuleManualEnableRequestCount:
        case AVX3Types::DiagnosticCode::ModuleManualDisableRequestCount:
        case AVX3Types::DiagnosticCode::EthernetMuxHolderUnitGUID:
        case AVX3Types::DiagnosticCode::EthernetMuxHolderIPAddress:
        case AVX3Types::DiagnosticCode::EthernetMuxIsFitted:
        case AVX3Types::DiagnosticCode::HasEthernetMux:
        case AVX3Types::DiagnosticCode::WantsEthernetMux:
        case AVX3Types::DiagnosticCode::TotalSeenRedundantPeerCount:
        case AVX3Types::DiagnosticCode::CurrentlySeenRedundantPeerCount:
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientCycleReadCount:
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientInterReadDelay:
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientCycleReadCount:
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientInterReadDelay:
        case AVX3Types::DiagnosticCode::TCPStatistics:
        case AVX3Types::DiagnosticCode::UDPStatistics:
        case AVX3Types::DiagnosticCode::ICMPStatistics:
        case AVX3Types::DiagnosticCode::IPStatistics:
        case AVX3Types::DiagnosticCode::IPFRAGStatistics:
        case AVX3Types::DiagnosticCode::ARPStatistics:
        case AVX3Types::DiagnosticCode::InternetLinkStatistics:
        case AVX3Types::DiagnosticCode::InternetHeapStatistics:
        case AVX3Types::DiagnosticCode::RawPCBMemoryStatistics:
        case AVX3Types::DiagnosticCode::UDPPCBMemoryStatistics:
        case AVX3Types::DiagnosticCode::TCPPCBMemoryStatistics:
        case AVX3Types::DiagnosticCode::TCPPCBListenMemoryStatistics:
        case AVX3Types::DiagnosticCode::TCPSegmentationMemoryStatistics:
        case AVX3Types::DiagnosticCode::TCPReassemblyMemoryStatistics:
        case AVX3Types::DiagnosticCode::FragmentedPBUFMemoryStatistics:
        case AVX3Types::DiagnosticCode::TimeoutMemoryStatistics:
        case AVX3Types::DiagnosticCode::PBUFMemoryStatistics:
        case AVX3Types::DiagnosticCode::PBUFPoolStatistics:
        case AVX3Types::DiagnosticCode::SystemNetworkFetchedPDUs:
        case AVX3Types::DiagnosticCode::SystemNetworkSentPDUs:
        case AVX3Types::DiagnosticCode::SystemNetworkUnfetchedPDUs:
        case AVX3Types::DiagnosticCode::SystemNetworkUnsentPDUs:
        case AVX3Types::DiagnosticCode::SystemNetwork0FetchedPDUs:
        case AVX3Types::DiagnosticCode::SystemNetwork0SentPDUs:
        case AVX3Types::DiagnosticCode::SystemNetwork0UnfetchedPDUs:
        case AVX3Types::DiagnosticCode::SystemNetwork0UnsentPDUs:
        case AVX3Types::DiagnosticCode::SystemNetwork1FetchedPDUs:
        case AVX3Types::DiagnosticCode::SystemNetwork1SentPDUs:
        case AVX3Types::DiagnosticCode::SystemNetwork1UnfetchedPDUs:
        case AVX3Types::DiagnosticCode::SystemNetwork1UnsentPDUs:
        case AVX3Types::DiagnosticCode::BackupNetworkFetchedPDUs:
        case AVX3Types::DiagnosticCode::BackupNetworkSentPDUs:
        case AVX3Types::DiagnosticCode::BackupNetworkUnfetchedPDUs:
        case AVX3Types::DiagnosticCode::BackupNetworkUnsentPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetworkFetchedPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetworkSentPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetworkUnfetchedPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetworkUnsentPDUs:
        case AVX3Types::DiagnosticCode::SystemRingBusFetchedFrames:
        case AVX3Types::DiagnosticCode::SystemRingBusSentFrames:
        case AVX3Types::DiagnosticCode::SystemRingBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::SystemRingBusUnsentFrames:
        case AVX3Types::DiagnosticCode::SystemRingBusSendQueueCount:
        case AVX3Types::DiagnosticCode::SystemRingBusSendQueueMax:
        case AVX3Types::DiagnosticCode::PropulsionLineBusFetchedFrames:
        case AVX3Types::DiagnosticCode::PropulsionLineBusSentFrames:
        case AVX3Types::DiagnosticCode::PropulsionLineBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::PropulsionLineBusUnsentFrames:
        case AVX3Types::DiagnosticCode::PropulsionLineBusSendQueueCount:
        case AVX3Types::DiagnosticCode::PropulsionLineBusSendQueueMax:
        case AVX3Types::DiagnosticCode::CrossBusFetchedFrames:
        case AVX3Types::DiagnosticCode::CrossBusSentFrames:
        case AVX3Types::DiagnosticCode::CrossBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::CrossBusUnsentFrames:
        case AVX3Types::DiagnosticCode::CrossBusSendQueueCount:
        case AVX3Types::DiagnosticCode::CrossBusSendQueueMax:
        case AVX3Types::DiagnosticCode::BackupBusFetchedFrames:
        case AVX3Types::DiagnosticCode::BackupBusSentFrames:
        case AVX3Types::DiagnosticCode::BackupBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::BackupBusUnsentFrames:
        case AVX3Types::DiagnosticCode::BackupBusSendQueueCount:
        case AVX3Types::DiagnosticCode::BackupBusSendQueueMax:
        case AVX3Types::DiagnosticCode::ExtensionBusFetchedFrames:
        case AVX3Types::DiagnosticCode::ExtensionBusSentFrames:
        case AVX3Types::DiagnosticCode::ExtensionBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::ExtensionBusUnsentFrames:
        case AVX3Types::DiagnosticCode::ExtensionBusSendQueueCount:
        case AVX3Types::DiagnosticCode::ExtensionBusSendQueueMax:
        case AVX3Types::DiagnosticCode::NMEA2000BusFetchedFrames:
        case AVX3Types::DiagnosticCode::NMEA2000BusSentFrames:
        case AVX3Types::DiagnosticCode::NMEA2000BusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::NMEA2000BusUnsentFrames:
        case AVX3Types::DiagnosticCode::NMEA2000BusSendQueueCount:
        case AVX3Types::DiagnosticCode::NMEA2000BusSendQueueMax:
        case AVX3Types::DiagnosticCode::MainMicroBusFetchedFrames:
        case AVX3Types::DiagnosticCode::MainMicroBusSentFrames:
        case AVX3Types::DiagnosticCode::MainMicroBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::MainMicroBusUnsentFrames:
        case AVX3Types::DiagnosticCode::MainMicroBusSendQueueCount:
        case AVX3Types::DiagnosticCode::MainMicroBusSendQueueMax:
        case AVX3Types::DiagnosticCode::MainAMicroBusFetchedFrames:
        case AVX3Types::DiagnosticCode::MainAMicroBusSentFrames:
        case AVX3Types::DiagnosticCode::MainAMicroBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::MainAMicroBusUnsentFrames:
        case AVX3Types::DiagnosticCode::MainAMicroBusSendQueueCount:
        case AVX3Types::DiagnosticCode::MainAMicroBusSendQueueMax:
        case AVX3Types::DiagnosticCode::MainBMicroBusFetchedFrames:
        case AVX3Types::DiagnosticCode::MainBMicroBusSentFrames:
        case AVX3Types::DiagnosticCode::MainBMicroBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::MainBMicroBusUnsentFrames:
        case AVX3Types::DiagnosticCode::MainBMicroBusSendQueueCount:
        case AVX3Types::DiagnosticCode::MainBMicroBusSendQueueMax:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel0BusFetchedFrames:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel0BusSentFrames:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel0BusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel0BusUnsentFrames:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel0BusSendQueueCount:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel0BusSendQueueMax:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel1BusFetchedFrames:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel1BusSentFrames:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel1BusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel1BusUnsentFrames:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel1BusSendQueueCount:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel1BusSendQueueMax:
        case AVX3Types::DiagnosticCode::BackupMicroBusFetchedFrames:
        case AVX3Types::DiagnosticCode::BackupMicroBusSentFrames:
        case AVX3Types::DiagnosticCode::BackupMicroBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::BackupMicroBusUnsentFrames:
        case AVX3Types::DiagnosticCode::BackupMicroBusSendQueueCount:
        case AVX3Types::DiagnosticCode::BackupMicroBusSendQueueMax:
        case AVX3Types::DiagnosticCode::APIMicroBusFetchedFrames:
        case AVX3Types::DiagnosticCode::APIMicroBusSentFrames:
        case AVX3Types::DiagnosticCode::APIMicroBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::APIMicroBusUnsentFrames:
        case AVX3Types::DiagnosticCode::APIMicroBusSendQueueCount:
        case AVX3Types::DiagnosticCode::APIMicroBusSendQueueMax:
        case AVX3Types::DiagnosticCode::COMMicroBusFetchedFrames:
        case AVX3Types::DiagnosticCode::COMMicroBusSentFrames:
        case AVX3Types::DiagnosticCode::COMMicroBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::COMMicroBusUnsentFrames:
        case AVX3Types::DiagnosticCode::COMMicroBusSendQueueCount:
        case AVX3Types::DiagnosticCode::COMMicroBusSendQueueMax:
        case AVX3Types::DiagnosticCode::GateMicroBusFetchedFrames:
        case AVX3Types::DiagnosticCode::GateMicroBusSentFrames:
        case AVX3Types::DiagnosticCode::GateMicroBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::GateMicroBusUnsentFrames:
        case AVX3Types::DiagnosticCode::GateMicroBusSendQueueCount:
        case AVX3Types::DiagnosticCode::GateMicroBusSendQueueMax:
        case AVX3Types::DiagnosticCode::XIMicroBusFetchedFrames:
        case AVX3Types::DiagnosticCode::XIMicroBusSentFrames:
        case AVX3Types::DiagnosticCode::XIMicroBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::XIMicroBusUnsentFrames:
        case AVX3Types::DiagnosticCode::XIMicroBusSendQueueCount:
        case AVX3Types::DiagnosticCode::XIMicroBusSendQueueMax:
        case AVX3Types::DiagnosticCode::BusBridgeFetchedFrames:
        case AVX3Types::DiagnosticCode::BusBridgeSentFrames:
        case AVX3Types::DiagnosticCode::BusBridgeUnfetchedFrames:
        case AVX3Types::DiagnosticCode::BusBridgeUnsentFrames:
        case AVX3Types::DiagnosticCode::BusBridgeBridgedFrames:
        case AVX3Types::DiagnosticCode::BusBridgeUnbridgedFrames:
        case AVX3Types::DiagnosticCode::SystemRingCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::SystemRingCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::SystemRingCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::SystemRingCANReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::SystemRingCANBusOffCount:
        case AVX3Types::DiagnosticCode::SystemRingCANModeChangeCount:
        case AVX3Types::DiagnosticCode::SystemRingCANHasFault:
        case AVX3Types::DiagnosticCode::SystemRingCANDeviceReceiveErrorCount:
        case AVX3Types::DiagnosticCode::SystemRingCANDeviceTransmitErrorCount:
        case AVX3Types::DiagnosticCode::PropulsionLineCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::PropulsionLineCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::PropulsionLineCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::PropulsionLineCANReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::PropulsionLineCANBusOffCount:
        case AVX3Types::DiagnosticCode::PropulsionLineCANModeChangeCount:
        case AVX3Types::DiagnosticCode::PropulsionLineCANHasFault:
        case AVX3Types::DiagnosticCode::PropulsionLineCANDeviceReceiveErrorCount:
        case AVX3Types::DiagnosticCode::PropulsionLineCANDeviceTransmitErrorCount:
        case AVX3Types::DiagnosticCode::CrossCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::CrossCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::CrossCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::CrossCANReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::CrossCANBusOffCount:
        case AVX3Types::DiagnosticCode::CrossCANModeChangeCount:
        case AVX3Types::DiagnosticCode::CrossCANHasFault:
        case AVX3Types::DiagnosticCode::CrossCANDeviceReceiveErrorCount:
        case AVX3Types::DiagnosticCode::CrossCANDeviceTransmitErrorCount:
        case AVX3Types::DiagnosticCode::BackupCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::BackupCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::BackupCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::BackupCANReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::BackupCANBusOffCount:
        case AVX3Types::DiagnosticCode::BackupCANModeChangeCount:
        case AVX3Types::DiagnosticCode::BackupCANHasFault:
        case AVX3Types::DiagnosticCode::BackupCANDeviceReceiveErrorCount:
        case AVX3Types::DiagnosticCode::BackupCANDeviceTransmitErrorCount:
        case AVX3Types::DiagnosticCode::ExtensionCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::ExtensionCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::ExtensionCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::ExtensionCANReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::ExtensionCANBusOffCount:
        case AVX3Types::DiagnosticCode::ExtensionCANModeChangeCount:
        case AVX3Types::DiagnosticCode::ExtensionCANHasFault:
        case AVX3Types::DiagnosticCode::ExtensionCANDeviceReceiveErrorCount:
        case AVX3Types::DiagnosticCode::ExtensionCANDeviceTransmitErrorCount:
        case AVX3Types::DiagnosticCode::NMEA2000CANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::NMEA2000CANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::NMEA2000CANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::NMEA2000CANReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::NMEA2000CANBusOffCount:
        case AVX3Types::DiagnosticCode::NMEA2000CANModeChangeCount:
        case AVX3Types::DiagnosticCode::NMEA2000CANHasFault:
        case AVX3Types::DiagnosticCode::NMEA2000CANDeviceReceiveErrorCount:
        case AVX3Types::DiagnosticCode::NMEA2000CANDeviceTransmitErrorCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkTunnelACANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkTunnelACANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkTunnelACANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkTunnelACANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkTunnelBCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkTunnelBCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkTunnelBCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkTunnelBCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::MainMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::MainAMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::MainBMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::PeerMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::BackupMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::APIMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::COMMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::GateMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::XIMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::MaxClaimedRXCANFrames:
        case AVX3Types::DiagnosticCode::MaxClaimedTXCANFrames:
        case AVX3Types::DiagnosticCode::MaxClaimedPDUs:
        case AVX3Types::DiagnosticCode::MaxClaimedFastPacketDatablocks:
        case AVX3Types::DiagnosticCode::RejectedRXCANFrameClaims:
        case AVX3Types::DiagnosticCode::RejectedTXCANFrameClaims:
        case AVX3Types::DiagnosticCode::RejectedPDUClaims:
        case AVX3Types::DiagnosticCode::RejectedFastPacketDatablockClaims:
        case AVX3Types::DiagnosticCode::HeapMemoryFree:
        case AVX3Types::DiagnosticCode::MaxClaimedConnectedModeDatablocks:
        case AVX3Types::DiagnosticCode::RejectedConnectedModeDatablockClaims:
        case AVX3Types::DiagnosticCode::IdleThreadStackFree:
        case AVX3Types::DiagnosticCode::ProcessStackFree:
        case AVX3Types::DiagnosticCode::MainThreadStackFree:
        case AVX3Types::DiagnosticCode::CommandThreadStackFree:
        case AVX3Types::DiagnosticCode::PriorityTxMaxClaimedPDUs:
        case AVX3Types::DiagnosticCode::PriorityTxRejectedPDUClaims:
        case AVX3Types::DiagnosticCode::ACMicroBusFetchedFrames:
        case AVX3Types::DiagnosticCode::ACMicroBusSentFrames:
        case AVX3Types::DiagnosticCode::ACMicroBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::ACMicroBusUnsentFrames:
        case AVX3Types::DiagnosticCode::ACMicroBusSendQueueCount:
        case AVX3Types::DiagnosticCode::ACMicroBusSendQueueMax:
        case AVX3Types::DiagnosticCode::ACMicroLinkCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::ACMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::LocalMicroBusFetchedFrames:
        case AVX3Types::DiagnosticCode::LocalMicroBusSentFrames:
        case AVX3Types::DiagnosticCode::LocalMicroBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::LocalMicroBusUnsentFrames:
        case AVX3Types::DiagnosticCode::LocalMicroBusSendQueueCount:
        case AVX3Types::DiagnosticCode::LocalMicroBusSendQueueMax:
        case AVX3Types::DiagnosticCode::LocalMicroLinkCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::LocalMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::ExternalSerial1USARTSentByteCount:
        case AVX3Types::DiagnosticCode::ExternalSerial1USARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::ExternalSerial1USARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::ExternalSerial1USARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::ExternalSerial1USARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::ExternalSerial2USARTSentByteCount:
        case AVX3Types::DiagnosticCode::ExternalSerial2USARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::ExternalSerial2USARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::ExternalSerial2USARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::ExternalSerial2USARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::HandheldRemoteNetworkFetchedPDUs:
        case AVX3Types::DiagnosticCode::HandheldRemoteNetworkSentPDUs:
        case AVX3Types::DiagnosticCode::HandheldRemoteNetworkUnfetchedPDUs:
        case AVX3Types::DiagnosticCode::HandheldRemoteNetworkUnsentPDUs:
        case AVX3Types::DiagnosticCode::HandheldRemoteBusFetchedFrames:
        case AVX3Types::DiagnosticCode::HandheldRemoteBusSentFrames:
        case AVX3Types::DiagnosticCode::HandheldRemoteBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::HandheldRemoteBusUnsentFrames:
        case AVX3Types::DiagnosticCode::HandheldRemoteBusSendQueueCount:
        case AVX3Types::DiagnosticCode::HandheldRemoteBusSendQueueMax:
        case AVX3Types::DiagnosticCode::EthMicroBusFetchedFrames:
        case AVX3Types::DiagnosticCode::EthMicroBusSentFrames:
        case AVX3Types::DiagnosticCode::EthMicroBusUnfetchedFrames:
        case AVX3Types::DiagnosticCode::EthMicroBusUnsentFrames:
        case AVX3Types::DiagnosticCode::EthMicroBusSendQueueCount:
        case AVX3Types::DiagnosticCode::EthMicroBusSendQueueMax:
        case AVX3Types::DiagnosticCode::EthMicroLinkCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkCANReceiveErrorCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkNILReceivedFrameCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkNILSentFrameCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkNILReceiveErrorCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkNILSendErrorCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkUSARTSentByteCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkUSARTReceivedByteCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkUSARTReceiveErrorCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkUSARTReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::EthMicroLinkUSARTTransmitOverrunCount:
        case AVX3Types::DiagnosticCode::NMEA2000ACANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::NMEA2000ACANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::NMEA2000ACANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::NMEA2000ACANReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::NMEA2000ACANBusOffCount:
        case AVX3Types::DiagnosticCode::NMEA2000ACANModeChangeCount:
        case AVX3Types::DiagnosticCode::NMEA2000ACANHasFault:
        case AVX3Types::DiagnosticCode::NMEA2000ACANDeviceReceiveErrorCount:
        case AVX3Types::DiagnosticCode::NMEA2000ACANDeviceTransmitErrorCount:
        case AVX3Types::DiagnosticCode::NMEA2000BCANReceivedFrameCount:
        case AVX3Types::DiagnosticCode::NMEA2000BCANTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::NMEA2000BCANTransmitErrorCount:
        case AVX3Types::DiagnosticCode::NMEA2000BCANReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::NMEA2000BCANBusOffCount:
        case AVX3Types::DiagnosticCode::NMEA2000BCANModeChangeCount:
        case AVX3Types::DiagnosticCode::NMEA2000BCANHasFault:
        case AVX3Types::DiagnosticCode::NMEA2000BCANDeviceReceiveErrorCount:
        case AVX3Types::DiagnosticCode::NMEA2000BCANDeviceTransmitErrorCount:
        case AVX3Types::DiagnosticCode::ETHReceivedFrameCount:
        case AVX3Types::DiagnosticCode::ETHReceivedWithErrors:
        case AVX3Types::DiagnosticCode::ETHTransmittedFrameCount:
        case AVX3Types::DiagnosticCode::ETHTransmitErrorCount:
        case AVX3Types::DiagnosticCode::ETHReceiveOverrunCount:
        case AVX3Types::DiagnosticCode::ETHBusErrors:
        case AVX3Types::DiagnosticCode::ETHLinkUps:
        case AVX3Types::DiagnosticCode::ETHRemoteFaults:
        case AVX3Types::DiagnosticCode::ETHPHYCommsErrors:
        case AVX3Types::DiagnosticCode::ETHStatus:
        case AVX3Types::DiagnosticCode::ETHMACAddressHigh:
        case AVX3Types::DiagnosticCode::ETHMACAddressLow:
        case AVX3Types::DiagnosticCode::ETHAutoNegotiationAdvertismentRegister:
        case AVX3Types::DiagnosticCode::ETHAutoNegotiationLinkPartnerAbilityRegister:
        case AVX3Types::DiagnosticCode::EthernetInterfaceFetchedFrames:
        case AVX3Types::DiagnosticCode::EthernetInterfaceSentFrames:
        case AVX3Types::DiagnosticCode::EthernetInterfaceUnfetchedFrames:
        case AVX3Types::DiagnosticCode::EthernetInterfaceUnsentFrames:
        case AVX3Types::DiagnosticCode::EthernetInterfaceGatewayIPAddress:
        case AVX3Types::DiagnosticCode::EthernetInterfaceIPAddress:
        case AVX3Types::DiagnosticCode::EthernetInterfaceNetworkMask:
        case AVX3Types::DiagnosticCode::ExternalNetwork0FetchedPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetwork0SentPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetwork0UnfetchedPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetwork0UnsentPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetwork1FetchedPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetwork1SentPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetwork1UnfetchedPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetwork1UnsentPDUs:
        case AVX3Types::DiagnosticCode::ExternalNetwork0CANTermination:
        case AVX3Types::DiagnosticCode::ExternalNetwork1CANTermination:
        case AVX3Types::DiagnosticCode::ACMicroBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::APIMicroBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::BackupBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::BackupMicroBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::COMMicroBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::CrossBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::EthMicroBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::ExtensionBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::GateMicroBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::HandheldRemoteBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::LocalMicroBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::MainMicroBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::MainAMicroBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::MainBMicroBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::NMEA2000BusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel0BusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::PeerMicroTunnel1BusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::PropulsionLineBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::SystemRingBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::XIMicroBusSendQueueDiscarded:
        case AVX3Types::DiagnosticCode::ExternalNetwork0SendQueueCount:
        case AVX3Types::DiagnosticCode::ExternalNetwork0SendQueueMax:
        case AVX3Types::DiagnosticCode::ExternalNetwork0SendQueueDiscarded:
        case AVX3Types::DiagnosticCode::ExternalNetwork1SendQueueCount:
        case AVX3Types::DiagnosticCode::ExternalNetwork1SendQueueMax:
        case AVX3Types::DiagnosticCode::ExternalNetwork1SendQueueDiscarded:
        case AVX3Types::DiagnosticCode::ADC1FSD:
        case AVX3Types::DiagnosticCode::ADC1Status:
        case AVX3Types::DiagnosticCode::ADC2FSD:
        case AVX3Types::DiagnosticCode::ADC2Status:
        case AVX3Types::DiagnosticCode::ADC3FSD:
        case AVX3Types::DiagnosticCode::ADC3Status:
        case AVX3Types::DiagnosticCode::MON_SERFSD:
        case AVX3Types::DiagnosticCode::MON_SERStatus:
        case AVX3Types::DiagnosticCode::MON_NMEA2KFSD:
        case AVX3Types::DiagnosticCode::MON_NMEA2KStatus:
        case AVX3Types::DiagnosticCode::MON_STN_BUSFSD:
        case AVX3Types::DiagnosticCode::MON_STN_BUSStatus:
        case AVX3Types::DiagnosticCode::MON_EXT_BUSFSD:
        case AVX3Types::DiagnosticCode::MON_EXT_BUSStatus:
        case AVX3Types::DiagnosticCode::MagADCFSD:
        case AVX3Types::DiagnosticCode::MagADCStatus:
        case AVX3Types::DiagnosticCode::PWRStationAFSD:
        case AVX3Types::DiagnosticCode::PWRStationAStatus:
        case AVX3Types::DiagnosticCode::PWRStationBFSD:
        case AVX3Types::DiagnosticCode::PWRStationBStatus:
        case AVX3Types::DiagnosticCode::SNSFSD:
        case AVX3Types::DiagnosticCode::SNSStatus:
        case AVX3Types::DiagnosticCode::AIO_A_ADCFSD:
        case AVX3Types::DiagnosticCode::AIO_A_ADCStatus:
        case AVX3Types::DiagnosticCode::AIO_B_ADCFSD:
        case AVX3Types::DiagnosticCode::AIO_B_ADCStatus:
        case AVX3Types::DiagnosticCode::ADC1_VTSLastReadValue:
        case AVX3Types::DiagnosticCode::ADC1_VREFINTLastReadValue:
        case AVX3Types::DiagnosticCode::ADC1_VBATLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_48VLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_5VLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_48V_CLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_5V_CLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_NMEA2K_VBUS_12V_N2LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_NMEA2K_VSENSE_12V_N2LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_NMEA2K_VBUS_12V_NLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_NMEA2K_VBUS_5V_NLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_NMEA2K_TEMPLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_SER_VBUS_12V_S2LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_SER_VSENSE_12V_S2LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_SER_VBUS_12V_SLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_SER_VBUS_5V_SLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_SER_TEMPLastReadValue:
        case AVX3Types::DiagnosticCode::ADCBTN_VALastReadValue:
        case AVX3Types::DiagnosticCode::ADCBTN_TCLastReadValue:
        case AVX3Types::DiagnosticCode::ADCBTN_SKLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_5V_MBLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_5V_MHLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMAG_RLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMAG_XLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMAG_YLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_5V_MSLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_5V_MSFSDLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_STN_BUS_VBUS_48V_SM2LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_STN_BUS_VSENSE_48V_SM2LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_STN_BUS_VBUS_MON_5V_SMLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_STN_BUS_TEMPLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_EXT_BUS_VBUS_48V_E2LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_EXT_BUS_VSENSE_48V_E2LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_EXT_BUS_TEMPLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_13V6LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_12VLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_SNS_5VLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_JHPU_5VLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_FLEX_12VLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_RPM_12VLastReadValue:
        case AVX3Types::DiagnosticCode::ADCFLEX_RESLastReadValue:
        case AVX3Types::DiagnosticCode::ADCJHPU_TEMPLastReadValue:
        case AVX3Types::DiagnosticCode::ADCJHPU_LVLLastReadValue:
        case AVX3Types::DiagnosticCode::ADCBRNG_LVLLastReadValue:
        case AVX3Types::DiagnosticCode::ADCFLEX_4TO20MALastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_POS_5VLastReadValue:
        case AVX3Types::DiagnosticCode::ADCSTRLastReadValue:
        case AVX3Types::DiagnosticCode::ADCREVLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_BKLIGHTLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_24VLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_VOUTLastReadValue:
        case AVX3Types::DiagnosticCode::ADCDM_SWLastReadValue:
        case AVX3Types::DiagnosticCode::ADCBUF_RLastReadValue:
        case AVX3Types::DiagnosticCode::ADCBUF_XLastReadValue:
        case AVX3Types::DiagnosticCode::ADCBUF_YLastReadValue:
        case AVX3Types::DiagnosticCode::ADCBUF_5VCLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMAG_0LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMAG_1LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMAG_2LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_3V3_ELastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_5V_ELastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_3V3_MLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_5V_MLastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_A_MON_REFLastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_A_MON_14V7LastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_A_MON_5VLastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_A_MON_OUT_LLastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_A_MON_OUT_HLastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_A_MON_IN1LastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_A_MON_IN2LastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_B_MON_REFLastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_B_MON_14V7LastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_B_MON_5VLastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_B_MON_OUT_LLastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_B_MON_OUT_HLastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_B_MON_IN1LastReadValue:
        case AVX3Types::DiagnosticCode::ADCAIO_B_MON_IN2LastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_13V2_JLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_9V_STRLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_9V_REVLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_5V_JLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_3V3_JLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_3V3_EGLastReadValue:
        case AVX3Types::DiagnosticCode::ADCSNS_VOUTLastReadValue:
        case AVX3Types::DiagnosticCode::ADCMON_POS_PWRLastReadValue:
        case AVX3Types::DiagnosticCode::ADCPWR_STATION_A_VBUS_48V_SSLastReadValue:
        case AVX3Types::DiagnosticCode::ADCPWR_STATION_A_VSENSE_48V_SSLastReadValue:
        case AVX3Types::DiagnosticCode::ADCPWR_STATION_A_VBUS_5V_SSLastReadValue:
        case AVX3Types::DiagnosticCode::ADCPWR_STATION_A_TEMPLastReadValue:
        case AVX3Types::DiagnosticCode::ADCPWR_STATION_B_VBUS_48V_SSLastReadValue:
        case AVX3Types::DiagnosticCode::ADCPWR_STATION_B_VSENSE_48V_SSLastReadValue:
        case AVX3Types::DiagnosticCode::ADCPWR_STATION_B_VBUS_5V_SSLastReadValue:
        case AVX3Types::DiagnosticCode::ADCPWR_STATION_B_TEMPLastReadValue:
        case AVX3Types::DiagnosticCode::ADCSNS_PWR_MON_ALastReadValue:
        case AVX3Types::DiagnosticCode::ADCSNS_FILT_ALastReadValue:
        case AVX3Types::DiagnosticCode::ADCSNS_PWR_MON_BLastReadValue:
        case AVX3Types::DiagnosticCode::ADCSNS_FILT_BLastReadValue:
        case AVX3Types::DiagnosticCode::ADCSNS_PWR_MON_CLastReadValue:
        case AVX3Types::DiagnosticCode::ADCSNS_FILT_CLastReadValue:
        case AVX3Types::DiagnosticCode::ADCSNS_PWR_MON_DLastReadValue:
        case AVX3Types::DiagnosticCode::ADCSNS_FILT_DLastReadValue:
        case AVX3Types::DiagnosticCode::ADCSNS_PT100_BLastReadValue:
        case AVX3Types::DiagnosticCode::ADCSNS_PT100_ALastReadValue:
        case AVX3Types::DiagnosticCode::ADCT_P_MON_REFLastReadValue:
        case AVX3Types::DiagnosticCode::ADCT_S_MON_REFLastReadValue:
        case AVX3Types::DiagnosticCode::ElectricMachineModeFeedback:
        case AVX3Types::DiagnosticCode::BatterySOC:
        case AVX3Types::DiagnosticCode::BatteryDischargePower:
        case AVX3Types::DiagnosticCode::BatteryTemperature:
        case AVX3Types::DiagnosticCode::ElectricalSystemErrorList:
        case AVX3Types::DiagnosticCode::ElectricMachineOffModeIsAvailable:
        case AVX3Types::DiagnosticCode::ElectricMachineRPMModeIsAvailable:
        case AVX3Types::DiagnosticCode::ElectricMachinePowerModeIsAvailable:
        case AVX3Types::DiagnosticCode::ElectricMachineTorqueModeIsAvailable:
        case AVX3Types::DiagnosticCode::ElectricMachineGearboxInterlock:
        case AVX3Types::DiagnosticCode::BatteryStatus:
        case AVX3Types::DiagnosticCode::BatteryVoltage:
        case AVX3Types::DiagnosticCode::BatteryDischargeCurrent:
        case AVX3Types::DiagnosticCode::ElectricMachineInLocal:
        case AVX3Types::DiagnosticCode::ElectricMachineRPMFeedback:
        case AVX3Types::DiagnosticCode::ElectricMachinePowerFeedback:
        case AVX3Types::DiagnosticCode::ElectricMachineTorqueFeedback:
        case AVX3Types::DiagnosticCode::TimeRemainingAtCurrentDischargePower:
        case AVX3Types::DiagnosticCode::TimeToFullCharge:
        case AVX3Types::DiagnosticCode::ShoreChargingChargePower:
        case AVX3Types::DiagnosticCode::UserFacingStateOfCharge:
        case AVX3Types::DiagnosticCode::ChargeLevel:
        case AVX3Types::DiagnosticCode::InletStatusFlags:
        case AVX3Types::DiagnosticCode::DCLinkStatus:
        case AVX3Types::DiagnosticCode::SwitchboardAvailability:
        case AVX3Types::DiagnosticCode::GensetAvailability:
        case AVX3Types::DiagnosticCode::ElectricalSystemStartStopStatus:
        case AVX3Types::DiagnosticCode::ElectricalSystemPowerMode:
        case AVX3Types::DiagnosticCode::LockPermission:
        case AVX3Types::DiagnosticCode::ChargePermission:
        case AVX3Types::DiagnosticCode::InletVoltageDemand:
        case AVX3Types::DiagnosticCode::ChargeCurrentDemand:
        case AVX3Types::DiagnosticCode::TotalChargePower:
        case AVX3Types::DiagnosticCode::ChargeState:
        case AVX3Types::DiagnosticCode::PreChargeState:
        case AVX3Types::DiagnosticCode::DisconnectorState:
        case AVX3Types::DiagnosticCode::ActualInletVoltage:
        case AVX3Types::DiagnosticCode::ActualChargeCurrent:
        case AVX3Types::DiagnosticCode::InletTemperatureHighSide:
        case AVX3Types::DiagnosticCode::InletTemperatureLowSide:
        case AVX3Types::DiagnosticCode::GensetWarmUpStatus:
        case AVX3Types::DiagnosticCode::EnergyStorageSystemHasFault:
        case AVX3Types::DiagnosticCode::ShoreChargingState:
        case AVX3Types::DiagnosticCode::ElectricMachinePowerLimitIsActive:
        case AVX3Types::DiagnosticCode::ShoreChargingPlugLockCount:
        case AVX3Types::DiagnosticCode::SetpointErrorSurge:
        case AVX3Types::DiagnosticCode::SetpointErrorSway:
        case AVX3Types::DiagnosticCode::SetpointErrorYaw:
        case AVX3Types::DiagnosticCode::SetpointDeltaYaw:
        case AVX3Types::DiagnosticCode::SetpointType:
        case AVX3Types::DiagnosticCode::PositionFixStatus:
        case AVX3Types::DiagnosticCode::SatelliteCount:
        case AVX3Types::DiagnosticCode::HDOP:
        case AVX3Types::DiagnosticCode::HeadingMode:
        case AVX3Types::DiagnosticCode::ControlInputAllocationMethod:
        case AVX3Types::DiagnosticCode::SwayAllocationMethod:
        case AVX3Types::DiagnosticCode::BackupOnOff:
        case AVX3Types::DiagnosticCode::BackupGearboxInput:
        case AVX3Types::DiagnosticCode::BackupRPMIncrement:
        case AVX3Types::DiagnosticCode::BackupRPMDecrement:
        case AVX3Types::DiagnosticCode::BackupSteeringIncrement:
        case AVX3Types::DiagnosticCode::BackupSteeringDecrement:
        case AVX3Types::DiagnosticCode::BackupReverseIncrement:
        case AVX3Types::DiagnosticCode::BackupReverseDecrement:
        case AVX3Types::DiagnosticCode::FiFiOnOff:
        case AVX3Types::DiagnosticCode::FiFiThrottleIdleInput:
        case AVX3Types::DiagnosticCode::FiFiThrottleInput:
        case AVX3Types::DiagnosticCode::TakeControlInput:
        case AVX3Types::DiagnosticCode::SteeringInput:
        case AVX3Types::DiagnosticCode::DEPRECATEDSteeringJoystickInput:
        case AVX3Types::DiagnosticCode::ThrottleInput:
        case AVX3Types::DiagnosticCode::ReverseInput:
        case AVX3Types::DiagnosticCode::CombinedInput:
        case AVX3Types::DiagnosticCode::MixedInput:
        case AVX3Types::DiagnosticCode::JetSteeringFeedback:
        case AVX3Types::DiagnosticCode::JetReverseFeedback:
        case AVX3Types::DiagnosticCode::JetShaftSpeed:
        case AVX3Types::DiagnosticCode::HydraulicOilLevel:
        case AVX3Types::DiagnosticCode::HydraulicOilPressure:
        case AVX3Types::DiagnosticCode::HydraulicOilTemperature:
        case AVX3Types::DiagnosticCode::HydraulicOilLevelOK:
        case AVX3Types::DiagnosticCode::HydraulicOilPressureOK:
        case AVX3Types::DiagnosticCode::HydraulicOilTemperatureOK:
        case AVX3Types::DiagnosticCode::BearingOilLevel:
        case AVX3Types::DiagnosticCode::BearingOilPressure:
        case AVX3Types::DiagnosticCode::BearingOilTemperature:
        case AVX3Types::DiagnosticCode::BearingOilLevelOK:
        case AVX3Types::DiagnosticCode::BearingOilPressureOK:
        case AVX3Types::DiagnosticCode::BearingOilTemperatureOK:
        case AVX3Types::DiagnosticCode::OpenLoopSteeringFeedback:
        case AVX3Types::DiagnosticCode::OpenLoopReverseFeedback:
        case AVX3Types::DiagnosticCode::LinearJetSteeringFeedback:
        case AVX3Types::DiagnosticCode::LinearJetReverseFeedback:
        case AVX3Types::DiagnosticCode::SteeringClosedLoopControlIsOK:
        case AVX3Types::DiagnosticCode::ReverseClosedLoopControlIsOK:
        case AVX3Types::DiagnosticCode::ReservedForFirstNTUSourceDiagnostic:
        case AVX3Types::DiagnosticCode::BackupSteeringIncDecDemand:
        case AVX3Types::DiagnosticCode::BackupReverseIncDecDemand:
        case AVX3Types::DiagnosticCode::BackupThrottleIncDecDemand:
        case AVX3Types::DiagnosticCode::BackupGearboxDemand:
        case AVX3Types::DiagnosticCode::RequestingBackup:
        case AVX3Types::DiagnosticCode::SteeringOutput:
        case AVX3Types::DiagnosticCode::ApplySteeringRamp:
        case AVX3Types::DiagnosticCode::ReverseOutput:
        case AVX3Types::DiagnosticCode::ApplyReverseRamp:
        case AVX3Types::DiagnosticCode::PhysicalGearboxOutput:
        case AVX3Types::DiagnosticCode::ThrottleOutput:
        case AVX3Types::DiagnosticCode::ApplyThrottleRamp:
        case AVX3Types::DiagnosticCode::PropulsionLineMode:
        case AVX3Types::DiagnosticCode::EmergencyDisengageActive:
        case AVX3Types::DiagnosticCode::ControlGearboxFeedback:
        case AVX3Types::DiagnosticCode::ControlSteeringFeedback:
        case AVX3Types::DiagnosticCode::ControlReverseFeedback:
        case AVX3Types::DiagnosticCode::ControlThrottleFeedback:
        case AVX3Types::DiagnosticCode::ControlGearShiftInhibited:
        case AVX3Types::DiagnosticCode::ControlForcedNeutral:
        case AVX3Types::DiagnosticCode::DEPRECATEDIndicationGearboxFeedback:
        case AVX3Types::DiagnosticCode::IndicationSteeringFeedback:
        case AVX3Types::DiagnosticCode::IndicationReverseFeedback:
        case AVX3Types::DiagnosticCode::IndicationShaftSpeedFeedback:
        case AVX3Types::DiagnosticCode::SupplyAVoltage:
        case AVX3Types::DiagnosticCode::SupplyBVoltage:
        case AVX3Types::DiagnosticCode::PropulsionLineErrorList:
        case AVX3Types::DiagnosticCode::BackupErrorList:
        case AVX3Types::DiagnosticCode::DEPRECATEDGearboxFeedback:
        case AVX3Types::DiagnosticCode::ControlStationSharedGearboxInput:
        case AVX3Types::DiagnosticCode::SupplyAStatus:
        case AVX3Types::DiagnosticCode::SupplyBStatus:
        case AVX3Types::DiagnosticCode::ControlXFeedback:
        case AVX3Types::DiagnosticCode::ControlYFeedback:
        case AVX3Types::DiagnosticCode::SteeringIncDecOutput:
        case AVX3Types::DiagnosticCode::ReverseIncDecOutput:
        case AVX3Types::DiagnosticCode::ForceOpenLoop:
        case AVX3Types::DiagnosticCode::IndicationOpenLoopSteeringFeedback:
        case AVX3Types::DiagnosticCode::IndicationOpenLoopReverseFeedback:
        case AVX3Types::DiagnosticCode::BackupThrottleIncrementDemand:
        case AVX3Types::DiagnosticCode::BackupThrottleDecrementDemand:
        case AVX3Types::DiagnosticCode::LocalThrottleIncrementDemand:
        case AVX3Types::DiagnosticCode::LocalThrottleDecrementDemand:
        case AVX3Types::DiagnosticCode::ThrottleIncrementOutput:
        case AVX3Types::DiagnosticCode::ThrottleDecrementOutput:
        case AVX3Types::DiagnosticCode::InterlocksOverridden:
        case AVX3Types::DiagnosticCode::HydraulicPowerIsPresent:
        case AVX3Types::DiagnosticCode::JetSetupInProgress:
        case AVX3Types::DiagnosticCode::RemoteGearboxControlAvailable:
        case AVX3Types::DiagnosticCode::BackupGearboxControlAvailable:
        case AVX3Types::DiagnosticCode::LocalGearboxControlAvailable:
        case AVX3Types::DiagnosticCode::PropulsionLinePowerMode:
        case AVX3Types::DiagnosticCode::ElectricMachineModeOutput:
        case AVX3Types::DiagnosticCode::ElectricMachineRPMOutput:
        case AVX3Types::DiagnosticCode::ElectricMachinePowerOutput:
        case AVX3Types::DiagnosticCode::ElectricMachineTorqueOutput:
        case AVX3Types::DiagnosticCode::IndicationElectricThrottleContributionFeedback:
        case AVX3Types::DiagnosticCode::HybridElectricOutputIsAvailable:
        case AVX3Types::DiagnosticCode::HybridBoostOutputIsAvailable:
        case AVX3Types::DiagnosticCode::HybridDieselOutputIsAvailable:
        case AVX3Types::DiagnosticCode::HybridGenerationOutputIsAvailable:
        case AVX3Types::DiagnosticCode::PropulsionLinePowerModeIsLocked:
        case AVX3Types::DiagnosticCode::PropulsionLineRPM:
        case AVX3Types::DiagnosticCode::EngineState:
        case AVX3Types::DiagnosticCode::EngineStartIsAllowed:
        case AVX3Types::DiagnosticCode::ShiftInhibitPinState:
        case AVX3Types::DiagnosticCode::ShiftIsInhibited:
        case AVX3Types::DiagnosticCode::ShaftEngagementOutput:
        case AVX3Types::DiagnosticCode::ControlShaftEngagementFeedback:
        case AVX3Types::DiagnosticCode::LinearSteeringOutput:
        case AVX3Types::DiagnosticCode::LinearReverseOutput:
        case AVX3Types::DiagnosticCode::ForceOpenLoopSteeringInBackup:
        case AVX3Types::DiagnosticCode::ForceOpenLoopReverseInBackup:
        case AVX3Types::DiagnosticCode::ZeroThrustElectricStopIsActive:
        case AVX3Types::DiagnosticCode::UpcomingPropulsionLineEvent:
        case AVX3Types::DiagnosticCode::UpcomingPropulsionLineEventCountdown:
        case AVX3Types::DiagnosticCode::AuxiliaryClutchOutput:
        case AVX3Types::DiagnosticCode::DEPRECATEDRemoteGearboxControlStatus:
        case AVX3Types::DiagnosticCode::PropulsionLineIndicationIsEnabled:
        case AVX3Types::DiagnosticCode::VectorRampIsAtPosition:
        case AVX3Types::DiagnosticCode::KeySwitchState:
        case AVX3Types::DiagnosticCode::LinearThrottleOutput:
        case AVX3Types::DiagnosticCode::ExtendedDigitalOutputState:
        case AVX3Types::DiagnosticCode::ExtendedRelayOutputState:
        case AVX3Types::DiagnosticCode::ExtendedAnalogOutput:
        case AVX3Types::DiagnosticCode::GearboxHighRatioOutput:
        case AVX3Types::DiagnosticCode::GearboxHighRatioIsEngaged:
        case AVX3Types::DiagnosticCode::FiFiState:
        case AVX3Types::DiagnosticCode::FiFiRequestDenied:
        case AVX3Types::DiagnosticCode::ExternalFiFiRequestInput:
        case AVX3Types::DiagnosticCode::FFSClutchEngaged:
        case AVX3Types::DiagnosticCode::RequestingPumpStationMode:
        case AVX3Types::DiagnosticCode::PumpStationThrottleDemand:
        case AVX3Types::DiagnosticCode::DPInControlPriority:
        case AVX3Types::DiagnosticCode::DPControlAzimuthFeedback:
        case AVX3Types::DiagnosticCode::DPControlMagnitudeFeedback:
        case AVX3Types::DiagnosticCode::DPIsAvailable:
        case AVX3Types::DiagnosticCode::DPIsOverridden:
        case AVX3Types::DiagnosticCode::DPxIsAllowedFlags:
        case AVX3Types::DiagnosticCode::DPControlAvailableOutputIsOn:
        case AVX3Types::DiagnosticCode::DPControlReadyOutputIsOn:
        case AVX3Types::DiagnosticCode::DPControlAllowedOutputIsOn:
        case AVX3Types::DiagnosticCode::EmergencyDisengageIsInProgress:
        case AVX3Types::DiagnosticCode::ShaftBrakeStatus:
        case AVX3Types::DiagnosticCode::JetShaftSpeedOutput:
        case AVX3Types::DiagnosticCode::NextMode:
        case AVX3Types::DiagnosticCode::NextDirectPropulsionPriority:
        case AVX3Types::DiagnosticCode::RemoteGearboxControlStatus:
        case AVX3Types::DiagnosticCode::PropulsionPowerLimitIsActive:
        case AVX3Types::DiagnosticCode::JetOperatingTime:
        case AVX3Types::DiagnosticCode::NavigationUpInput:
        case AVX3Types::DiagnosticCode::NavigationSelectInput:
        case AVX3Types::DiagnosticCode::NavigationDownInput:
        case AVX3Types::DiagnosticCode::OperatingPositionGearboxInput:
        case AVX3Types::DiagnosticCode::SoftButtonInput:
        case AVX3Types::DiagnosticCode::IlluminationInput:
        case AVX3Types::DiagnosticCode::AlarmAcknowledgementOrSilenceInput:
        case AVX3Types::DiagnosticCode::NavigationUpAvailability:
        case AVX3Types::DiagnosticCode::NavigationDownAvailability:
        case AVX3Types::DiagnosticCode::NavigationSelectAvailability:
        case AVX3Types::DiagnosticCode::SoftButtonAvailability:
        case AVX3Types::DiagnosticCode::IndicatedNotification:
        case AVX3Types::DiagnosticCode::NotificationSequenceNumber:
        case AVX3Types::DiagnosticCode::AlarmAcknowledgement:
        case AVX3Types::DiagnosticCode::WifiAccessPoint:
        case AVX3Types::DiagnosticCode::AutopilotActivated:
        case AVX3Types::DiagnosticCode::AutopilotSteeringInput:
        case AVX3Types::DiagnosticCode::HybridAutomaticInput:
        case AVX3Types::DiagnosticCode::HybridElectricInput:
        case AVX3Types::DiagnosticCode::HybridBoostInput:
        case AVX3Types::DiagnosticCode::HybridDieselInput:
        case AVX3Types::DiagnosticCode::HybridGenerationInput:
        case AVX3Types::DiagnosticCode::ClearElectricalSystemFaultsSequence:
        case AVX3Types::DiagnosticCode::RemoteBackupOnOffPort:
        case AVX3Types::DiagnosticCode::RemoteBackupOnOffStarboard:
        case AVX3Types::DiagnosticCode::RemoteBackupOnOffAll:
        case AVX3Types::DiagnosticCode::RemoteBackupZeroSpeed:
        case AVX3Types::DiagnosticCode::RemoteBackupIdle:
        case AVX3Types::DiagnosticCode::RemoteBackupRPMIncrement:
        case AVX3Types::DiagnosticCode::RemoteBackupRPMDecrement:
        case AVX3Types::DiagnosticCode::RemoteBackupSteeringIncrement:
        case AVX3Types::DiagnosticCode::RemoteBackupSteeringDecrement:
        case AVX3Types::DiagnosticCode::RemoteBackupReverseIncrement:
        case AVX3Types::DiagnosticCode::RemoteBackupReverseDecrement:
        case AVX3Types::DiagnosticCode::ClearElectricalSystemFaultsInput1:
        case AVX3Types::DiagnosticCode::ClearElectricalSystemFaultsInput2:
        case AVX3Types::DiagnosticCode::IndicatedNotificationSubCode:
        case AVX3Types::DiagnosticCode::SeriesHybridGensetNominalInput:
        case AVX3Types::DiagnosticCode::SeriesHybridGensetMaximumInput:
        case AVX3Types::DiagnosticCode::ShoreChargingStartInput:
        case AVX3Types::DiagnosticCode::ShoreChargingStopInput:
        case AVX3Types::DiagnosticCode::ElectricalSystemStopInput1:
        case AVX3Types::DiagnosticCode::ElectricalSystemStopInput2:
        case AVX3Types::DiagnosticCode::ElectricalSystemSwitchboardStartInput1:
        case AVX3Types::DiagnosticCode::ElectricalSystemSwitchboardStartInput2:
        case AVX3Types::DiagnosticCode::ElectricalSystemGensetStartInput1:
        case AVX3Types::DiagnosticCode::ElectricalSystemGensetStartInput2:
        case AVX3Types::DiagnosticCode::VesselExtendedDigitalInputState:
        case AVX3Types::DiagnosticCode::BeginGensetWarmUpInput1:
        case AVX3Types::DiagnosticCode::BeginGensetWarmUpInput2:
        case AVX3Types::DiagnosticCode::CancelGensetWarmUpInput1:
        case AVX3Types::DiagnosticCode::CancelGensetWarmUpInput2:
        case AVX3Types::DiagnosticCode::RemoteBackupPortGearboxControl:
        case AVX3Types::DiagnosticCode::RemoteBackupCentreGearboxControl:
        case AVX3Types::DiagnosticCode::RemoteBackupStarboardGearboxControl:
        case AVX3Types::DiagnosticCode::RemoteSteeringDemand:
        case AVX3Types::DiagnosticCode::RemoteReverseDemand:
        case AVX3Types::DiagnosticCode::RemoteGearboxDemand:
        case AVX3Types::DiagnosticCode::RemoteThrottleDemand:
        case AVX3Types::DiagnosticCode::RemoteApplySteeringRamp:
        case AVX3Types::DiagnosticCode::RemoteApplyReverseRamp:
        case AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp:
        case AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive:
        case AVX3Types::DiagnosticCode::SyncCount:
        case AVX3Types::DiagnosticCode::AlarmPresent:
        case AVX3Types::DiagnosticCode::WarningPresent:
        case AVX3Types::DiagnosticCode::CautionPresent:
        case AVX3Types::DiagnosticCode::InControlSetContext:
        case AVX3Types::DiagnosticCode::TakeControlAvailable:
        case AVX3Types::DiagnosticCode::AreaIlluminationLevel:
        case AVX3Types::DiagnosticCode::ErrorList:
        case AVX3Types::DiagnosticCode::NotificationList:
        case AVX3Types::DiagnosticCode::AutopilotState:
        case AVX3Types::DiagnosticCode::AutopilotSteeringFeedback:
        case AVX3Types::DiagnosticCode::ControlMode:
        case AVX3Types::DiagnosticCode::ControlAction:
        case AVX3Types::DiagnosticCode::ControlMethod:
        case AVX3Types::DiagnosticCode::RemoteXDemand:
        case AVX3Types::DiagnosticCode::RemoteYDemand:
        case AVX3Types::DiagnosticCode::ThrustScalingFactor:
        case AVX3Types::DiagnosticCode::Gain:
        case AVX3Types::DiagnosticCode::RemoteMinimumThrottleDemand:
        case AVX3Types::DiagnosticCode::ControlTransferLocked:
        case AVX3Types::DiagnosticCode::StationKeepingIsAvailable:
        case AVX3Types::DiagnosticCode::VirtualAnchorIsAvailable:
        case AVX3Types::DiagnosticCode::RegistrationStatus:
        case AVX3Types::DiagnosticCode::RemoteSteeringInput:
        case AVX3Types::DiagnosticCode::ControlInputAtZeroSpeedPosition:
        case AVX3Types::DiagnosticCode::PowerMode:
        case AVX3Types::DiagnosticCode::InHybridAutomatic:
        case AVX3Types::DiagnosticCode::HybridAutomaticIsAvailable:
        case AVX3Types::DiagnosticCode::HybridElectricIsAvailable:
        case AVX3Types::DiagnosticCode::HybridBoostIsAvailable:
        case AVX3Types::DiagnosticCode::HybridDieselIsAvailable:
        case AVX3Types::DiagnosticCode::HybridGenerationIsAvailable:
        case AVX3Types::DiagnosticCode::RemoteBackupSteeringInOpenLoop:
        case AVX3Types::DiagnosticCode::RemoteBackupReverseInOpenLoop:
        case AVX3Types::DiagnosticCode::HeadingAndVelocityIsAvailable:
        case AVX3Types::DiagnosticCode::PropulsionLinesAreAvailable:
        case AVX3Types::DiagnosticCode::VesselIndicationIsEnabled:
        case AVX3Types::DiagnosticCode::NightVisionModeIsAvailable:
        case AVX3Types::DiagnosticCode::RemoteApplyVectorRamp:
        case AVX3Types::DiagnosticCode::BackupSteeringDemand:
        case AVX3Types::DiagnosticCode::BackupReverseDemand:
        case AVX3Types::DiagnosticCode::BackupThrottleDemand:
        case AVX3Types::DiagnosticCode::RemoteBackupApplySteeringRamp:
        case AVX3Types::DiagnosticCode::RemoteBackupApplyReverseRamp:
        case AVX3Types::DiagnosticCode::RemoteBackupApplyThrottleRamp:
        case AVX3Types::DiagnosticCode::BowThrustIsAllocatable:
        case AVX3Types::DiagnosticCode::RemoteMaximumThrottle:
        case AVX3Types::DiagnosticCode::SurgeAheadEnvelopeScalingFactor:
        case AVX3Types::DiagnosticCode::SurgeAsternEnvelopeScalingFactor:
        case AVX3Types::DiagnosticCode::SwayEnvelopeScalingFactor:
        case AVX3Types::DiagnosticCode::YawEnvelopeScalingFactor:
        case AVX3Types::DiagnosticCode::FiFiAllowed:
        case AVX3Types::DiagnosticCode::RequestingFiFi:
        case AVX3Types::DiagnosticCode::FiFiControlSetThrottleDemand:
        case AVX3Types::DiagnosticCode::AutomaticShaftEngagementEnabled:
        case AVX3Types::DiagnosticCode::ExtendedDigitalInputState:
        case AVX3Types::DiagnosticCode::ExtendedAnalogInput:
        case AVX3Types::DiagnosticCode::DPControlEnableInput:
        case AVX3Types::DiagnosticCode::DPControlAzimuthDemand:
        case AVX3Types::DiagnosticCode::DPControlMagnitudeDemand:
        case AVX3Types::DiagnosticCode::DigitalInput1:
        case AVX3Types::DiagnosticCode::DigitalInput2:
        case AVX3Types::DiagnosticCode::DigitalInput3:
        case AVX3Types::DiagnosticCode::DigitalInput4:
        case AVX3Types::DiagnosticCode::DigitalInput5:
        case AVX3Types::DiagnosticCode::DigitalInput6:
        case AVX3Types::DiagnosticCode::DigitalInput7:
        case AVX3Types::DiagnosticCode::DigitalInput8:
        case AVX3Types::DiagnosticCode::DigitalInput9:
        case AVX3Types::DiagnosticCode::DigitalInput10:
        case AVX3Types::DiagnosticCode::DigitalOutput1:
        case AVX3Types::DiagnosticCode::DigitalOutput2:
        case AVX3Types::DiagnosticCode::DigitalOutput3:
        case AVX3Types::DiagnosticCode::DigitalOutput4:
        case AVX3Types::DiagnosticCode::DigitalOutput5:
        case AVX3Types::DiagnosticCode::DigitalOutput6:
        case AVX3Types::DiagnosticCode::DigitalOutput7:
        case AVX3Types::DiagnosticCode::DigitalOutput8:
        case AVX3Types::DiagnosticCode::DigitalOutput9:
        case AVX3Types::DiagnosticCode::DigitalOutput10:
        case AVX3Types::DiagnosticCode::AnalogInput1:
        case AVX3Types::DiagnosticCode::AnalogInput2:
        case AVX3Types::DiagnosticCode::AnalogInput3:
        case AVX3Types::DiagnosticCode::AnalogInput4:
        case AVX3Types::DiagnosticCode::AnalogOutput1:
        case AVX3Types::DiagnosticCode::AnalogOutput2:
        case AVX3Types::DiagnosticCode::Relay1:
        case AVX3Types::DiagnosticCode::Relay2:
        case AVX3Types::DiagnosticCode::BatteryDischargeIsAllowed:
        case AVX3Types::DiagnosticCode::GensetContributionDemand:
        case AVX3Types::DiagnosticCode::ShoreChargingStartIsAvailable:
        case AVX3Types::DiagnosticCode::ShoreChargingStopIsAvailable:
        case AVX3Types::DiagnosticCode::ElectricalSystemResetComponent:
        case AVX3Types::DiagnosticCode::ElectricalSystemResetScope:
        case AVX3Types::DiagnosticCode::ElectricalSystemResetInstance:
        case AVX3Types::DiagnosticCode::ElectricalSystemResetSystemInstance:
        case AVX3Types::DiagnosticCode::ElectricalSystemResetSubSystemInstance:
        case AVX3Types::DiagnosticCode::ShoreChargingInletLockIsAllowed:
        case AVX3Types::DiagnosticCode::ElectricalSystemOperation:
        case AVX3Types::DiagnosticCode::ElectricalSystemOperationComponent:
        case AVX3Types::DiagnosticCode::ElectricalSystemOperationScope:
        case AVX3Types::DiagnosticCode::ElectricalSystemOperationInstance:
        case AVX3Types::DiagnosticCode::ElectricalSystemOperationSystemInstance:
        case AVX3Types::DiagnosticCode::ElectricalSystemOperationSubSystemInstance:
        case AVX3Types::DiagnosticCode::ElectricalSystemStopIsAvailable1:
        case AVX3Types::DiagnosticCode::ElectricalSystemStopIsAvailable2:
        case AVX3Types::DiagnosticCode::ElectricalSystemSwitchboardStartIsAvailable1:
        case AVX3Types::DiagnosticCode::ElectricalSystemSwitchboardStartIsAvailable2:
        case AVX3Types::DiagnosticCode::ElectricalSystemGensetStartIsAvailable1:
        case AVX3Types::DiagnosticCode::ElectricalSystemGensetStartIsAvailable2:
        case AVX3Types::DiagnosticCode::BeginGensetWarmUpIsAvailable1:
        case AVX3Types::DiagnosticCode::BeginGensetWarmUpIsAvailable2:
        case AVX3Types::DiagnosticCode::CancelGensetWarmUpIsAvailable1:
        case AVX3Types::DiagnosticCode::CancelGensetWarmUpIsAvailable2:
        case AVX3Types::DiagnosticCode::RemoteBackupGearboxDemand:
        case AVX3Types::DiagnosticCode::VectoredControlIsAvailable:
        case AVX3Types::DiagnosticCode::ReservedForFirstXIUSourceDiagnostic:
        case AVX3Types::DiagnosticCode::SurgeInput:
        case AVX3Types::DiagnosticCode::SwayInput:
        case AVX3Types::DiagnosticCode::YawInput:
        case AVX3Types::DiagnosticCode::VirtualAnchorInput:
        case AVX3Types::DiagnosticCode::StationKeepingInput:
        case AVX3Types::DiagnosticCode::HoldInput:
        case AVX3Types::DiagnosticCode::GainDecrementInput:
        case AVX3Types::DiagnosticCode::GainIncrementInput:
        case AVX3Types::DiagnosticCode::SurgeInputAtMaximum:
        case AVX3Types::DiagnosticCode::SwayInputAtMaximum:
        case AVX3Types::DiagnosticCode::YawInputAtMaximum:
        case AVX3Types::DiagnosticCode::LocalSteeringIncDecDemand:
        case AVX3Types::DiagnosticCode::LocalReverseIncDecDemand:
        case AVX3Types::DiagnosticCode::LocalThrottleIncDecDemand:
        case AVX3Types::DiagnosticCode::LocalGearboxDemand:
        case AVX3Types::DiagnosticCode::RequestingLocal:
        case AVX3Types::DiagnosticCode::IdleAdjustmentOverride:
        case AVX3Types::DiagnosticCode::ThreeAxisGainOverride:
        case AVX3Types::DiagnosticCode::AutopilotIsAllowedOverride:
        case AVX3Types::DiagnosticCode::HeadingInput:
        case AVX3Types::DiagnosticCode::VelocityInput:
        case AVX3Types::DiagnosticCode::SurgeThrustInput:
        case AVX3Types::DiagnosticCode::YawThrustInput:
        case AVX3Types::DiagnosticCode::RateOfTurnLimitInput:
        case AVX3Types::DiagnosticCode::ControlModeInput:
        case AVX3Types::DiagnosticCode::ExternalHybridPowerModeOutput:
        case AVX3Types::DiagnosticCode::ExternalHybridPowerModeSequenceOutput:
        case AVX3Types::DiagnosticCode::ExternalHybridThrottleOutput:
        case AVX3Types::DiagnosticCode::ExternalHybridPowerModeFeedback:
        case AVX3Types::DiagnosticCode::ExternalHybridDieselModeAvailable:
        case AVX3Types::DiagnosticCode::ExternalHybridElectricModeAvailable:
        case AVX3Types::DiagnosticCode::ExternalHybridBoostModeAvailable:
        case AVX3Types::DiagnosticCode::ExternalHybridGenerationModeAvailable:
        case AVX3Types::DiagnosticCode::ExternalHybridPropulsionLineRPMFeedback:
        case AVX3Types::DiagnosticCode::ExternalHybridThrottleLimit:
        case AVX3Types::DiagnosticCode::ExternalHybridThrottleAttenuation:
        case AVX3Types::DiagnosticCode::AssociatedAlarmAcknowledgementOrSilenceInput:
        case AVX3Types::DiagnosticCode::BowThrusterThrustXDemand:
        case AVX3Types::DiagnosticCode::BowThrusterThrustYDemand:
        case AVX3Types::DiagnosticCode::BowThrusterActivateDemand:
        case AVX3Types::DiagnosticCode::MainTaskRunTime:
        case AVX3Types::DiagnosticCode::CommandTaskRunTime:
        case AVX3Types::DiagnosticCode::AssertionLine:
        case AVX3Types::DiagnosticCode::LastResetType:
        case AVX3Types::DiagnosticCode::AssertionReference:
        case AVX3Types::DiagnosticCode::PowerExternal5V:
        case AVX3Types::DiagnosticCode::PowerInput48V:
        case AVX3Types::DiagnosticCode::PowerInputA24V:
        case AVX3Types::DiagnosticCode::PowerInputB24V:
        case AVX3Types::DiagnosticCode::PowerInputCrossBus48V:
        case AVX3Types::DiagnosticCode::PowerInternal3V3:
        case AVX3Types::DiagnosticCode::PowerInternal3V3M:
        case AVX3Types::DiagnosticCode::PowerInternal5V:
        case AVX3Types::DiagnosticCode::PowerInternal5VA:
        case AVX3Types::DiagnosticCode::PowerInternal5VB:
        case AVX3Types::DiagnosticCode::PowerInternal5VIA:
        case AVX3Types::DiagnosticCode::PowerInternal5VIB:
        case AVX3Types::DiagnosticCode::PowerInternal5VM:
        case AVX3Types::DiagnosticCode::PowerInternal5VS:
        case AVX3Types::DiagnosticCode::PowerInternal5VX:
        case AVX3Types::DiagnosticCode::PowerInternal12V:
        case AVX3Types::DiagnosticCode::PowerInternal13V6:
        case AVX3Types::DiagnosticCode::PowerInternalSystemRingBus5V:
        case AVX3Types::DiagnosticCode::PowerOutputBackupBus48V:
        case AVX3Types::DiagnosticCode::PowerOutputCrossBus48V:
        case AVX3Types::DiagnosticCode::PowerOutputExtensionBus48V:
        case AVX3Types::DiagnosticCode::PowerOutputFlex12V:
        case AVX3Types::DiagnosticCode::PowerOutputGearboxExternal24V:
        case AVX3Types::DiagnosticCode::PowerOutputGearboxInternal24V:
        case AVX3Types::DiagnosticCode::PowerOutputJHPU5V:
        case AVX3Types::DiagnosticCode::PowerOutputPosition5V:
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusA24V:
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusB24V:
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusA48V:
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusB48V:
        case AVX3Types::DiagnosticCode::PowerOutputRPM12V:
        case AVX3Types::DiagnosticCode::PowerOutputSensor5V:
        case AVX3Types::DiagnosticCode::PowerOutputSystemRingBus24V:
        case AVX3Types::DiagnosticCode::PowerOutputSystemRingBus48V:
        case AVX3Types::DiagnosticCode::PowerInternal5VSensor:
        case AVX3Types::DiagnosticCode::PowerInternal5VHandle:
        case AVX3Types::DiagnosticCode::PowerInternal5VBase:
        case AVX3Types::DiagnosticCode::PowerExternalCAN12V:
        case AVX3Types::DiagnosticCode::PowerExternalCAN12VI:
        case AVX3Types::DiagnosticCode::PowerExternalCAN5V:
        case AVX3Types::DiagnosticCode::PowerExternalSerial12V:
        case AVX3Types::DiagnosticCode::PowerExternalSerial12VI:
        case AVX3Types::DiagnosticCode::PowerExternalSerial5V:
        case AVX3Types::DiagnosticCode::PowerBacklight20V:
        case AVX3Types::DiagnosticCode::PowerInput24V:
        case AVX3Types::DiagnosticCode::PowerCommonThrottle3V3:
        case AVX3Types::DiagnosticCode::PowerGearboxControl5V:
        case AVX3Types::DiagnosticCode::PowerGearboxControl3V3:
        case AVX3Types::DiagnosticCode::PowerGearboxInputDrive3V8:
        case AVX3Types::DiagnosticCode::PowerGearboxInputNeutral3V8:
        case AVX3Types::DiagnosticCode::PowerGearboxInputBackflush3V8:
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusA5V:
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusB5V:
        case AVX3Types::DiagnosticCode::PowerInputA24VRaw:
        case AVX3Types::DiagnosticCode::PowerInputA3V8:
        case AVX3Types::DiagnosticCode::PowerInputB24VRaw:
        case AVX3Types::DiagnosticCode::PowerInputB3V8:
        case AVX3Types::DiagnosticCode::PowerBacklight24V:
        case AVX3Types::DiagnosticCode::MicroprocessorTemperature:
        case AVX3Types::DiagnosticCode::PowerInputAV:
        case AVX3Types::DiagnosticCode::PowerInputBV:
        case AVX3Types::DiagnosticCode::PowerInternal24V:
        case AVX3Types::DiagnosticCode::PowerInternal3V3E:
        case AVX3Types::DiagnosticCode::PowerOutputSensorA:
        case AVX3Types::DiagnosticCode::PowerOutputSensorB:
        case AVX3Types::DiagnosticCode::PowerOutputSensorC:
        case AVX3Types::DiagnosticCode::PowerOutputSensorD:
        case AVX3Types::DiagnosticCode::PowerStationA48V:
        case AVX3Types::DiagnosticCode::PowerStationB48V:
        case AVX3Types::DiagnosticCode::PowerPosition:
        case AVX3Types::DiagnosticCode::PowerSteering9V:
        case AVX3Types::DiagnosticCode::PowerReverse9V:
        case AVX3Types::DiagnosticCode::PowerPrimaryThrottleRef:
        case AVX3Types::DiagnosticCode::PowerSecondaryThrottleRef:
        case AVX3Types::DiagnosticCode::PowerAnalogue5VA:
        case AVX3Types::DiagnosticCode::PowerAnalogue14V7A:
        case AVX3Types::DiagnosticCode::PowerAnalogueVREFA:
        case AVX3Types::DiagnosticCode::PowerAnalogue5VB:
        case AVX3Types::DiagnosticCode::PowerAnalogue14V7B:
        case AVX3Types::DiagnosticCode::PowerAnalogueVREFB:
        case AVX3Types::DiagnosticCode::FileSaveTime:
        case AVX3Types::DiagnosticCode::NodeRecordContent:
        case AVX3Types::DiagnosticCode::CANTermination:
        case AVX3Types::DiagnosticCode::ConfigurableFaultStatusRegister:
        case AVX3Types::DiagnosticCode::MainJobSlowestRunTime:
        case AVX3Types::DiagnosticCode::MainJobSlowestDescription:
        case AVX3Types::DiagnosticCode::CommandJobSlowestRunTime:
        case AVX3Types::DiagnosticCode::CommandJobSlowestDescription:
        case AVX3Types::DiagnosticCode::PerformanceMonitor0Description:
        case AVX3Types::DiagnosticCode::PerformanceMonitor0:
        case AVX3Types::DiagnosticCode::PerformanceMonitor1Description:
        case AVX3Types::DiagnosticCode::PerformanceMonitor1:
        case AVX3Types::DiagnosticCode::PerformanceMonitor2Description:
        case AVX3Types::DiagnosticCode::PerformanceMonitor2:
        case AVX3Types::DiagnosticCode::PerformanceMonitor3Description:
        case AVX3Types::DiagnosticCode::PerformanceMonitor3:
        case AVX3Types::DiagnosticCode::PerformanceMonitor4Description:
        case AVX3Types::DiagnosticCode::PerformanceMonitor4:
        case AVX3Types::DiagnosticCode::PerformanceMonitor5Description:
        case AVX3Types::DiagnosticCode::PerformanceMonitor5:
        case AVX3Types::DiagnosticCode::PerformanceMonitor6Description:
        case AVX3Types::DiagnosticCode::PerformanceMonitor6:
        case AVX3Types::DiagnosticCode::PerformanceMonitor7Description:
        case AVX3Types::DiagnosticCode::PerformanceMonitor7:
        case AVX3Types::DiagnosticCode::PerformanceMonitor8Description:
        case AVX3Types::DiagnosticCode::PerformanceMonitor8:
        case AVX3Types::DiagnosticCode::PerformanceMonitor9Description:
        case AVX3Types::DiagnosticCode::PerformanceMonitor9:
        case AVX3Types::DiagnosticCode::ErrorPollTime:
        case AVX3Types::DiagnosticCode::FaultPollTime:
        case AVX3Types::DiagnosticCode::FileSystemBlockCapacity:
        case AVX3Types::DiagnosticCode::FileSystemUnallocatedBlocks:
        case AVX3Types::DiagnosticCode::FileSystemBlockByteSize:
        case AVX3Types::DiagnosticCode::FileSystemDeviceFailureCount:
        case AVX3Types::DiagnosticCode::AbortLinkReference:
        case AVX3Types::DiagnosticCode::GPSLatitude:
        case AVX3Types::DiagnosticCode::GPSLongitude:
        case AVX3Types::DiagnosticCode::GPSHeading:
        case AVX3Types::DiagnosticCode::Northings:
        case AVX3Types::DiagnosticCode::Eastings:
        case AVX3Types::DiagnosticCode::SurgeVelocity:
        case AVX3Types::DiagnosticCode::SwayVelocity:
        case AVX3Types::DiagnosticCode::HeaveVelocity:
        case AVX3Types::DiagnosticCode::NorthingsError:
        case AVX3Types::DiagnosticCode::EastingsError:
        case AVX3Types::DiagnosticCode::SurgeVelocityError:
        case AVX3Types::DiagnosticCode::SwayVelocityError:
        case AVX3Types::DiagnosticCode::HeaveVelocityError:
        case AVX3Types::DiagnosticCode::RollVelocity:
        case AVX3Types::DiagnosticCode::PitchVelocity:
        case AVX3Types::DiagnosticCode::YawVelocity:
        case AVX3Types::DiagnosticCode::AntennaOffsetX:
        case AVX3Types::DiagnosticCode::AntennaOffsetY:
        case AVX3Types::DiagnosticCode::AntennaOffsetZ:
        case AVX3Types::DiagnosticCode::PitchAngle:
        case AVX3Types::DiagnosticCode::RollAngle:
        case AVX3Types::DiagnosticCode::YawAngle:
        case AVX3Types::DiagnosticCode::SetPointHeadingDelta:
        case AVX3Types::DiagnosticCode::SetPointHeadingError:
        case AVX3Types::DiagnosticCode::SetPointSurgeError:
        case AVX3Types::DiagnosticCode::SetPointSwayError:
        case AVX3Types::DiagnosticCode::AdvancedControlMode:
        case AVX3Types::DiagnosticCode::PositionFixStatusTime:
        case AVX3Types::DiagnosticCode::SurgeAcceleration:
        case AVX3Types::DiagnosticCode::SwayAcceleration:
        case AVX3Types::DiagnosticCode::HeaveAcceleration:
        case AVX3Types::DiagnosticCode::VRUOrientationQw:
        case AVX3Types::DiagnosticCode::VRUOrientationQx:
        case AVX3Types::DiagnosticCode::VRUOrientationQy:
        case AVX3Types::DiagnosticCode::VRUOrientationQz:
        case AVX3Types::DiagnosticCode::IMUStatus:
        case AVX3Types::DiagnosticCode::GPSSoftwareVersion:
        case AVX3Types::DiagnosticCode::VRUSoftwareVersionMajor:
        case AVX3Types::DiagnosticCode::VRUSoftwareVersionMinor:
        case AVX3Types::DiagnosticCode::VRUSoftwareVersionRevision:
        case AVX3Types::DiagnosticCode::VRUSoftwareVersionBuildNumber:
        case AVX3Types::DiagnosticCode::VRUSoftwareVersionSvnRevision:
        case AVX3Types::DiagnosticCode::GPSNorthVelocity:
        case AVX3Types::DiagnosticCode::GPSEastVelocity:
        case AVX3Types::DiagnosticCode::IMUUpdatesPerSecond:
        case AVX3Types::DiagnosticCode::ReservedForFirstBIUDiagnostic:
        case AVX3Types::DiagnosticCode::ReservedForFirstCIUDiagnostic:
        case AVX3Types::DiagnosticCode::SteeringSensor:
        case AVX3Types::DiagnosticCode::ReverseSensor:
        case AVX3Types::DiagnosticCode::ReverseFailedFlags:
        case AVX3Types::DiagnosticCode::ReverseDegradedFlags:
        case AVX3Types::DiagnosticCode::SteeringFailedFlags:
        case AVX3Types::DiagnosticCode::SteeringDegradedFlags:
        case AVX3Types::DiagnosticCode::SteeringControllerOutput:
        case AVX3Types::DiagnosticCode::ReverseControllerOutput:
        case AVX3Types::DiagnosticCode::LinearSteeringControllerOutput:
        case AVX3Types::DiagnosticCode::LinearReverseControllerOutput:
        case AVX3Types::DiagnosticCode::UnexpectedCrossBusUnitGUID:
        case AVX3Types::DiagnosticCode::MissingExpectedCrossBusUnitGUID:
        case AVX3Types::DiagnosticCode::GearboxFeedback:
        case AVX3Types::DiagnosticCode::UnexpectedPropulsionLineBusUnitGUID:
        case AVX3Types::DiagnosticCode::MissingExpectedPropulsionLineBusUnitGUID:
        case AVX3Types::DiagnosticCode::UnexpectedBackupBusUnitGUID:
        case AVX3Types::DiagnosticCode::MissingExpectedBackupBusUnitGUID:
        case AVX3Types::DiagnosticCode::GearboxDriveOutputCurrent:
        case AVX3Types::DiagnosticCode::GearboxNeutralOutputCurrent:
        case AVX3Types::DiagnosticCode::GearboxBackflushOutputCurrent:
        case AVX3Types::DiagnosticCode::UnexpectedLocalBusUnitGUID:
        case AVX3Types::DiagnosticCode::MissingExpectedLocalBusUnitGUID:
        case AVX3Types::DiagnosticCode::ThrottleIdleSwitch:
        case AVX3Types::DiagnosticCode::SelectedThrottleSurface:
        case AVX3Types::DiagnosticCode::PrimaryThrottleVoltageInternal:
        case AVX3Types::DiagnosticCode::SecondaryThrottleVoltageInternal:
        case AVX3Types::DiagnosticCode::PrimaryThrottleCurrentInternal:
        case AVX3Types::DiagnosticCode::SecondaryThrottleCurrentInternal:
        case AVX3Types::DiagnosticCode::PrimaryThrottleFrequencyFeedback:
        case AVX3Types::DiagnosticCode::SecondaryThrottleFrequencyFeedback:
        case AVX3Types::DiagnosticCode::PrimaryThrottleDutyCycleFeedback:
        case AVX3Types::DiagnosticCode::SecondaryThrottleDutyCycleFeedback:
        case AVX3Types::DiagnosticCode::AuxiliaryRelay1:
        case AVX3Types::DiagnosticCode::AuxiliaryRelay2:
        case AVX3Types::DiagnosticCode::IdleSwitch1:
        case AVX3Types::DiagnosticCode::IdleSwitch2:
        case AVX3Types::DiagnosticCode::EngineInLocal:
        case AVX3Types::DiagnosticCode::BatteryAHasFault:
        case AVX3Types::DiagnosticCode::BatteryBHasFault:
        case AVX3Types::DiagnosticCode::BatteryAIsSelected:
        case AVX3Types::DiagnosticCode::BatteryAIsPreferred:
        case AVX3Types::DiagnosticCode::BatteryAFaultCount:
        case AVX3Types::DiagnosticCode::BatteryBFaultCount:
        case AVX3Types::DiagnosticCode::AutopilotRudderInputVoltage:
        case AVX3Types::DiagnosticCode::AutopilotRudderOutputVoltage:
        case AVX3Types::DiagnosticCode::GearboxDriveFeedback:
        case AVX3Types::DiagnosticCode::GearboxNeutralFeedback:
        case AVX3Types::DiagnosticCode::GearboxBackflushFeedback:
        case AVX3Types::DiagnosticCode::ShiftInhibit1:
        case AVX3Types::DiagnosticCode::ShiftInhibit2:
        case AVX3Types::DiagnosticCode::JetSetupShaftEngagementState:
        case AVX3Types::DiagnosticCode::JetSetupShaftEngagementLastError:
        case AVX3Types::DiagnosticCode::HybridMaximumElectricRPM:
        case AVX3Types::DiagnosticCode::HybridMaximumDieselRPM:
        case AVX3Types::DiagnosticCode::HybridMaximumGenerationRPM:
        case AVX3Types::DiagnosticCode::HybridMaximumBoostRPM:
        case AVX3Types::DiagnosticCode::IdleRPM:
        case AVX3Types::DiagnosticCode::MaximumRPM:
        case AVX3Types::DiagnosticCode::MaximumGenerationPowerRPM:
        case AVX3Types::DiagnosticCode::ElectricMachineForcedNeutral:
        case AVX3Types::DiagnosticCode::ReservedForFirstSDUDiagnostic:
        case AVX3Types::DiagnosticCode::RingBusBroken:
        case AVX3Types::DiagnosticCode::RingBusBrokenCount:
        case AVX3Types::DiagnosticCode::UnexpectedSystemRingBusUnitGUID:
        case AVX3Types::DiagnosticCode::MissingExpectedSystemRingBusUnitGUID:
        case AVX3Types::DiagnosticCode::UnexpectedExtensionBusUnitGUID:
        case AVX3Types::DiagnosticCode::MissingExpectedExtensionBusUnitGUID:
        case AVX3Types::DiagnosticCode::RingBusStatus:
        case AVX3Types::DiagnosticCode::RingBusMessageOrbitTime:
        case AVX3Types::DiagnosticCode::BowThrusterFaultInput:
        case AVX3Types::DiagnosticCode::BowThrusterFaultInputOK:
        case AVX3Types::DiagnosticCode::BowThrusterState:
        case AVX3Types::DiagnosticCode::BowThrusterThrustXFeedback:
        case AVX3Types::DiagnosticCode::BowThrusterThrustYFeedback:
        case AVX3Types::DiagnosticCode::BowThrusterRPM:
        case AVX3Types::DiagnosticCode::BowThrusterIsAvailableInput:
        case AVX3Types::DiagnosticCode::BowThrusterIsAvailableInputOK:
        case AVX3Types::DiagnosticCode::BowThrusterDeployOutput:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::SupplyID Default<AVX3Types::SupplyID>()
    {
        return AVX3Types::SupplyID::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::SupplyID>()
    {
        return AVX3Types::SupplyIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::SupplyID value )
    {
        switch ( value )
        {
        case AVX3Types::SupplyID::Invalid:
        case AVX3Types::SupplyID::SupplyA:
        case AVX3Types::SupplyID::SupplyB:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::AxisSupervisorFailedFlagID Default<AVX3Types::AxisSupervisorFailedFlagID>()
    {
        return AVX3Types::AxisSupervisorFailedFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::AxisSupervisorFailedFlagID>()
    {
        return AVX3Types::AxisSupervisorFailedFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::AxisSupervisorFailedFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::AxisSupervisorFailedFlagID::ControllerError:
        case AVX3Types::AxisSupervisorFailedFlagID::PVBad:
        case AVX3Types::AxisSupervisorFailedFlagID::PVError:
        case AVX3Types::AxisSupervisorFailedFlagID::SPBad:
        case AVX3Types::AxisSupervisorFailedFlagID::SPError:
        case AVX3Types::AxisSupervisorFailedFlagID::Stuck:
        case AVX3Types::AxisSupervisorFailedFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::AxisSupervisorDegradedFlagID Default<AVX3Types::AxisSupervisorDegradedFlagID>()
    {
        return AVX3Types::AxisSupervisorDegradedFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::AxisSupervisorDegradedFlagID>()
    {
        return AVX3Types::AxisSupervisorDegradedFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::AxisSupervisorDegradedFlagID value )
    {
        switch ( value )
        {
        case AVX3Types::AxisSupervisorDegradedFlagID::Disturbed:
        case AVX3Types::AxisSupervisorDegradedFlagID::GaveUp:
        case AVX3Types::AxisSupervisorDegradedFlagID::Supply:
        case AVX3Types::AxisSupervisorDegradedFlagID::XCurrentSense:
        case AVX3Types::AxisSupervisorDegradedFlagID::YCurrentSense:
        case AVX3Types::AxisSupervisorDegradedFlagID::XSolenoidV:
        case AVX3Types::AxisSupervisorDegradedFlagID::YSolenoidV:
        case AVX3Types::AxisSupervisorDegradedFlagID::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::JetSetupMeasurement Default<AVX3Types::JetSetupMeasurement>()
    {
        return AVX3Types::JetSetupMeasurement{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::JetSetupMeasurement>()
    {
        return AVX3Types::JetSetupMeasurementWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::JetSetupMeasurement value )
    {
        switch ( value )
        {
        case AVX3Types::JetSetupMeasurement::Cancel:
        case AVX3Types::JetSetupMeasurement::EndStops:
        case AVX3Types::JetSetupMeasurement::IDeadband:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::JetSetupStep Default<AVX3Types::JetSetupStep>()
    {
        return AVX3Types::JetSetupStep{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::JetSetupStep>()
    {
        return AVX3Types::JetSetupStepWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::JetSetupStep value )
    {
        switch ( value )
        {
        case AVX3Types::JetSetupStep::Cancel:
        case AVX3Types::JetSetupStep::Finish:
        case AVX3Types::JetSetupStep::FindMovement:
        case AVX3Types::JetSetupStep::FindEndStop:
        case AVX3Types::JetSetupStep::CaptureEndStop:
        case AVX3Types::JetSetupStep::ReturnToMiddle:
        case AVX3Types::JetSetupStep::GoToPosition:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::JetSetupResult Default<AVX3Types::JetSetupResult>()
    {
        return AVX3Types::JetSetupResult{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::JetSetupResult>()
    {
        return AVX3Types::JetSetupResultWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::JetSetupResult value )
    {
        switch ( value )
        {
        case AVX3Types::JetSetupResult::Measuring:
        case AVX3Types::JetSetupResult::Succeed:
        case AVX3Types::JetSetupResult::WrongDirection:
        case AVX3Types::JetSetupResult::InvalidMeasurement:
        case AVX3Types::JetSetupResult::TooFarFromMiddle:
        case AVX3Types::JetSetupResult::FailedCommanding:
        case AVX3Types::JetSetupResult::MaximumCurrentReached:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::JetSetupShaftEngagementState Default<AVX3Types::JetSetupShaftEngagementState>()
    {
        return AVX3Types::JetSetupShaftEngagementState::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::JetSetupShaftEngagementState>()
    {
        return AVX3Types::JetSetupShaftEngagementStateWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::JetSetupShaftEngagementState value )
    {
        switch ( value )
        {
        case AVX3Types::JetSetupShaftEngagementState::Unknown:
        case AVX3Types::JetSetupShaftEngagementState::Neutral:
        case AVX3Types::JetSetupShaftEngagementState::Engaging:
        case AVX3Types::JetSetupShaftEngagementState::Drive:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::JetSetupShaftEngagementError Default<AVX3Types::JetSetupShaftEngagementError>()
    {
        return AVX3Types::JetSetupShaftEngagementError::OK;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::JetSetupShaftEngagementError>()
    {
        return AVX3Types::JetSetupShaftEngagementErrorWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::JetSetupShaftEngagementError value )
    {
        switch ( value )
        {
        case AVX3Types::JetSetupShaftEngagementError::OK:
        case AVX3Types::JetSetupShaftEngagementError::ErrorGearChangeTimeout:
        case AVX3Types::JetSetupShaftEngagementError::ErrorElectricMachine:
        case AVX3Types::JetSetupShaftEngagementError::ErrorGearCommand:
        case AVX3Types::JetSetupShaftEngagementError::ErrorShiftInhibited:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::InstanceCode Default<AVX3Types::InstanceCode>()
    {
        return AVX3Types::InstanceCode{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::InstanceCode>()
    {
        return AVX3Types::InstanceCodeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::InstanceCode value )
    {
        switch ( value )
        {
        case AVX3Types::InstanceCode::RemoteControllerMask:
        // case AVX3Types::InstanceCode::DisplayControllerMask: // Duplicate case value
        case AVX3Types::InstanceCode::ControlSetMask:
        case AVX3Types::InstanceCode::ControlSetTypeMask:
        case AVX3Types::InstanceCode::OperatingPositionMask:
        case AVX3Types::InstanceCode::ControlStationMask:
        case AVX3Types::InstanceCode::LocationMask:
        // case AVX3Types::InstanceCode::AreaMask: // Duplicate case value
        case AVX3Types::InstanceCode::IndexMask:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::XCPElectricalSystemInstanceCode Default<AVX3Types::XCPElectricalSystemInstanceCode>()
    {
        return AVX3Types::XCPElectricalSystemInstanceCode{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::XCPElectricalSystemInstanceCode>()
    {
        return AVX3Types::XCPElectricalSystemInstanceCodeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::XCPElectricalSystemInstanceCode value )
    {
        switch ( value )
        {
        case AVX3Types::XCPElectricalSystemInstanceCode::SystemModelMask:
        case AVX3Types::XCPElectricalSystemInstanceCode::IndexMask:
        case AVX3Types::XCPElectricalSystemInstanceCode::SubSystemIndexMask:
        case AVX3Types::XCPElectricalSystemInstanceCode::SystemIndexMask:
        case AVX3Types::XCPElectricalSystemInstanceCode::SystemFunctionMask:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::ElectricalSystemInstanceCode Default<AVX3Types::ElectricalSystemInstanceCode>()
    {
        return AVX3Types::ElectricalSystemInstanceCode{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::ElectricalSystemInstanceCode>()
    {
        return AVX3Types::ElectricalSystemInstanceCodeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::ElectricalSystemInstanceCode value )
    {
        switch ( value )
        {
        case AVX3Types::ElectricalSystemInstanceCode::SubSectionMask:
        case AVX3Types::ElectricalSystemInstanceCode::IndexMask:
        case AVX3Types::ElectricalSystemInstanceCode::SystemModelMask:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::NotificationLevel Default<AVX3Types::NotificationLevel>()
    {
        return AVX3Types::NotificationLevel{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::NotificationLevel>()
    {
        return AVX3Types::NotificationLevelWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::NotificationLevel value )
    {
        switch ( value )
        {
        case AVX3Types::NotificationLevel::Confirmation:
        case AVX3Types::NotificationLevel::Guidance:
        case AVX3Types::NotificationLevel::Warning:
        case AVX3Types::NotificationLevel::Alarm:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::JetSensorInput Default<AVX3Types::JetSensorInput>()
    {
        return AVX3Types::JetSensorInput::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::JetSensorInput>()
    {
        return AVX3Types::JetSensorInputWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::JetSensorInput value )
    {
        switch ( value )
        {
        case AVX3Types::JetSensorInput::JHPU_TEMP:
        case AVX3Types::JetSensorInput::JHPU_LVL:
        case AVX3Types::JetSensorInput::BRNG_LVL:
        case AVX3Types::JetSensorInput::FLEX_RES:
        case AVX3Types::JetSensorInput::FLEX_4TO20MA:
        case AVX3Types::JetSensorInput::RPM_PRSR:
        case AVX3Types::JetSensorInput::STR:
        case AVX3Types::JetSensorInput::REV:
        case AVX3Types::JetSensorInput::FILT_A:
        case AVX3Types::JetSensorInput::FILT_B:
        case AVX3Types::JetSensorInput::FILT_C:
        case AVX3Types::JetSensorInput::FILT_D:
        case AVX3Types::JetSensorInput::PT100_A:
        case AVX3Types::JetSensorInput::PT100_B:
        case AVX3Types::JetSensorInput::Invalid:
        case AVX3Types::JetSensorInput::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::VoyageDataReportMode Default<AVX3Types::VoyageDataReportMode>()
    {
        return AVX3Types::VoyageDataReportMode{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::VoyageDataReportMode>()
    {
        return AVX3Types::VoyageDataReportModeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::VoyageDataReportMode value )
    {
        switch ( value )
        {
        case AVX3Types::VoyageDataReportMode::NMEA0:
        case AVX3Types::VoyageDataReportMode::NMEA1:
        case AVX3Types::VoyageDataReportMode::Both:
        case AVX3Types::VoyageDataReportMode::Split:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::VoyageDataSentenceRate Default<AVX3Types::VoyageDataSentenceRate>()
    {
        return AVX3Types::VoyageDataSentenceRate{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::VoyageDataSentenceRate>()
    {
        return AVX3Types::VoyageDataSentenceRateWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::VoyageDataSentenceRate value )
    {
        switch ( value )
        {
        case AVX3Types::VoyageDataSentenceRate::Off:
        case AVX3Types::VoyageDataSentenceRate::OneHertz:
        case AVX3Types::VoyageDataSentenceRate::TwoHertz:
        case AVX3Types::VoyageDataSentenceRate::FourHertz:
        case AVX3Types::VoyageDataSentenceRate::Hourly:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::RegistrationStatus Default<AVX3Types::RegistrationStatus>()
    {
        return AVX3Types::RegistrationStatus::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::RegistrationStatus>()
    {
        return AVX3Types::RegistrationStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::RegistrationStatus value )
    {
        switch ( value )
        {
        case AVX3Types::RegistrationStatus::Unknown:
        case AVX3Types::RegistrationStatus::UpToDate:
        case AVX3Types::RegistrationStatus::RegistrationRequired:
        case AVX3Types::RegistrationStatus::UpdateRequired:
        case AVX3Types::RegistrationStatus::Mismatch:
        case AVX3Types::RegistrationStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::SupportOperation Default<AVX3Types::SupportOperation>()
    {
        return AVX3Types::SupportOperation::Error;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::SupportOperation>()
    {
        return AVX3Types::SupportOperationWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::SupportOperation value )
    {
        switch ( value )
        {
        case AVX3Types::SupportOperation::None:
        case AVX3Types::SupportOperation::OverrideSystem:
        case AVX3Types::SupportOperation::StopSystem:
        case AVX3Types::SupportOperation::WaitForSystemCredentialSynchronisation:
        case AVX3Types::SupportOperation::ReplaceUnit:
        case AVX3Types::SupportOperation::CheckAndCorrectVesselIdentifier:
        case AVX3Types::SupportOperation::ScanProgramImages:
        case AVX3Types::SupportOperation::DoResetOnNetwork0:
        case AVX3Types::SupportOperation::DoResetOnNetwork1:
        case AVX3Types::SupportOperation::DoResetOnNetwork0ExceptLocalConsoleNode:
        case AVX3Types::SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode:
        case AVX3Types::SupportOperation::IdentifyAndProgramNodeOnNetwork0:
        case AVX3Types::SupportOperation::IdentifyAndProgramNodeOnNetwork1:
        case AVX3Types::SupportOperation::WaitForNetworkExitBoot:
        case AVX3Types::SupportOperation::ReformatNVFileSystem:
        case AVX3Types::SupportOperation::RetrieveNodeRecordsAndMemberMap:
        case AVX3Types::SupportOperation::RetrieveVesselIdentifier:
        case AVX3Types::SupportOperation::WaitForBackupAndRestoreCompletion:
        case AVX3Types::SupportOperation::ReportSuccess:
        case AVX3Types::SupportOperation::ReportFailure:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::LeverOrdering Default<AVX3Types::LeverOrdering>()
    {
        return AVX3Types::LeverOrdering::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::LeverOrdering>()
    {
        return AVX3Types::LeverOrderingWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::LeverOrdering value )
    {
        switch ( value )
        {
        case AVX3Types::LeverOrdering::ReverseThrottle:
        case AVX3Types::LeverOrdering::ThrottleReverse:
        case AVX3Types::LeverOrdering::Unknown:
        case AVX3Types::LeverOrdering::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::UnitStatus Default<AVX3Types::UnitStatus>()
    {
        return AVX3Types::UnitStatus::Error;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::UnitStatus>()
    {
        return AVX3Types::UnitStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::UnitStatus value )
    {
        switch ( value )
        {
        case AVX3Types::UnitStatus::OK:
        case AVX3Types::UnitStatus::NotOK:
        case AVX3Types::UnitStatus::Missing:
        case AVX3Types::UnitStatus::Unexpected:
        case AVX3Types::UnitStatus::UnexpectedType:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::NetworkContext Default<AVX3Types::NetworkContext>()
    {
        return AVX3Types::NetworkContext::Error;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::NetworkContext>()
    {
        return AVX3Types::NetworkContextWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::NetworkContext value )
    {
        switch ( value )
        {
        case AVX3Types::NetworkContext::Unknown:
        case AVX3Types::NetworkContext::Cross0:
        case AVX3Types::NetworkContext::Cross1:
        case AVX3Types::NetworkContext::Cross2:
        case AVX3Types::NetworkContext::Cross3:
        case AVX3Types::NetworkContext::Cross4:
        case AVX3Types::NetworkContext::PortOuter:
        case AVX3Types::NetworkContext::PortInner:
        case AVX3Types::NetworkContext::CentrePort:
        case AVX3Types::NetworkContext::Centre:
        case AVX3Types::NetworkContext::CentreStarboard:
        case AVX3Types::NetworkContext::StarboardInner:
        case AVX3Types::NetworkContext::StarboardOuter:
        case AVX3Types::NetworkContext::Extension:
        case AVX3Types::NetworkContext::Ring:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::SystemContext Default<AVX3Types::SystemContext>()
    {
        return AVX3Types::SystemContext::Error;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::SystemContext>()
    {
        return AVX3Types::SystemContextWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::SystemContext value )
    {
        switch ( value )
        {
        case AVX3Types::SystemContext::ControlStation0:
        case AVX3Types::SystemContext::ControlStation1:
        case AVX3Types::SystemContext::ControlStation2:
        case AVX3Types::SystemContext::ControlStation3:
        case AVX3Types::SystemContext::ControlStation4:
        case AVX3Types::SystemContext::ControlStation5:
        case AVX3Types::SystemContext::PortOuter:
        case AVX3Types::SystemContext::PortInner:
        case AVX3Types::SystemContext::CentrePort:
        case AVX3Types::SystemContext::Centre:
        case AVX3Types::SystemContext::CentreStarboard:
        case AVX3Types::SystemContext::StarboardInner:
        case AVX3Types::SystemContext::StarboardOuter:
        case AVX3Types::SystemContext::None:
        case AVX3Types::SystemContext::Hybrid:
        case AVX3Types::SystemContext::Vessel:
        case AVX3Types::SystemContext::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::MeasurementsFunction Default<AVX3Types::MeasurementsFunction>()
    {
        return AVX3Types::MeasurementsFunction::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::MeasurementsFunction>()
    {
        return AVX3Types::MeasurementsFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::MeasurementsFunction value )
    {
        switch ( value )
        {
        case AVX3Types::MeasurementsFunction::None:
        case AVX3Types::MeasurementsFunction::VCUControl:
        case AVX3Types::MeasurementsFunction::ACUControl:
        case AVX3Types::MeasurementsFunction::PCUPropulsionLine:
        case AVX3Types::MeasurementsFunction::JCUControl:
        case AVX3Types::MeasurementsFunction::JCUControlR:
        case AVX3Types::MeasurementsFunction::JCUControlS:
        case AVX3Types::MeasurementsFunction::CCUControl:
        case AVX3Types::MeasurementsFunction::DPI1:
        case AVX3Types::MeasurementsFunction::DPI2:
        case AVX3Types::MeasurementsFunction::DPI3:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::UnitFunction Default<AVX3Types::UnitFunction>()
    {
        return AVX3Types::UnitFunction::Error;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::UnitFunction>()
    {
        return AVX3Types::UnitFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::UnitFunction value )
    {
        switch ( value )
        {
        case AVX3Types::UnitFunction::None:
        case AVX3Types::UnitFunction::Reverse:
        case AVX3Types::UnitFunction::Throttle:
        case AVX3Types::UnitFunction::Combined:
        case AVX3Types::UnitFunction::Mixed:
        case AVX3Types::UnitFunction::Steering:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::VesselPowerMode Default<AVX3Types::VesselPowerMode>()
    {
        return AVX3Types::VesselPowerMode::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::VesselPowerMode>()
    {
        return AVX3Types::VesselPowerModeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::VesselPowerMode value )
    {
        switch ( value )
        {
        case AVX3Types::VesselPowerMode::Diesel:
        case AVX3Types::VesselPowerMode::Electric:
        case AVX3Types::VesselPowerMode::Generation:
        case AVX3Types::VesselPowerMode::Boost:
        case AVX3Types::VesselPowerMode::ElectricOrDieselOrBoost:
        case AVX3Types::VesselPowerMode::ElectricOrGenerationOrBoost:
        case AVX3Types::VesselPowerMode::GensetNominal:
        case AVX3Types::VesselPowerMode::GensetMaximum:
        case AVX3Types::VesselPowerMode::Off:
        case AVX3Types::VesselPowerMode::Failsafe:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::PropulsionLinePowerMode Default<AVX3Types::PropulsionLinePowerMode>()
    {
        return AVX3Types::PropulsionLinePowerMode::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::PropulsionLinePowerMode>()
    {
        return AVX3Types::PropulsionLinePowerModeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::PropulsionLinePowerMode value )
    {
        switch ( value )
        {
        case AVX3Types::PropulsionLinePowerMode::Diesel:
        case AVX3Types::PropulsionLinePowerMode::Electric:
        case AVX3Types::PropulsionLinePowerMode::Generation:
        case AVX3Types::PropulsionLinePowerMode::Boost:
        case AVX3Types::PropulsionLinePowerMode::EngagingDiesel:
        case AVX3Types::PropulsionLinePowerMode::EngagingElectric:
        case AVX3Types::PropulsionLinePowerMode::EngagingGeneration:
        case AVX3Types::PropulsionLinePowerMode::EngagingBoost:
        case AVX3Types::PropulsionLinePowerMode::EngagingFailsafe:
        case AVX3Types::PropulsionLinePowerMode::Failsafe:
        case AVX3Types::PropulsionLinePowerMode::Invalid:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::ElectricalSystemPowerMode Default<AVX3Types::ElectricalSystemPowerMode>()
    {
        return AVX3Types::ElectricalSystemPowerMode::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::ElectricalSystemPowerMode>()
    {
        return AVX3Types::ElectricalSystemPowerModeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::ElectricalSystemPowerMode value )
    {
        switch ( value )
        {
        case AVX3Types::ElectricalSystemPowerMode::Off:
        case AVX3Types::ElectricalSystemPowerMode::Electric:
        case AVX3Types::ElectricalSystemPowerMode::GensetNominal:
        case AVX3Types::ElectricalSystemPowerMode::GensetMaximum:
        case AVX3Types::ElectricalSystemPowerMode::DieselElectric:
        case AVX3Types::ElectricalSystemPowerMode::EngagingOff:
        case AVX3Types::ElectricalSystemPowerMode::EngagingElectric:
        case AVX3Types::ElectricalSystemPowerMode::EngagingGensetNominal:
        case AVX3Types::ElectricalSystemPowerMode::EngagingGensetMaximum:
        case AVX3Types::ElectricalSystemPowerMode::EngagingDieselElectric:
        case AVX3Types::ElectricalSystemPowerMode::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::PropulsionLinePowerModeLock Default<AVX3Types::PropulsionLinePowerModeLock>()
    {
        return AVX3Types::PropulsionLinePowerModeLock::Error;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::PropulsionLinePowerModeLock>()
    {
        return AVX3Types::PropulsionLinePowerModeLockWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::PropulsionLinePowerModeLock value )
    {
        switch ( value )
        {
        case AVX3Types::PropulsionLinePowerModeLock::None:
        case AVX3Types::PropulsionLinePowerModeLock::Diesel:
        case AVX3Types::PropulsionLinePowerModeLock::Electric:
        case AVX3Types::PropulsionLinePowerModeLock::Generation:
        case AVX3Types::PropulsionLinePowerModeLock::Boost:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::VirtualAnchorMode Default<AVX3Types::VirtualAnchorMode>()
    {
        return AVX3Types::VirtualAnchorMode::Error;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::VirtualAnchorMode>()
    {
        return AVX3Types::VirtualAnchorModeWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::VirtualAnchorMode value )
    {
        switch ( value )
        {
        case AVX3Types::VirtualAnchorMode::Standard:
        case AVX3Types::VirtualAnchorMode::Chain:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::FrameReference Default<AVX3Types::FrameReference>()
    {
        return AVX3Types::FrameReference::Error;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::FrameReference>()
    {
        return AVX3Types::FrameReferenceWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::FrameReference value )
    {
        switch ( value )
        {
        case AVX3Types::FrameReference::None:
        case AVX3Types::FrameReference::ControlledVesselOrigin:
        case AVX3Types::FrameReference::VesselOrigin:
        case AVX3Types::FrameReference::GPS:
        case AVX3Types::FrameReference::GPSToVesselOrigin:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::OperatorHMIRole Default<AVX3Types::OperatorHMIRole>()
    {
        return AVX3Types::OperatorHMIRole{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<AVX3Types::OperatorHMIRole>()
    {
        return AVX3Types::OperatorHMIRoleWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::OperatorHMIRole value )
    {
        switch ( value )
        {
        case AVX3Types::OperatorHMIRole::Primary:
        case AVX3Types::OperatorHMIRole::External:
        case AVX3Types::OperatorHMIRole::PrimaryHybrid:
        case AVX3Types::OperatorHMIRole::ExternalAssociated:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::DEPRECATEDGearboxControlStatus Default<AVX3Types::DEPRECATEDGearboxControlStatus>()
    {
        return AVX3Types::DEPRECATEDGearboxControlStatus::Available;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::DEPRECATEDGearboxControlStatus>()
    {
        return AVX3Types::DEPRECATEDGearboxControlStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::DEPRECATEDGearboxControlStatus value )
    {
        switch ( value )
        {
        case AVX3Types::DEPRECATEDGearboxControlStatus::Available:
        case AVX3Types::DEPRECATEDGearboxControlStatus::NotInRemote:
        case AVX3Types::DEPRECATEDGearboxControlStatus::EngineInLocal:
        case AVX3Types::DEPRECATEDGearboxControlStatus::NotInDieselMode:
        case AVX3Types::DEPRECATEDGearboxControlStatus::ElectricMachineInLocal:
        case AVX3Types::DEPRECATEDGearboxControlStatus::Unavailable:
        case AVX3Types::DEPRECATEDGearboxControlStatus::ShaftBrakeEngaged:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::GearboxControlStatus Default<AVX3Types::GearboxControlStatus>()
    {
        return AVX3Types::GearboxControlStatus::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::GearboxControlStatus>()
    {
        return AVX3Types::GearboxControlStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::GearboxControlStatus value )
    {
        switch ( value )
        {
        case AVX3Types::GearboxControlStatus::Available:
        case AVX3Types::GearboxControlStatus::NotInRemote:
        case AVX3Types::GearboxControlStatus::EngineInLocal:
        case AVX3Types::GearboxControlStatus::NotInDieselMode:
        case AVX3Types::GearboxControlStatus::ElectricMachineInLocal:
        case AVX3Types::GearboxControlStatus::ProhibitedByFiFi:
        case AVX3Types::GearboxControlStatus::AutoEngageDisabled:
        case AVX3Types::GearboxControlStatus::ShaftBrakeEngaged:
        case AVX3Types::GearboxControlStatus::NoElectricMachineControl:
        case AVX3Types::GearboxControlStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::PropulsionLineEvent Default<AVX3Types::PropulsionLineEvent>()
    {
        return AVX3Types::PropulsionLineEvent::Error;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::PropulsionLineEvent>()
    {
        return AVX3Types::PropulsionLineEventWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::PropulsionLineEvent value )
    {
        switch ( value )
        {
        case AVX3Types::PropulsionLineEvent::None:
        case AVX3Types::PropulsionLineEvent::EngineStop:
        case AVX3Types::PropulsionLineEvent::EngineStart:
        case AVX3Types::PropulsionLineEvent::ZeroThrustElectricStop:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::ElectricalSystemControlStrategy Default<AVX3Types::ElectricalSystemControlStrategy>()
    {
        return AVX3Types::ElectricalSystemControlStrategy::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::ElectricalSystemControlStrategy>()
    {
        return AVX3Types::ElectricalSystemControlStrategyWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::ElectricalSystemControlStrategy value )
    {
        switch ( value )
        {
        case AVX3Types::ElectricalSystemControlStrategy::ParallelHybrid:
        case AVX3Types::ElectricalSystemControlStrategy::SeriesHybrid:
        case AVX3Types::ElectricalSystemControlStrategy::ElectricMachineOnly:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::ElectricalSystemOperation Default<AVX3Types::ElectricalSystemOperation>()
    {
        return AVX3Types::ElectricalSystemOperation::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::ElectricalSystemOperation>()
    {
        return AVX3Types::ElectricalSystemOperationWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::ElectricalSystemOperation value )
    {
        switch ( value )
        {
        case AVX3Types::ElectricalSystemOperation::None:
        case AVX3Types::ElectricalSystemOperation::Reset:
        case AVX3Types::ElectricalSystemOperation::Stop:
        case AVX3Types::ElectricalSystemOperation::SwitchboardStart:
        case AVX3Types::ElectricalSystemOperation::GensetStart:
        case AVX3Types::ElectricalSystemOperation::BeginGensetWarmUp:
        case AVX3Types::ElectricalSystemOperation::CancelGensetWarmUp:
        case AVX3Types::ElectricalSystemOperation::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline AVX3Types::ElectricalSystemStartStopStatus Default<AVX3Types::ElectricalSystemStartStopStatus>()
    {
        return AVX3Types::ElectricalSystemStartStopStatus::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<AVX3Types::ElectricalSystemStartStopStatus>()
    {
        return AVX3Types::ElectricalSystemStartStopStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( AVX3Types::ElectricalSystemStartStopStatus value )
    {
        switch ( value )
        {
        case AVX3Types::ElectricalSystemStartStopStatus::None:
        case AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartInitiated:
        case AVX3Types::ElectricalSystemStartStopStatus::GensetStartInitiated:
        case AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetWarmingUp:
        case AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetReadyToLoad:
        case AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetOnline:
        case AVX3Types::ElectricalSystemStartStopStatus::GensetStartHotelStarting:
        case AVX3Types::ElectricalSystemStartStopStatus::GensetStartHotelOnline:
        case AVX3Types::ElectricalSystemStartStopStatus::StopInProgress:
        case AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartBatteriesOnline:
        case AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartHotelStarting:
        case AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartHotelOnline:
        case AVX3Types::ElectricalSystemStartStopStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


}


namespace HamJet::Types::AVX3Types
{
    // Structures


}
