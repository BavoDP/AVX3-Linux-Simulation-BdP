/// Class to manage the Propulsion Settings Menu Screen in the MainScreen area
///
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "ListViewModel.h"
#include "SettingsModel.h"
#include "HJTypes/Types.h"

// Defines

// Types

namespace AVX3
{
    class PropulsionSettingsMenuScreen : public MenuScreen
    {
    public:
        using ExitToPropulsionLineHandler = void( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                  HamJet::Types::HJTypes::JetRole role );

        /// Construct the SettingsMenuScreen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        PropulsionSettingsMenuScreen( ExitToPropulsionLineHandler* pexitToPropulsionSettingCategoryList );

        /// Repopulate propulsion line list when the System Model has been updated
        ///
        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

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

        ExitToPropulsionLineHandler& _exitToPropulsionSettingCategoryList;
        ListViewModel<(uint32_t)HamJet::Types::HJTypes::PropulsionLineLocation::Count> _propulsionSettingsMenuViewModel;

    };
}

// Global data

// Macros

// Functions
