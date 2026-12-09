/// Class to manage the Unit Replacement Progress Screen in the MainScreen area
///

#pragma once

#include <stdint.h>
#include "MenuScreen.h"
#include "SupportProcedureViewModel.h"

namespace AVX3
{
    class ReplacementConfirmationProgressScreen : public MenuScreen
    {
    public:
        /// Construct the ReplacementConfirmationProgressScreen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        ReplacementConfirmationProgressScreen( ExitHandler* pconfirmOrExit );

        void Configure( HamJet::Types::HJTypes::GUID28 boundUnitGUID,
                        HamJet::Types::HJTypes::GUID28 replacementUnitGUID );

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
        HamJet::Types::HJTypes::GUID28 _boundUnitGUID;
        HamJet::Types::HJTypes::GUID28 _replacementUnitGUID;
        SupportProcedureViewModel _viewModel;
    };
}

