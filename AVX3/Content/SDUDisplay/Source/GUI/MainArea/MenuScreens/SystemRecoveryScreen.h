/// Class to manage the System Recovery Screen in the MainScreen area
///

#pragma once

#include <stdint.h>
#include "MenuScreen.h"
#include "SupportProcedureViewModel.h"

namespace AVX3
{
    class SystemRecoveryScreen : public MenuScreen
    {
    public:
        /// Construct the SystemRecoveryScreen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        SystemRecoveryScreen( ExitHandler* pconfirmOrExit );

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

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

        ExitHandler& _confirmOrExit;
        SupportProcedureViewModel _viewModel;

    };
}
