/// The Screen for the Moved Unit List
/// Used by the operator to view information about Moved Units,
/// which may result in a Unit Swap being added to the Replacement Confirmation List.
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
    class MovedUnitListScreen : public MenuScreen
    {
    public:
        /// Construct the Screen
        ///
        MovedUnitListScreen();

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

        ListViewModel<UnitReplacementStatusManager::MaximumMovedUnitCount> _movedUnitListViewModel;
    };
}
