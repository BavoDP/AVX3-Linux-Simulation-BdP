/// Manages the Input Availability for an SDU: An array of Softkey availability indicators and navigation availability indicators
///
#pragma once

// Includes
#include <stdint.h>

#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/DisplayController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "HJTypes/Types.h"

#include "Button.h"


namespace AVX3
{
// Types
class InputAvailabilityManager
{
public:
    /// Initialise the InputAvailabilityManager with the given buttons.
    /// It will store pointers to soft buttons so that if their Functionality changes this Manager will know.
    ///
    static void Init( ButtonVector& buttons );

    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function )
    ///
    static void HandleSystemModelUpdated();

    /// Handle InControlSetUpdated function.
    ///
    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle RemoteHybridAvailabilityUpdated function.
    ///
    /// @attribute Handler(RemoteHybridAvailabilityUpdated, Function)
    ///
    static void HandleRemoteHybridAvailabilityUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );


    /// Handle DisplayButtonAvailabilityUpdated function
    ///
    /// @attribute Handler(DisplayButtonAvailabilityUpdated, Function)
    ///
    static void HandleDisplayButtonAvailabilityUpdated( HamJet::Models::SystemModels::AVX3::DisplayController& displayController,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle PropulsionLineModeUpdated function.
    ///
    /// @attribute Handler(PropulsionLineModeUpdated, Function)
    ///
    static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// A slow tick just to ensure that in the absence of System Model Updates we still show the correct Availability eventually.
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Tick();

private:
    // private constructor as this is a static class
    InputAvailabilityManager();

    /// Update the softbutton indicators bound to gearboxes based on the current state of the system model
    ///
    static void UpdateGearboxIndicators();

    /// Update the SoftButton and Navigation button indicators based on the current state of the DisplayController
    ///
    static void UpdateDisplayIndicators();

    /// Update the SoftButton indicators bound to Hybdrid functions
    ///
    static void UpdateHybridIndicators();

    /// Determine from the availability source whether a button should be Active and/or Available.
    /// Returns whether the button should be Available, and sets the isActive flag appropriately.
    /// The Nav buttons may be available either because we want to use them for Illumination (and set Active),
    /// or because the Display is requesting that they are (set not Active).
    ///
    static bool NavButtonIsAvailable( bool& isActive,
                                      HamJet::Models::SystemModels::AVX3::Source<HamJet::Types::HJTypes::Discrete>& availabilitySource );
    using SoftButtons = HamJet::RTE::Collections::ReferenceVector<Button, HamJet::Models::SystemModels::AVX3::DisplayController::SoftButtonCount>;
    static SoftButtons _softButtons;

    static bool _inControl;

    static HamJet::Models::SystemModels::AVX3::DisplayController* _pdisplayController;
    static HamJet::Models::SystemModels::AVX3::RemoteController* _premoteController;

};

}
