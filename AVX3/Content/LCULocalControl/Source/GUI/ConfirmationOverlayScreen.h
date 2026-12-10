/// A class to manage a confirmation overlay screen in the LCU
///
/// @file   ConfirmationOverlayScreen.h
/// @date   30/01/2019
///

#pragma once

// Includes
#include "HJHAL/GraphicsDriver.h"

#include "GUI/Widgets.h"
#include "GUI/OverlayScreen.h"

// Defines

// Types

namespace AVX3
{

class ConfirmationOverlayScreen : public OverlayScreen
{
public:

    ConfirmationOverlayScreen() = delete;
    ConfirmationOverlayScreen( const HamJet::Drivers::RGBColour& borderColour,
                               const char* ptextLine1, const char* ptextLine2 );

    /// Draw this screen
    void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) override;

    void SetText( const char* ptextLine1, const char* ptextLine2 );

    void SetHandlers( void( *pconfirmHandler )( void ), void( *pcancelHandler )( void ) );

private:

    /// @see Screen::HandleNavSelect()
    ///
    bool HandleNavSelect() override;

    /// @see Screen::HandleNavEscape()
    ///
    bool HandleNavEscape() override;

    /// @see Screen::HandleNavUp()
    /// Consume Nav button presses - no background navigation
    ///
    bool HandleNavUp() override { return true; }

    /// @see Screen::HandleNavDown()
    /// Consume Nav button presses - no background navigation
    ///
    bool HandleNavDown() override { return true; }

    static constexpr int32_t _TextOffsetX = 20;
    static constexpr int32_t _TextOffsetY = 50;

    Widgets::Text _textLine1;
    Widgets::Text _textLine2;

    void( *_pconfirmHandler )( void );
    void( *_pcancelHandler )( void );
};
}
