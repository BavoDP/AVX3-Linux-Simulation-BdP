/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"
#include "JetAxesManager.h"
#include "JetControlParameters.h"

// Defines

// Types
namespace AVX3
{
    class JCUControlParameters : JetControlParameters
    {
    public:
        static void Init();

        // Jet Shaft Speed
        static bool ShaftSpeedInputIsFitted();
        static HamJet::Types::HJTypes::ValidatedUInt8 JetShaftFeatureCount();

        // Configuration
        static bool BearingOilPumpOutputIsFitted();
        static bool AuxiliaryHydraulicPumpInputIsFitted();
        static bool AuxiliaryHydraulicPumpOutputIsFitted();
        static bool ForcedWaterLubricationPumpInputIsFitted();

    private:

        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();
    };
}
// namespace AVX3
