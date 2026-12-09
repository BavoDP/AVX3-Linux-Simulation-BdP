/// Class to manage the Repair Menu Screen in the MainScreen area
///
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "ListViewModel.h"
#include "GUI/MainArea/MainAreaSTM.h"

// Defines

// Types

namespace AVX3
{
    class RepairMenuScreen : public MenuScreen
    {
    public:
        /// Construct the RepairMenuScreen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        RepairMenuScreen( ExitHandler* pexitToUnitReplacement,
                          ExitHandler* pexitToRegistrationStatus,
                          ExitHandler* pexitToSystemRecovery,
                          ExitHandler* pexitToUpdateRegistration );

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

    private:
        /// @see MenuScreen::HandleNavUp()
        ///
        void HandleNavUp() override;

        /// @see MenuScreen::HandleNavSelect()
        ///
        void HandleNavSelect() override;

        /// @see MenuScreen::HandleNavDown()
        ///
        void HandleNavDown() override;

        ExitHandler& _exitToUnitReplacement;
        ExitHandler& _exitToRegistrationStatus;
        ExitHandler& _exitToSystemRecovery;
        ExitHandler& _exitToUpdateRegistration;
        BaseListViewModel _repairMenuViewModel;

        // This enum needs to line up with the indices of what's on the GUI
        enum class MenuOption
        {
            UnitReplacement = 0,
            RegistrationStatus = 1,
            SystemRecovery = 2,
            UpdateRegistration = 3,
            MenuOptionCount
        };

    };
}
