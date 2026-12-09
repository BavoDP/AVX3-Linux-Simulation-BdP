/// The Screen for the Unit Replacement Status
/// Used by the operator as the entry point to view unit replacement status
/// and/or start unit replacement operations.

#pragma once

// Includes
#include "MenuScreen.h"
#include "ListViewModel.h"
#include "AVX3SystemModel/SystemConstraints.h"

// Types
namespace AVX3
{
    class UnitReplacementScreen : public MenuScreen
    {
    public:
        /// Construct the Screen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        ///
        UnitReplacementScreen( ExitHandler* pexitToMissingUnitList,
                               ExitHandler* pexitToUnexpectedUnitList,
                               ExitHandler* pexitToMovedUnitList,
                               ExitHandler* pexitToRetrySoftwareCompatibility,
                               ExitHandler* pexitToReplacementConfirmationList );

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

        enum class MenuOption
        {
            MissingUnitList = 0,
            UnexpectedUnitList = 1,
            MovedUnitList = 2,
            RetrySoftwareCompatibility = 3,
            ReplacementConfirmationList = 4,
            Count
        };

        ExitHandler& _exitToMissingUnitList;
        ExitHandler& _exitToUnexpectedUnitList;
        ExitHandler& _exitToMovedUnitList;
        ExitHandler& _exitToRetrySoftwareCompatibility;
        ExitHandler& _exitToReplacementConfirmationList;
        ListViewModel<static_cast<uint32_t>( MenuOption::Count )> _unitReplacementViewModel;
    };
}
