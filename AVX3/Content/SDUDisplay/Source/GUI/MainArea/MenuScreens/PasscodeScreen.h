/// Base Passcode Screen Class to manage Passcode Menu Screens in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "PasscodeViewModel.h"

// Defines

// Types

namespace AVX3
{

class PasscodeScreen : public MenuScreen
{
public:
    PasscodeScreen( PasscodeViewModel& passcodeViewModel );

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override;

    /// @see MenuScreen::EnterFromTop()
    ///
    void EnterFromTop() override;

    /// Let the Passcode Screen know that the passcode attempt was unsuccessful.
    ///
    void NotifyFailed();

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

    /// Action to perform once a valid code is entered
    ///
    virtual void ValidPasscodeEntryAction( uint32_t passcode ) = 0;

protected:
    // Keep all the ViewModels private
    PasscodeViewModel& _passcodeViewModel;

};
}
