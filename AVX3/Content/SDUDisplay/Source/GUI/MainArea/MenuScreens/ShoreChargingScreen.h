/// Class to manage the Shore Charging Screen in the Main Area
///

#pragma once

#include <stdint.h>
#include "MenuScreen.h"
#include "GUI/MainArea/MainAreaSTM.h"
#include "HamRTime/Timing/ExpiryTimer.h"

namespace AVX3
{

class ShoreChargingScreen : public MenuScreen
{
public:

    enum class Button
    {
        None,
        Start,
        Stop
    };

    /// Construct the ShoreChargingScreen
    ///
    ShoreChargingScreen();

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override;

    /// @see MenuScreen::EnterFromTop()
    ///
    void EnterFromTop() override;

    /// Set which button, if either, is currently active
    ///
    void SetActiveButton( Button button ) { _activeButon = button; }

private:
    /// @see MenuScreen::HandleNavUp()
    ///
    void HandleNavUp() override;

    /// @see MenuScreen::HandleNavSelect()
    ///
    void HandleNavSelect() override;

    /// @see MenuScreen::HandleNavDown()
    ///
    void HandleNavDown() override;

    ShoreChargingScreen::Button _activeButon;
};
}
