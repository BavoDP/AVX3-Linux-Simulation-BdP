/// Static class to manage the Notification Area of the GUI. This Area is an overlay over the MainArea.
/// This controls what Notification is shown in the main area, and how it is populated.
///
/// @file   NotificationAreaManager.h
/// @date   25/11/16
///

#pragma once

// Includes
#include <stdint.h>
#include "StaticNotifications/AlertViewModel.h"
#include "StaticNotifications/InformationViewModel.h"

#include "DisplayNotificationData.h"
// Defines

// Types

namespace AVX3
{
class NotificationAreaManager
{
public:
    /// Refresh the static Notifications in this Area every 100ms (~10fps)
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void UpdateStaticNotifications();

    /// Refresh the dynamic Notifications in this Area every 100ms (~10fps)
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void UpdateDynamicNotifications();

private:
    // Private constructor as this is a static class
    NotificationAreaManager() = delete;

    /// Populate the Alert View Model with the correct information for the current notification
    ///
    static void UpdateAlert();

    /// Populate the Info View Model with the correct information for the current notification
    ///
    static void UpdateInfo();

    /// Translate a NotificationData Layout to a NotificationViewModel Layout
    ///
    static NotificationViewModel::NotificationLayout TranslateLayout( DisplayNotificationData::NotificationLayout layout );

    /// Translate a NotificationData Icon to a NotificationViewModel Icon
    ///
    static NotificationViewModel::IconType TranslateIcon( DisplayNotificationData::NotificationIcon icon );

    // Keep all the ViewModels private
    static AlertViewModel _alertViewModel;
    static InformationViewModel _infoViewModel;

};
}
