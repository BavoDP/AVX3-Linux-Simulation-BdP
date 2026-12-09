/// Static class to manage the ThreeAxis InControl Feedback Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "GUI/ThreeAxisControlSetViewModel.h"
#include "GUI/MainArea/HomeScreens/AdvancedControlsStatusViewModel.h"
#include "GUI/MainArea/HomeScreens/VesselViewModel.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/RemoteDemandController.h"
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "HJHAL/PipeDriver.h"
#include "HamRTime/Collections/List.h"

/// PENDING: SW02-01-18 Change this to feedback instead of input.
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "ButtonReceiver.h"

// Defines

// Types

namespace AVX3
{
class ThreeAxisInControlFeedbackScreen
{
public:
    /// Refresh all ViewModels in this manager
    ///
    static void Refresh();

    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function )
    ///
    static void HandleSystemModelUpdated();

    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ControlModeAndActionUpdated, Function)
    ///
    static void HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Update the Feedback from the system model
    /// Done periodically
    ///
    /// @attribute Handler(CommandTick, 50)
    ///
    static void UpdateFeedback();

private:
    // Private constructor as this is a static class
    ThreeAxisInControlFeedbackScreen() = delete;

    static ThreeAxisControlSetViewModel _threeAxisControlSetViewModel;
    static AdvancedControlsStatusViewModel _advancedControlsStatusViewModel;
    static VesselViewModel _vesselViewModel;

    static HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* _pthreeAxisInControlSet;

    static HamJet::Types::HJTypes::ControlMode _controlMode;

    static HamJet::Types::HJTypes::ControlAction _controlAction;

    static bool _isSingleJetSystem;
};
}
