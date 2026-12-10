/// Mapping for xJU button and axis inputs
///

#pragma once

// Includes
#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"
#include "ButtonMapping.h"
#include "AxisMapping.h"

#include "HamRTime/ErrorNo.h"
// Defines

// Types
namespace AVX3
{
    enum class SwitchID
    {
        // NOTE: This is used as an INDEX - therefore as the Dead-Man Switch may be 'Not Fitted' - this only works when there is ONE switch.
        // If there is a second switch the Index breaks down as the Dead-Man Switch may be present or not.
        // If future switches are ALWAYS fitted, add them BEFORE this one. If they also may be 'Not Fitted', then we need a better plan...
        DeadMan = 0,
        Count
    };


    class xJUConsoleInputMap
    {
    public:

        enum ADCButton : uint8_t
        {
            TakeControlButton,
            VirtualAnchorToggleButton,
            StationKeepingToggleButton,
            ButtonCount
        };

        /// Counts for the maximum number of inputs
        /// Note that these may not all be fitted on a particular device
        /// The population data describes what is fitted
        /// and this is taken into account when filling the map in Init
        static const uint8_t ADCInputCount = 3;
        static const uint8_t MaximumAxisCount = 3;

        static ADCButtonMapping ADCButtonMap[ADCButton::ButtonCount];
        static AxisMapping AxisMap[MaximumAxisCount];

        static ErrorNo Status;

        /// Initialise the maps. Must be called after initialising
        /// the AVX3Calibration and AVX3Population services
        static void Init();

    private:
        // Delete constructor as this is a static class
        xJUConsoleInputMap() = delete;
    };

}
