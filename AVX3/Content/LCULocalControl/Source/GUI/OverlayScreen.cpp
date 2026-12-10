/// A class to manage a overlay screen in the LCU
///

// Includes
#include "GUI/OverlayScreen.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

OverlayScreen::OverlayScreen( const HamJet::Drivers::RGBColour& borderColour ) :
    _background( Widgets::Black, ( _OverlayX + _BorderWidth ), ( _OverlayY + _BorderWidth ),
    ( ( _OverlayX + _OverlayWidth ) - _BorderWidth ), ( ( _OverlayY + _OverlayHeight ) - _BorderWidth ), 1 ),
    _border( borderColour, _OverlayX, _OverlayY, ( _OverlayX + _OverlayWidth ), ( _OverlayY + _OverlayHeight ), 1 )
{
}

void OverlayScreen::Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver )
{
    // Draws the common theme for an overlay
    _border.Draw( graphicsDriver );
    _background.Draw( graphicsDriver );
}
