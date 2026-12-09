/// Mapping for CIU button and axis inputs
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
    class CIUConsoleInputMap
    {
    public:

        enum CIUButton : uint8_t
        {
            TakeControlButton,
            ButtonCount
        };

        /// Counts for the maximum number of inputs
        /// Note that these may not all be fitted on a particular device
        /// The population data describes what is fitted
        /// and this is taken into accoutn when filling the map in Init
        static const uint8_t ADCInputCount = 1;
        static const uint8_t AxisCount = 2;

        static ADCButtonMapping ButtonMap[CIUButton::ButtonCount];
        static AxisMapping AxisMap[AxisCount];

        static ErrorNo Status;

        /// Initialise the maps. Must be called after initialising
        /// the AVX3Calibration and AVX3Population services
        static void Init();

    private:
        // Delete constructor as this is a static class
        CIUConsoleInputMap() = delete;
    };

}
// namespace AVX3


// Global data

// Macros

// Functions
