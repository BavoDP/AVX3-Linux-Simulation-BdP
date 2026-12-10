/// Class to manage the Wifi Settings Screen in the MainScreen area
/// Note the implementation is more complex than is required for a single menu item,
/// however it has been left like this to allow the easy addition of other menu items in
/// the future if required.
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "WifiEnableViewModel.h"
#include "GUI/MainArea/MainAreaSTM.h"

// Defines

// Types

namespace AVX3
{
class WifiSettingsScreen : public MenuScreen
{
public:
    /// Construct the WifiSettingsScreen
    ///
    WifiSettingsScreen();

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override;

    /// @see MenuScreen::EnterFromTop()
    ///
    void EnterFromTop() override;

private:
    /// Update the GUI to show the currently active item
    ///
    void UpdateCurrentlyActiveItem();

    /// Notify other classes that Wifi has been enabled/disabled
    ///
    /// @attribute Trigger(WifiEnableSettingChanged, Function)
    ///
    void WifiEnableSettingChanged( bool active );

    /// @see MenuScreen::HandleNavUp()
    ///
    void HandleNavUp() override;

    /// @see MenuScreen::HandleNavSelect()
    ///
    void HandleNavSelect() override;

    /// @see MenuScreen::HandleNavDown()
    ///
    void HandleNavDown() override;

    // Keep all the ViewModels private
    WifiEnableViewModel _wifiEnableViewModel;

    WifiEnableViewModel::WifiEnableState _lastCommittedWifiEnable;

    enum class ActiveItem
    {
        None,
        WifiEnable,
    };

    ActiveItem _currentlyActiveItem;

};
}
