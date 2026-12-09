/// A class to manage a MultiPageScreen in the LCU
///
/// @file   MultiPageScreen.cpp
/// @date   29/01/19
///

// Includes
#include "GUI/MultiPageScreen.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

MultiPageScreen::MultiPageScreen( const char* titleLine1, const char* titleLine2, uint32_t pages ) :
    MainScreen( titleLine1, titleLine2 ),
_scrollbar( Widgets::White, Widgets::Grey, _ScrollbarOffsetX, _ScrollbarOffsetY,
            _ScrollbarWidth, Screen::_ScreenHeight - ( _ScrollbarOffsetY * 2 ), 0, 1, pages - 1 )
{
}

void MultiPageScreen::Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver )
{
    // Draw the base theme
    MainScreen::Draw( graphicsDriver );

    _scrollbar.Draw( graphicsDriver );
}


