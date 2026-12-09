/// Class to manage the System Menu Screen in the MainScreen area
///

// Includes
#include "SystemMenuScreen.h"

#include "AVX3Types/Types.h"
#include "AVX3SystemTracking/NodeTracker.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using HamJet::SystemAccess::AVX3::NodeTracker;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

SystemMenuScreen::SystemMenuScreen( ExitHandler* pexitToWifiSettings,
                                    ExitHandler* pexitToNTUCANTermination,
                                    ExitHandler* pexitToRepairMenu,
                                    ExitHandler* pexitToLampTest ) :
    _exitToWifiSettings( *pexitToWifiSettings ),
    _exitToNTUCANTermination( *pexitToNTUCANTermination ),
    _exitToRepairMenu( *pexitToRepairMenu ),
    _exitToLampTest( *pexitToLampTest ),
    _systemMenuViewModel( "menu_system", BaseListViewModel::Mode::TitleFixed,
                          SystemMenuScreen::MenuOption::MenuOptionCount,
                          false ),
    _ntuExists( false )
{
}

void SystemMenuScreen::Refresh()
{
    const auto* ppresentNTU = NodeTracker::Find(
        [] ( const HamJet::Models::SystemModels::AVX3::Node& node ) -> bool
        {
            return ( ( node.Type() == AppType::NTUMonitorNode ) &&
                     ( node.FirstPresentNetworkInfo() != nullptr ) );
        } );
    _ntuExists = ( ppresentNTU != nullptr );

    uint32_t itemIndex = 0;
    for ( uint_fast8_t i = 0; i < MenuOption::MenuOptionCount; i++ )
    {
        if ( ( i == MenuOption::NTUCANTermination ) && !_ntuExists )
        {
            // Do nothing. Skip this.
        }
        else
        {
            _systemMenuViewModel.SetText( itemIndex, _MenuOptionTitles[i] );
            itemIndex++;
        }
    }
    _systemMenuViewModel.SetItemCount( itemIndex );

    // Refresh the ViewModels in this Screen
    _systemMenuViewModel.Refresh();
}

void SystemMenuScreen::EnterFromTop()
{
    _systemMenuViewModel.SetCursor( 0 );
    Refresh();
}

void SystemMenuScreen::HandleNavUp()
{
    _systemMenuViewModel.CursorUp();
}

void SystemMenuScreen::HandleNavSelect()
{
    MenuOption option = MenuOption::MenuOptionCount;
    uint_fast8_t cursor = _systemMenuViewModel.Cursor();

    if ( !_ntuExists && ( cursor >= MenuOption::NTUCANTermination ) )
    {
        // Need to jump over this hidden option.
        option = static_cast<MenuOption>( cursor + 1 );
    }
    else
    {
        option = static_cast<MenuOption>( cursor );
    }

    switch ( option )
    {
        case MenuOption::WifiSettings:
            _exitToWifiSettings();
            break;
        case MenuOption::Repair:
            _exitToRepairMenu();
            break;
        case MenuOption::NTUCANTermination:
            _exitToNTUCANTermination();
            break;
        case MenuOption::LampTest:
            _exitToLampTest();
            break;
        case MenuOption::MenuOptionCount:
        default:
            // On an invalid tab!
            _DEBUG_ASSERT_( false );
            _systemMenuViewModel.SetCursor( 0 );
            break;
    }
}

void SystemMenuScreen::HandleNavDown()
{
    _systemMenuViewModel.CursorDown();
}
