/// Remote Notification Controller
///
/// Manages two lists of notifications, primary and secondary. Primary notifications are intended to have a higher chance of making it out
/// onto the bus (hence being split from the secondary list which may fill with concurrent Notifications).
/// Primary notifications are also not subjected to a startup delay.
///

#pragma once

// Includes
#include <stdint.h>

#include "NotificationController.h"

#include "ErrorSubCode.h"
#include "OperatingConditionSTM.h"

#include "AVX3SystemModel/Layout/Area/OperatingPosition.h"
#include "AVX3SystemModel/Layout/RemoteNotificationController.h"
#include "AVX3SystemModel/Layout/RemoteErrorController.h"
#include "AVX3SystemModel/Layout/ElectricalSystemErrorController.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Timing/ExpiryTimer.h"


// Defines & Macros

// Types

namespace AVX3
{
    class RemoteNotificationController : public NotificationController, HamJet::RTE::Patterns::Highlander<RemoteNotificationController>
    {
    public:
        RemoteNotificationController();

        static bool HasActiveAlarm();
        static bool HasActiveWarning();

        static bool SecondaryNotificationsDelayExpired()
        {
            return Instance()._secondaryNotifications.StartupDelayExpired();
        }

        /// Enumeration of the Modes and Actions that create notifications.
        /// Reduces memory usage as many of the mode-action combinations are not used for notifications.
        ///
        /// Note: Used for array indexes so must be contiguous
        ///       PENDING: Current expectations are all that relate to three axis control sets
        enum class ControlModeAndActionNotification : uint8_t
        {
            First = 0,
            ThreeAxisThrustHold = First,
            VirtualAnchor,
            StationKeeping,
            VelocityHold,
            AdvancedControlExternal,
            ThreeAxisExternal,
            Number,
            Invalid
        };

        static constexpr auto ControlModeAndActionCount = ControlModeAndActionNotification::Number;

        static ControlModeAndActionNotification ToControlModeAndActionNotification( HamJet::Types::HJTypes::ControlMode mode,
                                                                                    HamJet::Types::HJTypes::ControlAction action );

        static bool FromControlModeAndActionNotification( ControlModeAndActionNotification notification,
                                                          HamJet::Types::HJTypes::ControlMode& mode,
                                                          HamJet::Types::HJTypes::ControlAction& action );

        /// Enumeration of the Modes and Actions that create JETanchor notifications.
        /// Reduces memory usage as many of the mode-action combinations are not used for JETanchor notifications.
        ///
        /// Note: Used for array indexes so must be contiguous
        ///       PENDING: Current expectations are all that relate to three axis control sets
        enum class JETanchorNotification : uint8_t
        {
            First = 0,
            VirtualAnchor = First,
            StationKeeping,
            VelocityHold,
            AdvancedControlExternal,
            Number,
            Invalid
        };
        static constexpr auto JETanchorNotificationCount = JETanchorNotification::Number;

        static JETanchorNotification ToJETanchorNotification( HamJet::Types::HJTypes::ControlMode mode,
                                                              HamJet::Types::HJTypes::ControlAction action );

        static bool FromJETanchorNotification( JETanchorNotification notification,
                                               HamJet::Types::HJTypes::ControlMode& mode,
                                               HamJet::Types::HJTypes::ControlAction& action );

        /// @attribute Handler(CommandTick, 50)
        ///
        static void Poll();

        /// @attribute Handler(AlarmAcknowledgementUpdated, Function)
        ///
        static void HandleAlarmAcknowledgementUpdated( HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                                                       const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle when an item in the RemoteNotificationList of our Peer is updated, so that we can Synchronise if we're in Standby
        ///
        /// @attribute Handler(RemoteNotificationListUpdated, Function)
        ///
        static void HandleRemoteNotificationListUpdated( HamJet::Models::SystemModels::AVX3::RemoteNotificationController& remoteNotificationController,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle Operating Condition state change
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

        /// Helper functions for use by checker functions
        ///
        static HamJet::Models::SystemModels::AVX3::RemoteErrorController::RemoteErrorListSource* LocalNodeErrorList() { return _plocalNodeErrorList; }

    private:

        // see RemoteNotificationControllerData.cpp
        static const NotificationMapItem _PrimaryNotificationMap[];
        static const uint_fast8_t _PrimaryNotificationMapCount;
        static const NotificationMapItem _SecondaryNotificationMap[];
        static const uint_fast8_t _SecondaryNotificationMapCount;

        static NotificationGeneratorsVec _notificationGenerators;

        bool Update() override;
        bool Announce(bool changed) override;
        bool AnnounceNotification( Notification* ptoAnnounce );

        uint32_t NotificationCount() const;
        Notification* FindInLists( uint64_t notificationKey );

        // Secondary notifications have a startup delay of 20s.
        static const uint32_t _SecondaryNotificationsStartupDelay = 20000;

        static inline HamJet::Models::SystemModels::AVX3::RemoteErrorController::RemoteErrorListSource* _plocalNodeErrorList = nullptr;

        // We currently have the following Notification Lists:
        //  - Primary: NotificationMap based, checked on every other Tick.
        //  - Secondary: NotificationMap based, checked once every 4 ticks.
        //  - Generated: INotificationGenerator based, checked once every 4 ticks.
        MapBasedNotificationList _primaryNotifications;
        MapBasedNotificationList _secondaryNotifications;
        GeneratorBasedNotificationList _generatedNotifications;

        static constexpr uint32_t _NotificationListCount = 3;
        static_assert( _NotificationListCount == NotificationListCountPerRemoteSystem );
        HamJet::RTE::Collections::ReferenceVector<NotificationList, _NotificationListCount> _notificationLists;

        // The schedule defines the order in which NotificationLists will be updated on Tick.
        static constexpr uint8_t _NotificationScheduleCount = 4;
        NotificationList* _notificationSchedule[_NotificationScheduleCount];
        uint8_t _currentSchedule;
    };

}

