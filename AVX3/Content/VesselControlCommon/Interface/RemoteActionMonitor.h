/// RemoteActionMonitor. Class that converts from action events to notification state.
/// The classes doing the actual work of driving the boat and running the system call this class when
/// stuff happens. The RemoteNotificationController then calls this classes "IsPresent" functions
/// to determine which notifications are active, and whether they are re-triggered or superseded.
///
/// PENDING: (POST-R1:):
///          * AlarmGearboxUncommandedChange NOT implemented (no way to measure this yet).
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3SystemModel/Layout/AdvancedController.h"
#include "AVX3SystemModel/Layout/Area/RemoteControlSet.h"
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "AVX3SystemModel/Layout/Checks/RemoteControlSetCheck.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3Types/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/PropulsionLineMap.h"

#include "ActionNotification.h"
#include "ControlModeManager.h"
#include "GearboxDemandSTM.h"
#include "AutomaticGearboxDemandSTM.h"
#include "NotificationController.h"
#include "RemoteNotificationController.h"

// Defines & Macros

// Types

namespace AVX3
{
    class RemoteActionMonitor
    {
    public:

        /// Autopilot Events
        static void AutopilotEngaged();
        static void AutopilotWarnEngaged();
        static void AutopilotDisengaged();
        static void AutopilotEngagementDenied();
        static void AutopilotEngagementDeniedAlignment();
        static void AutopilotStillDisengaged();
        static void AutopilotRequestOff();

        /// Transfer Events
        static void ControlTransferDeniedAlign( HamJet::Models::SystemModels::AVX3::StandardControlSet* pcontrolSet );
        static void ControlTransferDeniedZeroSpeedIdle( HamJet::Models::SystemModels::AVX3::StandardControlSet* pcontrolSet );
        static void ControlTransferDeniedRecentre( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* pcontrolSet );
        static void ControlTransferDeniedUnAlignable();
        static void ControlTransferDeniedNeedsUnlock( HamJet::Models::SystemModels::AVX3::RemoteControlSet* pcontrolSet );
        static void ControlTransferred( HamJet::Models::SystemModels::AVX3::RemoteControlSet* pcontrolSet );
        static void ControlReasserted( HamJet::Models::SystemModels::AVX3::RemoteControlSet* pcontrolSet );
        static void ControlTransferLocked( HamJet::Models::SystemModels::AVX3::RemoteControlSet* pcontrolSet, bool locked );
        static void ControlTransferDeniedNeutralIdle( HamJet::Models::SystemModels::AVX3::RemoteControlSet* pcontrolSet,
                                                      bool allStations );

        /// FiFi Denied Event
        static void JETfighterRequestIsDenied( HamJet::Types::HJTypes::JETfighterRequestDeniedReason reasonDenied,
                                               HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// IsPresent functions
        static bool AlarmJETanchorFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                  bool& isAckRequired, bool &hasRetriggered );
        static bool AlarmJETanchorPoorGPSQualityIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                           bool& isAckRequired, bool &hasRetriggered );
        static bool DynamicAutopilotAlignIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                    bool& isAckRequired, bool &hasRetriggered );
        static bool DynamicControlSetAlignIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                     bool& isAckRequired, bool &hasRetriggered );
        static bool DynamicZeroSpeedIdleAlignIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                        bool& isAckRequired, bool &hasRetriggered );
        static bool DynamicThrottleShutdownIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                      bool& isAckRequired, bool &hasRetriggered );
        static bool ConfirmAndInstructToEngageAutopilotIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                  bool& isAckRequired, bool &hasRetriggered );
        static bool ConfirmAndInstructToDeactivateBackupIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                   bool& isAckRequired, bool &hasRetriggered );
        static bool GuideToRecentreControllerIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                        bool& isAckRequired, bool &hasRetriggered );
        static bool ConfirmTransferSuccessIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                     bool& isAckRequired, bool &hasRetriggered );
        static bool ConfirmAutopilotEngagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                      bool& isAckRequired, bool &hasRetriggered);
        static bool ConfirmBackflushEngagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                      bool& isAckRequired, bool &hasRetriggered);
        static bool WarnControlModeAndActionActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                bool& isAckRequired, bool &hasRetriggered );
        static bool WarnControlModeAndActionDeactivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                  bool& isAckRequired, bool &hasRetriggered );
        static bool WarnControlModeAndActionChangeDeniedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                   bool& isAckRequired, bool &hasRetriggered );
        static bool WarnJETanchorFunctionNotAvailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                bool& isAckRequired, bool &hasRetriggered );
        static bool WarnVirtualAnchorSwingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                     bool& isAckRequired, bool &hasRetriggered );
        static bool WarnTransferDeniedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                 bool& isAckRequired, bool &hasRetriggered);
        static bool WarnTransferDeniedNeedsUnlockIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                            bool& isAckRequired, bool &hasRetriggered );
        static bool WarnTransferDeniedNeedsNeutralIdleIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                 bool& isAckRequired, bool& hasRetriggered );
        static bool WarnTransferDeniedNeedsNeutralCentredIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                    bool& isAckRequired, bool& hasRetriggered );
        static bool WarnControlTransferLockedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                        bool& isAckRequired, bool &hasRetriggered );
        static bool WarnControlTransferUnlockedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                          bool& isAckRequired, bool &hasRetriggered );
        static bool WarnAutopilotDisengagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                      bool& isAckRequired, bool &hasRetriggered);
        static bool WarnAutopilotEngagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                   bool& isAckRequired, bool &hasRetriggered);
        static bool WarnAutopilotEngagementDeniedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                            bool& isAckRequired, bool &hasRetriggered);
        static bool WarnAutopilotEngagementDeniedAlignmentIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                     bool& isAckRequired, bool &hasRetriggered);
        static bool WarnGearShiftInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                     bool& isAckRequired, bool &hasRetriggered);
        static bool WarnDriveEngagementInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                     bool& isAckRequired, bool& hasRetriggered );
        static bool WarnDriveDisengagementInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                     bool& isAckRequired, bool& hasRetriggered );
        static bool WarnThrottleShutdownIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                   bool& isAckRequired, bool& hasRetriggered );
        static bool WarnEmergencyAllJetsDisengagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                             bool& isAckRequired, bool &hasRetriggered );
        static bool ConfirmCheckBackupControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSupperseded,
                                                        bool& isAckRequired, bool& hasRetriggered );
        static bool ConfirmAndInstructToDeactivateLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                  bool& isAckRequired, bool &hasRetriggered );
        static bool ConfirmAndInstructPlinesNotRemoteControllableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                            bool& isAckRequired, bool &hasRetriggered );
        static bool WarnElectricMachineForcedNeutralIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                               bool& isAckRequired, bool &hasRetriggered );

        static bool WarnBackflushUnavailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                       bool& isAckRequired, bool &hasRetriggered );

        static bool WarnGearboxControlUnavailableNotInRemoteIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                       bool& isAckRequired, bool &hasRetriggered );
        static bool WarnGearboxControlUnavailableEngineInLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                         bool& isAckRequired, bool &hasRetriggered );
        static bool WarnGearboxControlUnavailableNotInDieselIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool &isSuperseded,
                                                                       bool& isAckRequired, bool &hasRetriggered );
        static bool WarnGearboxControlUnavailableElectricMachineInLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                  bool& isAckRequired, bool& hasRetriggered );
        static bool WarnShaftBrakeActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                  bool& isAckRequired, bool& hasRetriggered );
        static bool WarnShaftBrakeInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                  bool& isAckRequired, bool& hasRetriggered );
        static bool WarnGearboxControlUnavailableShaftBrakeEngagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                  bool& isAckRequired, bool& hasRetriggered );
        static bool WarnGearboxControlUnavailableNoElectricMachineControlNotificationIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                                bool& isAckRequired, bool& hasRetriggered );
        static bool WarnAutomaticGearboxActivationDeniedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                   bool& isAckRequired, bool& hasRetriggered );
        static bool WarnGearChangeDeniedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                   bool& isAckRequired, bool& hasRetriggered );
        static bool WarnJETfighterPrimingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                    bool& isAckRequired, bool& hasRetriggered );
        static bool WarnJETfighterActiveIsPresent(  bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                    bool& isAckRequired, bool& hasRetriggered );
        static bool WarnJETfighterPumpStationActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                              bool& isAckRequired, bool& hasRetriggered );
        static bool WarnJETfighterDeactivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                        bool& isAckRequired, bool& hasRetriggered );
        static bool WarnJETfighterDeniedOperatingPositionIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                    bool& isAckRequired, bool& hasRetriggered );
        static bool WarnJETfighterDeniedThrottleTooHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                  bool& isAckRequired, bool& hasRetriggered );
        static bool WarnJETfighterDeniedGearboxEngagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                 bool& isAckRequired, bool& hasRetriggered );
        static bool WarnJETfighterDeniedCriteriaNotMetIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                 bool& isAckRequired, bool& hasRetriggered );
        static bool WarnJETfighterDeniedThreeAxisInControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                     bool& isAckRequired, bool& hasRetriggered );

        // NOTE: `ConfirmDPDeactivatedIsPresent()` is here in `RemoteActionMonitor` (alongside `WarnJETfighterDeactivatedIsPresent()`), but
        // `WarnDPxActivatedIsPresent()` is in `RemoteNotificationControllerData` (alongside `AlarmBackup/LocalActivatedIsPresent()`).
        // This does make sense as for deactivation we are catching an 'Action' (the *change* of state)' and it has a need for being superseded.
        static bool ConfirmDPDeactivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                                bool& isAckRequired, bool& hasRetriggered );


        /// Is there an active warning, for the purposes of flags in the ControlSync.
        /// This is an ugly hack, because sometimes we want to set the warning flag, but not send any warning notifications
        /// (e.g. when we're showing a dynamic guidance and we don't want the triggering warning to be shown instead of it, but
        ///   the warning error should still be orange).
        static bool HaveActiveWarning();

        /// Handlers

        /// @attribute Handler(PropulsionLineModeUpdated, Function)
        ///
        static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ControlShaftEngagementFeedbackUpdated, Function)
        ///
        /// Used to monitor for shift inhibits and backflush engaged
        ///
        static void HandleControlShaftEngagementFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(StandardControlDualInputUpdated, Function)
        ///
        static void HandleStandardControlDualInputUpdated( HamJet::Models::SystemModels::AVX3::DualInput& dualInput,
                                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ThreeAxisControlInputsUpdated, Function)
        ///
        static void HandleThreeAxisControlInputsUpdated( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet& controlSet,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle ControlModeSTM State Change
        ///
        /// @attribute Handler(ControlModeSTMStateChanged, Function)
        ///
        static void HandleControlModeSTMStateChanged( AVX3::ControlModeSTM::State previous, AVX3::ControlModeSTM::State current );

        /// Handle Control Mode Change Denied
        ///
        /// @attribute Handler(ControlModeChangeDenied, Function)
        ///
        static void HandleControlModeChangeDenied( HamJet::Types::HJTypes::ControlMode deniedControlMode,
                                                   HamJet::Types::HJTypes::ControlAction deniedControlAction );

        /// Handle JETanchor Function Not Available Notified
        ///
        /// @attribute Handler(JETanchorRefusedFunctionNotAvailable, Function)
        ///
        static void HandleJETanchorRefusedFunctionNotAvailable( HamJet::Types::HJTypes::ControlMode deniedControlMode,
                                                                HamJet::Types::HJTypes::ControlAction deniedControlAction );

        /// Handle Advanced Controls Set-point Status Updated
        ///
        /// @attribute Handler(AdvancedControlSetpointStatusUpdated, Function)
        ///
        static void HandleAdvancedControlsSetpointStatusUpdated( HamJet::Models::SystemModels::AVX3::AdvancedController& advancedController,
                                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle JETanchor Alarm Notification Enabled
        ///
        /// @attribute Handler(JETanchorAlarmNotificationEnabled, Function)
        ///
        static void HandleJETanchorAlarmNotificationEnabled( HamJet::Types::HJTypes::ControlMode controlMode,
                                                             HamJet::Types::HJTypes::ControlAction controlAction );

        /// Handle RemoteBackupControl source updates
        ///
        /// @attribute Handler(RemoteBackupControlUpdated, Function)
        ///
        static void HandleRemoteBackupControlUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(FFSStatusUpdated, Function)
        ///
        static void HandleFFSStatusUpdated( HamJet::Models::SystemModels::AVX3::FFSController& ffsController,
                                            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(PropulsionLineErrorListUpdated, Function)
        ///
        static void HandlePropulsionLineErrorListUpdated( HamJet::Models::SystemModels::AVX3::PropulsionErrorController& propulsionErrorController,
                                                          const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );


        /// Handle Gearbox Demand State Signal
        ///
        /// @attribute Handler(GearboxDemandSTMSignal, Function)
        ///
        static void HandleGearboxDemandStateSignal( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                    AVX3::GearboxDemandSTM::Signal signal );

        /// Handle Automatic Gearbox Demand State Signal
        ///
        /// @attribute Handler(AutomaticGearboxDemandSTMSignal, Function)
        ///
        static void HandleAutomaticGearboxDemandStateSignal( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                             AVX3::AutomaticGearboxDemandSTM::Signal signal );


        /// Handle the System Model being updated
        ///
        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

    private:

        static void NotifyGearboxButtonUnavailable( HamJet::Types::HJTypes::PropulsionLineLocation location );

        using PropulsionLineSpecificActionNotification = HamJet::Models::System::PropulsionLineSpecific<ActionNotification>;

        class PropulsionLineCycler
        {
        public:
            PropulsionLineCycler() : _propulsionLineIndex{ 0 } {}

            bool Cycle( PropulsionLineSpecificActionNotification& actionNotifications,
                        bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                        bool& isAckRequired, bool& hasRetriggered );

        private:
            uint8_t _propulsionLineIndex;
        };

        class ControlStationCycler
        {
        public:
            ControlStationCycler() : _controlStationIndex{ 0 } {}

            bool Cycle( ActionNotification (&actionNotifications)[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTotalControlStations],
                        bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                        bool& isAckRequired, bool& hasRetriggered );

        private:
            uint8_t _controlStationIndex;
        };

        class RemoteControlSetCycler
        {
        public:
            RemoteControlSetCycler() : _controlSetIndex{ 0 } {}

            bool Cycle( DelayedActionNotification (&actionNotifications)[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControlSets],
                        bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                        bool& isAckRequired, bool& hasRetriggered );

        private:
            uint8_t _controlSetIndex;
        };

        class FireFightingControlSetCycler
        {
        public:
            FireFightingControlSetCycler() : _fifiControlSetIndex{ 0 } {}

            bool Cycle( ActionNotification( &actionNotifications )[ HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumFireFightingControlSets ],
                        bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                        bool& isAckRequired, bool& hasRetriggered );

        private:
            uint8_t _fifiControlSetIndex;
        };

        // PENDING - Could add cyclers for ControlModeAndAction, StandardControlSet, ThreeAxisControlSet

        static const uint32_t _NotificationInputTargetCount = 4;
        static_assert( HamJet::Data::Utilities::Enum::Value( HamJet::Types::HJTypes::InputTarget::All ) == ( _NotificationInputTargetCount - 1 ),
                       "New InputTarget added, _NotificationInputTargetCount needs to be updated." );

        static const HamJet::Types::AVX3Types::RemoteErrorID _AlarmJETanchorFaultErrorList[];

        // Helper function
        static void ActivateTheCorrectDynamicThrottleShutdownNotification( int32_t inputTargetIndex );

        static HamJet::Models::SystemModels::AVX3::RemoteControlSetCheck StandardControlSetIsInControl( uint32_t& controlSetIndex );

        /// Control Mode and Action Events
        static void ControlModeAndActionActivated( RemoteNotificationController::ControlModeAndActionNotification controlModeAndAction );
        static void ControlModeAndActionDeactivated( RemoteNotificationController::ControlModeAndActionNotification controlModeAndAction );
        static void ControlModeAndActionChangeDenied( RemoteNotificationController::ControlModeAndActionNotification controlModeAndAction,
                                                      HamJet::Models::SystemModels::AVX3::RemoteControlSet* pcontrolSet );
        static void JETanchorRefusedFunctionNotAvailable( RemoteNotificationController::ControlModeAndActionNotification controlModeAndAction );

        /// FiFi State Events
        static void JETfighterStateUpdated( HamJet::Types::HJTypes::JETfighterState state, HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// DP State Events
        /// NOTE: It is assumed that `propulsionLine` has a valid Bound Location
        static void ActiveDPPriorityUpdated( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                             HamJet::Types::HJTypes::DirectPropulsionControlPriority dpPriorityPrevious,
                                             HamJet::Types::HJTypes::DirectPropulsionControlPriority dpPriorityNow );
        static inline HamJet::Models::System::PropulsionLineSpecific<bool> _showBackflushUnavailableWarning{ false };

        /// Autopilot notifications
        static ActionNotification _autopilotEngagedNotification;
        static ActionNotification _autopilotWarnEngagedNotification;
        static ActionNotification _autopilotDisengagedNotification;
        static ActionNotification _autopilotEngagementDeniedNotification;
        static ActionNotification _autopilotEngagementDeniedAlignmentNotification;
        static ActionNotification _autopilotReEngageNotification;
        static DelayedActionNotification _dynamicAutopilotAlignNotification;

        /// Transfer notifications - STATION-Based (NOTE - includes allowance for External Control Stations)
        static ActionNotification _controlTransferredNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTotalControlStations];
        static ActionNotification _controlTransferDeniedNotification;
        static ActionNotification _controlTransferDeniedNeedsNeutralIdleNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTotalControlStations];
        static ActionNotification _controlTransferDeniedNeedsNeutralCentredNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTotalControlStations];
        static ActionNotification _controlTransferLockedNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTotalControlStations];
        static ActionNotification _controlTransferUnlockedNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTotalControlStations];
        static ActionNotification _controlTransferDeniedNeedsUnlockNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTotalControlStations];
        /// Alignment notifications - CONTROL-SET Based (NOTE - NO allowance required for External Control Sets - they don't use Alignment)
        static DelayedActionNotification _dynamicZeroSpeedIdleNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumStandardControlSets];
        static DelayedActionNotification _dynamicAlignNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumStandardControlSets];
        static DelayedActionNotification _recentreControllerNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumThreeAxisControlSets];

        /// FireFighting Notifications
        static inline PropulsionLineSpecificActionNotification _ffsJETfighterPrimingNotification{};
        static inline PropulsionLineSpecificActionNotification _ffsJETfighterActiveNotification{};
        static inline PropulsionLineSpecificActionNotification _ffsJETfighterPumpStationActiveNotification{};
        static inline PropulsionLineSpecificActionNotification _ffsJETfighterDeactivatedNotification{};

        struct JETfighterDeniedNotification
        {
            PropulsionLineSpecificActionNotification OperatingPosition{};
            PropulsionLineSpecificActionNotification ThrottleTooHigh{};
            PropulsionLineSpecificActionNotification GearboxEngaged{};
            PropulsionLineSpecificActionNotification CriteriaNotMet{};
            PropulsionLineSpecificActionNotification ThreeAxisInControl{};
        };
        static JETfighterDeniedNotification _jetFighterDenied;

        /// DP Notifications
        static inline PropulsionLineSpecificActionNotification _dpDeactivatedNotification{};

        /// Control Mode notifications
        // No Area based arrays here as only one Area can turn on/off each mode at a time,
        // on re-trigger the old Notifications are always superseded.
        static ActionNotification _controlModeAndActionActivatedNotification[
            HamJet::Data::Utilities::Enum::Value( RemoteNotificationController::ControlModeAndActionCount )];

        static ActionNotification _controlModeAndActionDeactivatedNotification[
            HamJet::Data::Utilities::Enum::Value( RemoteNotificationController::ControlModeAndActionCount )];

        static HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex _controlModeAndActionDeactivatedTriggeredStation;

        static ActionNotification _controlModeAndActionChangeDeniedNotification[
            HamJet::Data::Utilities::Enum::Value( RemoteNotificationController::ControlModeAndActionCount )];

        static HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex _controlModeAndActionChangeDeniedTriggeredStation;

        /// JETanchor notifications
        // Based on Control Mode and Action:
        static ActionNotification _unavailableJETanchorFunctionNotification[
            HamJet::Data::Utilities::Enum::Value( RemoteNotificationController::ControlModeAndActionCount )];

        static ActionNotification _virtualAnchorSwingNotification;
        static RemoteNotificationController::JETanchorNotification _enabledJETanchorFaultNotification;
        static RemoteNotificationController::JETanchorNotification _enabledPoorGPSFaultNotification;

        /// Gearbox & Throttle shutdown Notifications
        static inline PropulsionLineSpecificActionNotification _gearShiftInhibitedNotification{};
        static inline PropulsionLineSpecificActionNotification _throttleShutdownNotification{};
        static inline PropulsionLineSpecificActionNotification _backflushEngagedNotification{};
        // The indexes of this array are to be kept aligned with HJTypes::InputTarget (apart from None)
        static DelayedActionNotification _dynamicThrottleShutdownNotification[_NotificationInputTargetCount];

        /// Electric only mode Shaft engagement/disengagement inhibited Notification
        static inline PropulsionLineSpecificActionNotification _driveEngagementInhibitedNotification{};
        static inline PropulsionLineSpecificActionNotification _driveDisengagementInhibitedNotification{};

        /// Backup notifications
        static DelayedActionNotification _checkBackupControlNotification;
        // Action behaviour is defined by Systems (not written down TTBOMK, Adam just said it)
        static const uint32_t _CheckBackupControlNotificationDelay = 4000;
        static constexpr HamJet::Types::HJTypes::SignalBipolar _CheckBackupControlMovementThreshold =
            HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( 10 );

        // Deactivate guidance notifications are actually OPERATING POSITION based - so we track them by REMOTE Control Set...
        /// Backup notifications
        static DelayedActionNotification _deactivateBackupNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControlSets];

        /// Local notifications
        static DelayedActionNotification _deactivateLocalNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControlSets];

        /// Uncontrollable P-Line notifications
        static DelayedActionNotification _nonControllablePLineNotification[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControlSets];

        /// Emergency Disengage
        static ActionNotification _emergencyDisengageNotification;

        /// Electric-Machine Gearbox Interlock
        static inline PropulsionLineSpecificActionNotification _electricMachineForcedNeutralNotification{};

        /// Backflush Unavailable
        static inline PropulsionLineSpecificActionNotification _backflushUnavailableNotificiation{};

        /// Gearbox Control Unavailable
        struct GearboxControlUnavailable
        {
            PropulsionLineSpecificActionNotification NotInRemoteNotification{};
            PropulsionLineSpecificActionNotification EngineInLocalNotification{};
            PropulsionLineSpecificActionNotification NotInDieselNotification{};
            PropulsionLineSpecificActionNotification ElectricMachineInLocalNotification{};
            PropulsionLineSpecificActionNotification ShaftBrakeEngagedNotification{};
            PropulsionLineSpecificActionNotification NoElectricMachineControlNotification{};
            PropulsionLineSpecificActionNotification AutomaticGearboxActivationDenied{};
            PropulsionLineSpecificActionNotification GearChangeDenied{};
        };
        static GearboxControlUnavailable _gearboxControlUnavailable;

        /// Shaft Brake Notification

        static inline PropulsionLineSpecificActionNotification _shaftBrakeActivatedNotificiation{};
        static inline PropulsionLineSpecificActionNotification _shaftBrakeInhibitedNotificiation{};

        /// System state tracking variables
        static bool _anyPropulsionLineInBackup;
        static bool _anyPropulsionLineInLocal;
        static bool _mismatchedPropulsionLineModePrecedence;
        static bool _emergencyDisengageActive;
        static inline HamJet::Models::System::PropulsionLineSpecific<bool> _inThrottleShutdown{ false };
        static inline HamJet::Models::System::PropulsionLineSpecific<bool> _gearShiftInhibitedLastTime{ false };
        static inline HamJet::Models::System::PropulsionLineSpecific<HamJet::Types::HJTypes::GearboxState> _lastGearboxState{ HamJet::Types::HJTypes::GearboxState::Unknown };
        static inline HamJet::Models::System::PropulsionLineSpecific<HamJet::Types::HJTypes::GearboxState> _lastShaftEngagementState{ HamJet::Types::HJTypes::GearboxState::Unknown };
        static inline HamJet::Models::System::PropulsionLineSpecific<bool> _electricMachineForcedNeutralIsActive{ false };
        static inline HamJet::Models::System::PropulsionLineSpecific<bool> _shaftBrakeHasActivated { false };
        static inline HamJet::Models::System::PropulsionLineSpecific<bool> _shaftBrakeIsInhibited{ false };
        static HamJet::Types::HJTypes::SignalBipolar _initialStandardControlInputs[_NotificationInputTargetCount];
        static HamJet::Types::HJTypes::SignalBipolar _initialThreeAxisControlInputs[3];
    };
}
