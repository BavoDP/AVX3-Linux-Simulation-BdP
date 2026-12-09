/// A class to manage an alarm overlay screen in the LCU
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

    class AlarmOverlayScreen : public AlertOverlayScreen
    {
    public:

        AlarmOverlayScreen() = delete;
        AlarmOverlayScreen( const char* ptextLine1, const char* ptextLine2 );

        /// Draw this screen
        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) override;

        void SetAlarmCount( int32_t alarmCount );

    private:
        void AssignAlarmCountDependentTitleText();

        int32_t _alarmCount;
    };

}

// Global data

// Macros

// Functions
