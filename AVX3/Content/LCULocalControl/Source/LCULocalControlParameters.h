/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"
#include "HJTypes/Types.h"

// Defines

// Types
namespace AVX3
{
    class LCULocalControlParameters
    {
    public:
        static void Init();

        /// Gearbox Configuration
        static HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime();

        /// Sounder Configuration
        static bool SounderIsDisabled();

        /// PropulsionType Configuration
        static HamJet::Types::HJTypes::VesselPropulsionType PropulsionType();

        /// Shaft Brake Parameters
        static HamJet::Types::HJTypes::ShaftBrakeConfiguration ShaftBrakeConfiguration();
    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();
    };

}
// namespace AVX3
