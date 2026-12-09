/// Not Participating Screen
///
/// @file   NotParticipatingScreen.h
/// @date   10/6/2019
///

#pragma once

// Includes
#include "GUI/Widgets.h"
#include "GUI/Screen.h"

// Defines

// Types

namespace AVX3
{
    class NotParticipatingScreen : public Screen
    {
    public:
        NotParticipatingScreen() = default;

        /// Draw this screen
        ///
        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) override;

        /// Handle a NavSelect button press
        ///
        virtual bool HandleNavSelect() override
        {
            // Always consume the enter key, so we can never leave this screen
            return true;
        };

    };
}

// Global data

// Macros

// Functions
