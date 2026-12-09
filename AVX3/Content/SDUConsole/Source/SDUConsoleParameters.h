/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"

// Defines

// Types
namespace AVX3
{
    class SDUConsoleParameters
    {
    public:
        static void Init();

        static bool SounderIsDisabled();
        static bool DisableVesselPositionDataLogging();

        static HamJet::Types::HJTypes::VesselPropulsionType PropulsionType();
        static bool HybridBoostModeIsFitted();
        static bool HybridGenerationModeIsFitted();
        static bool HybridAutomaticModeIsFitted();

        static bool SDUBackupIsFitted();

    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

        static DataItem<bool> _sounderIsDisabled;
        static DataItem<bool> _disableVesselPositionDataLogging;

        static DataItem<HamJet::Types::HJTypes::VesselPropulsionType> _propulsionType;
        static DataItem<bool> _hybridBoostModeIsFitted;
        static DataItem<bool> _hybridGenerationModeIsFitted;
        static DataItem<bool> _hybridAutomaticModeIsFitted;

        static DataItem<bool> _sduBackupIsFitted;

    };

}
// namespace AVX3
