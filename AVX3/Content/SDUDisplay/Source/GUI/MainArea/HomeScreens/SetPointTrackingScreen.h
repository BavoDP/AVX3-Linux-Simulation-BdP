/// Static class to manage the Set Point Tracking Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "SetPointTrackingViewModel.h"
#include "VesselViewModel.h"
#include "AVX3SystemModel/Layout/RemoteDemandController.h"
#include "HJHAL/PipeDriver.h"
// Defines

// Types

namespace AVX3
{
    class SetPointTrackingScreen
    {
    public:
        /// Refresh all ViewModels in this manager
        ///
        static void Refresh();

        /// @attribute Handler(ControlModeAndActionUpdated, Function)
        ///
        static void HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                       const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Update the screen from the system model
        /// Done periodically
        ///
        /// @attribute Handler(CommandTick, 50)
        ///
        static void Update();

    private:
        // Private constructor as this is a static class
        SetPointTrackingScreen() = delete;

        static SetPointTrackingViewModel _setPointTrackingViewModel;
        static VesselViewModel _vesselViewModel;

        static HamJet::Types::HJTypes::ControlMode _controlMode;
        static HamJet::Types::HJTypes::ControlAction _controlAction;
    };
}
