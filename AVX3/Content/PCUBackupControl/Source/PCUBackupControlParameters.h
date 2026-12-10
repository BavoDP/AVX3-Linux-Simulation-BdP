/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"

// Defines

// Types
namespace AVX3
{
    class PCUBackupControlParameters
    {
    public:
        static void Init();

        static HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime();

        /// PropulsionType Configuration
        static HamJet::Types::HJTypes::VesselPropulsionType PropulsionType();

    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();
    };

}
