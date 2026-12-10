/// Class to manage the Enter Setup Warning Screen in the MainScreen area
///

#pragma once

#include <stdint.h>
#include "MenuScreen.h"
#include "EnterSetupWarningViewModel.h"
#include "HamRTime/Timing/ExpiryTimer.h"

namespace AVX3
{
    class EnterSetupWarningScreen : public MenuScreen
    {
    public:
        /// Construct the EnterSetupWarningScreen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        ///
        EnterSetupWarningScreen( ExitHandler* pconfirm,
                                 ExitHandler* pexit );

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

        static constexpr uint32_t _SupportNodeInitTimeoutMs = 5000;

        ExitHandler& _confirm;
        ExitHandler& _exit;
        EnterSetupWarningViewModel _viewModel;
        bool _supportOperationsAreAvailable;
        HamJet::RTE::Timing::ExpiryTimer _supportNodeInitTimer;
    };
}
