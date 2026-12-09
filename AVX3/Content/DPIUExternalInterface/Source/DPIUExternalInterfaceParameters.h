/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///
/// Implements the GPIUCommonParameters as well as DPIU-specific stuff.
///

#pragma once

// Includes
#include "GPIUCommon/GPIUCommonParameters.h"
#include "GPIUCommon/GPIUInputOutputManager.h"
#include "HJTypes/Types.h"


// Types
namespace AVX3
{
    class DPIUExternalInterfaceParameters
    {
    public:
        static void Init();

        static GPIUInputOutputManager::AnalogOutputID AzimuthFeedbackAOUT();
        static GPIUInputOutputManager::AnalogOutputID MagnitudeFeedbackAOUT();
        static GPIUInputOutputManager::AnalogInputID AzimuthDemandAIN();
        static GPIUInputOutputManager::AnalogInputID MagnitudeDemandAIN();

        static GPIUInputOutputManager::DigitalIOID EnableInputDIO();
        static GPIUInputOutputManager::DigitalIOID AllowedOutputDIO();
        static GPIUInputOutputManager::DigitalIOID AvailableOutputDIO();
        static GPIUInputOutputManager::DigitalIOID ReadyOutputDIO();
        static GPIUInputOutputManager::RelayID InputPowerSourceRelay();

    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();
    };

}
// namespace AVX3
