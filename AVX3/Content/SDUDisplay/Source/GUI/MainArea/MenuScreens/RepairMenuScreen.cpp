/// Class to manage the Registration Menu Screen in the MainScreen area
///

// Includes
#include "RepairMenuScreen.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

RepairMenuScreen::RepairMenuScreen( ExitHandler* pexitToUnitReplacement,
                                    ExitHandler* pexitToRegistrationStatus,
                                    ExitHandler* pexitToSystemRecovery,
                                    ExitHandler* pexitToUpdateRegistration ) :
    _exitToUnitReplacement( *pexitToUnitReplacement ),
    _exitToRegistrationStatus( *pexitToRegistrationStatus ),
    _exitToSystemRecovery( *pexitToSystemRecovery ),
    _exitToUpdateRegistration( *pexitToUpdateRegistration ),
    _repairMenuViewModel( "repair_menu", BaseListViewModel::Mode::CursorOnly,
                           static_cast<uint8_t>( RepairMenuScreen::MenuOption::MenuOptionCount ), false,
                           static_cast<uint8_t>( RepairMenuScreen::MenuOption::MenuOptionCount ) )
{}

void RepairMenuScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _repairMenuViewModel.Refresh();
}

void RepairMenuScreen::EnterFromTop()
{
    _repairMenuViewModel.SetCursor( 0 );
    Refresh();
}

void RepairMenuScreen::HandleNavUp()
{
    _repairMenuViewModel.CursorUp();
}

void RepairMenuScreen::HandleNavSelect()
{
    MenuOption option = static_cast<MenuOption>( _repairMenuViewModel.Cursor() );
    switch ( option )
    {
    case MenuOption::UnitReplacement:
        _exitToUnitReplacement();
        break;
    case MenuOption::RegistrationStatus:
        _exitToRegistrationStatus();
        break;
    case MenuOption::SystemRecovery:
        _exitToSystemRecovery();
        break;
    case MenuOption::UpdateRegistration:
        _exitToUpdateRegistration();
        break;
    case MenuOption::MenuOptionCount:
    default:
        // On an invalid tab!
        _DEBUG_ASSERT_( false );
        _repairMenuViewModel.SetCursor( 0 );
        break;
    }
}

void RepairMenuScreen::HandleNavDown()
{
    _repairMenuViewModel.CursorDown();
}
