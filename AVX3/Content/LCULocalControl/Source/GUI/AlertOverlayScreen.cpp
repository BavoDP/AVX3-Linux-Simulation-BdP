/// Class to manage common notification overlay screen behaviour and geometry in the LCU
///

// Includes
#include "GUI/AlertOverlayScreen.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::RTE::Utilities;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

AlertOverlayScreen::AlertOverlayScreen( const HamJet::Drivers::RGBColour& borderColour, const char* pinitialTitleText,
                                        const char* ptextLine1, const char* ptextLine2 ) :
    _background( Widgets::Black, _BorderWidth, _BorderWidth, ( Screen::_ScreenWidth - _BorderWidth ), ( Screen::_ScreenHeight - _BorderWidth ), 1 ),
    _border( borderColour, 0, 0, Screen::_ScreenWidth, Screen::_ScreenHeight, 1 ),
    _titleBackground( borderColour, 0, 0, Screen::_ScreenWidth, _TitleBackgroundHeight, 1 ),
    _title( Widgets::White, ( Screen::_ScreenWidth / 2 ), _BorderWidth, HamJet::Drivers::TextAnchor::TopCenter,
            HamJet::Drivers::TextFont::Bold36, nullptr ),
    _textLine1( Widgets::White, ( Screen::_ScreenWidth / 2 ), ( _CentreY - ( _TextLineSpacing / 2 ) ),
                HamJet::Drivers::CenterCenter, HamJet::Drivers::Bold25, ptextLine1 ),
    _textLine2( Widgets::White, ( Screen::_ScreenWidth / 2 ), ( _CentreY + ( _TextLineSpacing / 2 ) ),
                HamJet::Drivers::CenterCenter, HamJet::Drivers::Bold25, ptextLine2 )
{
    _title.pText = pinitialTitleText;
}

void AlertOverlayScreen::Draw( HamJet::Drivers::GraphicsDriver & graphicsDriver )
{
    _border.Draw( graphicsDriver );
    _background.Draw( graphicsDriver );
    _titleBackground.Draw( graphicsDriver );
    _title.Draw( graphicsDriver );
    _textLine1.Draw( graphicsDriver );
    _textLine2.Draw( graphicsDriver );
}

void AlertOverlayScreen::SetText( const char* ptextLine1, const char* ptextLine2 )
{
    _textLine1.pText = ptextLine1;
    _textLine2.pText = ptextLine2;
}
