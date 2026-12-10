/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"

// Defines

// Types
namespace AVX3
{
    class xJUConsoleParameters
    {
    public:
        static void Init();

        static bool VirtualAnchorInputIsFitted();
        static bool StationKeepingInputIsFitted();

        static bool SurgeInputIsInverted();
        static bool SwayInputIsInverted();
        static bool YawInputIsInverted();

    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

        static DataItem<bool> _virtualAnchorInputIsFitted;
        static DataItem<bool> _stationKeepingInputIsFitted;
        static DataItem<bool> _surgeInputIsInverted;
        static DataItem<bool> _swayInputIsInverted;
        static DataItem<bool> _yawInputIsInverted;
    };
}
// namespace AVX3

