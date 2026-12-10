/// Class to manage the Propulsion Settings Menu Screen in the MainScreen area
///
///

// Includes
#include "PropulsionSettingsMenuScreen.h"
#include "DisplayModelManager.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HJTypes/Utilities.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;


// Class Implementation
PropulsionSettingsMenuScreen::PropulsionSettingsMenuScreen( ExitToPropulsionLineHandler* pexitToPropulsionSettingCategoryList ) :
    _exitToPropulsionSettingCategoryList( *pexitToPropulsionSettingCategoryList ),
    _propulsionSettingsMenuViewModel( "menu_propulsion_settings", BaseListViewModel::Mode::TitleFixed, 0, false )
{ }

void PropulsionSettingsMenuScreen::HandleSystemModelUpdated()
{ }

void PropulsionSettingsMenuScreen::Refresh()
{
    // Setup the propulsion line location list
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        _propulsionSettingsMenuViewModel.SetText( iterator.Index(), HJTypes::Utilities::ToString( iterator.Item().BoundLocation(),
                                                                                                  iterator.Item().Role() ) );
    }
    _propulsionSettingsMenuViewModel.SetItemCount( systemModel.PropulsionLines().Count() );

    // Refresh the ViewModels in this Screen
    _propulsionSettingsMenuViewModel.Refresh();
}

void PropulsionSettingsMenuScreen::EnterFromTop()
{
    _propulsionSettingsMenuViewModel.SetCursor( 0 );
}

void PropulsionSettingsMenuScreen::HandleNavUp()
{
    _propulsionSettingsMenuViewModel.CursorUp();
}

void PropulsionSettingsMenuScreen::HandleNavSelect()
{
    // Tell the MainArea to configure and show the Setting Screen for the adjustment displayed at the current cursor
    if ( _propulsionSettingsMenuViewModel.IsEmpty() )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        uint8_t selectedIndex = _propulsionSettingsMenuViewModel.Cursor();

        // Figure out the selected propulsion line location from the selectedIndex ...
        SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
        if ( selectedIndex < systemModel.PropulsionLines().Count() )
        {
            PropulsionLine& propulsionLine = systemModel.PropulsionLines().Item( selectedIndex );
            // ... and invoke the settings screen for the selected propulsion line
            _exitToPropulsionSettingCategoryList( propulsionLine.BoundLocation(), propulsionLine.Role() );
        }
    }
}

void PropulsionSettingsMenuScreen::HandleNavDown()
{
    _propulsionSettingsMenuViewModel.CursorDown();
}
