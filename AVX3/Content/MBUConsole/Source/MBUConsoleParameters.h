/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///
/// @file   MBUConsoleParameters.h
/// @date   19/03/18
///

#pragma once

// Includes
#include "DataItem.h"

// Defines

// Types
namespace AVX3
{
    class MBUConsoleParameters
    {
    public:
        static void Init();

        static bool GainInputsAreFitted();
        static bool ThrustHoldModeInputIsFitted();

        /// Advanced Control Buttons.
        static bool VirtualAnchorInputIsFitted();
        static bool StationKeepingInputIsFitted();

        static bool SurgeAndSwayInputsAreInverted();

    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

        static DataItem<bool> _gainInputsAreFitted;
        static DataItem<bool> _thrustHoldModeInputIsFitted;
        static DataItem<bool> _virtualAnchorInputIsFitted;
        static DataItem<bool> _stationKeepingInputIsFitted;
        static DataItem<bool> _surgeAndSwayInputsAreInverted;
    };
}
// namespace AVX3
