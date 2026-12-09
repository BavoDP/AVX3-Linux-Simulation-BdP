/// A class to manage a main screen in the LCU
///
/// @file   MainScreen.h
/// @date   30/01/2019
///

#pragma once

// Includes
#include "HJHAL/GraphicsDriver.h"
#include "GUI/Widgets.h"
#include "GUI/Screen.h"

// Defines

// Types

namespace AVX3
{

    class MainScreen : public Screen
    {
    public:
        MainScreen() = delete;
        MainScreen( const char* titleLine1, const char* titleLine2 );

        /// Draw this screen
        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) override;

        void SetTitleText( const char * ptitleRow1Text, const char * ptitleRow2Text );

    private:

        static constexpr uint32_t _LeftRightSeparatorOffsetX = 35;
        static constexpr uint32_t _LeftRightSeparatorMarginY = 5;
        static constexpr uint32_t _SeparatorWidth = 1;

        static constexpr uint32_t _TitleOffsetY = 2;

        Widgets::Text _titleRow1;
        Widgets::Text _titleRow2;

        Widgets::Line _leftSeparator;
        Widgets::Line _rightSeparator;

    };

}

// Global data

// Macros

// Functions
