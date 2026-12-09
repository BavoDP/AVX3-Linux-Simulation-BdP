/// The Screen for the Unexpected Unit List
/// Used by the operator to view information about Unexpected Units,
/// which may result in a Unit Replacement being added to the Replacement Confirmation List.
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
    class UnexpectedUnitListScreen : public MenuScreen
    {
    public:
        /// Construct the Screen
        ///
        UnexpectedUnitListScreen();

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

        ListViewModel<UnitReplacementStatusManager::MaximumUnexpectedUnitCount> _unexpectedUnitListViewModel;
    };
}
