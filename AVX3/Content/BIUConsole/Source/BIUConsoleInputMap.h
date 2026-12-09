/// Mapping for BIU button inputs
///

#pragma once

// Includes
#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"
#include "ButtonMapping.h"

#include "HamRTime/ErrorNo.h"


// Defines

// Types
namespace AVX3
{
    class BIUConsoleInputMap
    {
    public:

        enum BIUButton : uint8_t
        {
            BackupToggleButton,
            RPMIncrementButton,
            RPMDecrementButton,
            SteeringDecrementButton,
            SteeringIncrementButton,
            ReverseIncrementButton,
            ReverseDecrementButton,
            BackupGearboxControlButton,
            ButtonCount
        };

        /// Counts for the maximum number of ADC inputs
        /// Note that these (as well as the actual buttons) may not all
        /// be fitted on a particular device. The population data describes
        /// what is fitted and this is taken into account when filling the map in Init
        static const uint8_t ADCInputCount = 8;

        static ADCButtonMapping ButtonMap[BIUButton::ButtonCount];

        static ErrorNo Status;

        /// Initialise the maps. Must be called after initialising
        /// the AVX3Calibration and AVX3Population services
        static void Init();

    private:
        // Delete constructor as this is a static class
        BIUConsoleInputMap() = delete;
    };

}
// namespace AVX3


// Global data

// Macros

// Functions
