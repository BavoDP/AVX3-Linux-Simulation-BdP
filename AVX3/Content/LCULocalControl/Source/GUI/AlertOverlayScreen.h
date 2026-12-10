/// Class to manage common notification overlay screen behaviour and geometry in the LCU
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

    class AlertOverlayScreen : public Screen
    {
    public:

        AlertOverlayScreen() = delete;
        AlertOverlayScreen( const HamJet::Drivers::RGBColour& borderColour,
                            const char* pinitialTitleText,
                            const char* ptextLine1, const char* ptextLine2 );

        /// Draw this screen
        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) override;

        void SetText( const char* ptextLine1, const char* ptextLine2 );

    protected:
        /// @see Screen::HandleNavSelect()
        /// Consume Nav button presses - alarm must be acknowledged, no background navigation
        ///
        bool HandleNavSelect() override { return true; }

        /// @see Screen::HandleNavEscape()
        /// Consume Nav button presses - alarm must be acknowledged, no background navigation
        ///
        bool HandleNavEscape() override { return true; }

        /// @see Screen::HandleNavUp()
        /// Consume Nav button presses - alarm must be acknowledged, no background navigation
        ///
        bool HandleNavUp() override { return true; }

        /// @see Screen::HandleNavDown()
        /// Consume Nav button presses - alarm must be acknowledged, no background navigation
        ///
        bool HandleNavDown() override { return true; }

        static constexpr int32_t _BorderWidth = 4;
        static constexpr int32_t _TitleBackgroundHeight = 40;
        static constexpr int32_t _TextLineSpacing = 30;
        static constexpr int32_t _CentreY = _TitleBackgroundHeight + ( _ScreenHeight - _TitleBackgroundHeight ) / 2;

        char _titleText[10];

        Widgets::Rectangle _background;
        Widgets::Rectangle _border;
        Widgets::Rectangle _titleBackground;
        Widgets::Text _title;
        Widgets::Text _textLine1;
        Widgets::Text _textLine2;
    };

}

// Global data

// Macros

// Functions
