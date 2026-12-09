/// Static class to manage the Soft-key Area of the GUI
///
/// Terminology note: A Soft-key is the display of the soft functionality
/// A SoftButton is the physical button
///

#pragma once

// Includes
#include <stdint.h>
#include "SoftkeyViewModel.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/RemoteDemandController.h"
#include "DisplayButtonManager.h"

#include "HamRTime/Collections/List.h"
// Defines

// Types

namespace AVX3
{

static_assert( SoftkeyViewModel::SoftkeyCount == DisplayButtonManager::SoftButtonCount, "The ViewModel this Manager manages is not compatible with the buttons in this node" );
class SoftkeyAreaManager
{
public:
    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function )
    ///
    static void HandleSystemModelUpdated();

    /// Handle PropulsionLineModeUpdated function.
    ///
    /// @attribute Handler(PropulsionLineModeUpdated, Function)
    ///
    static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle RemoteGearboxDemandUpdated function.
    ///
    /// @attribute Handler(RemoteGearboxDemandUpdated, Function)
    ///
    static void HandleRemoteGearboxDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle ControlGearboxFeedbackUpdated function.
    ///
    /// @attribute Handler(ControlGearboxFeedbackUpdated, Function)
    ///
    static void HandleControlGearboxFeedbackUpdated( HamJet::Models::SystemModels::AVX3::Gearbox& gearbox,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle PowertrainOutputUpdated function.
    ///
    /// @attribute Handler(PowertrainOutputUpdated, Function)
    ///
    static void HandlePowertrainOutputUpdated( const HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Refresh the Soft-key Area every 100ms (10fps)
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// @attribute Handler(ButtonFunctionChanged, Function)
    ///
    static void HandleButtonFunctionChanged( DisplayButtonManager::Button button, DisplayButtonManager::Function function );

    /// @attribute Handler(VesselPowerModeUpdated, Function)
    ///
    static void HandleVesselPowerModeUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

private:
    // Private constructor as this is a static class
    SoftkeyAreaManager() = delete;

    /// Update the Soft-key Area from the system model
    ///
    static void UpdateSoftkeys();

    /// Determine the Soft-key state for a Gearbox soft-key from system feedback and demand.
    ///
    static SoftkeyViewModel::SoftkeyState DetermineGearboxState( HamJet::Types::HJTypes::GearboxState feedback,
                                                                 HamJet::Types::HJTypes::GearboxState demand,
                                                                 bool feedbackIsHighRatio, bool demandIsHighRatio );

    static HamJet::Types::HJTypes::PropulsionLineLocation GetGearboxLocation( DisplayButtonManager::Function function );

    /// Get the State of a PropulsionLine's Gearbox
    ///
    static SoftkeyViewModel::SoftkeyState GetGearboxState( DisplayButtonManager::Function function );

    /// Get the Status of a PropulsionLine's Shaft Brake
    ///
    static SoftkeyViewModel::ShaftBrakeStatus GetShaftBrakeStatus( DisplayButtonManager::Function function );

    static SoftkeyViewModel::SoftkeyState GetHybridAutomaticState();

    static SoftkeyViewModel::SoftkeyState GetHybridState( DisplayButtonManager::Function function,
                                                          HamJet::Types::HJTypes::PropulsionLineLocation location );

    static bool GetHybridHighlighted( DisplayButtonManager::Function function );

    static SoftkeyViewModel::SoftkeyState GetHybridState( const HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                          const HamJet::Types::AVX3Types::PropulsionLinePowerMode engagingMode,
                                                          const HamJet::Types::AVX3Types::PropulsionLinePowerMode activeMode,
                                                          const SoftkeyViewModel::SoftkeyState inactiveState,
                                                          const SoftkeyViewModel::SoftkeyState unavailableState,
                                                          const SoftkeyViewModel::SoftkeyState engagingState,
                                                          const SoftkeyViewModel::SoftkeyState activeState,
                                                          const SoftkeyViewModel::SoftkeyState lockedState );

    // Keep all the ViewModels private
    static SoftkeyViewModel _softkeyViewModel;

    static HamJet::Models::SystemModels::AVX3::RemoteDemandController* _pleaderRemoteDemandController;
    static HamJet::Models::SystemModels::AVX3::RemoteController* _pleaderRemoteController;
};
}
