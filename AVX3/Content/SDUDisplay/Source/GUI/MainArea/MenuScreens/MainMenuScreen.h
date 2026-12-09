/// Class to manage the Main Menu Screen in the MainScreen area
///
/// @file   MainMenuScreen.h
/// @date   23/01/17
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "MainMenuViewModel.h"

// Defines

// Types
namespace AVX3
{
class MainMenuScreen : public MenuScreen
{
public:
    /// Construct the MainMenuScreen with all of its ExitHandlers.
    /// All handlers are mandatory, these are only taken as pointers
    /// for convenient use with lambdas.
    ///
    MainMenuScreen( ExitHandler* pexitToAlarmMenu,
                    ExitHandler* pexitToDiagnosticMenu,
                    ExitHandler* pexitToAdjustmentsMenu,
                    ExitHandler* pexitToPropulsionSettingsMenu,
                    ExitHandler* pexitToSystemMenu );

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override;

    /// @see MenuScreen::EnterFromTop()
    ///
    void EnterFromTop() override;

    /// Set whether to enable access to the Adjustment Menus
    ///
    void SetEnableAdjustmentMenus( bool value );

private:
    /// Exit Handlers:
    ExitHandler& _exitToAlarmMenu;
    ExitHandler& _exitToDiagnosticMenu;
    ExitHandler& _exitToAdjustmentsMenu;
    ExitHandler& _exitToPropulsionSettingsMenu;
    ExitHandler& _exitToSystemMenu;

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
    MainMenuViewModel _mainMenuViewModel;

};
}
