/// Class to manage the Active Alarm List Menu Screen in the MainScreen area
///
/// @file   ActiveAlarmListScreen.h
/// @date   23/01/17
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "ListViewModel.h"
#include "AVX3SystemModel/Layout/RemoteNotificationController.h"

// Defines

// Types

namespace AVX3
{
class ActiveAlarmListScreen : public MenuScreen
{
public:
    /// Construct the ActiveAlarmListScreen
    ///
    ActiveAlarmListScreen();

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override;

    /// @see MenuScreen::EnterFromTop()
    ///
    void EnterFromTop() override;

    /// Handle when an item in the RemoteNotificationList is updated
    ///
    /// @attribute Handler(RemoteNotificationListUpdated, Function)
    ///
    static void HandleRemoteNotificationListUpdated( HamJet::Models::SystemModels::AVX3::RemoteNotificationController& remoteNotificationController,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

private:
    /// Populate the screen with the current list of active alarms
    ///
    void Populate();

    /// @see MenuScreen::HandleNavUp()
    ///
    void HandleNavUp() override;

    /// @see MenuScreen::HandleNavSelect()
    ///
    void HandleNavSelect() override;

    /// @see MenuScreen::HandleNavDown()
    ///
    void HandleNavDown() override;

    // Even though this isn't a static class the handlers for updates are static, therefore we'll hold this pointer statically.
    // This is fine as all instances of this class (there's only ever one but even if there were more) would use the same data.
    static HamJet::Models::SystemModels::AVX3::RemoteNotificationController *_pactiveRemoteNotificationController;

    // Keep all the ViewModels private
    ListViewModel<HamJet::Models::SystemModels::AVX3::RemoteNotificationController::NotificationListCapacity> _alarmListViewModel;

};
}
