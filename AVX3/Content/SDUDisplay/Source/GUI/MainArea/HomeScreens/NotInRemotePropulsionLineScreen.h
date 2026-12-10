/// Static class to manage the NotInRemote PropulsionLine Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "PropulsionLineViewModel.h"
#include "VesselViewModel.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "HJHAL/PipeDriver.h"
#include "Generated/HWMap.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Timing/ExpiryTimer.h"
// Defines

// Types

namespace AVX3
{
class NotInRemotePropulsionLineScreen
{
public:
    /// Refresh all ViewModels in this manager
    ///
    static void Refresh();

    /// Handle PropulsionLineModeUpdated function.
    ///
    /// @attribute Handler(PropulsionLineModeUpdated, Function)
    ///
    static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(EngineStatusUpdated, Function)
    ///
    static void HandleEngineStatusUpdated( HamJet::Models::SystemModels::AVX3::Engine& engine,
        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle NewParametersLoaded function.
    ///
    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

private:
    // Private constructor as this is a static class for static people
    NotInRemotePropulsionLineScreen() = delete;
    ~NotInRemotePropulsionLineScreen() = delete;

    // In backup or local, we apply a delay before indicating a fault when in failsafe.
    // This is because for some Propulsion types, entering backup from some modes transitions via failsafe briefly,
    // and when this is happening we don't want to show a message saying "Hybrid/Electric System Fault" as this is misleading.
    // See http://hamctl/trac/ticket/8624
    //
    // PENDING - The delay could/should come from parameters, but this was added very late
    //           in the Waianakarua release cycle and we don't want to make further node record changes.
    //           However, we don't expect any transition to take longer than 30s unless something is wrong.
    static constexpr uint32_t _InFailsafeIndicationDelayInBackupOrLocal = 30'000;
    static inline HamJet::Models::System::PropulsionLineSpecific<HamJet::RTE::Timing::ExpiryTimer> _inFailsafeIndicationDelayInBackupOrLocalTimer{};

    /// Update the View Model from the system model
    ///
    static void Update();

    static PropulsionLineViewModel _propulsionLineViewModel;
    static VesselViewModel _vesselViewModel;
};
}
