/// A Database of Notification Data for generating text Summaries.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NotificationDatabaseGen/Source/NotificationDatabaseGen.py
/// XML Model:
///     BuildTools/CodeGen/NotificationDatabaseGen/Source/NotificationDatabaseModel.py
/// Generator Command Line:
///     -o Source/Generated/SummaryNotificationDatabase.cpp -t Templates/SummaryNotificationDatabase.cpp.tmpl -d ../../Platform/AVX3Types/Definitions/Types.xml ../../Platform/AVX3NotificationDefinitions/NotificationDatabase.xml
///


#include "SummaryNotificationDatabase.h"
using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
// Constant data
// This pointer will be populated on construction
SummaryNotificationData* SummaryNotificationDatabase::_punknownNotification = nullptr;
SummaryNotificationData SummaryNotificationDatabase::_notifications[NotificationDatabase::NotificationCount] =
{
    // Release 1.1 Notifications:
    {
        NotificationID::DynamicAutopilotAlign,
        NotificationData::NotificationLevel::Guidance,
        ""
    },
    {
        NotificationID::DynamicControlSetAlign,
        NotificationData::NotificationLevel::Guidance,
        ""
    },
    {
        NotificationID::DynamicZeroSpeedIdleAlign,
        NotificationData::NotificationLevel::Guidance,
        ""
    },
    {
        NotificationID::DynamicReduceThrottles,
        NotificationData::NotificationLevel::Guidance,
        ""
    },
    {
        NotificationID::DynamicThrottleShutdown,
        NotificationData::NotificationLevel::Guidance,
        ""
    },
    {
        NotificationID::ConfirmAndInstructToDeactivateBackup,
        NotificationData::NotificationLevel::Confirmation,
        "Backup Activated"
    },
    {
        NotificationID::ConfirmAndInstructToEngageAutopilot,
        NotificationData::NotificationLevel::Guidance,
        ""
    },
    {
        NotificationID::ConfirmTransferSuccess,
        NotificationData::NotificationLevel::Confirmation,
        "Control Transferred"
    },
    {
        NotificationID::ConfirmAutopilotEngaged,
        NotificationData::NotificationLevel::Confirmation,
        "Autopilot Engaged"
    },
    {
        NotificationID::ConfirmBackflushEngaged,
        NotificationData::NotificationLevel::Confirmation,
        "Backflush Engaged"
    },
    {
        NotificationID::WarnTransferDenied,
        NotificationData::NotificationLevel::Warning,
        "Transfer Denied"
    },
    {
        NotificationID::WarnGearShiftInhibited,
        NotificationData::NotificationLevel::Warning,
        "Shift Inhibit: [J]"
    },
    {
        NotificationID::WarnThrottleShutdown,
        NotificationData::NotificationLevel::Warning,
        "Throttle Shutdown: [J]"
    },
    {
        NotificationID::WarnAutopilotEngaged,
        NotificationData::NotificationLevel::Warning,
        "Autopilot Engaged"
    },
    {
        NotificationID::WarnAutopilotDisengaged,
        NotificationData::NotificationLevel::Warning,
        "Autopilot Disengaged"
    },
    {
        NotificationID::WarnAutopilotEngagementDenied,
        NotificationData::NotificationLevel::Warning,
        "Autopilot Denied"
    },
    {
        NotificationID::WarnAutopilotEngagementDeniedAlignment,
        NotificationData::NotificationLevel::Warning,
        "Autopilot Denied"
    },
    {
        NotificationID::WarnBackflushThrottleTooHigh,
        NotificationData::NotificationLevel::Warning,
        "Backflush RPM Limit: [J]"
    },
    {
        NotificationID::WarnBackflushEngagedTooLong,
        NotificationData::NotificationLevel::Warning,
        "Backflush Time Limit: [J]"
    },
    {
        NotificationID::WarnSystemRedundancyLost,
        NotificationData::NotificationLevel::Warning,
        "System Redundancy Lost"
    },
    {
        NotificationID::WarnPropulsionSystemRedundancyLost,
        NotificationData::NotificationLevel::Warning,
        "Redundancy Lost: [J]"
    },
    {
        NotificationID::WarnControlStationRedundancyLost,
        NotificationData::NotificationLevel::Warning,
        "Redundancy Lost: [S]"
    },
    {
        NotificationID::WarnDisplayAcknowledgeInputFault,
        NotificationData::NotificationLevel::Warning,
        "Alarm Button Fault: [S]"
    },
    {
        NotificationID::WarnEmergencyAllJetsDisengaged,
        NotificationData::NotificationLevel::Warning,
        "Jet Emergency Disengage"
    },
    {
        NotificationID::WarnNetworkError,
        NotificationData::NotificationLevel::Warning,
        "Network Errors"
    },
    {
        NotificationID::AlarmBackupOnOffInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Backup Activation: [J]"
    },
    {
        NotificationID::AlarmBackupThrottleInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Backup Throttle: [J]"
    },
    {
        NotificationID::AlarmBackupGearboxInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Backup Gearbox: [J]"
    },
    {
        NotificationID::AlarmBackupSteeringInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Backup Steering: [J]"
    },
    {
        NotificationID::AlarmBackupReverseInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Backup Reverse: [J]"
    },
    {
        NotificationID::AlarmBackupInputSomeLost,
        NotificationData::NotificationLevel::Alarm,
        "No Backup Control: [J]"
    },
    {
        NotificationID::AlarmBackupInputAllLost,
        NotificationData::NotificationLevel::Alarm,
        "No Backup Control: [J]"
    },
    {
        NotificationID::AlarmBackupLampControlFault,
        NotificationData::NotificationLevel::Alarm,
        "Backup Lamp: [J]"
    },
    {
        NotificationID::AlarmRemoteTakeControlInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Take Control Button: [S]"
    },
    {
        NotificationID::AlarmRemoteThrottleInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Throttle Control: [S]"
    },
    {
        NotificationID::AlarmRemoteGearboxInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Gearbox Control: [S]"
    },
    {
        NotificationID::AlarmRemoteSteeringInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Steering Control: [S]"
    },
    {
        NotificationID::AlarmRemoteReverseInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Reverse Control: [S]"
    },
    {
        NotificationID::AlarmRemoteThrottleDemandLost,
        NotificationData::NotificationLevel::Alarm,
        "Remote Throttle: [J]"
    },
    {
        NotificationID::AlarmRemoteGearboxDemandLost,
        NotificationData::NotificationLevel::Alarm,
        "Remote Gearbox: [J]"
    },
    {
        NotificationID::AlarmRemoteSteeringDemandLost,
        NotificationData::NotificationLevel::Alarm,
        "Remote Steering: [J]"
    },
    {
        NotificationID::AlarmRemoteReverseDemandLost,
        NotificationData::NotificationLevel::Alarm,
        "Remote Reverse: [J]"
    },
    {
        NotificationID::AlarmRemoteLampControlFault,
        NotificationData::NotificationLevel::Alarm,
        "Remote Lamp: [S]"
    },
    {
        NotificationID::AlarmDisplayNavigationInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Display Button: [S]"
    },
    {
        NotificationID::AlarmDisplayLampControlFault,
        NotificationData::NotificationLevel::Alarm,
        "Display Lamp: [S]"
    },
    {
        NotificationID::AlarmDisplaySounderControlFault,
        NotificationData::NotificationLevel::Alarm,
        "Alarm Sounder: [S]"
    },
    {
        NotificationID::AlarmJetSteeringControlFault,
        NotificationData::NotificationLevel::Alarm,
        "Jet Steering: [J]"
    },
    {
        NotificationID::AlarmJetReverseControlFault,
        NotificationData::NotificationLevel::Alarm,
        "Jet Reverse: [J]"
    },
    {
        NotificationID::AlarmThrottleFeedbackFault,
        NotificationData::NotificationLevel::Alarm,
        "Throttle Feedback: [J]"
    },
    {
        NotificationID::AlarmGearboxFeedbackFault,
        NotificationData::NotificationLevel::Alarm,
        "Gearbox Feedback: [J]"
    },
    {
        NotificationID::AlarmJetSteeringFeedbackFault,
        NotificationData::NotificationLevel::Alarm,
        "Steering Feedback: [J]"
    },
    {
        NotificationID::AlarmJetReverseFeedbackFault,
        NotificationData::NotificationLevel::Alarm,
        "Reverse Feedback: [J]"
    },
    {
        NotificationID::AlarmThrottleControl,
        NotificationData::NotificationLevel::Alarm,
        "Throttle Control: [J]"
    },
    {
        NotificationID::AlarmGearboxControl,
        NotificationData::NotificationLevel::Alarm,
        "Gearbox Control: [J]"
    },
    {
        NotificationID::AlarmGearboxUncommandedChange,
        NotificationData::NotificationLevel::Alarm,
        "Gearbox Control: [J]"
    },
    {
        NotificationID::AlarmRemoteHelmLost,
        NotificationData::NotificationLevel::Alarm,
        "Steering Control: [S]"
    },
    {
        NotificationID::AlarmRemoteReverseLeverLost,
        NotificationData::NotificationLevel::Alarm,
        "Reverse Control: [S]"
    },
    {
        NotificationID::AlarmRemoteThrottleLeverLost,
        NotificationData::NotificationLevel::Alarm,
        "Throttle Control: [S]"
    },
    {
        NotificationID::AlarmRemoteControlStationLost,
        NotificationData::NotificationLevel::Alarm,
        "Loss of Op Pos: [S]"
    },
    {
        NotificationID::AlarmJetControlLost,
        NotificationData::NotificationLevel::Alarm,
        "No Jet Control: [J]"
    },
    {
        NotificationID::AlarmPropulsionSystemLost,
        NotificationData::NotificationLevel::Alarm,
        "No Jet Control: [J]"
    },
    {
        NotificationID::AlarmDisplayLeaderLost,
        NotificationData::NotificationLevel::Alarm,
        "Station Display Error"
    },
    {
        NotificationID::DEPRECATEDAlarmRemotePowerFaultAtStation,
        NotificationData::NotificationLevel::Alarm,
        "Internal Power: [S]"
    },
    {
        NotificationID::DEPRECATEDAlarmRemotePowerFault,
        NotificationData::NotificationLevel::Alarm,
        "Internal Power Fault"
    },
    {
        NotificationID::DEPRECATEDAlarmPropulsionSystemPowerFault,
        NotificationData::NotificationLevel::Alarm,
        "Internal Power: [J]"
    },
    {
        NotificationID::AlarmControlSystemPowerFault,
        NotificationData::NotificationLevel::Alarm,
        "System Power Fault: [J]"
    },
    {
        NotificationID::AlarmHydraulicOilLevelLow,
        NotificationData::NotificationLevel::Alarm,
        "H.Oil Level Low: [J]"
    },
    {
        NotificationID::AlarmHydraulicOilTempHigh,
        NotificationData::NotificationLevel::Alarm,
        "H.Oil Temp High: [J]"
    },
    {
        NotificationID::AlarmHydraulicSensorLost,
        NotificationData::NotificationLevel::Alarm,
        "H.Oil Sensor Lost: [J]"
    },
    {
        NotificationID::AlarmJetFreewheeling,
        NotificationData::NotificationLevel::Alarm,
        "Waterjet Freewheeling: [J]"
    },
    {
        NotificationID::AlarmShaftRPMSensorLost,
        NotificationData::NotificationLevel::Alarm,
        "Shaft Speed Sensor: [J]"
    },
    {
        NotificationID::AlarmEngineRPMSensorLost,
        NotificationData::NotificationLevel::Alarm,
        "Engine Sensor: [J]"
    },
    {
        NotificationID::AlarmEngineTempHigh,
        NotificationData::NotificationLevel::Alarm,
        "Engine Temp High: [J]"
    },
    {
        NotificationID::AlarmBackupActivated,
        NotificationData::NotificationLevel::Alarm,
        "Backup Activated: [J]"
    },
    {
        NotificationID::AlarmAutopilotControlError,
        NotificationData::NotificationLevel::Alarm,
        "Autopilot Control Error"
    },
    {
        NotificationID::AlarmSystemBindingError,
        NotificationData::NotificationLevel::Alarm,
        "System not as Commissioned"
    },
    {
        NotificationID::AlarmPropulsionBindingError,
        NotificationData::NotificationLevel::Alarm,
        "System Binding: [J]"
    },
    {
        NotificationID::AlarmSystemRedundancyLost,
        NotificationData::NotificationLevel::Alarm,
        "Loss of System Redundancy"
    },
    {
        NotificationID::AlarmUnknownNotification,
        NotificationData::NotificationLevel::Alarm,
        "Unknown"
    },
    {
        NotificationID::TooManyNotifications,
        NotificationData::NotificationLevel::Warning,
        "Too Many Notifications"
    },
    // Release 1.2 Notifications:
    {
        NotificationID::WarnNoRemoteControlSetInControl,
        NotificationData::NotificationLevel::Warning,
        "No Control"
    },
    {
        NotificationID::AlarmJetShaftNotRotating,
        NotificationData::NotificationLevel::Alarm,
        "Shaft Not Rotating: [J]"
    },
    // Release 2 Notifications:
    {
        NotificationID::GuideToRecentreController,
        NotificationData::NotificationLevel::Guidance,
        ""
    },
    {
        NotificationID::AlarmRemoteVirtualAnchorInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Virtual Anchor Button: [S]"
    },
    {
        NotificationID::AlarmRemoteStationKeepingInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Station Keeping Button: [S]"
    },
    {
        NotificationID::AlarmRemoteMouseBoatButtonError,
        NotificationData::NotificationLevel::Alarm,
        "MouseBoat Button: [S]"
    },
    // Release 2.1 Notifications:
    {
        NotificationID::WarnControlModeAndActionActivated,
        NotificationData::NotificationLevel::Warning,
        "[M] {[A] }ON"
    },
    {
        NotificationID::WarnControlModeAndActionDeactivated,
        NotificationData::NotificationLevel::Warning,
        "[M] {[A] }OFF"
    },
    {
        NotificationID::WarnControlModeAndActionChangeDenied,
        NotificationData::NotificationLevel::Warning,
        "[M] {[A] }Denied"
    },
    {
        NotificationID::DEPRECATEDWarnJETanchorSetPointApplied,
        NotificationData::NotificationLevel::Warning,
        "New Set Point Applied"
    },
    {
        NotificationID::AlarmJETanchorFault,
        NotificationData::NotificationLevel::Alarm,
        "JETanchor Fault: [M]"
    },
    {
        NotificationID::AlarmJETanchorPoorGPSQuality,
        NotificationData::NotificationLevel::Alarm,
        "Poor GPS Quality: [M]"
    },
    {
        NotificationID::WarnJETanchorNoDifferentialGPS,
        NotificationData::NotificationLevel::Warning,
        "No Differential GPS"
    },
    {
        NotificationID::AlarmJETanchorMaximumThrust,
        NotificationData::NotificationLevel::Alarm,
        "Maximum Thrust: [M]"
    },
    {
        NotificationID::WarnJETanchorMaximumThrust,
        NotificationData::NotificationLevel::Warning,
        "Maximum Thrust: [M]"
    },
    {
        NotificationID::AlarmJETanchorCannotHoldPosition,
        NotificationData::NotificationLevel::Alarm,
        "Cannot Hold Position: [M]"
    },
    {
        NotificationID::WarnJETanchorCannotHoldPosition,
        NotificationData::NotificationLevel::Warning,
        "Cannot Hold Position: [M]"
    },
    {
        NotificationID::AlarmJETanchorCannotHoldHeading,
        NotificationData::NotificationLevel::Alarm,
        "Cannot Hold Heading: [M]"
    },
    {
        NotificationID::WarnJETanchorCannotHoldHeading,
        NotificationData::NotificationLevel::Warning,
        "Cannot Hold Heading: [M]"
    },
    {
        NotificationID::WarnVirtualAnchorSwing,
        NotificationData::NotificationLevel::Warning,
        "Virtual Anchor Swing"
    },
    {
        NotificationID::WarnJETanchorFunctionNotAvailable,
        NotificationData::NotificationLevel::Warning,
        "[M] Not Available"
    },
    {
        NotificationID::WarnTransferDeniedNeedsUnlock,
        NotificationData::NotificationLevel::Warning,
        "Control Locked: [S]"
    },
    {
        NotificationID::WarnControlTransferLocked,
        NotificationData::NotificationLevel::Warning,
        "Station Locked: [S]"
    },
    {
        NotificationID::WarnControlTransferUnlocked,
        NotificationData::NotificationLevel::Warning,
        "Station Unlocked: [S]"
    },
    // Release 2.1 Jet Faults Notifications:
    {
        NotificationID::AlarmHydraulicOilPressureLow,
        NotificationData::NotificationLevel::Alarm,
        "H.Oil Press Low: [J]"
    },
    {
        NotificationID::AlarmHydraulicOilPressureHigh,
        NotificationData::NotificationLevel::Alarm,
        "H.Oil Press High: [J]"
    },
    {
        NotificationID::AlarmBearingOilLevelLow,
        NotificationData::NotificationLevel::Alarm,
        "B.Oil Level Low: [J]"
    },
    {
        NotificationID::AlarmBearingOilTempHigh,
        NotificationData::NotificationLevel::Alarm,
        "B.Oil Temp High: [J]"
    },
    {
        NotificationID::AlarmBearingOilPressureCritical,
        NotificationData::NotificationLevel::Alarm,
        "B.Oil Press Critical: [J]"
    },
    {
        NotificationID::AlarmBearingOilSensorLost,
        NotificationData::NotificationLevel::Alarm,
        "B.Oil Sensor Lost: [J]"
    },
    // Other Release 2.1 Notifications:
    {
        NotificationID::AlarmRemoteCombinedInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Thr/Rev Control: [S]"
    },
    {
        NotificationID::ConfirmCheckBackupControl,
        NotificationData::NotificationLevel::Confirmation,
        "Test Backup Control Request"
    },
    {
        NotificationID::WarnEngineStartInhibited,
        NotificationData::NotificationLevel::Warning,
        "Engine Start Inhibited"
    },
    {
        NotificationID::AlarmDisallowedGPSSoftwareVersion,
        NotificationData::NotificationLevel::Alarm,
        "Wrong GPS Version"
    },
    {
        NotificationID::AlarmLocalActivated,
        NotificationData::NotificationLevel::Alarm,
        "Local Activated: [J]"
    },
    {
        NotificationID::AlarmDisplayLost,
        NotificationData::NotificationLevel::Alarm,
        "Station Display Error: [S]"
    },
    // Acheron Notifications:
    {
        NotificationID::AlarmLocalOnOffInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Local Activation: [J]"
    },
    {
        NotificationID::AlarmLocalThrottleInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Local Throttle: [J]"
    },
    {
        NotificationID::AlarmLocalGearboxInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Local Gearbox: [J]"
    },
    {
        NotificationID::AlarmLocalSteeringInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Local Steering: [J]"
    },
    {
        NotificationID::AlarmLocalReverseInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Local Reverse: [J]"
    },
    {
        NotificationID::AlarmLocalNavigationInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Local Button: [J]"
    },
    {
        NotificationID::AlarmLocalAlarmSilenceInputFault,
        NotificationData::NotificationLevel::Alarm,
        "Local Alarm Button: [J]"
    },
    {
        NotificationID::AlarmLocalDisplayControlFault,
        NotificationData::NotificationLevel::Alarm,
        "Local Display: [J]"
    },
    {
        NotificationID::AlarmLocalInputLost,
        NotificationData::NotificationLevel::Alarm,
        "Local Control: [J]"
    },
    {
        NotificationID::AlarmInterlocksOverridden,
        NotificationData::NotificationLevel::Alarm,
        "Interlocks Override: [J]"
    },
    {
        NotificationID::WarnSystemTimeNotSet,
        NotificationData::NotificationLevel::Warning,
        "System Time Not Set"
    },
    {
        NotificationID::AlarmVoyageDataRecorderInterfaceFault,
        NotificationData::NotificationLevel::Alarm,
        "VDR Interface Fault"
    },
    {
        NotificationID::ConfirmRegistrationRequired,
        NotificationData::NotificationLevel::Confirmation,
        "System Registration Required"
    },
    {
        NotificationID::ConfirmAndInstructToDeactivateLocal,
        NotificationData::NotificationLevel::Confirmation,
        "Local Activated"
    },
    {
        NotificationID::ConfirmAndInstructPropulsionLinesNotRemoteControllable,
        NotificationData::NotificationLevel::Confirmation,
        "PL in Backup or Local"
    },
    {
        NotificationID::ConfirmAndInstructBackupPrecludedByLocal,
        NotificationData::NotificationLevel::Confirmation,
        "No Backup Control:Local Active"
    },
    // Buller Notifications:
    {
        NotificationID::AlarmJETanchorPrecludedFault,
        NotificationData::NotificationLevel::Alarm,
        "JETanchor Fault"
    },
    // Clutha Notifications:
    {
        NotificationID::AlarmHandHeldRemoteDisconnected,
        NotificationData::NotificationLevel::Alarm,
        "Hand Held Remote Disconnected"
    },
    {
        NotificationID::AlarmSystemConstraintsExceeded,
        NotificationData::NotificationLevel::Alarm,
        "System Constraint Fault"
    },
    {
        NotificationID::AlarmFailsafeDisconnected,
        NotificationData::NotificationLevel::Alarm,
        "Failsafe Disconnected"
    },
    // Dart Notifications:
    {
        NotificationID::AlarmEngineLocalControlActive,
        NotificationData::NotificationLevel::Alarm,
        "Engine Local Control: [J]"
    },
    // Edison Notifications:
    {
        NotificationID::WarnPropulsionLineNetworkError,
        NotificationData::NotificationLevel::Warning,
        "Network Errors: [J]"
    },
    {
        NotificationID::AlarmJETlinkAddressClaimFailure,
        NotificationData::NotificationLevel::Alarm,
        "JETlink Address Claim Failure"
    },
    {
        NotificationID::AlarmJETlinkDemandTimeout,
        NotificationData::NotificationLevel::Alarm,
        "JETlink Demand Timeout"
    },
    {
        NotificationID::AlarmRemoteBackupActivated,
        NotificationData::NotificationLevel::Alarm,
        "Backup Activated"
    },
    {
        NotificationID::AlarmCannotControlHeadingAndVelocity,
        NotificationData::NotificationLevel::Alarm,
        "Cannot Control Heading/Velocity"
    },
    // Electrical System Control Notifications:
    {
        NotificationID::AlarmElectricMachineControl,
        NotificationData::NotificationLevel::Alarm,
        "Electric Machine: [E]"
    },
    {
        NotificationID::AlarmElectricMachineFeedback,
        NotificationData::NotificationLevel::Alarm,
        "Electric Machine Fbk: [J]"
    },
    {
        NotificationID::AlarmBatteryStatusLost,
        NotificationData::NotificationLevel::Alarm,
        "Battery Status Unknown{: [E]}"
    },
    {
        NotificationID::WarnElectricMachineForcedNeutral,
        NotificationData::NotificationLevel::Warning,
        "E.M. GB Interlock: [J]"
    },
    // Electrical System Interface Notifications:
    {
        NotificationID::AlarmBatteryControllerComms,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Ctrl. Comms.{: [E]}"
    },
    {
        NotificationID::AlarmElectricalControlSystemComms,
        NotificationData::NotificationLevel::Alarm,
        "Electrical Sys. Comms{: [E]}"
    },
    // Electrical System Notifications:
    {
        NotificationID::AlarmACIsolatorsOpen,
        NotificationData::NotificationLevel::Alarm,
        "AC Isolators Open: [E]"
    },
    {
        NotificationID::AlarmBatteryCellTemperatureCriticallyHigh,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Cell T. High{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryCellTemperatureLow,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Cell T. Low{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryCellVoltageHigh,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Cell Voltage{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryControllerFault,
        NotificationData::NotificationLevel::Alarm,
        "Battery Controller{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryConverterComms,
        NotificationData::NotificationLevel::Alarm,
        "Batt. DC-DC Comms{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryConverterCooling,
        NotificationData::NotificationLevel::Alarm,
        "Batt. DC-DC Cool.{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryConverterCurrentHigh,
        NotificationData::NotificationLevel::Alarm,
        "Batt. DC-DC Curr.{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryConverterEmergencyStop,
        NotificationData::NotificationLevel::Alarm,
        "Batt. DC-DC E-Stop{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryConverterFault,
        NotificationData::NotificationLevel::Alarm,
        "Batt. DC-DC{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryConverterLocalControl,
        NotificationData::NotificationLevel::Alarm,
        "Batt. DC-DC Local{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryConverterTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "Batt. DC-DC Temp.{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryConverterVoltageHigh,
        NotificationData::NotificationLevel::Alarm,
        "Batt. DC-DC Volt.{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryCooling,
        NotificationData::NotificationLevel::Alarm,
        "Battery Cooling{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryCurrentHigh,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Current High{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryEmergencyStop,
        NotificationData::NotificationLevel::Alarm,
        "Battery E-Stop{: [E]}"
    },
    {
        NotificationID::AlarmBatteryFault,
        NotificationData::NotificationLevel::Alarm,
        "Battery Fault{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryFilterCoilPackTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Filt. Temp.{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryFuse,
        NotificationData::NotificationLevel::Alarm,
        "Battery Fuse Fault{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryInterlocked,
        NotificationData::NotificationLevel::Alarm,
        "Battery Interlock{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryLocalControl,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Local Cntrl{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryLowStateOfCharge,
        NotificationData::NotificationLevel::Alarm,
        "Battery Low Charge{: [E]}"
    },
    {
        NotificationID::AlarmBatteryMaintenanceChargeNeeded,
        NotificationData::NotificationLevel::Alarm,
        "Maintenance Charge{: [E]}"
    },
    {
        NotificationID::AlarmBatterySpaceDoorOpen,
        NotificationData::NotificationLevel::Alarm,
        "Battery Space Door{: [E]}"
    },
    {
        NotificationID::AlarmBatterySpaceFireDetected,
        NotificationData::NotificationLevel::Alarm,
        "Battery Space Fire{: [E]}"
    },
    {
        NotificationID::AlarmBatterySpaceFireDetection,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Fire Detection{: [E]}"
    },
    {
        NotificationID::AlarmBatterySpaceGasDetected,
        NotificationData::NotificationLevel::Alarm,
        "Battery Space Gas{: [E]}"
    },
    {
        NotificationID::AlarmBatterySpaceGasDetection,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Gas Detection{: [E]}"
    },
    {
        NotificationID::AlarmBatterySpaceAmbientTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "Battery Ambient Temp.{: [E]}"
    },
    {
        NotificationID::AlarmBatteryTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "Battery Temp. High{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryTemperatureLow,
        NotificationData::NotificationLevel::Alarm,
        "Battery Temp. Low{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryVoltageHigh,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Voltage High{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryVoltageLow,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Voltage Low{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmCoolerFuse,
        NotificationData::NotificationLevel::Alarm,
        "Cooler Fuse Fault{: [E]}"
    },
    {
        NotificationID::AlarmDCLinkFault,
        NotificationData::NotificationLevel::Alarm,
        "DC-Link Fault{: [E]}"
    },
    {
        NotificationID::AlarmDCLinkVoltageHigh,
        NotificationData::NotificationLevel::Alarm,
        "DC-Link Voltage High{: [E]}"
    },
    {
        NotificationID::AlarmDCLinkVoltageLow,
        NotificationData::NotificationLevel::Alarm,
        "DC-Link Voltage Low{: [E]}"
    },
    {
        NotificationID::AlarmDCLinkVoltageMeasurement,
        NotificationData::NotificationLevel::Alarm,
        "DC-Link Voltage Meas.{: [E]}"
    },
    {
        NotificationID::AlarmElectricMachineFault,
        NotificationData::NotificationLevel::Alarm,
        "Electric Machine Fault: [E]"
    },
    {
        NotificationID::AlarmElectricMachineTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "Elec. Mach. Temp. High: [E]"
    },
    {
        NotificationID::AlarmElectricMachineTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        "E.M. Temp. Sensor: [E]"
    },
    {
        NotificationID::AlarmElectricPropulsionCooling,
        NotificationData::NotificationLevel::Alarm,
        "Elec. Mach. Cooling: [E]"
    },
    {
        NotificationID::AlarmElectricalControlSystemFault,
        NotificationData::NotificationLevel::Alarm,
        "Elec. Cntrl Sys. Fault{: [E]}"
    },
    {
        NotificationID::AlarmElectricalSystem24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        "Elec. Sys. 24V Redund.{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterComms,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. Comms{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterCurrentHigh,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. Current{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterEmergencyStop,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. E-Stop{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterFault,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. Fault{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterFuse,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. Fuse Fault{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterLocalControl,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. In Local{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterPowerLimit,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. Power Limit{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterVoltageHigh,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. Volt. High{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterDCLinkVoltageLow,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. Volt. Low{: [E]}"
    },
    {
        NotificationID::WarnBatteryConverterTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "Batt. DC-DC Temp.{: [E]}{ [I]}"
    },
    {
        NotificationID::WarnBatteryCurrentHigh,
        NotificationData::NotificationLevel::Warning,
        "Batt. Current High{: [E]}{ [I]}"
    },
    {
        NotificationID::WarnBatteryFilterCoilPackTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "Batt. Filt. Temp.{: [E]}{ [I]}"
    },
    {
        NotificationID::WarnBatteryTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "Battery Temp. High{: [E]}{ [I]}"
    },
    {
        NotificationID::WarnBatteryVoltageLow,
        NotificationData::NotificationLevel::Warning,
        "Batt. Voltage Low{: [E]}{ [I]}"
    },
    {
        NotificationID::WarnDCLinkVoltageHigh,
        NotificationData::NotificationLevel::Warning,
        "DC-Link Voltage High{: [E]}"
    },
    {
        NotificationID::WarnDCLinkVoltageLow,
        NotificationData::NotificationLevel::Warning,
        "DC-Link Voltage Low{: [E]}"
    },
    {
        NotificationID::WarnElectricMachineTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "Elec. Mach. Temp. High: [E]"
    },
    {
        NotificationID::WarnPropulsionInverterTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "P. Invert. Temp. High{: [E]}"
    },
    {
        NotificationID::WarnHybridTransitionFailedToEngageGearbox,
        NotificationData::NotificationLevel::Warning,
        "Failed to Engage GB: [J]"
    },
    {
        NotificationID::WarnHybridTransitionFailedToDisengageGearbox,
        NotificationData::NotificationLevel::Warning,
        "Failed to Disengage GB: [J]"
    },
    // Waianakarua Notifications:
    {
        NotificationID::WarnBackflushUnavailable,
        NotificationData::NotificationLevel::Warning,
        "Backflush Unavailable: [J]"
    },
    {
        NotificationID::WarnTransferDeniedNeedsNeutralIdle,
        NotificationData::NotificationLevel::Warning,
        "Transfer Denied"
    },
    {
        NotificationID::WarnTransferDeniedNeedsNeutralCentredController,
        NotificationData::NotificationLevel::Warning,
        "Transfer Denied"
    },
    {
        NotificationID::WarnGearboxControlUnavailableNotInRemote,
        NotificationData::NotificationLevel::Warning,
        "GB Control Unavail.: [J]"
    },
    {
        NotificationID::WarnGearboxControlUnavailableEngineInLocal,
        NotificationData::NotificationLevel::Warning,
        "GB Control Unavail.: [J]"
    },
    {
        NotificationID::WarnGearboxControlUnavailableNotInDiesel,
        NotificationData::NotificationLevel::Warning,
        "GB Control Unavail.: [J]"
    },
    {
        NotificationID::WarnHybridTransitionFailedToEngageAuxiliaryClutch,
        NotificationData::NotificationLevel::Warning,
        "PTI/PTO Engage Fail: [J]"
    },
    {
        NotificationID::WarnHybridTransitionFailedToDisengageAuxiliaryClutch,
        NotificationData::NotificationLevel::Warning,
        "PTI/PTO Disengage Fail: [J]"
    },
    {
        NotificationID::AlarmAuxiliaryClutchUncommandedChange,
        NotificationData::NotificationLevel::Alarm,
        "PTI/PTO Clutch Control: [J]"
    },
    {
        NotificationID::AlarmInternalCombustionAndElectricMachineRPMControlConflict,
        NotificationData::NotificationLevel::Alarm,
        "E.M./Diesel Conflict: [J]"
    },
    {
        NotificationID::AlarmExternalHybridFeedbackLost,
        NotificationData::NotificationLevel::Alarm,
        "External Hybrid Feedback Lost"
    },
    // Waiapu Notifications:
    {
        NotificationID::WarnBowThrusterActivated,
        NotificationData::NotificationLevel::Warning,
        "Bow Thruster Activated"
    },
    {
        NotificationID::WarnBowThrusterDeactivated,
        NotificationData::NotificationLevel::Warning,
        "Bow Thruster Deactivated"
    },
    {
        NotificationID::WarnBowThrusterActivationDenied,
        NotificationData::NotificationLevel::Warning,
        "Bow Thruster Activation Denied"
    },
    {
        NotificationID::WarnBowThrusterOperationPausedForRecovery,
        NotificationData::NotificationLevel::Warning,
        "Bow Thruster Paused For Recovery"
    },
    {
        NotificationID::AlarmBowThrusterHydraulicOilPressureTooLow,
        NotificationData::NotificationLevel::Alarm,
        "Bow Thruster Hyd.Oil Press Low"
    },
    {
        NotificationID::AlarmBowThrusterHydraulicOilPressureTooHigh,
        NotificationData::NotificationLevel::Alarm,
        "Bow Thruster Hyd.Oil Press High"
    },
    {
        NotificationID::AlarmBowThrusterHydraulicOilLevelTooLow,
        NotificationData::NotificationLevel::Alarm,
        "Bow Thruster Hyd.Oil Level Low"
    },
    {
        NotificationID::AlarmBowThrusterHydraulicSensorLost,
        NotificationData::NotificationLevel::Alarm,
        "Bow Thruster Hyd.Sensor Lost"
    },
    {
        NotificationID::AlarmBowThrusterHydraulicOilTemperatureTooHigh,
        NotificationData::NotificationLevel::Alarm,
        "Bow Thruster Hyd.Oil Temp High"
    },
    {
        NotificationID::AlarmBowThrusterFaultInputActive,
        NotificationData::NotificationLevel::Alarm,
        "Bow Thruster Fault Input Active"
    },
    {
        NotificationID::AlarmBowThrusterNotDeployed,
        NotificationData::NotificationLevel::Alarm,
        "Thruster Not Deployed"
    },
    {
        NotificationID::AlarmBowThrusterDeployed,
        NotificationData::NotificationLevel::Alarm,
        "Thruster Deployed"
    },
    {
        NotificationID::AlarmBowThrusterActive,
        NotificationData::NotificationLevel::Alarm,
        "Thruster Active"
    },
    {
        NotificationID::AlarmBowThrusterPortSolenoidCurrentFault,
        NotificationData::NotificationLevel::Alarm,
        "Bow Thruster Port Solenoid Fault"
    },
    {
        NotificationID::AlarmBowThrusterStarboardSolenoidCurrentFault,
        NotificationData::NotificationLevel::Alarm,
        "Bow Thruster Stbd Solenoid Fault"
    },
    {
        NotificationID::AlarmBowThrusterRPMFollowUpFault,
        NotificationData::NotificationLevel::Alarm,
        "Bow Thruster RPM Follow Fault"
    },
    {
        NotificationID::AlarmBowThrusterRPMSensorLost,
        NotificationData::NotificationLevel::Alarm,
        "Bow Thruster RPM Sensor Lost"
    },
    {
        NotificationID::WarnBowThrusterRecoveryCompleted,
        NotificationData::NotificationLevel::Warning,
        "Bow Thruster Recovered"
    },
    // Waiaruhe Notifications:
    {
        NotificationID::AlarmElectricMachineLocalControlActive,
        NotificationData::NotificationLevel::Alarm,
        "E.M. Local Control: [J]"
    },
    {
        NotificationID::WarnGearboxControlUnavailableElectricMachineInLocal,
        NotificationData::NotificationLevel::Warning,
        "GB Control Unavail.: [J]"
    },
    {
        NotificationID::WarnDriveEngagementInhibited,
        NotificationData::NotificationLevel::Warning,
        "Engagement Inhibit: [J]"
    },
    {
        NotificationID::WarnDriveDisengagementInhibited,
        NotificationData::NotificationLevel::Warning,
        "Disengagement Inhibit: [J]"
    },
    // ShaftBrake Notifications:
    {
        NotificationID::WarnShaftBrakeActivated,
        NotificationData::NotificationLevel::Warning,
        " Shaft Brake Activated: [J]"
    },
    {
        NotificationID::WarnShaftBrakeInhibited,
        NotificationData::NotificationLevel::Warning,
        "Shaft Brake Inhibited: [J]"
    },
    {
        NotificationID::AlarmShaftBrakeEngagedFault,
        NotificationData::NotificationLevel::Alarm,
        "Shaft Brake Engaged: [J]"
    },
    {
        NotificationID::AlarmShaftBrakeFollowupFault,
        NotificationData::NotificationLevel::Alarm,
        "Shaft Brake Followup: [J]"
    },
    {
        NotificationID::AlarmShaftBrakeFailure,
        NotificationData::NotificationLevel::Alarm,
        "Shaft Brake Failure: [J]"
    },
    {
        NotificationID::AlarmShaftBrakeOutputFault,
        NotificationData::NotificationLevel::Alarm,
        "Brake Output Fault: [J]"
    },
    // Waiariki Notifications:
    {
        NotificationID::WarnAutomaticGearboxActivationDenied,
        NotificationData::NotificationLevel::Warning,
        "Denied: [J]"
    },
    {
        NotificationID::WarnGearChangeDenied,
        NotificationData::NotificationLevel::Warning,
        "Denied: [J]"
    },
    {
        NotificationID::AlarmJETfighterOnOffInputFault,
        NotificationData::NotificationLevel::Alarm,
        "JETfighter Activate: [J]"
    },
    {
        NotificationID::AlarmJETfighterThrottleIdleInputFault,
        NotificationData::NotificationLevel::Alarm,
        "JETfighter Idle: [J]"
    },
    {
        NotificationID::AlarmJETfighterThrottleInputFault,
        NotificationData::NotificationLevel::Alarm,
        "JETfighter Thr Input: [J]"
    },
    {
        NotificationID::WarnJETfighterPriming,
        NotificationData::NotificationLevel::Warning,
        "JETfighter Priming: [J]"
    },
    {
        NotificationID::WarnJETfighterActive,
        NotificationData::NotificationLevel::Warning,
        "JETfighter Active: [J]"
    },
    {
        NotificationID::WarnJETfighterPumpStationActive,
        NotificationData::NotificationLevel::Warning,
        "Pump Station Active: [J]"
    },
    {
        NotificationID::WarnJETfighterDeactivated,
        NotificationData::NotificationLevel::Warning,
        "JETfighter Deactivated: [J]"
    },
    {
        NotificationID::WarnJETfighterDeniedOperatingPosition,
        NotificationData::NotificationLevel::Warning,
        "JETfighter Denied: [J]"
    },
    {
        NotificationID::WarnJETfighterDeniedThrottleTooHigh,
        NotificationData::NotificationLevel::Warning,
        "JETfighter Denied: [J]"
    },
    {
        NotificationID::WarnJETfighterDeniedGearboxEngaged,
        NotificationData::NotificationLevel::Warning,
        "JETfighter Denied: [J]"
    },
    {
        NotificationID::WarnJETfighterDeniedCriteriaNotMet,
        NotificationData::NotificationLevel::Warning,
        "JETfighter Denied: [J]"
    },
    {
        NotificationID::WarnJETfighterDeniedThreeAxisInControl,
        NotificationData::NotificationLevel::Warning,
        "JETfighter Denied: [J]"
    },
    {
        NotificationID::WarnJETfighterExternalFaultInput,
        NotificationData::NotificationLevel::Warning,
        "JETfighter External Fault Input"
    },
    {
        NotificationID::AlarmJETfighterExternalThrottleDemandTooLow,
        NotificationData::NotificationLevel::Alarm,
        "Ext Throttle Dmd Low: [J]"
    },
    {
        NotificationID::AlarmJETfighterExternalThrottleDemandTooHigh,
        NotificationData::NotificationLevel::Alarm,
        "Ext Throttle Dmd High: [J]"
    },
    {
        NotificationID::AlarmJETfighterPumpClutchActive,
        NotificationData::NotificationLevel::Alarm,
        "Fire Pump Clutch Active:[J]"
    },
    {
        NotificationID::AlarmJETfighterGearboxRatioControlFault,
        NotificationData::NotificationLevel::Alarm,
        "Gear Ratio Ctrl Fault: [J]"
    },
    {
        NotificationID::AlarmPropulsionLineExtendedIOFault,
        NotificationData::NotificationLevel::Alarm,
        "Extended IO Fault: [J]"
    },
    // MORE Waiaruhe Notifications:
    {
        NotificationID::AlarmElectricMachineInterfaceFaultPropulsionUnavailable,
        NotificationData::NotificationLevel::Alarm,
        "E.M. Interface: [J]"
    },
    {
        NotificationID::AlarmElectricMachineInterfaceFaultHybridUnavailable,
        NotificationData::NotificationLevel::Alarm,
        "E.M. Interface: [J]"
    },
    {
        NotificationID::AlarmElectricMachineControlCommsPropulsionUnavailable,
        NotificationData::NotificationLevel::Alarm,
        "E.M. Control Comms: [J]"
    },
    {
        NotificationID::AlarmElectricMachineControlCommsHybridUnavailable,
        NotificationData::NotificationLevel::Alarm,
        "E.M. Control Comms: [J]"
    },
    {
        NotificationID::WarnGearboxControlUnavailableShaftBrakeEngaged,
        NotificationData::NotificationLevel::Warning,
        "GB Control Unavail.: [J]"
    },
    {
        NotificationID::WarnGearboxControlUnavailableNoElectricMachineControl,
        NotificationData::NotificationLevel::Warning,
        "GB Control Unavail.: [J]"
    },
    // DP Control Notifications:
    {
        NotificationID::WarnDPxActivated,
        NotificationData::NotificationLevel::Warning,
        "DP[I] Activated: [J]"
    },
    {
        NotificationID::ConfirmDPDeactivated,
        NotificationData::NotificationLevel::Confirmation,
        "DP Control Deactivated"
    },
    {
        NotificationID::ConfirmDPxDeniedByLocal,
        NotificationData::NotificationLevel::Confirmation,
        "No DP[I] Control:Local Activated"
    },
    {
        NotificationID::ConfirmDPxDeniedByBackup,
        NotificationData::NotificationLevel::Confirmation,
        "No DP[I] Control:Backup Activated"
    },
    {
        NotificationID::ConfirmDPxDeniedByRemoteOverride,
        NotificationData::NotificationLevel::Confirmation,
        "No DP[I] Control:Remote Override"
    },
    {
        NotificationID::ConfirmDPxDeniedByDirect1,
        NotificationData::NotificationLevel::Confirmation,
        "No DP[I] Control:DP1 Activated"
    },
    {
        NotificationID::ConfirmDPxDeniedByDirect2,
        NotificationData::NotificationLevel::Confirmation,
        "No DP[I] Control:DP2 Activated"
    },
    {
        NotificationID::AlarmDPxDeniedEmergencyDisengage,
        NotificationData::NotificationLevel::Alarm,
        "No DP[I]: ED Active: [J]"
    },
    {
        NotificationID::AlarmDPxDeniedEngineLocal,
        NotificationData::NotificationLevel::Alarm,
        "No DP[I]: Engine Local: [J]"
    },
    {
        NotificationID::AlarmDPxDeniedGearboxNotInDrive,
        NotificationData::NotificationLevel::Alarm,
        "No DP[I]: Not In D: [J]"
    },
    {
        NotificationID::AlarmDPxDeniedNoGearboxControl,
        NotificationData::NotificationLevel::Alarm,
        "No DP[I]: Gearbox Ctrl: [J]"
    },
    {
        NotificationID::AlarmDPxDeniedNoEngineControl,
        NotificationData::NotificationLevel::Alarm,
        "No DP[I]: Engine Ctrl: [J]"
    },
    {
        NotificationID::AlarmDPxDeniedNoJetControl,
        NotificationData::NotificationLevel::Alarm,
        "No DP[I]: Jet Ctrl: [J]"
    },
    {
        NotificationID::AlarmDPxDeniedInvalidDemand,
        NotificationData::NotificationLevel::Alarm,
        "No DP[I]: Input OOR: [J]"
    },
    {
        NotificationID::AlarmNoDPxControl,
        NotificationData::NotificationLevel::Alarm,
        "No DP[I]: [J]"
    },
    // EHXGlassBridge Notifications:
    {
        NotificationID::AlarmExternalDisplayPowerRedundancyLost,
        NotificationData::NotificationLevel::Alarm,
        "External Display Redun. Supply"
    },
    {
        NotificationID::AlarmEHDUCommunicationsFromAVXLost,
        NotificationData::NotificationLevel::Alarm,
        "AVX Comms Lost"
    },
    {
        NotificationID::AlarmEHDUPropulsionCommunicationsFromAVXLost,
        NotificationData::NotificationLevel::Alarm,
        "AVX Propulsion Comms: [J]"
    },
    {
        NotificationID::AlarmEHDUXCICommunicationsFromAVXLost,
        NotificationData::NotificationLevel::Alarm,
        "AVX XCI Communications Lost"
    },
    {
        NotificationID::AlarmLostElectricalSystemInterface,
        NotificationData::NotificationLevel::Alarm,
        "Elec. Sys. Interface{: [E]}"
    },
    {
        NotificationID::AlarmLostElectricalSystemInterfaceRedundancy,
        NotificationData::NotificationLevel::Alarm,
        "Elec. Sys. Int. Redun.{: [E]}"
    },
    {
        NotificationID::AlarmBatteryControllerRedundancy,
        NotificationData::NotificationLevel::Alarm,
        "BSC Redundancy{: [E]}"
    },
    {
        NotificationID::AlarmElectricalControlSystemRedundancy,
        NotificationData::NotificationLevel::Alarm,
        "ECS Redundancy{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorEngineFault,
        NotificationData::NotificationLevel::Alarm,
        "G. Engine Fault{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorEngineEmergencyStopActivated,
        NotificationData::NotificationLevel::Alarm,
        "G. Engine E-Stop{: [E]}"
    },
    {
        NotificationID::WarnGeneratorElectricMachineTemperatureTooHigh,
        NotificationData::NotificationLevel::Warning,
        "G. E.M. Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorElectricMachineTemperatureTooHigh,
        NotificationData::NotificationLevel::Alarm,
        "G. E.M. Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorElectricMachineTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        "G. E.M. Temp. Sensor{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorInverterFault,
        NotificationData::NotificationLevel::Alarm,
        "G. Invert. Fault{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorInverterEmergencyStopActivated,
        NotificationData::NotificationLevel::Alarm,
        "G. Invert. E-Stop{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorInverterCommsFault,
        NotificationData::NotificationLevel::Alarm,
        "G. Invert. Comms{: [E]}"
    },
    {
        NotificationID::WarnGeneratorInverterTemperatureTooHigh,
        NotificationData::NotificationLevel::Warning,
        "G. Invert. Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorInverterTemperatureTooHigh,
        NotificationData::NotificationLevel::Alarm,
        "G. Invert. Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorInverterPowerLimit,
        NotificationData::NotificationLevel::Alarm,
        "G. Invert. Power Limit{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorInverterResolverFault,
        NotificationData::NotificationLevel::Alarm,
        "G. Invert. Resolver{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorInverterEarthFault,
        NotificationData::NotificationLevel::Alarm,
        "G. Invert. Earth{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorInverterLocalControlComms,
        NotificationData::NotificationLevel::Alarm,
        "G. Invert. Local Comms{: [E]}"
    },
    {
        NotificationID::WarnElectricMachineBearingTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "E.M. B. Temp. High: [E]"
    },
    {
        NotificationID::AlarmElectricMachineBearingTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "E.M. B. Temp. High: [E]"
    },
    {
        NotificationID::WarnElectricMachineWindingTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "E.M. W. Temp. High: [E]"
    },
    {
        NotificationID::AlarmElectricMachineWindingTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "E.M. W. Temp. High: [E]"
    },
    {
        NotificationID::AlarmPropulsionInverterResolverFault,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. Resolver{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterEarthFault,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. Earth{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterLocalControlComms,
        NotificationData::NotificationLevel::Alarm,
        "P. Invert. Local Comms{: [E]}"
    },
    {
        NotificationID::WarnHouseLoadFilterTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "H. Filter Temp. High{: [E]}"
    },
    {
        NotificationID::WarnHouseLoadTransformerTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "H. Transf. Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        "H. Temp. Sensor{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadFilterTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "H. Filter Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadTransformerTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "H. Transf. Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadInverterFault,
        NotificationData::NotificationLevel::Alarm,
        "H. Inverter Fault{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadInverterLocalControl,
        NotificationData::NotificationLevel::Alarm,
        "H. Inverter In Local{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadInverterDCLinkVoltageLow,
        NotificationData::NotificationLevel::Alarm,
        "H. Invert. Volt. Low{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadInverterTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "H. Invert. Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadInverterEmergencyStop,
        NotificationData::NotificationLevel::Alarm,
        "H. Invert. E-Stop{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadInverterComms,
        NotificationData::NotificationLevel::Alarm,
        "H. Invert. Comms{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadInverterPowerLimit,
        NotificationData::NotificationLevel::Alarm,
        "H. Invert. Power Limit{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadInverterLocalControlComms,
        NotificationData::NotificationLevel::Alarm,
        "H. Invert. Local Comms{: [E]}"
    },
    {
        NotificationID::WarnHouseLoadInverterTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "H. Invert. Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmBatteryFilterCoilPackTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Filt. Pt100{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmElectricalControlSystemToBatteryStringControllerComms,
        NotificationData::NotificationLevel::Alarm,
        "ECS to BSC Comms{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmElectricPropulsion24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        "Elec. Prop. 24V Redund.[E]"
    },
    {
        NotificationID::AlarmBatteryConverter24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        "Bat DC-DC 24V Red.{: [E]}"
    },
    {
        NotificationID::AlarmDCLink24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        "DC-Link 24V Redund.{: [E]}"
    },
    {
        NotificationID::AlarmBatteryCellTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Cell T. High{: [E]}{ [I]}"
    },
    {
        NotificationID::WarnBatteryCellVoltageHigh,
        NotificationData::NotificationLevel::Warning,
        "Batt. Cell V. High{: [E]}{ [I]}"
    },
    {
        NotificationID::WarnBatteryCellVoltageLow,
        NotificationData::NotificationLevel::Warning,
        "Batt. Cell V. Low{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryCellVoltageLow,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Cell V. Low{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatterySafetyShutdown,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Safety S/D{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryGroundFault,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Ground{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryContactorFault,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Contactor{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryLowTemperatureChargeCurrentHigh,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Low T. Chrge{: [E]}{ [I]}"
    },
    {
        NotificationID::WarnBatteryInternalComms,
        NotificationData::NotificationLevel::Warning,
        "Batt. Int. Comms{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryCoolantLeak,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Coolant Leak{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryCoolantTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Cool. T. Hi{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryCoolantTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Cool. T. S.{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmExternalElectricAndHybridInputFault,
        NotificationData::NotificationLevel::Alarm,
        "External Display Lost: [S]"
    },
    {
        NotificationID::AlarmElectricalSystemModeControlFault,
        NotificationData::NotificationLevel::Alarm,
        "Elec. Sys. Mode Cntrl{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorStartedUnexpectedly,
        NotificationData::NotificationLevel::Alarm,
        "G. Started{: [E]}"
    },
    {
        NotificationID::AlarmBatteryHVILFault,
        NotificationData::NotificationLevel::Alarm,
        "Battery HVIL{: [E]}{ [I]}"
    },
    {
        NotificationID::WarnBatteryInternalCommsRedundancy,
        NotificationData::NotificationLevel::Warning,
        "Batt. Int. Red.{: [E]}{ [I]}"
    },
    {
        NotificationID::WarnBatteryServiceRequired,
        NotificationData::NotificationLevel::Warning,
        "Batt. Service{: [E]}{ [I]}"
    },
    {
        NotificationID::WarnBatteryPreChargeFailed,
        NotificationData::NotificationLevel::Warning,
        "Batt. Pre-charge{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryControllerCommsRedundancy,
        NotificationData::NotificationLevel::Alarm,
        "BSC Comms Redundancy{: [E]}"
    },
    {
        NotificationID::WarnDCLinkTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "DC-Link Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmDCLinkTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "DC-Link Temp. High{: [E]}"
    },
    {
        NotificationID::AlarmElectricalControlSystemHardwareFault,
        NotificationData::NotificationLevel::Alarm,
        "ECS Hardware Fault{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorInverter24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        "Generator 24V Red.{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadInverter24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        "House Load 24V Red.{: [E]}"
    },
    {
        NotificationID::AlarmPropulsionInverterEmergencyStopInput,
        NotificationData::NotificationLevel::Alarm,
        "P. E-Stop Input{: [E]}"
    },
    {
        NotificationID::WarnElectricalControlSystemHardwareFault,
        NotificationData::NotificationLevel::Warning,
        "ECS Hardware Fault{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorEngineStartFailed,
        NotificationData::NotificationLevel::Alarm,
        "G. Engine Start Failed{: [E]}"
    },
    {
        NotificationID::WarnGeneratorEngineNoLongerReady,
        NotificationData::NotificationLevel::Warning,
        "G. Engine Not Ready{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorEngineNoLongerReady,
        NotificationData::NotificationLevel::Alarm,
        "G. Engine Not Ready{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorEmergencyStart,
        NotificationData::NotificationLevel::Alarm,
        "Generator E. Start{: [E]}"
    },
    {
        NotificationID::WarnGeneratorEngineFault,
        NotificationData::NotificationLevel::Warning,
        "G. Engine Fault{: [E]}"
    },
    {
        NotificationID::AlarmShoreChargingSequenceFailed,
        NotificationData::NotificationLevel::Alarm,
        "Shore Charging Seq{: [E]}"
    },
    {
        NotificationID::AlarmShoreChargingFault,
        NotificationData::NotificationLevel::Alarm,
        "Shore Charg. HW Fault{: [E]}"
    },
    {
        NotificationID::AlarmShoreChargingChargerIncompatible,
        NotificationData::NotificationLevel::Alarm,
        "Charger Incompatible{: [E]}"
    },
    {
        NotificationID::AlarmShoreChargingChargerFault,
        NotificationData::NotificationLevel::Alarm,
        "Shore Charger Fault{: [E]}"
    },
    {
        NotificationID::AlarmShoreChargingControllerFault,
        NotificationData::NotificationLevel::Alarm,
        "Charge Controller{: [E]}"
    },
    {
        NotificationID::AlarmShoreChargingControllerComms,
        NotificationData::NotificationLevel::Alarm,
        "Charg. Ctrl. Comms.{: [E]}"
    },
    {
        NotificationID::AlarmShoreChargingSafetyShutdown,
        NotificationData::NotificationLevel::Alarm,
        "Shore Charg. Shutdown{: [E]}"
    },
    {
        NotificationID::AlarmShoreChargeController24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        "Shore Chg. 24V Redund.{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorStoppedUnexpectedly,
        NotificationData::NotificationLevel::Alarm,
        "G. Stopped{: [E]}"
    },
    {
        NotificationID::AlarmBatteryCellsOutOfBalance,
        NotificationData::NotificationLevel::Alarm,
        "Batt. Cell Balance{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmGeneratorInverterLocalControl,
        NotificationData::NotificationLevel::Alarm,
        "G. Inverter In Local{: [E]}"
    },
    {
        NotificationID::AlarmDCLinkInsulation,
        NotificationData::NotificationLevel::Alarm,
        "DC-Link Insulation{: [E]}"
    },
    {
        NotificationID::WarnBowThrusterAvailable,
        NotificationData::NotificationLevel::Alarm,
        "Unknown"
    },
    {
        NotificationID::WarnBowThrusterUnavailable,
        NotificationData::NotificationLevel::Alarm,
        "Unknown"
    },
    {
        NotificationID::WarnBatteryLowStateOfCharge,
        NotificationData::NotificationLevel::Warning,
        "Battery Low Charge{: [E]}{ [I]}"
    },
    {
        NotificationID::AlarmBatteryLowStateOfChargeAndGeneratorStarted,
        NotificationData::NotificationLevel::Alarm,
        "Battery Low Charge{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadInverterBreakerOpen,
        NotificationData::NotificationLevel::Alarm,
        "H. Inverter Breaker{: [E]}"
    },
    {
        NotificationID::WarnShoreChargingTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        "Shore Charg. Temp High{: [E]}"
    },
    {
        NotificationID::AlarmShoreChargingTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        "S. Charge Temp. Sensor{: [E]}"
    },
    {
        NotificationID::AlarmShoreChargingTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        "Shore Charg. Temp High{: [E]}"
    },
    {
        NotificationID::AlarmBatteryConnectionFailed,
        NotificationData::NotificationLevel::Alarm,
        "Battery Connection{: [E]}"
    },
    {
        NotificationID::AlarmGeneratorControlFault,
        NotificationData::NotificationLevel::Alarm,
        "G. Control Fault{: [E]}"
    },
    {
        NotificationID::AlarmDCLinkInsulationMonitorDisabledUnexpectedly,
        NotificationData::NotificationLevel::Alarm,
        "Ins. Monitor Disabled{: [E]}"
    },
    {
        NotificationID::AlarmHouseLoadControlFault,
        NotificationData::NotificationLevel::Alarm,
        "House L. Control Fault{: [E]}"
    },
};
// Data validation (strictly less than to account for the requirement for null terminator):
// Release 1.1 Notifications:
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmAndInstructToDeactivateBackup summary is too long to fit" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmTransferSuccess summary is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmAutopilotEngaged summary is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmBackflushEngaged summary is too long to fit" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "WarnTransferDenied summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "WarnGearShiftInhibited summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnThrottleShutdown summary is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "WarnAutopilotEngaged summary is too long to fit" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "WarnAutopilotDisengaged summary is too long to fit" );
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "WarnAutopilotEngagementDenied summary is too long to fit" );
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "WarnAutopilotEngagementDeniedAlignment summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBackflushThrottleTooHigh summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBackflushEngagedTooLong summary is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "WarnSystemRedundancyLost summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "WarnPropulsionSystemRedundancyLost summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlStationRedundancyLost summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "WarnDisplayAcknowledgeInputFault summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "WarnEmergencyAllJetsDisengaged summary is too long to fit" );
static_assert( 14 < SummaryNotificationData::MaximumSummaryTextLength, "WarnNetworkError summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupOnOffInputFault summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupThrottleInputFault summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupGearboxInputFault summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupSteeringInputFault summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupReverseInputFault summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupInputSomeLost summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupInputAllLost summary is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupLampControlFault summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteTakeControlInputFault summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteThrottleInputFault summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteGearboxInputFault summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteSteeringInputFault summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteReverseInputFault summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteThrottleDemandLost summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteGearboxDemandLost summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteSteeringDemandLost summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteReverseDemandLost summary is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteLampControlFault summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisplayNavigationInputFault summary is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisplayLampControlFault summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisplaySounderControlFault summary is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetSteeringControlFault summary is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetReverseControlFault summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmThrottleFeedbackFault summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmGearboxFeedbackFault summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetSteeringFeedbackFault summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetReverseFeedbackFault summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmThrottleControl summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmGearboxControl summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmGearboxUncommandedChange summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteHelmLost summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteReverseLeverLost summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteThrottleLeverLost summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteControlStationLost summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetControlLost summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmPropulsionSystemLost summary is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisplayLeaderLost summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "DEPRECATEDAlarmRemotePowerFaultAtStation summary is too long to fit" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "DEPRECATEDAlarmRemotePowerFault summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "DEPRECATEDAlarmPropulsionSystemPowerFault summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmControlSystemPowerFault summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilLevelLow summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilTempHigh summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicSensorLost summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetFreewheeling summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftRPMSensorLost summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmEngineRPMSensorLost summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmEngineTempHigh summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupActivated summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmAutopilotControlError summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmSystemBindingError summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmPropulsionBindingError summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmSystemRedundancyLost summary is too long to fit" );
static_assert( 7 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmUnknownNotification summary is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "TooManyNotifications summary is too long to fit" );
// Release 1.2 Notifications:
static_assert( 10 < SummaryNotificationData::MaximumSummaryTextLength, "WarnNoRemoteControlSetInControl summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetShaftNotRotating summary is too long to fit" );
// Release 2 Notifications:
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteVirtualAnchorInputFault summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteStationKeepingInputFault summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteMouseBoatButtonError summary is too long to fit" );
// Release 2.1 Notifications:
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlModeAndActionActivated summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlModeAndActionDeactivated summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlModeAndActionChangeDenied summary is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "DEPRECATEDWarnJETanchorSetPointApplied summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorFault summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorPoorGPSQuality summary is too long to fit" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETanchorNoDifferentialGPS summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorMaximumThrust summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETanchorMaximumThrust summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorCannotHoldPosition summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETanchorCannotHoldPosition summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorCannotHoldHeading summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETanchorCannotHoldHeading summary is too long to fit" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "WarnVirtualAnchorSwing summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETanchorFunctionNotAvailable summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnTransferDeniedNeedsUnlock summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlTransferLocked summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlTransferUnlocked summary is too long to fit" );
// Release 2.1 Jet Faults Notifications:
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilPressureLow summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilPressureHigh summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilLevelLow summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilTempHigh summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilPressureCritical summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilSensorLost summary is too long to fit" );
// Other Release 2.1 Notifications:
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteCombinedInputFault summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmCheckBackupControl summary is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "WarnEngineStartInhibited summary is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisallowedGPSSoftwareVersion summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalActivated summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisplayLost summary is too long to fit" );
// Acheron Notifications:
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalOnOffInputFault summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalThrottleInputFault summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalGearboxInputFault summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalSteeringInputFault summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalReverseInputFault summary is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalNavigationInputFault summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalAlarmSilenceInputFault summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalDisplayControlFault summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalInputLost summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmInterlocksOverridden summary is too long to fit" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "WarnSystemTimeNotSet summary is too long to fit" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmVoyageDataRecorderInterfaceFault summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmRegistrationRequired summary is too long to fit" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmAndInstructToDeactivateLocal summary is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmAndInstructPropulsionLinesNotRemoteControllable summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmAndInstructBackupPrecludedByLocal summary is too long to fit" );
// Buller Notifications:
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorPrecludedFault summary is too long to fit" );
// Clutha Notifications:
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHandHeldRemoteDisconnected summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmSystemConstraintsExceeded summary is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmFailsafeDisconnected summary is too long to fit" );
// Dart Notifications:
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmEngineLocalControlActive summary is too long to fit" );
// Edison Notifications:
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnPropulsionLineNetworkError summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETlinkAddressClaimFailure summary is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETlinkDemandTimeout summary is too long to fit" );
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteBackupActivated summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmCannotControlHeadingAndVelocity summary is too long to fit" );
// Electrical System Control Notifications:
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Control summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Feedback summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Status Lost summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Electric Machine Forced Neutral summary is too long to fit" );
// Electrical System Interface Notifications:
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Controller Comms summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical Control System Comms summary is too long to fit" );
// Electrical System Notifications:
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm AC-Isolators Open summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cell Temperature Critically High summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cell Temperature Low summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cell Voltage High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Controller Fault summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Comms summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Cooling summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Current High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Emergency Stop summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Fault summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Local Control summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Temperature High summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Voltage High summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cooling summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Current High summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Emergency Stop summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Fault summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Filter Coil Pack Temperature High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Fuse summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Interlocked summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Local Control summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Low State Of Charge summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Maintenance Charge Needed summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Door Open summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Fire Detected summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Fire Detection summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Gas Detected summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Gas Detection summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Ambient Temperature High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Temperature High summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Temperature Low summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Voltage High summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Voltage Low summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Cooler Fuse summary is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Fault summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Voltage High summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Voltage Low summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Voltage Measurement summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Fault summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Temperature High summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Temperature Sensor summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Propulsion Cooling summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical Control System Fault summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical System 24V Supply Redundancy summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Comms summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Current High summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Emergency Stop summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Fault summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Fuse summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Local Control summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Power Limit summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Temperature High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Voltage High summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter DC-Link Voltage Low summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Converter Temperature High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Current High summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Filter Coil Pack Temperature High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Temperature High summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Voltage Low summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn DC-Link Voltage High summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn DC-Link Voltage Low summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Electric Machine Temperature High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Propulsion Inverter Temperature High summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Hybrid Transition Failed To Engage Gearbox summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Hybrid Transition Failed To Disengage Gearbox summary is too long to fit" );
// Waianakarua Notifications:
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Backflush Unavailable summary is too long to fit" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Transfer Denied Needs Neutral Idle summary is too long to fit" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Transfer Denied Needs Neutral Centred Controller summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable Not In Remote summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable Engine In Local summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable Not In Diesel summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Hybrid Transition Failed To Engage Auxiliary Clutch summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Hybrid Transition Failed To Disengage Auxiliary Clutch summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Auxiliary Clutch Uncommanded Change summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Internal Combustion And Electric Machine RPM Control Conflict summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm External Hybrid Feedback Lost summary is too long to fit" );
// Waiapu Notifications:
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterActivated summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterDeactivated summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterActivationDenied summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterOperationPausedForRecovery summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterHydraulicOilPressureTooLow summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterHydraulicOilPressureTooHigh summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterHydraulicOilLevelTooLow summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterHydraulicSensorLost summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterHydraulicOilTemperatureTooHigh summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterFaultInputActive summary is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterNotDeployed summary is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterDeployed summary is too long to fit" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterActive summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterPortSolenoidCurrentFault summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterStarboardSolenoidCurrentFault summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterRPMFollowUpFault summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterRPMSensorLost summary is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterRecoveryCompleted summary is too long to fit" );
// Waiaruhe Notifications:
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Local Control Active summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable Electric Machine In Local summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "WarnDriveEngagementInhibited summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "WarnDriveDisengagementInhibited summary is too long to fit" );
// ShaftBrake Notifications:
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "WarnShaftBrakeActivated summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "WarnShaftBrakeInhibited summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeEngagedFault summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeFollowupFault summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeFailure summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeOutputFault summary is too long to fit" );
// Waiariki Notifications:
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "WarnAutomaticGearboxActivationDenied summary is too long to fit" );
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "WarnGearChangeDenied summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm JETfighter OnOff Input Fault summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm JETfighter Throttle Idle Input Fault summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm JETfighter Throttle Input Fault summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterPriming summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterActive summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterPumpStationActive summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeactivated summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeniedOperatingPosition summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeniedThrottleTooHigh summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeniedGearboxEngaged summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeniedCriteriaNotMet summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeniedThreeAxisInControl summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterExternalFaultInput summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterExternalThrottleDemandTooLow summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterExternalThrottleDemandTooHigh summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterPumpClutchActive summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterGearboxRatioControlFault summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmPropulsionLineExtendedIOFault summary is too long to fit" );
// MORE Waiaruhe Notifications:
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Interface Fault Propulsion Unavailable summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Interface Fault Hybrid Unavailable summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Control Comms Propulsion Unavailable summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Control Comms Hybrid Unavailable summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable Shaft Brake Engaged summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable No Electric Machine Control summary is too long to fit" );
// DP Control Notifications:
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnDPxActivated summary is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPDeactivated summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPxDeniedByLocal summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPxDeniedByBackup summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPxDeniedByRemoteOverride summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPxDeniedByDirect1 summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPxDeniedByDirect2 summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedEmergencyDisengage summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedEngineLocal summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedGearboxNotInDrive summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedNoGearboxControl summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedNoEngineControl summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedNoJetControl summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedInvalidDemand summary is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmNoDPxControl summary is too long to fit" );
// EHXGlassBridge Notifications:
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm External Display Power Redundancy Lost summary is too long to fit" );
static_assert( 14 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm EHDU Communications From AVX Lost summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm EHDU Propulsion Communications From AVX Lost summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm EHDU XCI Communications From AVX Lost summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Lost Electrical System Interface summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Lost Electrical System Interface Redundancy summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Controller Redundancy summary is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical Control System Redundancy summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Engine Fault summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Engine Emergency Stop Activated summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Generator Electric Machine Temperature Too High summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Electric Machine Temperature Too High summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Electric Machine Temperature Sensor summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Fault summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Emergency Stop Activated summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Comms Fault summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Generator Inverter Temperature Too High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Temperature Too High summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Power Limit summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Resolver Fault summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Earth Fault summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Local Control Comms summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Electric Machine Bearing Temperature High summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Bearing Temperature High summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Electric Machine Winding Temperature High summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Winding Temperature High summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Resolver Fault summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Earth Fault summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Local Control Comms summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn House Load Filter Temperature High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn House Load Transformer Temperature High summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Temperature Sensor summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Filter Temperature High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Transformer Temperature High summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Fault summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Local Control summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter DC-Link Voltage Low summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Temperature High summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Emergency Stop summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Comms summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Power Limit summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Local Control Comms summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn House Load Inverter Temperature High summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Filter Coil Pack Temperature Sensor summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical Control System To Battery String Controller Comms summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Propulsion 24V Supply Redundancy summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter 24V Supply Redundancy summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link 24V Supply Redundancy summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cell Temperature High summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Cell Voltage High summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Cell Voltage Low summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cell Voltage Low summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Safety Shutdown summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Ground Fault summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Contactor Fault summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Low Temperature Charge Current High summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Internal Comms summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Coolant Leak summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Coolant Temperature High summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Coolant Temperature Sensor summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm External Electric And Hybrid Input Fault summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical System Mode Control Fault summary is too long to fit" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Started Unexpectedly summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery HVIL Fault summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Internal Comms Redundancy summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Service Required summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Pre-Charge Failed summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Controller Comms Redundancy summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn DC-Link Temperature High summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Temperature High summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical Control System Hardware Fault summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter 24V Supply Redundancy summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter 24V Supply Redundancy summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Emergency Stop Input summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Electrical Control System Hardware Fault summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Engine Start Failed summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Generator Engine No Longer Ready summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Engine No Longer Ready summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Emergency Start summary is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Generator Engine Fault summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Sequence Failed summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Fault summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Charger Incompatible summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Charger Fault summary is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Controller Fault summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Controller Comms summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Safety Shutdown summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charge Controller 24V Supply Redundancy summary is too long to fit" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Stopped Unexpectedly summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cells Out Of Balance summary is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Local Control summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Insulation summary is too long to fit" );
static_assert( 7 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterAvailable summary is too long to fit" );
static_assert( 7 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterUnavailable summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Low State Of Charge summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Low State Of Charge And Generator Started summary is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Breaker Open summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Shore Charging Temperature High summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Temperature Sensor summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Temperature High summary is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Connection Failed summary is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Control Fault summary is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Insulation Monitor Disabled Unexpectedly summary is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Control Fault summary is too long to fit" );
