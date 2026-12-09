/// Mapping for MBU button and axis inputs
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
    class MBUConsoleInputMap
    {
    public:

        enum MBUADCButton : uint8_t
        {
            TakeControlButton,
            VirtualAnchorToggleButton,
            StationKeepingToggleButton,
            ADCButtonCount
        };

        enum MBUGPIOButton : uint8_t
        {
            MouseboatHoldToggleButton,
            MouseboatGainDecrementButton,
            MouseboatGainIncrementButton,
            GPIOButtonCount
        };

        enum MBUAxis : uint8_t
        {
            Surge = 0,
            Sway = 1,
            Yaw = 2
        };

        /// Counts for the maximum number of inputs
        /// Note that these may not all be fitted on a particular device
        /// The population data describes what is fitted
        /// and this is taken into account when filling the map in Init
        static const uint8_t ADCInputCount = 3;
        static const uint8_t GPIOInputCount = 3;
        static const uint8_t AxisCount = 3;

        static ADCButtonMapping ADCButtonMap[MBUADCButton::ADCButtonCount];
        static GPIOButtonMapping GPIOButtonMap[MBUGPIOButton::GPIOButtonCount];
        static AxisMapping AxisMap[AxisCount];

        static ErrorNo Status;

        /// Initialise the maps. Must be called after initialising
        /// the AVX3Calibration and AVX3Population services
        static void Init();

    private:
        // Delete constructor as this is a static class
        MBUConsoleInputMap() = delete;
    };

}
// namespace AVX3


// Global data

// Macros

// Functions
