/// The Screen for the Replacement Confirmation List
/// Used by the operator to view and select a Replacement (or Swap) to confirm.
///

#pragma once

// Includes
#include "MenuScreen.h"
#include "ListViewModel.h"
#include "UnitReplacementStatusManager.h"
#include "AVX3SystemModel/SystemConstraints.h"

// Types
namespace AVX3
{
    class ReplacementConfirmationListScreen : public MenuScreen
    {
    public:
        using ExitToReplacementHandler = void( HamJet::Types::HJTypes::GUID28 boundUnitGUID,
                                               HamJet::Types::HJTypes::GUID28 replacementUnitGUID );
        /// Construct the Screen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        ///
        ReplacementConfirmationListScreen( ExitToReplacementHandler* pconfirmReplacement,
                                           ExitToReplacementHandler* pconfirmSwap );

        /// @see MenuScreen::Refresh
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop
        ///
        void EnterFromTop() override;

    private:

        /// @see MenuScreen::HandleNavUp
        ///
        void HandleNavUp() override;

        /// @see MenuScreen::HandleNavSelect
        ///
        void HandleNavSelect() override;

        /// @see MenuScreen::HandleNavDown
        ///
        void HandleNavDown() override;

        ExitToReplacementHandler& _confirmReplacement;
        ExitToReplacementHandler& _confirmSwap;
        ListViewModel<UnitReplacementStatusManager::MaximumAvailableConfirmationCount> _replacementConfirmationListViewModel;
    };
}
