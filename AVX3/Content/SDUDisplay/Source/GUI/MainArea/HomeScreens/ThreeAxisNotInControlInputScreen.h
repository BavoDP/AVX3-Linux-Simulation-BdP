/// Static class to manage the ThreeAxis NotInControl Input Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "GUI/ThreeAxisControlSetViewModel.h"
#include "HJHAL/PipeDriver.h"
#include "Generated/HWMap.h"
#include "HamRTime/Collections/List.h"

// Defines

// Types

namespace AVX3
{
class ThreeAxisNotInControlInputScreen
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

    /// Update the Inputs from the system model
    /// Done periodically and whenever the InControl ControlSet changes
    ///
    /// @attribute Handler(CommandTick, 50)
    ///
    static void UpdateInputs();

private:
    // Private constructor as this is a static class
    ThreeAxisNotInControlInputScreen() = delete;

    static ThreeAxisControlSetViewModel _threeAxisControlSetViewModel;

    // Keep track of the InControl Three Axis Control Set
    // This will come out as nullptr if there's no ThreeAxisControlSet in control
    static HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* _pthreeAxisInControlSet;

    static bool _isSingleJetSystem;
};
}
