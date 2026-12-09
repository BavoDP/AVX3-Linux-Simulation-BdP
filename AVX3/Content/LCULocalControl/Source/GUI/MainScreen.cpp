/// A class to manage a main screen in the LCU
///
/// @file   MainScreen.cpp
/// @date   30/01/19
///

// Includes
#include "GUI/MainScreen.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Drivers;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

MainScreen::MainScreen( const char* titleLine1, const char* titleLine2 ) :
    Screen(),
    _titleRow1( Widgets::White, _ScreenWidth / 2, _TitleOffsetY, TextAnchor::TopCenter, TextFont::Bold36, titleLine1 ),
    _titleRow2( Widgets::White, _ScreenWidth / 2, _TitleOffsetY + 36, TextAnchor::TopCenter, TextFont::Bold36, titleLine2 ),
    _leftSeparator( Widgets::LocalBlue,
                    _LeftRightSeparatorOffsetX, _LeftRightSeparatorMarginY,
                    _LeftRightSeparatorOffsetX, Screen::_ScreenHeight - _LeftRightSeparatorMarginY,
                    _SeparatorWidth ),
    _rightSeparator( Widgets::LocalBlue,
                     Screen::_ScreenWidth - _leftSeparator.X, _leftSeparator.Y,
                     Screen::_ScreenWidth - _leftSeparator.X2, _leftSeparator.Y2,
                     _SeparatorWidth )
{
}

void MainScreen::Draw( GraphicsDriver& graphicsDriver )
{
    // Draw the base theme
    _titleRow1.Draw( graphicsDriver );
    _titleRow2.Draw( graphicsDriver );

    _leftSeparator.Draw( graphicsDriver );
    _rightSeparator.Draw( graphicsDriver );
}

void MainScreen::SetTitleText( const char* ptitleRow1Text, const char* ptitleRow2Text )
{
    if ( ptitleRow1Text != nullptr )
    {
        _titleRow1.pText = ptitleRow1Text;
    }

    if ( ptitleRow2Text != nullptr )
    {
        _titleRow2.pText = ptitleRow2Text;
    }
}
