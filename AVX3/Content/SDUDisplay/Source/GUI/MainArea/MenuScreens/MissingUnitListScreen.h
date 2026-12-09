/// The Screen for the Missing Unit List
/// Used by the operator to view information about Missing Units,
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
    class MissingUnitListScreen : public MenuScreen
    {
    public:
        /// Construct the Screen
        ///
        MissingUnitListScreen();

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

        ListViewModel<UnitReplacementStatusManager::MaximumMissingUnitCount> _missingUnitListViewModel;
    };
}
