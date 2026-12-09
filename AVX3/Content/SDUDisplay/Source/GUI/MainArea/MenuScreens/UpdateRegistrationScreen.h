/// Class to manage the Update Registration Menu Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "PasscodeScreen.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "UpdateRegistrationPasscodeViewModel.h"
#include "NMEA2000Comms/Commander.h"
#include "NMEA2000Comms/GroupFunction.h"
#include "AVX3Protocol/Protocol.h"
#include "RegistrationCommander.h"

// Defines

// Types

namespace AVX3
{

class UpdateRegistrationScreen : public PasscodeScreen
{
public:
    /// Construct the UpdateRegistrationScreen with all of its ExitHandlers.
    /// All handlers are mandatory, these are only taken as pointers
    /// for convenient use with lambdas.
    ///
    UpdateRegistrationScreen( ExitHandler* pregistrationOK );

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override;

    /// @attribute Handler(VesselStatusUpdated, Function)
    ///
    static void HandleVesselStatusUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(SystemModelUpdated, Function)
    ///
    static void HandleSystemModelUpdated();

private:
    /// @see PasscodeScreen::ValidPasscodeEntryAction()
    ///
    void ValidPasscodeEntryAction( uint32_t passcode ) override;

    /// Decides if any of the commands has failed network delivery
    ///
    bool RegistrationFailedDelivery();

    /// Decides if any of the command controllers are currently commanding
    ///
    bool HasCommandingController();

    /// Decides if any of the command controllers are idle
    ///
    bool HasIdlingController();

    /// Checks for network presence of all remote controller control nodes
    ///
    bool RemoteControllerNodesAreVisible();

    /// Configures the required RegistrationCommanders based on the system configuration
    ///
    static void ConfigureRegistrationCommanders();

    /// Cancels any current Commanding on all Commanders
    ///
    static void CancelRegistrationCommanding();

    /// Fetches the active Remote Controller registration states
    ///
    HamJet::Types::AVX3Types::RegistrationStatus ActiveRegistrationStatus();

    static HamJet::Models::SystemModels::AVX3::RemoteController* _pactiveRemoteController;

    ExitHandler& _registrationOK;
    UpdateRegistrationPasscodeViewModel _updateRegistrationPasscodeViewModel;

    HamJet::Protocols::AVX3Protocol::RegistrationParameterPairs _registrationFields;

    static RegistrationCommander _registrationCommanders[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers];
    static bool _commandersAreConfigured;
};
}
