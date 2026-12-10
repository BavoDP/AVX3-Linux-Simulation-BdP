/// Class to manage the Main Menu Screen in the MainScreen area
///

// Includes
#include "MainMenuScreen.h"
#include "GUI/IndicatorArea/IndicatorAreaManager.h"
// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

MainMenuScreen::MainMenuScreen( ExitHandler* pexitToAlarmMenu,
                                ExitHandler* pexitToDiagnosticMenu,
                                ExitHandler* pexitToAdjustmentsMenu,
                                ExitHandler* pexitToPropulsionSettingsMenu,
                                ExitHandler* pexitToSystemMenu ) :
    _exitToAlarmMenu( *pexitToAlarmMenu ),
    _exitToDiagnosticMenu( *pexitToDiagnosticMenu ),
    _exitToAdjustmentsMenu( *pexitToAdjustmentsMenu ),
    _exitToPropulsionSettingsMenu( *pexitToPropulsionSettingsMenu ),
    _exitToSystemMenu( *pexitToSystemMenu )
{}

void MainMenuScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _mainMenuViewModel.Refresh();
}

void MainMenuScreen::EnterFromTop()
{
    _mainMenuViewModel.SetSelectedTab( MainMenuViewModel::Tab::Alarm );
    Refresh();
}

void AVX3::MainMenuScreen::SetEnableAdjustmentMenus( bool value )
{
    _mainMenuViewModel.SetEnableAdjustments( value );
}

void MainMenuScreen::HandleNavUp()
{
    _mainMenuViewModel.SelectionUp();
}

void MainMenuScreen::HandleNavSelect()
{
    MainMenuViewModel::Tab tab = _mainMenuViewModel.SelectedTab();
    switch ( tab )
    {
        case MainMenuViewModel::Tab::Alarm:
            _exitToAlarmMenu();
            break;
        case MainMenuViewModel::Tab::Diagnostic:
            _exitToDiagnosticMenu();
            break;
        case MainMenuViewModel::Tab::Adjustments:
            _exitToAdjustmentsMenu();
            break;
        case MainMenuViewModel::Tab::PropulsionSettings:
            _exitToPropulsionSettingsMenu();
            break;
        case MainMenuViewModel::Tab::System:
            _exitToSystemMenu();
            break;
        default:
            // On an invalid tab!
            _DEBUG_ASSERT_( false );
            _mainMenuViewModel.SetSelectedTab( MainMenuViewModel::Tab::Alarm );
            break;
    }
}

void MainMenuScreen::HandleNavDown()
{
    _mainMenuViewModel.SelectionDown();
}
