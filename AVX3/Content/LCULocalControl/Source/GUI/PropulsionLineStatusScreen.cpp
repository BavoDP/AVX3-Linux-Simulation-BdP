/// Propulsion Line Status Screen View
///
/// @file   PropulsionLineStatusScreen.cpp
/// @date   21/01/2019
///

// Includes
#include "PropulsionLineStatusScreen.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

PropulsionLineStatusScreen::PropulsionLineStatusScreen() :
    MultiPageScreen( "Propulsion-Line", "Status", 3),
    _item1( Widgets::White, _FirstStatusItemX, _FirstStatusItemY ),
    _item2( Widgets::White, _item1.X, _item1.Y + Widgets::StatusItem::ItemHeight ),
    _MenuIcon( PropulsionLineStatusScreen::_MenuIconX, PropulsionLineStatusScreen::_MenuIconY ),
    _propulsionLineStatusViewModel( _item1, _item2 )
{
}

void PropulsionLineStatusScreen::Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver )
{
    // Before drawing anything. Update our viewModel to make sure we are drawing with the latest data!
    _propulsionLineStatusViewModel.Update();

    // Update scroll bar
    _scrollbar.Value = _propulsionLineStatusViewModel.PageNumber();

    // Draw the base theme
    MultiPageScreen::Draw( graphicsDriver );

    // Draw the items
    _item1.Draw( graphicsDriver );
    _item2.Draw( graphicsDriver );

    _MenuIcon.Draw( graphicsDriver );
}

bool PropulsionLineStatusScreen::HandleNavUp()
{
    _propulsionLineStatusViewModel.ChangePage( false );
    return true;
}

bool PropulsionLineStatusScreen::HandleNavDown()
{
    _propulsionLineStatusViewModel.ChangePage( true );
    return true;
}
