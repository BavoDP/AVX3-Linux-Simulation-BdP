/// Class to manage the Automatic Software Update Progress Screen in the MainScreen area
///

#pragma once

#include <stdint.h>
#include "MenuScreen.h"
#include "SupportProcedureViewModel.h"

namespace AVX3
{
    class SoftwareUpdateProgressScreen : public MenuScreen
    {
    public:
        /// Construct the Screen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        SoftwareUpdateProgressScreen( ExitHandler* confirmForUnitReplacement,
                                               ExitHandler* confirmForSystemUpgrade );

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Set whether this screen is for system software upgrade or unit replacement software update
        ///
        void SetForSystemSoftwareUpgrade( bool forSystemSoftwareUpgrade ) { _forSystemSoftwareUpgrade = forSystemSoftwareUpgrade; }

    private:
        /// @see MenuScreen::HandleNavUp()
        ///
        void HandleNavUp() override {}

        /// @see MenuScreen::HandleNavSelect()
        ///
        void HandleNavSelect() override;

        /// @see MenuScreen::HandleNavDown()
        ///
        void HandleNavDown() override {}

        ExitHandler& _confirmForUnitReplacement;
        ExitHandler& _confirmForSystemUpgrade;

        bool _forSystemSoftwareUpgrade;
        SupportProcedureViewModel _viewModel;

    };
}


