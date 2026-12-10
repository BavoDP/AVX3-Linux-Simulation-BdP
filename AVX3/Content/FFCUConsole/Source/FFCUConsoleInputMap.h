/// Mapping for FFCU button and axis inputs
///

#pragma once

// Includes
#include "HJHAL/HAL.h"
#include "xJUCommon/Generated/HWMap.h"
#include "ButtonMapping.h"
#include "AxisMapping.h"

#include "HamRTime/ErrorNo.h"


// Types
namespace AVX3
{
    class FFCUConsoleInputMap
    {
    public:

        enum ADCButton : uint_fast8_t
        {
            ActivateButton,
            IdleThrottleButton,
            ButtonCount
        };

        enum ADCAxis : uint_fast8_t
        {
            MAG_0Input,
            MAG_1Input,
            InputCount
        };


        static ADCButtonMapping ADCButtonMap[ADCButton::ButtonCount];
        static AxisMapping AxisInputMap[ADCAxis::InputCount];

        static ErrorNo Status;

        /// Initialise the maps. Must be called after initialising the AVX3Calibration and AVX3Population services
        static void Init();

    private:
        // Private / Deleted constructor as this is a static class
        FFCUConsoleInputMap() = delete;
        ~FFCUConsoleInputMap() = delete;
    };

}
// namespace AVX3
