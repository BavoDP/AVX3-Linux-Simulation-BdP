/// A class to manage a warning overlay screen in the LCU
///

#pragma once

// Includes
#include "HJHAL/GraphicsDriver.h"

#include "GUI/Widgets.h"
#include "GUI/AlertOverlayScreen.h"

// Defines

// Types

namespace AVX3
{

    class WarningOverlayScreen : public AlertOverlayScreen
    {
    public:

        WarningOverlayScreen() = delete;
        WarningOverlayScreen( const char* ptextLine1, const char* ptextLine2 ) :
            AlertOverlayScreen( AVX3::Widgets::Orange, "WARNING", ptextLine1, ptextLine2 )
        {}
    };

}

// Global data

// Macros

// Functions
