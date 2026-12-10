/// Class to manage the Registration Status Menu Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "RegistrationStatusViewModel.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "ListViewModel.h"
#include "UnitReplacementStatusManager.h"
#include "TableViewModel.h"

// Defines

// Types

namespace AVX3
{
    class RegistrationStatusScreen : public MenuScreen
    {
    public:
        /// Construct the RegistrationStatusScreen
        ///
        RegistrationStatusScreen();

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Handle when the Vessel Status is updated
        ///
        /// @attribute Handler(VesselStatusUpdated, Function)
        ///
        static void HandleVesselStatusUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    private:
        /// Populate the screen with the current Registration status
        ///
        void Populate();

        /// @see MenuScreen::HandleNavUp()
        ///
        void HandleNavUp() override;

        /// @see MenuScreen::HandleNavSelect()
        ///
        void HandleNavSelect() override;

        /// @see MenuScreen::HandleNavDown()
        ///
        void HandleNavDown() override;

        void UpdateRegistrationRequiredStatus( RegistrationStatusViewModel::RegistrationStatus& status );

        void PopulateCRUDTable( const RegistrationStatusViewModel::RegistrationStatus status );

        RegistrationStatusViewModel _viewModel;
        TableViewModel _crudTableViewModel;

        // Static as there should only be one, no matter how many instances of this screen exist
        static HamJet::Models::SystemModels::AVX3::RemoteController* _pactiveRemoteController;
    };
}
