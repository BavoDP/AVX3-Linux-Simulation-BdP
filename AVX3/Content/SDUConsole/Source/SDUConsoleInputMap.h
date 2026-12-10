/// Mapping for SDU button inputs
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
class SDUConsoleInputMap
{
public:

    // The SDUConsoleButtonMonitor::SendRemoteButtons() and DisplayController::UpdateDisplayButtonInputs()
    //  relies on the order of this enum. The leftmost softkey is the SoftButton0.
    enum SDUButton : uint8_t
    {
        SoftButton0 = 0,
        SoftButton1,
        SoftButton2,
        SoftButton3,
        SoftButton4,
        AlarmAckOrSilenceButton,
        DownButton,
        SelectButton,
        UpButton,
        ButtonCount
    };

    /// Count for the maximum number of ADC inputs
    /// Note that these (as well as the button inputs) may not all be fitted on a particular device
    /// The population data describes what is fitted
    /// and this is taken into account when filling the map in Init
    static const uint8_t ADCInputCount = 9;

    static ADCButtonMapping ButtonMap[SDUButton::ButtonCount];

    static ErrorNo Status;

    /// Initialise the maps. Must be called after initialising
    /// the AVX3Calibration and AVX3Population services (if applicable),
    /// and after the SystemModel has been built, and any time it is rebuilt
    ///
    static void Init();

private:
    // Delete constructor as this is a static class
    SDUConsoleInputMap() = delete;
};

}
// namespace AVX3


// Global data

// Macros

// Functions
