/// A class to manage a overlay screen in the LCU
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
    class OverlayScreen : public Screen
    {
    public:

        OverlayScreen() = delete;
        explicit OverlayScreen( const HamJet::Drivers::RGBColour& borderColour );

        /// Draw this screen
        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) override;

    protected:
        // Protected so the child class knows how big the overlay is and
        // where to put the objects inside the overlay area.
        static constexpr int32_t _OverlayX = 0;
        static constexpr int32_t _OverlayY = 40;

        static constexpr int32_t _OverlayWidth = 320;
        static constexpr int32_t _OverlayHeight = 160;

        static constexpr int32_t _TextLineSpacing = 25;

    private:
        static constexpr int32_t _BorderWidth = 4;

        Widgets::Rectangle _background;
        Widgets::Rectangle _border;
    };
}

// Global data

// Macros

// Functions
