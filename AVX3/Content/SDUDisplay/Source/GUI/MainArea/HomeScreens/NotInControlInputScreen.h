/// Static class to manage the NotInControl Input Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "GUI/StandardControlSetViewModel.h"
#include "HJHAL/PipeDriver.h"
#include "Generated/HWMap.h"
#include "HamRTime/Collections/List.h"


// Types
namespace AVX3
{
class NotInControlInputScreen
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
    NotInControlInputScreen() = delete;

    static StandardControlSetViewModel _inControlSetViewModel;

    // Keep track of the Control-Set In-Control - it may be 'Standard' or 'Targeted', but Three-Axis is handled elsewhere...
    // This will come out as nullptr if there's no Standard or Targeted Control-Set in control.
    static HamJet::Models::SystemModels::AVX3::RemoteControlSet* _pinControlSet;
};
}
