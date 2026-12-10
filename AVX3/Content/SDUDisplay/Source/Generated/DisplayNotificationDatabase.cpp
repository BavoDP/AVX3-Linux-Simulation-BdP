/// A Database of Local Notification Data. This just uses the base NotificationData.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NotificationDatabaseGen/Source/NotificationDatabaseGen.py
/// XML Model:
///     BuildTools/CodeGen/NotificationDatabaseGen/Source/NotificationDatabaseModel.py
/// Generator Command Line:
///     -o Source/Generated/DisplayNotificationDatabase.cpp -t Templates/DisplayNotificationDatabase.cpp.tmpl -d ../../Platform/AVX3Types/Definitions/Types.xml ../../Platform/AVX3NotificationDefinitions/NotificationDatabase.xml
///


// Includes
#include "DisplayNotificationDatabase.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
// This pointer will be populated on construction
DisplayNotificationData* DisplayNotificationDatabase::_punknownNotification = nullptr;
DisplayNotificationData DisplayNotificationDatabase::_notifications[NotificationDatabase::NotificationCount] =
{
    // Release 1.1 Notifications:
    {
        NotificationID::DynamicAutopilotAlign,
        NotificationData::NotificationLevel::Guidance,
        NotificationData::NotificationPriority::OperatorGuidance,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::Dynamic,
        nullptr,
        "Steer to Dead-Ahead to Engage Autopilot",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // This Notification used to have text defined but not displayed. Checked with Systems and it shouldn't display anything.
    {
        NotificationID::DynamicControlSetAlign,
        NotificationData::NotificationLevel::Guidance,
        NotificationData::NotificationPriority::OperatorGuidance,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::Dynamic,
        nullptr,
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // The wording of this Notification needs to work with both separate and combined levers
    {
        NotificationID::DynamicZeroSpeedIdleAlign,
        NotificationData::NotificationLevel::Guidance,
        NotificationData::NotificationPriority::OperatorGuidance,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::Dynamic,
        nullptr,
        "Set Levers to Zero-Speed and Idle to Transfer",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::DynamicReduceThrottles,
        NotificationData::NotificationLevel::Guidance,
        NotificationData::NotificationPriority::OperatorGuidance,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::Dynamic,
        nullptr,
        "Reduce Throttle",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::DynamicThrottleShutdown,
        NotificationData::NotificationLevel::Guidance,
        NotificationData::NotificationPriority::OperatorGuidance,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::Dynamic,
        nullptr,
        "Reduce Throttle to Idle",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmAndInstructToDeactivateBackup,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "Backup Activated",
        "Backup Activated",
        "Press Backup Panel Power Button to Deactivate",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmAndInstructToEngageAutopilot,
        NotificationData::NotificationLevel::Guidance,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        nullptr,
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::NotAP,
        "Reactivate Autopilot to Engage",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmTransferSuccess,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::TwoShortBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Control Transferred",
        "Control Transferred",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmAutopilotEngaged,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::TwoShortBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Autopilot Engaged",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::AP,
        "Autopilot Engaged",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmBackflushEngaged,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::TwoShortBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Backflush Engaged",
        "Backflush Engaged",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnTransferDenied,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleText,
        "Transfer Denied",
        "Control Transfer Denied",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGearShiftInhibited,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shift Inhibit: [J]",
        "Gear Shift Inhibited",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnThrottleShutdown,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleIcon,
        "Throttle Shutdown: [J]",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::ThrottleShutdown,
        "Forced Engine Idle",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::WarnAutopilotEngaged,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Autopilot Engaged",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::AP,
        "Autopilot Engaged",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnAutopilotDisengaged,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Autopilot Disengaged",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::NotAP,
        "Autopilot Disengaged",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnAutopilotEngagementDenied,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Autopilot Denied",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::NotAP,
        "Autopilot Engagement Denied",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnAutopilotEngagementDeniedAlignment,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Autopilot Denied",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::NotAP,
        "Autopilot Engagement Denied",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBackflushThrottleTooHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Backflush RPM Limit: [J]",
        "Backflush RPM Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBackflushEngagedTooLong,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Backflush Time Limit: [J]",
        "Disengage Backflush to Prevent Damage",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnSystemRedundancyLost,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "System Redundancy Lost",
        "Loss of\\nSystem Redundancy",
        nullptr,
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnPropulsionSystemRedundancyLost,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "Redundancy Lost: [J]",
        "Loss of\\nSystem Redundancy",
        nullptr,
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::WarnControlStationRedundancyLost,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "Redundancy Lost: [S]",
        "Loss of\\nSystem Redundancy",
        nullptr,
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station"
    },
    {
        NotificationID::WarnDisplayAcknowledgeInputFault,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Alarm Button Fault: [S]",
        "Alarm Button Error",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Display",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnEmergencyAllJetsDisengaged,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::EmergencyDisengageOperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleText,
        "Jet Emergency Disengage",
        "Jet Emergency Disengage",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnNetworkError,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "Network Errors",
        "Network Errors Detected",
        "Check Connectors",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBackupOnOffInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "Backup Activation: [J]",
        "Backup Activation Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::AlarmBackupThrottleInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "Backup Throttle: [J]",
        "Backup Throttle Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::AlarmBackupGearboxInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "Backup Gearbox: [J]",
        "Backup Gearbox Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::AlarmBackupSteeringInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "Backup Steering: [J]",
        "Backup Steering Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::AlarmBackupReverseInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "Backup Reverse: [J]",
        "Backup Reverse Duct Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::AlarmBackupInputSomeLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "No Backup Control: [J]",
        "No Backup Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::AlarmBackupInputAllLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No Backup Control: [J]",
        "No Backup Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBackupLampControlFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "Backup Lamp: [J]",
        "Backup Lamp Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::AlarmRemoteTakeControlInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Take Control Button: [S]",
        "Take Control Button Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteThrottleInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Throttle Control: [S]",
        "Throttle Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteGearboxInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Gearbox Control: [S]",
        "Gearbox Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteSteeringInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Steering Control: [S]",
        "Steering Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteReverseInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Reverse Control: [S]",
        "Reverse Duct Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteThrottleDemandLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Remote Throttle: [J]",
        "No Remote Throttle Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteGearboxDemandLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Remote Gearbox: [J]",
        "No Remote Gearbox Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteSteeringDemandLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Remote Steering: [J]",
        "No Remote Steering Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteReverseDemandLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Remote Reverse: [J]",
        "No Remote Reverse Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteLampControlFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Remote Lamp: [S]",
        "Remote Control Lamp Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDisplayNavigationInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Display Button: [S]",
        "Button Error",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Display",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDisplayLampControlFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Display Lamp: [S]",
        "Remote Control Lamp Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Display",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDisplaySounderControlFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Alarm Sounder: [S]",
        "Alarm Sounder Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Display",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJetSteeringControlFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Jet Steering: [J]",
        "Jet Steering Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJetReverseControlFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Jet Reverse: [J]",
        "Jet Reverse Duct Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmThrottleFeedbackFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Throttle Feedback: [J]",
        "Throttle Feedback Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGearboxFeedbackFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Gearbox Feedback: [J]",
        "Gearbox Feedback Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJetSteeringFeedbackFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "Steering Feedback: [J]",
        "No Jet Steering Feedback",
        "Reduce Jet Thrust",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJetReverseFeedbackFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "Reverse Feedback: [J]",
        "No Jet Reverse Duct Feedback",
        "Reduce Jet Thrust",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmThrottleControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Throttle Control: [J]",
        "No Throttle Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGearboxControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Gearbox Control: [J]",
        "No Gearbox Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGearboxUncommandedChange,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Gearbox Control: [J]",
        "Gearbox Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteHelmLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Steering Control: [S]",
        "Steering Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteReverseLeverLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Reverse Control: [S]",
        "Reverse Duct Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteThrottleLeverLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Throttle Control: [S]",
        "Throttle Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // PENDING: Verify text with Systems
    {
        NotificationID::AlarmRemoteControlStationLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Loss of Op Pos: [S]",
        "Loss of Operating Position",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJetControlLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No Jet Control: [J]",
        "No Jet Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionSystemLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No Jet Control: [J]",
        "No Jet Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDisplayLeaderLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "Station Display Error",
        "Station Display Error",
        "Lost Communication with Vessel Controller",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::DEPRECATEDAlarmRemotePowerFaultAtStation,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Internal Power: [S]",
        "Internal Power Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::DEPRECATEDAlarmRemotePowerFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::SingleText,
        "Internal Power Fault",
        "Internal Power Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::DEPRECATEDAlarmPropulsionSystemPowerFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Internal Power: [J]",
        "Internal Power Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmControlSystemPowerFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "System Power Fault: [J]",
        "Control System Power Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHydraulicOilLevelLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "H.Oil Level Low: [J]",
        "Jet Hydraulic Oil\\nLevel Critical",
        "Reduce Jet Thrust",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHydraulicOilTempHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "H.Oil Temp High: [J]",
        "Jet Hydraulic Oil\\nTemperature Too High",
        "Reduce Jet Thrust",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHydraulicSensorLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H.Oil Sensor Lost: [J]",
        "Jet Hydraulic Oil Sensor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJetFreewheeling,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Waterjet Freewheeling: [J]",
        "Waterjet Freewheeling",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShaftRPMSensorLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shaft Speed Sensor: [J]",
        "Shaft Speed Sensor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmEngineRPMSensorLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Engine Sensor: [J]",
        "Engine Sensor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmEngineTempHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Engine Temp High: [J]",
        "Engine Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBackupActivated,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::OperatorActionAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Backup Activated: [J]",
        "Backup Control Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmAutopilotControlError,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Autopilot Control Error",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::NotAP,
        "Autopilot Control Error",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmSystemBindingError,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "System not as Commissioned",
        "System not as Commissioned",
        nullptr,
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionBindingError,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "System Binding: [J]",
        "System not as Commissioned",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual"
    },
    {
        NotificationID::AlarmSystemRedundancyLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Loss of System Redundancy",
        "Loss of\\nSystem Redundancy",
        nullptr,
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // This must be an alarm so that if it is actually an alarm it gives us the option to silence/acknowledge it
    {
        NotificationID::AlarmUnknownNotification,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::Lowest,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::SingleText,
        "Unknown",
        "Unknown Notification",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::TooManyNotifications,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::Lowest,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::SingleText,
        "Too Many Notifications",
        "Too Many Notifications",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Release 1.2 Notifications:
    {
        NotificationID::WarnNoRemoteControlSetInControl,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "No Control",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::Helm,
        "Press the Take Control button to assert control",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJetShaftNotRotating,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shaft Not Rotating: [J]",
        "Jet Shaft Not Rotating",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Release 2 Notifications:
    {
        NotificationID::GuideToRecentreController,
        NotificationData::NotificationLevel::Guidance,
        NotificationData::NotificationPriority::OperatorGuidance,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::DoubleText,
        nullptr,
        "Controller not centred",
        "Recentre Controller then\\npress Take Control button",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteVirtualAnchorInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Virtual Anchor Button: [S]",
        "Virtual Anchor Button Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteStationKeepingInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Station Keeping Button: [S]",
        "Station Keeping Button Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteMouseBoatButtonError,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "MouseBoat Button: [S]",
        "MouseBoat Button Error",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Release 2.1 Notifications:
    {
        NotificationID::WarnControlModeAndActionActivated,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "[M] {[A] }ON",
        "Skipper is Responsible for Situational Awareness and Safe Vessel Operation",
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }ON",
        DisplayNotificationData::NotificationIcon::Manual,
        "SKIPPER AID ONLY -\\nDO NOT LEAVE UNATTENDED"
    },
    {
        NotificationID::WarnControlModeAndActionDeactivated,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleIcon,
        "[M] {[A] }OFF",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }OFF",
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station"
    },
    {
        NotificationID::WarnControlModeAndActionChangeDenied,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleText,
        "[M] {[A] }Denied",
        "[M] {[A] }Denied",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::DEPRECATEDWarnJETanchorSetPointApplied,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "New Set Point Applied",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "New Set Point Applied",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJETanchorFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "JETanchor Fault: [M]",
        "JETanchor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }OFF",
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual"
    },
    {
        NotificationID::AlarmJETanchorPoorGPSQuality,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleIcon,
        "Poor GPS Quality: [M]",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::GPSNoFix,
        "Poor GPS Quality",
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }OFF"
    },
    {
        NotificationID::WarnJETanchorNoDifferentialGPS,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No Differential GPS",
        "No GPS Differential Correction",
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }ON",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJETanchorMaximumThrust,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Maximum Thrust: [M]",
        "Maximum Thrust",
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }ON",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnJETanchorMaximumThrust,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Maximum Thrust: [M]",
        "Maximum Thrust",
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }ON",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJETanchorCannotHoldPosition,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Cannot Hold Position: [M]",
        "Cannot Hold Position",
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }ON",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnJETanchorCannotHoldPosition,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Cannot Hold Position: [M]",
        "Cannot Hold Position",
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }ON",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJETanchorCannotHoldHeading,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Cannot Hold Heading: [M]",
        "Cannot Hold Heading",
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }ON",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnJETanchorCannotHoldHeading,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Cannot Hold Heading: [M]",
        "Cannot Hold Heading",
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }ON",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnVirtualAnchorSwing,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "Virtual Anchor Swing",
        "Check for Hazards",
        nullptr,
        DisplayNotificationData::NotificationIcon::Anchor,
        "Anchor Swing",
        DisplayNotificationData::NotificationIcon::BoatWithAnchor,
        "Virtual Anchor ON"
    },
    {
        NotificationID::WarnJETanchorFunctionNotAvailable,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "[M] Not Available",
        "Function Not Available",
        nullptr,
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] {[A] }OFF",
        DisplayNotificationData::NotificationIcon::Manual,
        "Contact HJ Supplier"
    },
    {
        NotificationID::WarnTransferDeniedNeedsUnlock,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "Control Locked: [S]",
        "Control Transfer Denied",
        nullptr,
        DisplayNotificationData::NotificationIcon::Unlocked,
        "Request to Unlock Station",
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station"
    },
    {
        NotificationID::WarnControlTransferLocked,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Station Locked: [S]",
        "Station Locked",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnControlTransferUnlocked,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Station Unlocked: [S]",
        "Station Unlocked",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Release 2.1 Jet Faults Notifications:
    {
        NotificationID::AlarmHydraulicOilPressureLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "H.Oil Press Low: [J]",
        "Jet Hydraulic Oil\\nPressure Low",
        "Reduce Jet Thrust",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHydraulicOilPressureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "H.Oil Press High: [J]",
        "Jet Hydraulic Oil\\nPressure High",
        "Reduce Jet Thrust",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBearingOilLevelLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "B.Oil Level Low: [J]",
        "Jet Bearing Oil\\nLevel Critical",
        "Reduce Jet Thrust",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBearingOilTempHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "B.Oil Temp High: [J]",
        "Jet Bearing Oil\\nTemperature Too High",
        "Reduce Jet Thrust",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBearingOilPressureCritical,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "B.Oil Press Critical: [J]",
        "Jet Bearing Oil\\nPressure Critical",
        "Reduce Jet Thrust",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBearingOilSensorLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "B.Oil Sensor Lost: [J]",
        "Jet Bearing Oil Sensor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Other Release 2.1 Notifications:
    {
        NotificationID::AlarmRemoteCombinedInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Thr/Rev Control: [S]",
        "Throttle and Reverse Duct\\nControl Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmCheckBackupControl,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorReminder,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Test Backup Control Request",
        "Test Backup Controls\\nRegularly",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "All Jets",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnEngineStartInhibited,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "Engine Start Inhibited",
        "Engine Start Inhibited",
        "Set Controls to Idle,\\nZero Speed and Neutral",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDisallowedGPSSoftwareVersion,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Wrong GPS Version",
        "Wrong GPS Version",
        nullptr,
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmLocalActivated,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::OperatorActionAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Local Activated: [J]",
        "Local Control Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDisplayLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Station Display Error: [S]",
        "Station Display Error",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Display",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Acheron Notifications:
    {
        NotificationID::AlarmLocalOnOffInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Local Activation: [J]",
        "Local Activation Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmLocalThrottleInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Local Throttle: [J]",
        "Local Throttle Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmLocalGearboxInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Local Gearbox: [J]",
        "Local Gearbox Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmLocalSteeringInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Local Steering: [J]",
        "Local Steering Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmLocalReverseInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Local Reverse: [J]",
        "Local Reverse Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmLocalNavigationInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Local Button: [J]",
        "Local Button Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmLocalAlarmSilenceInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Local Alarm Button: [J]",
        "Local Alarm Button Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmLocalDisplayControlFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Local Display: [J]",
        "Local Display Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmLocalInputLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Local Control: [J]",
        "Local Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmInterlocksOverridden,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Interlocks Override: [J]",
        "Interlocks Override",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnSystemTimeNotSet,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "System Time Not Set",
        "System Time Not Set",
        nullptr,
        DisplayNotificationData::NotificationIcon::Manual,
        "Contact HJ Supplier",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmVoyageDataRecorderInterfaceFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "VDR Interface Fault",
        "VDR Interface Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmRegistrationRequired,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorReminder,
        NotificationSound::TwoShortBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "System Registration Required",
        "System Registration Required",
        nullptr,
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmAndInstructToDeactivateLocal,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "Local Activated",
        "Local Activated",
        "Press Local Panel\\nPower Button to Deactivate",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmAndInstructPropulsionLinesNotRemoteControllable,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "PL in Backup or Local",
        "Propulsion-Lines in Backup or Local Control",
        "Press Power Button to\\nDeactivate",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmAndInstructBackupPrecludedByLocal,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "No Backup Control:Local Active",
        "No Backup Control\\nLocal Is Activated",
        "Press Local Panel\\nPower Button to Deactivate",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Buller Notifications:
    {
        NotificationID::AlarmJETanchorPrecludedFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "JETanchor Fault",
        "JETanchor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Clutha Notifications:
    {
        NotificationID::AlarmHandHeldRemoteDisconnected,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Hand Held Remote Disconnected",
        "Hand Held Remote\\nDisconnected",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmSystemConstraintsExceeded,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "System Constraint Fault",
        "System Constraint Fault",
        "Attempt a Power Cycle",
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmFailsafeDisconnected,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Failsafe Disconnected",
        "Hand Held Remote\\n Failsafe Disconnected",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Dart Notifications:
    {
        NotificationID::AlarmEngineLocalControlActive,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Engine Local Control: [J]",
        "Engine Local Control\\nActive",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Edison Notifications:
    {
        NotificationID::WarnPropulsionLineNetworkError,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "Network Errors: [J]",
        "Network Errors Detected",
        "Check Connectors",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJETlinkAddressClaimFailure,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "JETlink Address Claim Failure",
        "JETlink Address Claim Failure",
        "JETlink Setup Required",
        DisplayNotificationData::NotificationIcon::Manual,
        "Contact HJ Supplier",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJETlinkDemandTimeout,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "JETlink Demand Timeout",
        "JETlink Demand Timeout",
        "Check JETlink Connection",
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmRemoteBackupActivated,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::OperatorActionAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Backup Activated",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "Backup Control Activated",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmCannotControlHeadingAndVelocity,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "Cannot Control Heading/Velocity",
        "Cannot Control\\nHeading/Velocity",
        "Assert Manual Control",
        DisplayNotificationData::NotificationIcon::ControlModeAndActionDependent,
        "[M] OFF",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Electrical System Control Notifications:
    {
        NotificationID::AlarmElectricMachineControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Electric Machine: [E]",
        "Electric Machine Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[E]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricMachineFeedback,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Electric Machine Fbk: [J]",
        "No Electric Machine Feedback",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryStatusLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Status Unknown{: [E]}",
        "Status Unknown",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnElectricMachineForcedNeutral,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "E.M. GB Interlock: [J]",
        "Electric Machine Gearbox Interlock",
        "Gearbox Disengaged",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Electrical System Interface Notifications:
    {
        NotificationID::AlarmBatteryControllerComms,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Ctrl. Comms.{: [E]}",
        "Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery Controller",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricalControlSystemComms,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Electrical Sys. Comms{: [E]}",
        "Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::ECS,
        "{[E] }Electrical Control System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Electrical System Notifications:
    {
        NotificationID::AlarmACIsolatorsOpen,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "AC Isolators Open: [E]",
        "AC Isolators Open",
        "[E]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryCellTemperatureCriticallyHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Cell T. High{: [E]}{ [I]}",
        "Cell Temperature Critically High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryCellTemperatureLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Cell T. Low{: [E]}{ [I]}",
        "Cell Temperature Too Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryCellVoltageHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Cell Voltage{: [E]}{ [I]}",
        " Cell Voltage Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryControllerFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Controller{: [E]}{ [I]}",
        "Controller Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryConverterComms,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. DC-DC Comms{: [E]}{ [I]}",
        "Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryConverterCooling,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. DC-DC Cool.{: [E]}{ [I]}",
        "Cooling Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryConverterCurrentHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. DC-DC Curr.{: [E]}{ [I]}",
        "Current Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryConverterEmergencyStop,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. DC-DC E-Stop{: [E]}{ [I]}",
        "Emergency Stop Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryConverterFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. DC-DC{: [E]}{ [I]}",
        "Converter Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryConverterLocalControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. DC-DC Local{: [E]}{ [I]}",
        "Local Control Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryConverterTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. DC-DC Temp.{: [E]}{ [I]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryConverterVoltageHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. DC-DC Volt.{: [E]}{ [I]}",
        "Voltage Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryCooling,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Cooling{: [E]}{ [I]}",
        "Cooling Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryCurrentHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Current High{: [E]}{ [I]}",
        "Current Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryEmergencyStop,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery E-Stop{: [E]}",
        "Emergency Stop Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Fault{: [E]}{ [I]}",
        "Battery Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryFilterCoilPackTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Filt. Temp.{: [E]}{ [I]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]} Filter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryFuse,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Fuse Fault{: [E]}{ [I]}",
        "Fuse Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryInterlocked,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Interlock{: [E]}{ [I]}",
        "Interlock Open",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryLocalControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Local Cntrl{: [E]}{ [I]}",
        "Local Control Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryLowStateOfCharge,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Low Charge{: [E]}",
        "Low State Of Charge",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryMaintenanceChargeNeeded,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Maintenance Charge{: [E]}",
        "Maintenance Charge Needed",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatterySpaceDoorOpen,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Space Door{: [E]}",
        "Door Open",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery Space",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatterySpaceFireDetected,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Space Fire{: [E]}",
        "Fire Detected",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery Space",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatterySpaceFireDetection,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Fire Detection{: [E]}",
        "Fire Detection System Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery Space",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatterySpaceGasDetected,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Space Gas{: [E]}",
        "Gas Detected",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery Space",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatterySpaceGasDetection,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Gas Detection{: [E]}",
        "Gas Detection System Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery Space",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatterySpaceAmbientTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Ambient Temp.{: [E]}",
        "Ambient Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery Space",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Temp. High{: [E]}{ [I]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryTemperatureLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Temp. Low{: [E]}{ [I]}",
        "Temperature Too Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryVoltageHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Voltage High{: [E]}{ [I]}",
        "Voltage Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryVoltageLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Voltage Low{: [E]}{ [I]}",
        "Voltage Too Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmCoolerFuse,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "Cooler Fuse Fault{: [E]}",
        "Cooler Fuse Fault",
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDCLinkFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "DC-Link Fault{: [E]}",
        "DC-Link Fault",
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDCLinkVoltageHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "DC-Link Voltage High{: [E]}",
        "Voltage Too High",
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDCLinkVoltageLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "DC-Link Voltage Low{: [E]}",
        "Voltage Too Low",
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDCLinkVoltageMeasurement,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "DC-Link Voltage Meas.{: [E]}",
        "Voltage Measurement Fault",
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricMachineFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Electric Machine Fault: [E]",
        "Electric Machine Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[E]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricMachineTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Elec. Mach. Temp. High: [E]",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[E] Electric Machine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricMachineTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "E.M. Temp. Sensor: [E]",
        "Temperature Sensor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[E] Electric Machine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricPropulsionCooling,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Elec. Mach. Cooling: [E]",
        "Cooling Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[E] Electric Propulsion",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricalControlSystemFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Elec. Cntrl Sys. Fault{: [E]}",
        "Control System Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ECS,
        "{[E] }Electrical Control System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricalSystem24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Elec. Sys. 24V Redund.{: [E]}",
        "24V Supply Redundancy Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::ECS,
        "{[E] }Electrical Control System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterComms,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Comms{: [E]}",
        "Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterCurrentHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Current{: [E]}",
        "Current Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterEmergencyStop,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. E-Stop{: [E]}",
        "Emergency Stop Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Fault{: [E]}",
        "Propulsion Inverter Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterFuse,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Fuse Fault{: [E]}",
        "Fuse Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterLocalControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. In Local{: [E]}",
        "Local Control Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterPowerLimit,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Power Limit{: [E]}",
        "Power Limit",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterVoltageHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Volt. High{: [E]}",
        "Voltage Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterDCLinkVoltageLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Volt. Low{: [E]}",
        "DC-Link Voltage Too Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryConverterTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. DC-DC Temp.{: [E]}{ [I]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryCurrentHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Current High{: [E]}{ [I]}",
        "Current Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryFilterCoilPackTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Filt. Temp.{: [E]}{ [I]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]} Filter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Temp. High{: [E]}{ [I]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryVoltageLow,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Voltage Low{: [E]}{ [I]}",
        "Voltage Too Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnDCLinkVoltageHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "DC-Link Voltage High{: [E]}",
        "Voltage Too High",
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnDCLinkVoltageLow,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "DC-Link Voltage Low{: [E]}",
        "Voltage Too Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnElectricMachineTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Elec. Mach. Temp. High: [E]",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[E] Electric Machine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnPropulsionInverterTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnHybridTransitionFailedToEngageGearbox,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "Failed to Engage GB: [J]",
        "Failed to Engage Gearbox",
        "Check Engine Running",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnHybridTransitionFailedToDisengageGearbox,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Failed to Disengage GB: [J]",
        "Failed to Disengage Gearbox",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Waianakarua Notifications:
    {
        NotificationID::WarnBackflushUnavailable,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Backflush Unavailable: [J]",
        "Backflush Unavailable",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnTransferDeniedNeedsNeutralIdle,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "Transfer Denied",
        "Control Transfer Denied",
        "Reduce Throttle and Enter Neutral",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnTransferDeniedNeedsNeutralCentredController,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "Transfer Denied",
        "Control Transfer Denied",
        "Centre Controller and Enter Neutral",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGearboxControlUnavailableNotInRemote,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "GB Control Unavail.: [J]",
        "Gearbox Control Unavailable",
        "Not in Remote Control",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGearboxControlUnavailableEngineInLocal,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "GB Control Unavail.: [J]",
        "Gearbox Control Unavailable",
        "Engine Local Control Active",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGearboxControlUnavailableNotInDiesel,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "GB Control Unavail.: [J]",
        "Gearbox Control Unavailable",
        "Change to Diesel Mode",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnHybridTransitionFailedToEngageAuxiliaryClutch,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "PTI/PTO Engage Fail: [J]",
        "Failed to Engage PTI/PTO Clutch",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnHybridTransitionFailedToDisengageAuxiliaryClutch,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "PTI/PTO Disengage Fail: [J]",
        "Failed to Disengage PTI/PTO Clutch",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmAuxiliaryClutchUncommandedChange,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "PTI/PTO Clutch Control: [J]",
        "PTI/PTO Clutch Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmInternalCombustionAndElectricMachineRPMControlConflict,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::OperatorActionAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "E.M./Diesel Conflict: [J]",
        "Electric Machine & Diesel RPM Conflict",
        "Emergency Stop to\\nPrevent Damage",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmExternalHybridFeedbackLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "External Hybrid Feedback Lost",
        "External Hybrid Feedback Lost",
        "Check External CAN Connection",
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Waiapu Notifications:
    {
        NotificationID::WarnBowThrusterActivated,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Bow Thruster Activated",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Bow Thruster Activated",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBowThrusterDeactivated,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Bow Thruster Deactivated",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThrusterUnavailable,
        "Bow Thruster Deactivated",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBowThrusterActivationDenied,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Bow Thruster Activation Denied",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThrusterUnavailable,
        "Bow Thruster Activation Denied",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBowThrusterOperationPausedForRecovery,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Bow Thruster Paused For Recovery",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThrusterUnavailable,
        "Bow Thruster Operation Paused For Recovery",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterHydraulicOilPressureTooLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Bow Thruster Hyd.Oil Press Low",
        "Hydraulic Oil Pressure Too Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterHydraulicOilPressureTooHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Bow Thruster Hyd.Oil Press High",
        "Hydraulic Oil Pressure Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterHydraulicOilLevelTooLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Bow Thruster Hyd.Oil Level Low",
        "Hydraulic Oil Level Too Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterHydraulicSensorLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Bow Thruster Hyd.Sensor Lost",
        "Hydraulic Sensor Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterHydraulicOilTemperatureTooHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Bow Thruster Hyd.Oil Temp High",
        "Hydraulic Oil Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterFaultInputActive,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Bow Thruster Fault Input Active",
        "Fault Input Active",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterNotDeployed,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Thruster Not Deployed",
        "Thruster Not Deployed",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterDeployed,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Thruster Deployed",
        "Thruster Deployed",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterActive,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Thruster Active",
        "Thruster Active",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterPortSolenoidCurrentFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Bow Thruster Port Solenoid Fault",
        "Port Solenoid Current Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterStarboardSolenoidCurrentFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Bow Thruster Stbd Solenoid Fault",
        "Starboard Solenoid Current Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterRPMFollowUpFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Bow Thruster RPM Follow Fault",
        "RPM Follow-Up Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBowThrusterRPMSensorLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Bow Thruster RPM Sensor Lost",
        "RPM Sensor Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Centre Bow Thruster",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBowThrusterRecoveryCompleted,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::SingleIcon,
        "Bow Thruster Recovered",
        nullptr,
        nullptr,
        DisplayNotificationData::NotificationIcon::BowThruster,
        "Bow Thruster Recovered",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Waiaruhe Notifications:
    {
        NotificationID::AlarmElectricMachineLocalControlActive,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "E.M. Local Control: [J]",
        "Local Control Active",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[J] Electric Machine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGearboxControlUnavailableElectricMachineInLocal,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "GB Control Unavail.: [J]",
        "Gearbox Control Unavailable",
        "Electric Machine Local Control Active",
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnDriveEngagementInhibited,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Engagement Inhibit: [J]",
        "Drive Engagement Inhibited",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnDriveDisengagementInhibited,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Disengagement Inhibit: [J]",
        "Drive Disengagement Inhibited",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // ShaftBrake Notifications:
    {
        NotificationID::WarnShaftBrakeActivated,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        " Shaft Brake Activated: [J]",
        "Shaft Brake Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnShaftBrakeInhibited,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shaft Brake Inhibited: [J]",
        "Shaft Brake Inhibited",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShaftBrakeEngagedFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shaft Brake Engaged: [J]",
        "Shaft Brake Engaged Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShaftBrakeFollowupFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shaft Brake Followup: [J]",
        "Shaft Brake Followup Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShaftBrakeFailure,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::SafetyCriticalAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shaft Brake Failure: [J]",
        "Shaft Brake Failure",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShaftBrakeOutputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Brake Output Fault: [J]",
        "Shaft Brake Output Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // Waiariki Notifications:
    {
        NotificationID::WarnAutomaticGearboxActivationDenied,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Denied: [J]",
        "Boost Jet Activation Denied",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGearChangeDenied,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Denied: [J]",
        "Gear Change Denied",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJETfighterOnOffInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "JETfighter Activate: [J]",
        "JETfighter Activate\\nButton Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::AlarmJETfighterThrottleIdleInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "JETfighter Idle: [J]",
        "JETfighter Idle\\nButton Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::AlarmJETfighterThrottleInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "JETfighter Thr Input: [J]",
        "JETfighter Throttle\\nInput Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::WarnJETfighterPriming,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "JETfighter Priming: [J]",
        "JETfighter Priming",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighter,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnJETfighterActive,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "JETfighter Active: [J]",
        "JETfighter Active",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighter,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnJETfighterPumpStationActive,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Pump Station Active: [J]",
        "PumpStation Active",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighter,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnJETfighterDeactivated,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "JETfighter Deactivated: [J]",
        "JETfighter Deactivated",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighterDeactivated,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnJETfighterDeniedOperatingPosition,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "JETfighter Denied: [J]",
        "JETfighter Denied",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighterDeactivated,
        "Operating Position",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::WarnJETfighterDeniedThrottleTooHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "JETfighter Denied: [J]",
        "JETfighter Denied",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighterDeactivated,
        "Throttle Too High",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::WarnJETfighterDeniedGearboxEngaged,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "JETfighter Denied: [J]",
        "JETfighter Denied",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighterDeactivated,
        "Gearbox Engaged",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::WarnJETfighterDeniedCriteriaNotMet,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "JETfighter Denied: [J]",
        "JETfighter Denied",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighterDeactivated,
        "Criteria Not Met",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::WarnJETfighterDeniedThreeAxisInControl,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "JETfighter Denied: [J]",
        "JETfighter Denied",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighterDeactivated,
        "3-Axis In Control",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]"
    },
    {
        NotificationID::WarnJETfighterExternalFaultInput,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "JETfighter External Fault Input",
        "JETfighter External\\nFault Input",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighter,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJETfighterExternalThrottleDemandTooLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Ext Throttle Dmd Low: [J]",
        "External Throttle\\nDemand Too Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighter,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJETfighterExternalThrottleDemandTooHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Ext Throttle Dmd High: [J]",
        "External Throttle\\nDemand Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighter,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJETfighterPumpClutchActive,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Fire Pump Clutch Active:[J]",
        "JETfighter Pump\\nClutch Active",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighter,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmJETfighterGearboxRatioControlFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Gear Ratio Ctrl Fault: [J]",
        "Gearbox Ratio\\nControl Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::JETfighter,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionLineExtendedIOFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Extended IO Fault: [J]",
        "Propulsion Line\\nExtended IO Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // MORE Waiaruhe Notifications:
    {
        NotificationID::AlarmElectricMachineInterfaceFaultPropulsionUnavailable,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "E.M. Interface: [J]",
        "Electric Machine Interface Fault",
        "Propulsion Unavailable",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricMachineInterfaceFaultHybridUnavailable,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "E.M. Interface: [J]",
        "Electric Machine Interface Fault",
        "Hybrid Modes Unavailable",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricMachineControlCommsPropulsionUnavailable,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "E.M. Control Comms: [J]",
        "Electric Machine Control Communications Lost",
        "Propulsion Unavailable",
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricMachineControlCommsHybridUnavailable,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "E.M. Control Comms: [J]",
        "Electric Machine Control Communications Lost",
        "Hybrid Modes Unavailable",
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGearboxControlUnavailableShaftBrakeEngaged,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "GB Control Unavail.: [J]",
        "Gearbox Control Unavailable",
        "Shaft Brake Active",
        DisplayNotificationData::NotificationIcon::Jet,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGearboxControlUnavailableNoElectricMachineControl,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "GB Control Unavail.: [J]",
        "Gearbox Control Unavailable",
        "No Electric Machine Control",
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[J]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // DP Control Notifications:
    {
        NotificationID::WarnDPxActivated,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::OperatorWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "DP[I] Activated: [J]",
        "Direct [I] Control Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmDPDeactivated,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::TwoShortBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "DP Control Deactivated",
        "Direct Control Deactivated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmDPxDeniedByLocal,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::TwoShortBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I] Control:Local Activated",
        "No Direct [I] Control\\nLocal Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmDPxDeniedByBackup,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::TwoShortBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I] Control:Backup Activated",
        "No Direct [I] Control\\nBackup Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmDPxDeniedByRemoteOverride,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::TwoShortBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I] Control:Remote Override",
        "No Direct [I] Control\\nRemote Overriding",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmDPxDeniedByDirect1,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::TwoShortBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I] Control:DP1 Activated",
        "No Direct [I] Control\\nDirect 1 Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::ConfirmDPxDeniedByDirect2,
        NotificationData::NotificationLevel::Confirmation,
        NotificationData::NotificationPriority::OperatorActionConfirmation,
        NotificationSound::TwoShortBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I] Control:DP2 Activated",
        "No Direct [I] Control\\nDirect 2 Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDPxDeniedEmergencyDisengage,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I]: ED Active: [J]",
        "No Direct [I] Control\\nEmergency Disengaged",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDPxDeniedEngineLocal,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I]: Engine Local: [J]",
        "No Direct [I] Control\\nEngine In Local",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDPxDeniedGearboxNotInDrive,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I]: Not In D: [J]",
        "No Direct [I] Control\\nNot In Drive",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDPxDeniedNoGearboxControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I]: Gearbox Ctrl: [J]",
        "No Direct [I] Control\\nGearbox Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDPxDeniedNoEngineControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I]: Engine Ctrl: [J]",
        "No Direct [I] Control\\nEngine Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDPxDeniedNoJetControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I]: Jet Ctrl: [J]",
        "No Direct [I] Control\\nJet Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDPxDeniedInvalidDemand,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I]: Input OOR: [J]",
        "No Direct [I] Control\\nInterface Out Of Range",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmNoDPxControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "No DP[I]: [J]",
        "No Direct [I] Control",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] DP[I]",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    // EHXGlassBridge Notifications:
    {
        NotificationID::AlarmExternalDisplayPowerRedundancyLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "External Display Redun. Supply",
        "External Display\\nRedundant Power Failure",
        nullptr,
        DisplayNotificationData::NotificationIcon::Manual,
        "Read the Manual",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmEHDUCommunicationsFromAVXLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::SingleText,
        "AVX Comms Lost",
        "All AVX Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmEHDUPropulsionCommunicationsFromAVXLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "AVX Propulsion Comms: [J]",
        "AVX Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::Jet,
        "[J] Propulsion Controller",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmEHDUXCICommunicationsFromAVXLost,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "AVX XCI Communications Lost",
        "AVX Communications Lost",
        "External Interface Controller",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmLostElectricalSystemInterface,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Elec. Sys. Interface{: [E]}",
        "Interface Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::ECS,
        "{[E] }Electrical Control System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmLostElectricalSystemInterfaceRedundancy,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Elec. Sys. Int. Redun.{: [E]}",
        "Interface Redundancy Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::ECS,
        "{[E] }Electrical Control System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryControllerRedundancy,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "BSC Redundancy{: [E]}",
        "Redundancy Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery Controller",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricalControlSystemRedundancy,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "ECS Redundancy{: [E]}",
        "Redundancy Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::ECS,
        "{[E] }Electrical Control System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorEngineFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Engine Fault{: [E]}",
        "Engine Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorEngineEmergencyStopActivated,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Engine E-Stop{: [E]}",
        "Emergency Stop Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Engine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGeneratorElectricMachineTemperatureTooHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. E.M. Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Electric Machine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorElectricMachineTemperatureTooHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. E.M. Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Electric Machine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorElectricMachineTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. E.M. Temp. Sensor{: [E]}",
        "Temperature Sensor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Electric Machine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorInverterFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Invert. Fault{: [E]}",
        "Inverter Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorInverterEmergencyStopActivated,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Invert. E-Stop{: [E]}",
        "Emergency Stop Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorInverterCommsFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Invert. Comms{: [E]}",
        "Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGeneratorInverterTemperatureTooHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Invert. Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorInverterTemperatureTooHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Invert. Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorInverterPowerLimit,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Invert. Power Limit{: [E]}",
        "Power Limit",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorInverterResolverFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Invert. Resolver{: [E]}",
        "Resolver Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorInverterEarthFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Invert. Earth{: [E]}",
        "Earth Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorInverterLocalControlComms,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Invert. Local Comms{: [E]}",
        "Local Control Panel Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnElectricMachineBearingTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "E.M. B. Temp. High: [E]",
        "Bearing Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[E] Electric Machine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricMachineBearingTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "E.M. B. Temp. High: [E]",
        "Bearing Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[E] Electric Machine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnElectricMachineWindingTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "E.M. W. Temp. High: [E]",
        "Winding Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[E] Electric Machine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricMachineWindingTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "E.M. W. Temp. High: [E]",
        "Winding Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[E] Electric Machine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterResolverFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Resolver{: [E]}",
        "Resolver Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterEarthFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Earth{: [E]}",
        "Earth Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterLocalControlComms,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. Invert. Local Comms{: [E]}",
        "Local Control Panel Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::Inverter,
        "{[E] }Propulsion Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnHouseLoadFilterTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Filter Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Filter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnHouseLoadTransformerTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Transf. Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Transformer",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Temp. Sensor{: [E]}",
        "Temperature Sensor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadFilterTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Filter Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Filter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadTransformerTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Transf. Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Transformer",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadInverterFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Inverter Fault{: [E]}",
        "Inverter Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadInverterLocalControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Inverter In Local{: [E]}",
        "Local Control Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadInverterDCLinkVoltageLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Invert. Volt. Low{: [E]}",
        "DC-Link Voltage Too Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadInverterTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Invert. Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadInverterEmergencyStop,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Invert. E-Stop{: [E]}",
        "Emergency Stop Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadInverterComms,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Invert. Comms{: [E]}",
        "Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadInverterPowerLimit,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Invert. Power Limit{: [E]}",
        "Power Limit",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadInverterLocalControlComms,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Invert. Local Comms{: [E]}",
        "Local Control Panel Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnHouseLoadInverterTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Invert. Temp. High{: [E]}",
        "Temperature Too High",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryFilterCoilPackTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Filt. Pt100{: [E]}{ [I]}",
        "Temperature Sensor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converter{ [I]} Filter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricalControlSystemToBatteryStringControllerComms,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "ECS to BSC Comms{: [E]}{ [I]}",
        "Communication Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ECS,
        "{[E] }Electrical Control System",
        DisplayNotificationData::NotificationIcon::Battery,
        "Battery String Controller"
    },
    {
        NotificationID::AlarmElectricPropulsion24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Elec. Prop. 24V Redund.[E]",
        "Redundant 24V Power Failure",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "[E] Electric Propulsion",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryConverter24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Bat DC-DC 24V Red.{: [E]}",
        "Redundant 24V Power Failure",
        nullptr,
        DisplayNotificationData::NotificationIcon::DCDCConverter,
        "{[E] }Battery Converters",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDCLink24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "DC-Link 24V Redund.{: [E]}",
        "Redundant 24V Power Failure",
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryCellTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "Batt. Cell T. High{: [E]}{ [I]}",
        "Cell Temperature High",
        "Reduce Jet Thrust",
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryCellVoltageHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Cell V. High{: [E]}{ [I]}",
        "Cell Voltage High",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryCellVoltageLow,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Cell V. Low{: [E]}{ [I]}",
        "Cell Voltage Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryCellVoltageLow,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Cell V. Low{: [E]}{ [I]}",
        "Cell Voltage Low",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatterySafetyShutdown,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Safety S/D{: [E]}{ [I]}",
        "Safety Shutdown",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryGroundFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Ground{: [E]}{ [I]}",
        "Ground Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryContactorFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Contactor{: [E]}{ [I]}",
        "Contactor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryLowTemperatureChargeCurrentHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "Batt. Low T. Chrge{: [E]}{ [I]}",
        "Charging At Too Low Temperature",
        "Permanent Cell Damage Imminent",
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryInternalComms,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Int. Comms{: [E]}{ [I]}",
        "Communications Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryCoolantLeak,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Coolant Leak{: [E]}{ [I]}",
        "Battery Coolant Leak",
        nullptr,
        DisplayNotificationData::NotificationIcon::BatteryStack,
        "{[E] }Battery{ Stack [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryCoolantTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Cool. T. Hi{: [E]}{ [I]}",
        "Battery Coolant Temperature High",
        nullptr,
        DisplayNotificationData::NotificationIcon::BatteryStack,
        "{[E] }Battery{ Stack [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryCoolantTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Cool. T. S.{: [E]}{ [I]}",
        "Battery Coolant Temperature Sensor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::BatteryStack,
        "{[E] }Battery{ Stack [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmExternalElectricAndHybridInputFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "External Display Lost: [S]",
        "External Display Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::Position,
        "[S] Station",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricalSystemModeControlFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "Elec. Sys. Mode Cntrl{: [E]}",
        "Mode Control Fault",
        "{[E] }Electrical System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorStartedUnexpectedly,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Started{: [E]}",
        "Engine Started Unexpectedly",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryHVILFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery HVIL{: [E]}{ [I]}",
        "High Voltage Interlock Open",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryInternalCommsRedundancy,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Int. Red.{: [E]}{ [I]}",
        "Internal Comms Redundancy Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryServiceRequired,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Service{: [E]}{ [I]}",
        "Service Required",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryPreChargeFailed,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Pre-charge{: [E]}{ [I]}",
        "Pre-charge Failed",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryControllerCommsRedundancy,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "BSC Comms Redundancy{: [E]}",
        "Communications Redundancy Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery Controller",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnDCLinkTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "DC-Link Temp. High{: [E]}",
        "Temperature Too High",
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDCLinkTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "DC-Link Temp. High{: [E]}",
        "Temperature Too High",
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmElectricalControlSystemHardwareFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostCriticalFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleTextAndIcon,
        "ECS Hardware Fault{: [E]}",
        "Hardware Fault",
        "Shutdown Recommended",
        DisplayNotificationData::NotificationIcon::ECS,
        "{[E] }Electrical Control System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorInverter24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Generator 24V Red.{: [E]}",
        "Redundant 24V Power Failure",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadInverter24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "House Load 24V Red.{: [E]}",
        "Redundant 24V Power Failure",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmPropulsionInverterEmergencyStopInput,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "P. E-Stop Input{: [E]}",
        "Emergency Stop Input Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ElectricMachine,
        "{[E] } Electric Propulsion",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnElectricalControlSystemHardwareFault,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "ECS Hardware Fault{: [E]}",
        "Hardware Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ECS,
        "{[E] }Electrical Control System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorEngineStartFailed,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Engine Start Failed{: [E]}",
        "Start Failed",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] } Generator Engine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGeneratorEngineNoLongerReady,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Engine Not Ready{: [E]}",
        "Not Ready To Load",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] } Generator Engine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorEngineNoLongerReady,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Engine Not Ready{: [E]}",
        "Not Ready To Load",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] } Generator Engine",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorEmergencyStart,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Generator E. Start{: [E]}",
        "Emergency Start",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnGeneratorEngineFault,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Engine Fault{: [E]}",
        "Engine Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShoreChargingSequenceFailed,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shore Charging Seq{: [E]}",
        "Sequence Failed",
        nullptr,
        DisplayNotificationData::NotificationIcon::ShoreChargingInlet,
        "{[E] }Shore Charging System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShoreChargingFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shore Charg. HW Fault{: [E]}",
        "Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ShoreChargingInlet,
        "{[E] }Shore Charging System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShoreChargingChargerIncompatible,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Charger Incompatible{: [E]}",
        "Incompatibility Detected",
        nullptr,
        DisplayNotificationData::NotificationIcon::ShoreChargingSupply,
        "{[E] }Shore Charger",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShoreChargingChargerFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shore Charger Fault{: [E]}",
        "Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ShoreChargingSupply,
        "{[E] }Shore Charger",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShoreChargingControllerFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Charge Controller{: [E]}",
        "Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ShoreChargingController,
        "{[E] }Charge Controller",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShoreChargingControllerComms,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Charg. Ctrl. Comms.{: [E]}",
        "Communications Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::ShoreChargingController,
        "{[E] }Charge Controller",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShoreChargingSafetyShutdown,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::LostFunctionalityAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shore Charg. Shutdown{: [E]}",
        "Safety Shutdown",
        nullptr,
        DisplayNotificationData::NotificationIcon::ShoreChargingInlet,
        "{[E] }Shore Charging System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShoreChargeController24VSupplyRedundancy,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shore Chg. 24V Redund.{: [E]}",
        "24V Supply Redundancy Lost",
        nullptr,
        DisplayNotificationData::NotificationIcon::ShoreChargingController,
        "{[E] }Charge Controller",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorStoppedUnexpectedly,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Stopped{: [E]}",
        "Engine Stopped Unexpectedly",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryCellsOutOfBalance,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Batt. Cell Balance{: [E]}{ [I]}",
        "Cells Out Of Balance",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorInverterLocalControl,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Inverter In Local{: [E]}",
        "Local Control Activated",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] }Generator Inverter",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDCLinkInsulation,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "DC-Link Insulation{: [E]}",
        "Insulation Fault",
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBowThrusterAvailable,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::Lowest,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::SingleText,
        "Unknown",
        "Unknown Notification",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBowThrusterUnavailable,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::Lowest,
        NotificationSound::Silence,
        DisplayNotificationData::NotificationLayout::SingleText,
        "Unknown",
        "Unknown Notification",
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnBatteryLowStateOfCharge,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Low Charge{: [E]}{ [I]}",
        "Low State Of Charge",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery{ System [I]}",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryLowStateOfChargeAndGeneratorStarted,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndDoubleIcon,
        "Battery Low Charge{: [E]}",
        "Low State Of Charge",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery",
        DisplayNotificationData::NotificationIcon::Generator,
        "Generator Started"
    },
    {
        NotificationID::AlarmHouseLoadInverterBreakerOpen,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "H. Inverter Breaker{: [E]}",
        "House Inverter Breaker Open",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::WarnShoreChargingTemperatureHigh,
        NotificationData::NotificationLevel::Warning,
        NotificationData::NotificationPriority::ProblemWarning,
        NotificationSound::TwoLongBeeps,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shore Charg. Temp High{: [E]}",
        "Temperature High",
        nullptr,
        DisplayNotificationData::NotificationIcon::ShoreChargingInlet,
        "{[E] }Shore Charging System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShoreChargingTemperatureSensor,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "S. Charge Temp. Sensor{: [E]}",
        "Temperature Sensor Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::ShoreChargingInlet,
        "{[E] }Shore Charging System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmShoreChargingTemperatureHigh,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Shore Charg. Temp High{: [E]}",
        "Temperature High",
        nullptr,
        DisplayNotificationData::NotificationIcon::ShoreChargingInlet,
        "{[E] }Shore Charging System",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmBatteryConnectionFailed,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "Battery Connection{: [E]}",
        "Connection Failed",
        nullptr,
        DisplayNotificationData::NotificationIcon::Battery,
        "{[E] }Battery",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmGeneratorControlFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "G. Control Fault{: [E]}",
        "Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::Generator,
        "{[E] } Generator",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmDCLinkInsulationMonitorDisabledUnexpectedly,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::DoubleText,
        "Ins. Monitor Disabled{: [E]}",
        "Insulation Monitor Disabled",
        "{[E] }DC-Link",
        DisplayNotificationData::NotificationIcon::None,
        nullptr,
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
    {
        NotificationID::AlarmHouseLoadControlFault,
        NotificationData::NotificationLevel::Alarm,
        NotificationData::NotificationPriority::ProblemAlarm,
        NotificationSound::Continuous,
        DisplayNotificationData::NotificationLayout::TextAndIcon,
        "House L. Control Fault{: [E]}",
        "Control Fault",
        nullptr,
        DisplayNotificationData::NotificationIcon::HouseLoad,
        "{[E] }House Load",
        DisplayNotificationData::NotificationIcon::None,
        nullptr
    },
};
// Data validation (strictly less than to account for the requirement for null terminator):
// Release 1.1 Notifications:
static_assert( 39 < DisplayNotificationData::MaximumTitleText0Length, "DynamicAutopilotAlign title is too long to fit" );
static_assert( 45 < DisplayNotificationData::MaximumTitleText0Length, "DynamicZeroSpeedIdleAlign title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "DynamicReduceThrottles title is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "DynamicThrottleShutdown title is too long to fit" );
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmAndInstructToDeactivateBackup summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmAndInstructToDeactivateBackup title is too long to fit" );
static_assert( 45 < DisplayNotificationData::MaximumTitleText1Length, "ConfirmAndInstructToDeactivateBackup second title is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumIconTextLength, "ConfirmAndInstructToEngageAutopilot icon text is too long to fit" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmTransferSuccess summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmTransferSuccess title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "ConfirmTransferSuccess icon text is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmAutopilotEngaged summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumIconTextLength, "ConfirmAutopilotEngaged icon text is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmBackflushEngaged summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmBackflushEngaged title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "ConfirmBackflushEngaged icon text is too long to fit" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "WarnTransferDenied summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "WarnTransferDenied title is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "WarnGearShiftInhibited summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "WarnGearShiftInhibited title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnGearShiftInhibited icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnThrottleShutdown summary is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumIconTextLength, "WarnThrottleShutdown icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnThrottleShutdown second icon text is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "WarnAutopilotEngaged summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumIconTextLength, "WarnAutopilotEngaged icon text is too long to fit" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "WarnAutopilotDisengaged summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumIconTextLength, "WarnAutopilotDisengaged icon text is too long to fit" );
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "WarnAutopilotEngagementDenied summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumIconTextLength, "WarnAutopilotEngagementDenied icon text is too long to fit" );
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "WarnAutopilotEngagementDeniedAlignment summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumIconTextLength, "WarnAutopilotEngagementDeniedAlignment icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBackflushThrottleTooHigh summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "WarnBackflushThrottleTooHigh title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnBackflushThrottleTooHigh icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBackflushEngagedTooLong summary is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumTitleText0Length, "WarnBackflushEngagedTooLong title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnBackflushEngagedTooLong icon text is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "WarnSystemRedundancyLost summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "WarnSystemRedundancyLost title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "WarnSystemRedundancyLost icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "WarnPropulsionSystemRedundancyLost summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "WarnPropulsionSystemRedundancyLost title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "WarnPropulsionSystemRedundancyLost icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnPropulsionSystemRedundancyLost second icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlStationRedundancyLost summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "WarnControlStationRedundancyLost title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "WarnControlStationRedundancyLost icon text is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "WarnControlStationRedundancyLost second icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "WarnDisplayAcknowledgeInputFault summary is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumTitleText0Length, "WarnDisplayAcknowledgeInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "WarnDisplayAcknowledgeInputFault icon text is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "WarnEmergencyAllJetsDisengaged summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "WarnEmergencyAllJetsDisengaged title is too long to fit" );
static_assert( 14 < SummaryNotificationData::MaximumSummaryTextLength, "WarnNetworkError summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "WarnNetworkError title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText1Length, "WarnNetworkError second title is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupOnOffInputFault summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBackupOnOffInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupOnOffInputFault icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupOnOffInputFault second icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupThrottleInputFault summary is too long to fit" );
static_assert( 29 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBackupThrottleInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupThrottleInputFault icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupThrottleInputFault second icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupGearboxInputFault summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBackupGearboxInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupGearboxInputFault icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupGearboxInputFault second icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupSteeringInputFault summary is too long to fit" );
static_assert( 29 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBackupSteeringInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupSteeringInputFault icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupSteeringInputFault second icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupReverseInputFault summary is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBackupReverseInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupReverseInputFault icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupReverseInputFault second icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupInputSomeLost summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBackupInputSomeLost title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupInputSomeLost icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupInputSomeLost second icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupInputAllLost summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBackupInputAllLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupInputAllLost icon text is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupLampControlFault summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBackupLampControlFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupLampControlFault icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupLampControlFault second icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteTakeControlInputFault summary is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteTakeControlInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteTakeControlInputFault icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteThrottleInputFault summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteThrottleInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteThrottleInputFault icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteGearboxInputFault summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteGearboxInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteGearboxInputFault icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteSteeringInputFault summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteSteeringInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteSteeringInputFault icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteReverseInputFault summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteReverseInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteReverseInputFault icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteThrottleDemandLost summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteThrottleDemandLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteThrottleDemandLost icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteGearboxDemandLost summary is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteGearboxDemandLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteGearboxDemandLost icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteSteeringDemandLost summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteSteeringDemandLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteSteeringDemandLost icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteReverseDemandLost summary is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteReverseDemandLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteReverseDemandLost icon text is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteLampControlFault summary is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteLampControlFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteLampControlFault icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisplayNavigationInputFault summary is too long to fit" );
static_assert( 12 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDisplayNavigationInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmDisplayNavigationInputFault icon text is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisplayLampControlFault summary is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDisplayLampControlFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmDisplayLampControlFault icon text is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisplaySounderControlFault summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDisplaySounderControlFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmDisplaySounderControlFault icon text is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetSteeringControlFault summary is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJetSteeringControlFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJetSteeringControlFault icon text is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetReverseControlFault summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJetReverseControlFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJetReverseControlFault icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmThrottleFeedbackFault summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "AlarmThrottleFeedbackFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmThrottleFeedbackFault icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmGearboxFeedbackFault summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "AlarmGearboxFeedbackFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmGearboxFeedbackFault icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetSteeringFeedbackFault summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJetSteeringFeedbackFault title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText1Length, "AlarmJetSteeringFeedbackFault second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJetSteeringFeedbackFault icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetReverseFeedbackFault summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJetReverseFeedbackFault title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText1Length, "AlarmJetReverseFeedbackFault second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJetReverseFeedbackFault icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmThrottleControl summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "AlarmThrottleControl title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmThrottleControl icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmGearboxControl summary is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumTitleText0Length, "AlarmGearboxControl title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmGearboxControl icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmGearboxUncommandedChange summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "AlarmGearboxUncommandedChange title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmGearboxUncommandedChange icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteHelmLost summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteHelmLost title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteHelmLost icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteReverseLeverLost summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteReverseLeverLost title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteReverseLeverLost icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteThrottleLeverLost summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteThrottleLeverLost title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteThrottleLeverLost icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteControlStationLost summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteControlStationLost title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteControlStationLost icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetControlLost summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJetControlLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJetControlLost icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmPropulsionSystemLost summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "AlarmPropulsionSystemLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmPropulsionSystemLost icon text is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisplayLeaderLost summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDisplayLeaderLost title is too long to fit" );
static_assert( 41 < DisplayNotificationData::MaximumTitleText1Length, "AlarmDisplayLeaderLost second title is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "DEPRECATEDAlarmRemotePowerFaultAtStation summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "DEPRECATEDAlarmRemotePowerFaultAtStation title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "DEPRECATEDAlarmRemotePowerFaultAtStation icon text is too long to fit" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "DEPRECATEDAlarmRemotePowerFault summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "DEPRECATEDAlarmRemotePowerFault title is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "DEPRECATEDAlarmPropulsionSystemPowerFault summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "DEPRECATEDAlarmPropulsionSystemPowerFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "DEPRECATEDAlarmPropulsionSystemPowerFault icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmControlSystemPowerFault summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "AlarmControlSystemPowerFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmControlSystemPowerFault icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilLevelLow summary is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumTitleText0Length, "AlarmHydraulicOilLevelLow title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText1Length, "AlarmHydraulicOilLevelLow second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmHydraulicOilLevelLow icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilTempHigh summary is too long to fit" );
static_assert( 40 < DisplayNotificationData::MaximumTitleText0Length, "AlarmHydraulicOilTempHigh title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText1Length, "AlarmHydraulicOilTempHigh second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmHydraulicOilTempHigh icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicSensorLost summary is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumTitleText0Length, "AlarmHydraulicSensorLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmHydraulicSensorLost icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetFreewheeling summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJetFreewheeling title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJetFreewheeling icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftRPMSensorLost summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "AlarmShaftRPMSensorLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmShaftRPMSensorLost icon text is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmEngineRPMSensorLost summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "AlarmEngineRPMSensorLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmEngineRPMSensorLost icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmEngineTempHigh summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "AlarmEngineTempHigh title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmEngineTempHigh icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupActivated summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBackupActivated title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBackupActivated icon text is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmAutopilotControlError summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumIconTextLength, "AlarmAutopilotControlError icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmSystemBindingError summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "AlarmSystemBindingError title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "AlarmSystemBindingError icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmPropulsionBindingError summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "AlarmPropulsionBindingError title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmPropulsionBindingError icon text is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "AlarmPropulsionBindingError second icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmSystemRedundancyLost summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "AlarmSystemRedundancyLost title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "AlarmSystemRedundancyLost icon text is too long to fit" );
static_assert( 7 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmUnknownNotification summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "AlarmUnknownNotification title is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "TooManyNotifications summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "TooManyNotifications title is too long to fit" );
// Release 1.2 Notifications:
static_assert( 10 < SummaryNotificationData::MaximumSummaryTextLength, "WarnNoRemoteControlSetInControl summary is too long to fit" );
static_assert( 47 < DisplayNotificationData::MaximumIconTextLength, "WarnNoRemoteControlSetInControl icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetShaftNotRotating summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJetShaftNotRotating title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJetShaftNotRotating icon text is too long to fit" );
// Release 2 Notifications:
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "GuideToRecentreController title is too long to fit" );
static_assert( 52 < DisplayNotificationData::MaximumTitleText1Length, "GuideToRecentreController second title is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteVirtualAnchorInputFault summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteVirtualAnchorInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteVirtualAnchorInputFault icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteStationKeepingInputFault summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteStationKeepingInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteStationKeepingInputFault icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteMouseBoatButtonError summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteMouseBoatButtonError title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteMouseBoatButtonError icon text is too long to fit" );
// Release 2.1 Notifications:
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlModeAndActionActivated summary is too long to fit" );
static_assert( 74 < DisplayNotificationData::MaximumTitleText0Length, "WarnControlModeAndActionActivated title is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumIconTextLength, "WarnControlModeAndActionActivated icon text is too long to fit" );
static_assert( 44 < DisplayNotificationData::MaximumIconTextLength, "WarnControlModeAndActionActivated second icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlModeAndActionDeactivated summary is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumIconTextLength, "WarnControlModeAndActionDeactivated icon text is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "WarnControlModeAndActionDeactivated second icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlModeAndActionChangeDenied summary is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumTitleText0Length, "WarnControlModeAndActionChangeDenied title is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "DEPRECATEDWarnJETanchorSetPointApplied summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "DEPRECATEDWarnJETanchorSetPointApplied icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorFault summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJETanchorFault title is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETanchorFault icon text is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETanchorFault second icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorPoorGPSQuality summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETanchorPoorGPSQuality icon text is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETanchorPoorGPSQuality second icon text is too long to fit" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETanchorNoDifferentialGPS summary is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETanchorNoDifferentialGPS title is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumIconTextLength, "WarnJETanchorNoDifferentialGPS icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorMaximumThrust summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJETanchorMaximumThrust title is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETanchorMaximumThrust icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETanchorMaximumThrust summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETanchorMaximumThrust title is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumIconTextLength, "WarnJETanchorMaximumThrust icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorCannotHoldPosition summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJETanchorCannotHoldPosition title is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETanchorCannotHoldPosition icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETanchorCannotHoldPosition summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETanchorCannotHoldPosition title is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumIconTextLength, "WarnJETanchorCannotHoldPosition icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorCannotHoldHeading summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJETanchorCannotHoldHeading title is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETanchorCannotHoldHeading icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETanchorCannotHoldHeading summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETanchorCannotHoldHeading title is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumIconTextLength, "WarnJETanchorCannotHoldHeading icon text is too long to fit" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "WarnVirtualAnchorSwing summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "WarnVirtualAnchorSwing title is too long to fit" );
static_assert( 12 < DisplayNotificationData::MaximumIconTextLength, "WarnVirtualAnchorSwing icon text is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumIconTextLength, "WarnVirtualAnchorSwing second icon text is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETanchorFunctionNotAvailable summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETanchorFunctionNotAvailable title is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumIconTextLength, "WarnJETanchorFunctionNotAvailable icon text is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "WarnJETanchorFunctionNotAvailable second icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnTransferDeniedNeedsUnlock summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "WarnTransferDeniedNeedsUnlock title is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumIconTextLength, "WarnTransferDeniedNeedsUnlock icon text is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "WarnTransferDeniedNeedsUnlock second icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlTransferLocked summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "WarnControlTransferLocked title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "WarnControlTransferLocked icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "WarnControlTransferUnlocked summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "WarnControlTransferUnlocked title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "WarnControlTransferUnlocked icon text is too long to fit" );
// Release 2.1 Jet Faults Notifications:
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilPressureLow summary is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumTitleText0Length, "AlarmHydraulicOilPressureLow title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText1Length, "AlarmHydraulicOilPressureLow second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmHydraulicOilPressureLow icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilPressureHigh summary is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumTitleText0Length, "AlarmHydraulicOilPressureHigh title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText1Length, "AlarmHydraulicOilPressureHigh second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmHydraulicOilPressureHigh icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilLevelLow summary is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBearingOilLevelLow title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText1Length, "AlarmBearingOilLevelLow second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBearingOilLevelLow icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilTempHigh summary is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBearingOilTempHigh title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText1Length, "AlarmBearingOilTempHigh second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBearingOilTempHigh icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilPressureCritical summary is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBearingOilPressureCritical title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText1Length, "AlarmBearingOilPressureCritical second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBearingOilPressureCritical icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilSensorLost summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBearingOilSensorLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmBearingOilSensorLost icon text is too long to fit" );
// Other Release 2.1 Notifications:
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteCombinedInputFault summary is too long to fit" );
static_assert( 41 < DisplayNotificationData::MaximumTitleText0Length, "AlarmRemoteCombinedInputFault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteCombinedInputFault icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmCheckBackupControl summary is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmCheckBackupControl title is too long to fit" );
static_assert( 8 < DisplayNotificationData::MaximumIconTextLength, "ConfirmCheckBackupControl icon text is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "WarnEngineStartInhibited summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "WarnEngineStartInhibited title is too long to fit" );
static_assert( 46 < DisplayNotificationData::MaximumTitleText1Length, "WarnEngineStartInhibited second title is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisallowedGPSSoftwareVersion summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDisallowedGPSSoftwareVersion title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "AlarmDisallowedGPSSoftwareVersion icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalActivated summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "AlarmLocalActivated title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmLocalActivated icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDisplayLost summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDisplayLost title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmDisplayLost icon text is too long to fit" );
// Acheron Notifications:
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalOnOffInputFault summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "AlarmLocalOnOffInputFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmLocalOnOffInputFault icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalThrottleInputFault summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "AlarmLocalThrottleInputFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmLocalThrottleInputFault icon text is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalGearboxInputFault summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "AlarmLocalGearboxInputFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmLocalGearboxInputFault icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalSteeringInputFault summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "AlarmLocalSteeringInputFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmLocalSteeringInputFault icon text is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalReverseInputFault summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "AlarmLocalReverseInputFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmLocalReverseInputFault icon text is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalNavigationInputFault summary is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumTitleText0Length, "AlarmLocalNavigationInputFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmLocalNavigationInputFault icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalAlarmSilenceInputFault summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "AlarmLocalAlarmSilenceInputFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmLocalAlarmSilenceInputFault icon text is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalDisplayControlFault summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "AlarmLocalDisplayControlFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmLocalDisplayControlFault icon text is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalInputLost summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "AlarmLocalInputLost title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmLocalInputLost icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmInterlocksOverridden summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "AlarmInterlocksOverridden title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmInterlocksOverridden icon text is too long to fit" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "WarnSystemTimeNotSet summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "WarnSystemTimeNotSet title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "WarnSystemTimeNotSet icon text is too long to fit" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmVoyageDataRecorderInterfaceFault summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "AlarmVoyageDataRecorderInterfaceFault title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "AlarmVoyageDataRecorderInterfaceFault icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmRegistrationRequired summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmRegistrationRequired title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "ConfirmRegistrationRequired icon text is too long to fit" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmAndInstructToDeactivateLocal summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmAndInstructToDeactivateLocal title is too long to fit" );
static_assert( 46 < DisplayNotificationData::MaximumTitleText1Length, "ConfirmAndInstructToDeactivateLocal second title is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmAndInstructPropulsionLinesNotRemoteControllable summary is too long to fit" );
static_assert( 43 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmAndInstructPropulsionLinesNotRemoteControllable title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumTitleText1Length, "ConfirmAndInstructPropulsionLinesNotRemoteControllable second title is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmAndInstructBackupPrecludedByLocal summary is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmAndInstructBackupPrecludedByLocal title is too long to fit" );
static_assert( 46 < DisplayNotificationData::MaximumTitleText1Length, "ConfirmAndInstructBackupPrecludedByLocal second title is too long to fit" );
// Buller Notifications:
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETanchorPrecludedFault summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJETanchorPrecludedFault title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETanchorPrecludedFault icon text is too long to fit" );
// Clutha Notifications:
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHandHeldRemoteDisconnected summary is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumTitleText0Length, "AlarmHandHeldRemoteDisconnected title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmHandHeldRemoteDisconnected icon text is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmSystemConstraintsExceeded summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "AlarmSystemConstraintsExceeded title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText1Length, "AlarmSystemConstraintsExceeded second title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "AlarmSystemConstraintsExceeded icon text is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmFailsafeDisconnected summary is too long to fit" );
static_assert( 41 < DisplayNotificationData::MaximumTitleText0Length, "AlarmFailsafeDisconnected title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmFailsafeDisconnected icon text is too long to fit" );
// Dart Notifications:
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmEngineLocalControlActive summary is too long to fit" );
static_assert( 29 < DisplayNotificationData::MaximumTitleText0Length, "AlarmEngineLocalControlActive title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmEngineLocalControlActive icon text is too long to fit" );
// Edison Notifications:
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnPropulsionLineNetworkError summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "WarnPropulsionLineNetworkError title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText1Length, "WarnPropulsionLineNetworkError second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnPropulsionLineNetworkError icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETlinkAddressClaimFailure summary is too long to fit" );
static_assert( 29 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJETlinkAddressClaimFailure title is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText1Length, "AlarmJETlinkAddressClaimFailure second title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETlinkAddressClaimFailure icon text is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETlinkDemandTimeout summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJETlinkDemandTimeout title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "AlarmJETlinkDemandTimeout second title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETlinkDemandTimeout icon text is too long to fit" );
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmRemoteBackupActivated summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumIconTextLength, "AlarmRemoteBackupActivated icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmCannotControlHeadingAndVelocity summary is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumTitleText0Length, "AlarmCannotControlHeadingAndVelocity title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText1Length, "AlarmCannotControlHeadingAndVelocity second title is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumIconTextLength, "AlarmCannotControlHeadingAndVelocity icon text is too long to fit" );
// Electrical System Control Notifications:
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Control summary is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Control title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Control icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Feedback summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Feedback title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Feedback icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Status Lost summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Status Lost title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Status Lost icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Electric Machine Forced Neutral summary is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumTitleText0Length, "Warn Electric Machine Forced Neutral title is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumTitleText1Length, "Warn Electric Machine Forced Neutral second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Electric Machine Forced Neutral icon text is too long to fit" );
// Electrical System Interface Notifications:
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Controller Comms summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Controller Comms title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Controller Comms icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical Control System Comms summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electrical Control System Comms title is too long to fit" );
static_assert( 42 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electrical Control System Comms icon text is too long to fit" );
// Electrical System Notifications:
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm AC-Isolators Open summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "Alarm AC-Isolators Open title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText1Length, "Alarm AC-Isolators Open second title is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cell Temperature Critically High summary is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Cell Temperature Critically High title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Cell Temperature Critically High icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cell Temperature Low summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Cell Temperature Low title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Cell Temperature Low icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cell Voltage High summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Cell Voltage High title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Cell Voltage High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Controller Fault summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Controller Fault title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Controller Fault icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Comms summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Converter Comms title is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Converter Comms icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Cooling summary is too long to fit" );
static_assert( 13 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Converter Cooling title is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Converter Cooling icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Current High summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Converter Current High title is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Converter Current High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Emergency Stop summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Converter Emergency Stop title is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Converter Emergency Stop icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Fault summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Converter Fault title is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Converter Fault icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Local Control summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Converter Local Control title is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Converter Local Control icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Converter Temperature High title is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Converter Temperature High icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter Voltage High summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Converter Voltage High title is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Converter Voltage High icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cooling summary is too long to fit" );
static_assert( 13 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Cooling title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Cooling icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Current High summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Current High title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Current High icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Emergency Stop summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Emergency Stop title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Emergency Stop icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Fault summary is too long to fit" );
static_assert( 13 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Fault title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Fault icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Filter Coil Pack Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Filter Coil Pack Temperature High title is too long to fit" );
static_assert( 44 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Filter Coil Pack Temperature High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Fuse summary is too long to fit" );
static_assert( 10 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Fuse title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Fuse icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Interlocked summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Interlocked title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Interlocked icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Local Control summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Local Control title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Local Control icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Low State Of Charge summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Low State Of Charge title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Low State Of Charge icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Maintenance Charge Needed summary is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Maintenance Charge Needed title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Maintenance Charge Needed icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Door Open summary is too long to fit" );
static_assert( 9 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Space Door Open title is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Space Door Open icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Fire Detected summary is too long to fit" );
static_assert( 13 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Space Fire Detected title is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Space Fire Detected icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Fire Detection summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Space Fire Detection title is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Space Fire Detection icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Gas Detected summary is too long to fit" );
static_assert( 12 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Space Gas Detected title is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Space Gas Detected icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Gas Detection summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Space Gas Detection title is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Space Gas Detection icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Space Ambient Temperature High summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Space Ambient Temperature High title is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Space Ambient Temperature High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Temperature High title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Temperature High icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Temperature Low summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Temperature Low title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Temperature Low icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Voltage High summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Voltage High title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Voltage High icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Voltage Low summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Voltage Low title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Voltage Low icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Cooler Fuse summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Cooler Fuse title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Alarm Cooler Fuse second title is too long to fit" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Fault summary is too long to fit" );
static_assert( 13 < DisplayNotificationData::MaximumTitleText0Length, "Alarm DC-Link Fault title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Alarm DC-Link Fault second title is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Voltage High summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Alarm DC-Link Voltage High title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Alarm DC-Link Voltage High second title is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Voltage Low summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Alarm DC-Link Voltage Low title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Alarm DC-Link Voltage Low second title is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Voltage Measurement summary is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumTitleText0Length, "Alarm DC-Link Voltage Measurement title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Alarm DC-Link Voltage Measurement second title is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Fault summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Fault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Fault icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Temperature High title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Temperature High icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Temperature Sensor summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Temperature Sensor title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Temperature Sensor icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Propulsion Cooling summary is too long to fit" );
static_assert( 13 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Propulsion Cooling title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Propulsion Cooling icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical Control System Fault summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electrical Control System Fault title is too long to fit" );
static_assert( 42 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electrical Control System Fault icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical System 24V Supply Redundancy summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electrical System 24V Supply Redundancy title is too long to fit" );
static_assert( 42 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electrical System 24V Supply Redundancy icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Comms summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Comms title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Comms icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Current High summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Current High title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Current High icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Emergency Stop summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Emergency Stop title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Emergency Stop icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Fault summary is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Fault title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Fault icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Fuse summary is too long to fit" );
static_assert( 10 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Fuse title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Fuse icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Local Control summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Local Control title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Local Control icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Power Limit summary is too long to fit" );
static_assert( 11 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Power Limit title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Power Limit icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Temperature High title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Temperature High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Voltage High summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Voltage High title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Voltage High icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter DC-Link Voltage Low summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter DC-Link Voltage Low title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter DC-Link Voltage Low icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Converter Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Converter Temperature High title is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Converter Temperature High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Current High summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Current High title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Current High icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Filter Coil Pack Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Filter Coil Pack Temperature High title is too long to fit" );
static_assert( 44 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Filter Coil Pack Temperature High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Temperature High title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Temperature High icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Voltage Low summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Voltage Low title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Voltage Low icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn DC-Link Voltage High summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Warn DC-Link Voltage High title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Warn DC-Link Voltage High second title is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn DC-Link Voltage Low summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Warn DC-Link Voltage Low title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumIconTextLength, "Warn DC-Link Voltage Low icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Electric Machine Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn Electric Machine Temperature High title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Warn Electric Machine Temperature High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Propulsion Inverter Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn Propulsion Inverter Temperature High title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Warn Propulsion Inverter Temperature High icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Hybrid Transition Failed To Engage Gearbox summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Warn Hybrid Transition Failed To Engage Gearbox title is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText1Length, "Warn Hybrid Transition Failed To Engage Gearbox second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Hybrid Transition Failed To Engage Gearbox icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Hybrid Transition Failed To Disengage Gearbox summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Warn Hybrid Transition Failed To Disengage Gearbox title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Hybrid Transition Failed To Disengage Gearbox icon text is too long to fit" );
// Waianakarua Notifications:
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Backflush Unavailable summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "Warn Backflush Unavailable title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Backflush Unavailable icon text is too long to fit" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Transfer Denied Needs Neutral Idle summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "Warn Transfer Denied Needs Neutral Idle title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumTitleText1Length, "Warn Transfer Denied Needs Neutral Idle second title is too long to fit" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Transfer Denied Needs Neutral Centred Controller summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "Warn Transfer Denied Needs Neutral Centred Controller title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumTitleText1Length, "Warn Transfer Denied Needs Neutral Centred Controller second title is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable Not In Remote summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Warn Gearbox Control Unavailable Not In Remote title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText1Length, "Warn Gearbox Control Unavailable Not In Remote second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Gearbox Control Unavailable Not In Remote icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable Engine In Local summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Warn Gearbox Control Unavailable Engine In Local title is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText1Length, "Warn Gearbox Control Unavailable Engine In Local second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Gearbox Control Unavailable Engine In Local icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable Not In Diesel summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Warn Gearbox Control Unavailable Not In Diesel title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText1Length, "Warn Gearbox Control Unavailable Not In Diesel second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Gearbox Control Unavailable Not In Diesel icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Hybrid Transition Failed To Engage Auxiliary Clutch summary is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumTitleText0Length, "Warn Hybrid Transition Failed To Engage Auxiliary Clutch title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Hybrid Transition Failed To Engage Auxiliary Clutch icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Hybrid Transition Failed To Disengage Auxiliary Clutch summary is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumTitleText0Length, "Warn Hybrid Transition Failed To Disengage Auxiliary Clutch title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Hybrid Transition Failed To Disengage Auxiliary Clutch icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Auxiliary Clutch Uncommanded Change summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Auxiliary Clutch Uncommanded Change title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm Auxiliary Clutch Uncommanded Change icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Internal Combustion And Electric Machine RPM Control Conflict summary is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Internal Combustion And Electric Machine RPM Control Conflict title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumTitleText1Length, "Alarm Internal Combustion And Electric Machine RPM Control Conflict second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm Internal Combustion And Electric Machine RPM Control Conflict icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm External Hybrid Feedback Lost summary is too long to fit" );
static_assert( 29 < DisplayNotificationData::MaximumTitleText0Length, "Alarm External Hybrid Feedback Lost title is too long to fit" );
static_assert( 29 < DisplayNotificationData::MaximumTitleText1Length, "Alarm External Hybrid Feedback Lost second title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "Alarm External Hybrid Feedback Lost icon text is too long to fit" );
// Waiapu Notifications:
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterActivated summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumIconTextLength, "WarnBowThrusterActivated icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterDeactivated summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumIconTextLength, "WarnBowThrusterDeactivated icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterActivationDenied summary is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumIconTextLength, "WarnBowThrusterActivationDenied icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterOperationPausedForRecovery summary is too long to fit" );
static_assert( 42 < DisplayNotificationData::MaximumIconTextLength, "WarnBowThrusterOperationPausedForRecovery icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterHydraulicOilPressureTooLow summary is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterHydraulicOilPressureTooLow title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterHydraulicOilPressureTooLow icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterHydraulicOilPressureTooHigh summary is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterHydraulicOilPressureTooHigh title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterHydraulicOilPressureTooHigh icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterHydraulicOilLevelTooLow summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterHydraulicOilLevelTooLow title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterHydraulicOilLevelTooLow icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterHydraulicSensorLost summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterHydraulicSensorLost title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterHydraulicSensorLost icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterHydraulicOilTemperatureTooHigh summary is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterHydraulicOilTemperatureTooHigh title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterHydraulicOilTemperatureTooHigh icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterFaultInputActive summary is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterFaultInputActive title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterFaultInputActive icon text is too long to fit" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterNotDeployed summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterNotDeployed title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterNotDeployed icon text is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterDeployed summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterDeployed title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterDeployed icon text is too long to fit" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterActive summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterActive title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterActive icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterPortSolenoidCurrentFault summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterPortSolenoidCurrentFault title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterPortSolenoidCurrentFault icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterStarboardSolenoidCurrentFault summary is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterStarboardSolenoidCurrentFault title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterStarboardSolenoidCurrentFault icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterRPMFollowUpFault summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterRPMFollowUpFault title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterRPMFollowUpFault icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBowThrusterRPMSensorLost summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "AlarmBowThrusterRPMSensorLost title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "AlarmBowThrusterRPMSensorLost icon text is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterRecoveryCompleted summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumIconTextLength, "WarnBowThrusterRecoveryCompleted icon text is too long to fit" );
// Waiaruhe Notifications:
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Local Control Active summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Local Control Active title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Local Control Active icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable Electric Machine In Local summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Warn Gearbox Control Unavailable Electric Machine In Local title is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumTitleText1Length, "Warn Gearbox Control Unavailable Electric Machine In Local second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Gearbox Control Unavailable Electric Machine In Local icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "WarnDriveEngagementInhibited summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "WarnDriveEngagementInhibited title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnDriveEngagementInhibited icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "WarnDriveDisengagementInhibited summary is too long to fit" );
static_assert( 29 < DisplayNotificationData::MaximumTitleText0Length, "WarnDriveDisengagementInhibited title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnDriveDisengagementInhibited icon text is too long to fit" );
// ShaftBrake Notifications:
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "WarnShaftBrakeActivated summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "WarnShaftBrakeActivated title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnShaftBrakeActivated icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "WarnShaftBrakeInhibited summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "WarnShaftBrakeInhibited title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnShaftBrakeInhibited icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeEngagedFault summary is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumTitleText0Length, "AlarmShaftBrakeEngagedFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmShaftBrakeEngagedFault icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeFollowupFault summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "AlarmShaftBrakeFollowupFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmShaftBrakeFollowupFault icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeFailure summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "AlarmShaftBrakeFailure title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmShaftBrakeFailure icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeOutputFault summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "AlarmShaftBrakeOutputFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmShaftBrakeOutputFault icon text is too long to fit" );
// Waiariki Notifications:
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "WarnAutomaticGearboxActivationDenied summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "WarnAutomaticGearboxActivationDenied title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnAutomaticGearboxActivationDenied icon text is too long to fit" );
static_assert( 16 < SummaryNotificationData::MaximumSummaryTextLength, "WarnGearChangeDenied summary is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumTitleText0Length, "WarnGearChangeDenied title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnGearChangeDenied icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm JETfighter OnOff Input Fault summary is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumTitleText0Length, "Alarm JETfighter OnOff Input Fault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "Alarm JETfighter OnOff Input Fault icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm JETfighter OnOff Input Fault second icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm JETfighter Throttle Idle Input Fault summary is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumTitleText0Length, "Alarm JETfighter Throttle Idle Input Fault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "Alarm JETfighter Throttle Idle Input Fault icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm JETfighter Throttle Idle Input Fault second icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm JETfighter Throttle Input Fault summary is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumTitleText0Length, "Alarm JETfighter Throttle Input Fault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "Alarm JETfighter Throttle Input Fault icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm JETfighter Throttle Input Fault second icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterPriming summary is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETfighterPriming title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterPriming icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterActive summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETfighterActive title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterActive icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterPumpStationActive summary is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETfighterPumpStationActive title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterPumpStationActive icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeactivated summary is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETfighterDeactivated title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterDeactivated icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeniedOperatingPosition summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETfighterDeniedOperatingPosition title is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterDeniedOperatingPosition icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterDeniedOperatingPosition second icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeniedThrottleTooHigh summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETfighterDeniedThrottleTooHigh title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterDeniedThrottleTooHigh icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterDeniedThrottleTooHigh second icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeniedGearboxEngaged summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETfighterDeniedGearboxEngaged title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterDeniedGearboxEngaged icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterDeniedGearboxEngaged second icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeniedCriteriaNotMet summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETfighterDeniedCriteriaNotMet title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterDeniedCriteriaNotMet icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterDeniedCriteriaNotMet second icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterDeniedThreeAxisInControl summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETfighterDeniedThreeAxisInControl title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterDeniedThreeAxisInControl icon text is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterDeniedThreeAxisInControl second icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterExternalFaultInput summary is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumTitleText0Length, "WarnJETfighterExternalFaultInput title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "WarnJETfighterExternalFaultInput icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterExternalThrottleDemandTooLow summary is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJETfighterExternalThrottleDemandTooLow title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETfighterExternalThrottleDemandTooLow icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterExternalThrottleDemandTooHigh summary is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJETfighterExternalThrottleDemandTooHigh title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETfighterExternalThrottleDemandTooHigh icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterPumpClutchActive summary is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJETfighterPumpClutchActive title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETfighterPumpClutchActive icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterGearboxRatioControlFault summary is too long to fit" );
static_assert( 29 < DisplayNotificationData::MaximumTitleText0Length, "AlarmJETfighterGearboxRatioControlFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmJETfighterGearboxRatioControlFault icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmPropulsionLineExtendedIOFault summary is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumTitleText0Length, "AlarmPropulsionLineExtendedIOFault title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "AlarmPropulsionLineExtendedIOFault icon text is too long to fit" );
// MORE Waiaruhe Notifications:
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Interface Fault Propulsion Unavailable summary is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Interface Fault Propulsion Unavailable title is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText1Length, "Alarm Electric Machine Interface Fault Propulsion Unavailable second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Interface Fault Propulsion Unavailable icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Interface Fault Hybrid Unavailable summary is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Interface Fault Hybrid Unavailable title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Alarm Electric Machine Interface Fault Hybrid Unavailable second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Interface Fault Hybrid Unavailable icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Control Comms Propulsion Unavailable summary is too long to fit" );
static_assert( 44 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Control Comms Propulsion Unavailable title is too long to fit" );
static_assert( 22 < DisplayNotificationData::MaximumTitleText1Length, "Alarm Electric Machine Control Comms Propulsion Unavailable second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Control Comms Propulsion Unavailable icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Control Comms Hybrid Unavailable summary is too long to fit" );
static_assert( 44 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Control Comms Hybrid Unavailable title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Alarm Electric Machine Control Comms Hybrid Unavailable second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Control Comms Hybrid Unavailable icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable Shaft Brake Engaged summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Warn Gearbox Control Unavailable Shaft Brake Engaged title is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumTitleText1Length, "Warn Gearbox Control Unavailable Shaft Brake Engaged second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Gearbox Control Unavailable Shaft Brake Engaged icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Gearbox Control Unavailable No Electric Machine Control summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Warn Gearbox Control Unavailable No Electric Machine Control title is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText1Length, "Warn Gearbox Control Unavailable No Electric Machine Control second title is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumIconTextLength, "Warn Gearbox Control Unavailable No Electric Machine Control icon text is too long to fit" );
// DP Control Notifications:
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "WarnDPxActivated summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "WarnDPxActivated title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "WarnDPxActivated icon text is too long to fit" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPDeactivated summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmDPDeactivated title is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumIconTextLength, "ConfirmDPDeactivated icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPxDeniedByLocal summary is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmDPxDeniedByLocal title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "ConfirmDPxDeniedByLocal icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPxDeniedByBackup summary is too long to fit" );
static_assert( 39 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmDPxDeniedByBackup title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "ConfirmDPxDeniedByBackup icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPxDeniedByRemoteOverride summary is too long to fit" );
static_assert( 40 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmDPxDeniedByRemoteOverride title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "ConfirmDPxDeniedByRemoteOverride icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPxDeniedByDirect1 summary is too long to fit" );
static_assert( 41 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmDPxDeniedByDirect1 title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "ConfirmDPxDeniedByDirect1 icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "ConfirmDPxDeniedByDirect2 summary is too long to fit" );
static_assert( 41 < DisplayNotificationData::MaximumTitleText0Length, "ConfirmDPxDeniedByDirect2 title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "ConfirmDPxDeniedByDirect2 icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedEmergencyDisengage summary is too long to fit" );
static_assert( 43 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDPxDeniedEmergencyDisengage title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmDPxDeniedEmergencyDisengage icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedEngineLocal summary is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDPxDeniedEngineLocal title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmDPxDeniedEngineLocal icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedGearboxNotInDrive summary is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDPxDeniedGearboxNotInDrive title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmDPxDeniedGearboxNotInDrive icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedNoGearboxControl summary is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDPxDeniedNoGearboxControl title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmDPxDeniedNoGearboxControl icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedNoEngineControl summary is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDPxDeniedNoEngineControl title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmDPxDeniedNoEngineControl icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedNoJetControl summary is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDPxDeniedNoJetControl title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmDPxDeniedNoJetControl icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedInvalidDemand summary is too long to fit" );
static_assert( 45 < DisplayNotificationData::MaximumTitleText0Length, "AlarmDPxDeniedInvalidDemand title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmDPxDeniedInvalidDemand icon text is too long to fit" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmNoDPxControl summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "AlarmNoDPxControl title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "AlarmNoDPxControl icon text is too long to fit" );
// EHXGlassBridge Notifications:
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm External Display Power Redundancy Lost summary is too long to fit" );
static_assert( 42 < DisplayNotificationData::MaximumTitleText0Length, "Alarm External Display Power Redundancy Lost title is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumIconTextLength, "Alarm External Display Power Redundancy Lost icon text is too long to fit" );
static_assert( 14 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm EHDU Communications From AVX Lost summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm EHDU Communications From AVX Lost title is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm EHDU Propulsion Communications From AVX Lost summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "Alarm EHDU Propulsion Communications From AVX Lost title is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumIconTextLength, "Alarm EHDU Propulsion Communications From AVX Lost icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm EHDU XCI Communications From AVX Lost summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "Alarm EHDU XCI Communications From AVX Lost title is too long to fit" );
static_assert( 29 < DisplayNotificationData::MaximumTitleText1Length, "Alarm EHDU XCI Communications From AVX Lost second title is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Lost Electrical System Interface summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Lost Electrical System Interface title is too long to fit" );
static_assert( 42 < DisplayNotificationData::MaximumIconTextLength, "Alarm Lost Electrical System Interface icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Lost Electrical System Interface Redundancy summary is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Lost Electrical System Interface Redundancy title is too long to fit" );
static_assert( 42 < DisplayNotificationData::MaximumIconTextLength, "Alarm Lost Electrical System Interface Redundancy icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Controller Redundancy summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Controller Redundancy title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Controller Redundancy icon text is too long to fit" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical Control System Redundancy summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electrical Control System Redundancy title is too long to fit" );
static_assert( 42 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electrical Control System Redundancy icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Engine Fault summary is too long to fit" );
static_assert( 12 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Engine Fault title is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Engine Fault icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Engine Emergency Stop Activated summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Engine Emergency Stop Activated title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Engine Emergency Stop Activated icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Generator Electric Machine Temperature Too High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn Generator Electric Machine Temperature Too High title is too long to fit" );
static_assert( 43 < DisplayNotificationData::MaximumIconTextLength, "Warn Generator Electric Machine Temperature Too High icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Electric Machine Temperature Too High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Electric Machine Temperature Too High title is too long to fit" );
static_assert( 43 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Electric Machine Temperature Too High icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Electric Machine Temperature Sensor summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Electric Machine Temperature Sensor title is too long to fit" );
static_assert( 43 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Electric Machine Temperature Sensor icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Fault summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Inverter Fault title is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Inverter Fault icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Emergency Stop Activated summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Inverter Emergency Stop Activated title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Inverter Emergency Stop Activated icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Comms Fault summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Inverter Comms Fault title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Inverter Comms Fault icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Generator Inverter Temperature Too High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn Generator Inverter Temperature Too High title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Warn Generator Inverter Temperature Too High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Temperature Too High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Inverter Temperature Too High title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Inverter Temperature Too High icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Power Limit summary is too long to fit" );
static_assert( 11 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Inverter Power Limit title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Inverter Power Limit icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Resolver Fault summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Inverter Resolver Fault title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Inverter Resolver Fault icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Earth Fault summary is too long to fit" );
static_assert( 11 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Inverter Earth Fault title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Inverter Earth Fault icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Local Control Comms summary is too long to fit" );
static_assert( 39 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Inverter Local Control Comms title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Inverter Local Control Comms icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Electric Machine Bearing Temperature High summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "Warn Electric Machine Bearing Temperature High title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Warn Electric Machine Bearing Temperature High icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Bearing Temperature High summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Bearing Temperature High title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Bearing Temperature High icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Electric Machine Winding Temperature High summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "Warn Electric Machine Winding Temperature High title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Warn Electric Machine Winding Temperature High icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Winding Temperature High summary is too long to fit" );
static_assert( 28 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Machine Winding Temperature High title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Machine Winding Temperature High icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Resolver Fault summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Resolver Fault title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Resolver Fault icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Earth Fault summary is too long to fit" );
static_assert( 11 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Earth Fault title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Earth Fault icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Local Control Comms summary is too long to fit" );
static_assert( 39 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Local Control Comms title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Local Control Comms icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn House Load Filter Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn House Load Filter Temperature High title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn House Load Filter Temperature High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn House Load Transformer Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn House Load Transformer Temperature High title is too long to fit" );
static_assert( 39 < DisplayNotificationData::MaximumIconTextLength, "Warn House Load Transformer Temperature High icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Temperature Sensor summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Temperature Sensor title is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Temperature Sensor icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Filter Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Filter Temperature High title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Filter Temperature High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Transformer Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Transformer Temperature High title is too long to fit" );
static_assert( 39 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Transformer Temperature High icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Fault summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Inverter Fault title is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Inverter Fault icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Local Control summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Inverter Local Control title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Inverter Local Control icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter DC-Link Voltage Low summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Inverter DC-Link Voltage Low title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Inverter DC-Link Voltage Low icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Inverter Temperature High title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Inverter Temperature High icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Emergency Stop summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Inverter Emergency Stop title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Inverter Emergency Stop icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Comms summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Inverter Comms title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Inverter Comms icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Power Limit summary is too long to fit" );
static_assert( 11 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Inverter Power Limit title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Inverter Power Limit icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Local Control Comms summary is too long to fit" );
static_assert( 39 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Inverter Local Control Comms title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Inverter Local Control Comms icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn House Load Inverter Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn House Load Inverter Temperature High title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Warn House Load Inverter Temperature High icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Filter Coil Pack Temperature Sensor summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Filter Coil Pack Temperature Sensor title is too long to fit" );
static_assert( 44 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Filter Coil Pack Temperature Sensor icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical Control System To Battery String Controller Comms summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electrical Control System To Battery String Controller Comms title is too long to fit" );
static_assert( 42 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electrical Control System To Battery String Controller Comms icon text is too long to fit" );
static_assert( 25 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electrical Control System To Battery String Controller Comms second icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Propulsion 24V Supply Redundancy summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electric Propulsion 24V Supply Redundancy title is too long to fit" );
static_assert( 36 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electric Propulsion 24V Supply Redundancy icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Converter 24V Supply Redundancy summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Converter 24V Supply Redundancy title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Converter 24V Supply Redundancy icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link 24V Supply Redundancy summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm DC-Link 24V Supply Redundancy title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Alarm DC-Link 24V Supply Redundancy second title is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cell Temperature High summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Cell Temperature High title is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText1Length, "Alarm Battery Cell Temperature High second title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Cell Temperature High icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Cell Voltage High summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Cell Voltage High title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Cell Voltage High icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Cell Voltage Low summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Cell Voltage Low title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Cell Voltage Low icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cell Voltage Low summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Cell Voltage Low title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Cell Voltage Low icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Safety Shutdown summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Safety Shutdown title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Safety Shutdown icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Ground Fault summary is too long to fit" );
static_assert( 12 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Ground Fault title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Ground Fault icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Contactor Fault summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Contactor Fault title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Contactor Fault icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Low Temperature Charge Current High summary is too long to fit" );
static_assert( 31 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Low Temperature Charge Current High title is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumTitleText1Length, "Alarm Battery Low Temperature Charge Current High second title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Low Temperature Charge Current High icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Internal Comms summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Internal Comms title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Internal Comms icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Coolant Leak summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Coolant Leak title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Coolant Leak icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Coolant Temperature High summary is too long to fit" );
static_assert( 32 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Coolant Temperature High title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Coolant Temperature High icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Coolant Temperature Sensor summary is too long to fit" );
static_assert( 40 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Coolant Temperature Sensor title is too long to fit" );
static_assert( 33 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Coolant Temperature Sensor icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm External Electric And Hybrid Input Fault summary is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumTitleText0Length, "Alarm External Electric And Hybrid Input Fault title is too long to fit" );
static_assert( 21 < DisplayNotificationData::MaximumIconTextLength, "Alarm External Electric And Hybrid Input Fault icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical System Mode Control Fault summary is too long to fit" );
static_assert( 18 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electrical System Mode Control Fault title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumTitleText1Length, "Alarm Electrical System Mode Control Fault second title is too long to fit" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Started Unexpectedly summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Started Unexpectedly title is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Started Unexpectedly icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery HVIL Fault summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery HVIL Fault title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery HVIL Fault icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Internal Comms Redundancy summary is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Internal Comms Redundancy title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Internal Comms Redundancy icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Service Required summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Service Required title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Service Required icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Pre-Charge Failed summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Pre-Charge Failed title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Pre-Charge Failed icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Controller Comms Redundancy summary is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Controller Comms Redundancy title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Controller Comms Redundancy icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn DC-Link Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Warn DC-Link Temperature High title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Warn DC-Link Temperature High second title is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Temperature High summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm DC-Link Temperature High title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Alarm DC-Link Temperature High second title is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electrical Control System Hardware Fault summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Electrical Control System Hardware Fault title is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText1Length, "Alarm Electrical Control System Hardware Fault second title is too long to fit" );
static_assert( 42 < DisplayNotificationData::MaximumIconTextLength, "Alarm Electrical Control System Hardware Fault icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter 24V Supply Redundancy summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Inverter 24V Supply Redundancy title is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Inverter 24V Supply Redundancy icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter 24V Supply Redundancy summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Inverter 24V Supply Redundancy title is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Inverter 24V Supply Redundancy icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Propulsion Inverter Emergency Stop Input summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Propulsion Inverter Emergency Stop Input title is too long to fit" );
static_assert( 37 < DisplayNotificationData::MaximumIconTextLength, "Alarm Propulsion Inverter Emergency Stop Input icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Electrical Control System Hardware Fault summary is too long to fit" );
static_assert( 14 < DisplayNotificationData::MaximumTitleText0Length, "Warn Electrical Control System Hardware Fault title is too long to fit" );
static_assert( 42 < DisplayNotificationData::MaximumIconTextLength, "Warn Electrical Control System Hardware Fault icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Engine Start Failed summary is too long to fit" );
static_assert( 12 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Engine Start Failed title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Engine Start Failed icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Generator Engine No Longer Ready summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "Warn Generator Engine No Longer Ready title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn Generator Engine No Longer Ready icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Engine No Longer Ready summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Engine No Longer Ready title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Engine No Longer Ready icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Emergency Start summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Emergency Start title is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Emergency Start icon text is too long to fit" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Generator Engine Fault summary is too long to fit" );
static_assert( 12 < DisplayNotificationData::MaximumTitleText0Length, "Warn Generator Engine Fault title is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumIconTextLength, "Warn Generator Engine Fault icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Sequence Failed summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Shore Charging Sequence Failed title is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumIconTextLength, "Alarm Shore Charging Sequence Failed icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Fault summary is too long to fit" );
static_assert( 13 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Shore Charging Fault title is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumIconTextLength, "Alarm Shore Charging Fault icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Charger Incompatible summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Shore Charging Charger Incompatible title is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumIconTextLength, "Alarm Shore Charging Charger Incompatible icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Charger Fault summary is too long to fit" );
static_assert( 13 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Shore Charging Charger Fault title is too long to fit" );
static_assert( 30 < DisplayNotificationData::MaximumIconTextLength, "Alarm Shore Charging Charger Fault icon text is too long to fit" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Controller Fault summary is too long to fit" );
static_assert( 13 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Shore Charging Controller Fault title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Shore Charging Controller Fault icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Controller Comms summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Shore Charging Controller Comms title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Shore Charging Controller Comms icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Safety Shutdown summary is too long to fit" );
static_assert( 15 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Shore Charging Safety Shutdown title is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumIconTextLength, "Alarm Shore Charging Safety Shutdown icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charge Controller 24V Supply Redundancy summary is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Shore Charge Controller 24V Supply Redundancy title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Shore Charge Controller 24V Supply Redundancy icon text is too long to fit" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Stopped Unexpectedly summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Stopped Unexpectedly title is too long to fit" );
static_assert( 26 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Stopped Unexpectedly icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Cells Out Of Balance summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Cells Out Of Balance title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Cells Out Of Balance icon text is too long to fit" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Inverter Local Control summary is too long to fit" );
static_assert( 23 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Inverter Local Control title is too long to fit" );
static_assert( 35 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Inverter Local Control icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Insulation summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Alarm DC-Link Insulation title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Alarm DC-Link Insulation second title is too long to fit" );
static_assert( 7 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterAvailable summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "WarnBowThrusterAvailable title is too long to fit" );
static_assert( 7 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterUnavailable summary is too long to fit" );
static_assert( 20 < DisplayNotificationData::MaximumTitleText0Length, "WarnBowThrusterUnavailable title is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Battery Low State Of Charge summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Warn Battery Low State Of Charge title is too long to fit" );
static_assert( 34 < DisplayNotificationData::MaximumIconTextLength, "Warn Battery Low State Of Charge icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Low State Of Charge And Generator Started summary is too long to fit" );
static_assert( 19 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Low State Of Charge And Generator Started title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Low State Of Charge And Generator Started icon text is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Low State Of Charge And Generator Started second icon text is too long to fit" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Inverter Breaker Open summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Inverter Breaker Open title is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Inverter Breaker Open icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Warn Shore Charging Temperature High summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Warn Shore Charging Temperature High title is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumIconTextLength, "Warn Shore Charging Temperature High icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Temperature Sensor summary is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Shore Charging Temperature Sensor title is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumIconTextLength, "Alarm Shore Charging Temperature Sensor icon text is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Shore Charging Temperature High summary is too long to fit" );
static_assert( 16 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Shore Charging Temperature High title is too long to fit" );
static_assert( 38 < DisplayNotificationData::MaximumIconTextLength, "Alarm Shore Charging Temperature High icon text is too long to fit" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Battery Connection Failed summary is too long to fit" );
static_assert( 17 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Battery Connection Failed title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumIconTextLength, "Alarm Battery Connection Failed icon text is too long to fit" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Generator Control Fault summary is too long to fit" );
static_assert( 13 < DisplayNotificationData::MaximumTitleText0Length, "Alarm Generator Control Fault title is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumIconTextLength, "Alarm Generator Control Fault icon text is too long to fit" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm DC-Link Insulation Monitor Disabled Unexpectedly summary is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumTitleText0Length, "Alarm DC-Link Insulation Monitor Disabled Unexpectedly title is too long to fit" );
static_assert( 24 < DisplayNotificationData::MaximumTitleText1Length, "Alarm DC-Link Insulation Monitor Disabled Unexpectedly second title is too long to fit" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm House Load Control Fault summary is too long to fit" );
static_assert( 13 < DisplayNotificationData::MaximumTitleText0Length, "Alarm House Load Control Fault title is too long to fit" );
static_assert( 27 < DisplayNotificationData::MaximumIconTextLength, "Alarm House Load Control Fault icon text is too long to fit" );
