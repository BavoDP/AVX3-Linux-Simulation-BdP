/// Static class to manage all ViewModels in the Indicator Area
///
/// @file   IndicatorAreaManager.h
/// @date   12/08/16
///

#pragma once

// Includes
#include <stdint.h>
#include "IndicatorViewModel.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/AutopilotController.h"

#include "HamRTime/Collections/List.h"


// Defines

// Types

namespace AVX3
{
class IndicatorAreaManager
{
public:
    /// @attribute Handler(PropulsionLineModeUpdated, Function)
    ///
    static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(FFSStatusUpdated, Function)
    ///
    static void HandleFFSStatusUpdated( HamJet::Models::SystemModels::AVX3::FFSController& ffsController,
                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ControlTransferLockedUpdated, Function)
    ///
    static void HandleControlTransferLockedUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ControlModeAndActionUpdated, Function)
    ///
    static void HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(AutopilotStateUpdated, Function)
    ///
    static void HandleAutopilotStateUpdated( HamJet::Models::SystemModels::AVX3::AutopilotController& autopilotController,
                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(RemoteBackupControlUpdated, Function)
    ///
    static void HandleRemoteBackupControlUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Refresh the Indicator Area every 100ms (10fps)
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

private:
    // Private constructor as this is a static class
    IndicatorAreaManager() = delete;
    ~IndicatorAreaManager();

    /// Update the Propulsion Region from the saved PropulsionLines
    ///
    static void UpdatePropulsion();

    /// Update the System Region from the current state of the NotificationManager level
    ///
    static void UpdateSystemAlarm();

    /// Update the In-Control Control Set Type from a RemoteController
    ///
    static void UpdateControlSetType( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController );

    // Keep all the ViewModels private
    static IndicatorViewModel _indicatorViewModel;
    static bool _indicateAutopilotState;

};
}
