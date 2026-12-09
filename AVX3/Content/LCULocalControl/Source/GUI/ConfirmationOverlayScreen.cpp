/// A class to manage a confirmation overlay screen in the LCU
///
/// @file   ConfirmationOverlayScreen.cpp
/// @date   30/01/19
///

// Includes
#include "GUI/ConfirmationOverlayScreen.h"

#include "LocalAvailabilityManager.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

ConfirmationOverlayScreen::ConfirmationOverlayScreen( const HamJet::Drivers::RGBColour& borderColour,
                                                      const char* ptextLine1, const char* ptextLine2 ) :
    OverlayScreen( borderColour ),
    _textLine1( Widgets::White, _OverlayX + _TextOffsetX, _OverlayY + _TextOffsetY,
        HamJet::Drivers::TopLeft, HamJet::Drivers::Bold25, ptextLine1 ),
    _textLine2( Widgets::White, _textLine1.X, _textLine1.Y + _TextLineSpacing,
        HamJet::Drivers::TopLeft, HamJet::Drivers::Bold25, ptextLine2 ),
    _pconfirmHandler(nullptr),
    _pcancelHandler(nullptr)
{
}

void ConfirmationOverlayScreen::Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver )
{
    // Draws the common theme for an overlay
    OverlayScreen::Draw( graphicsDriver );

    _textLine1.Draw( graphicsDriver );
    _textLine2.Draw( graphicsDriver );
}

void ConfirmationOverlayScreen::SetText( const char* ptextLine1, const char* ptextLine2 )
{
    _textLine1.pText = ptextLine1;
    _textLine2.pText = ptextLine2;
}

void ConfirmationOverlayScreen::SetHandlers( void( *pconfirmHandler )( void ), void( *pcancelHandler )( void ) )
{
    _pconfirmHandler = pconfirmHandler;
    _pcancelHandler = pcancelHandler;
}

bool ConfirmationOverlayScreen::HandleNavSelect()
{
    if ( _pconfirmHandler != nullptr )
    {
        _pconfirmHandler();
    }
    return true;
}

bool ConfirmationOverlayScreen::HandleNavEscape()
{
    if ( _pcancelHandler != nullptr )
    {
        _pcancelHandler();
    }
    return true;
}
