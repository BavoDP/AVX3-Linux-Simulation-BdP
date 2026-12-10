/// Class to manage the Adjustment Screen in the MainScreen area
///
/// @file   AdjustmentScreen.h
/// @date   06/11/2018
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "AdjustmentViewModel.h"
#include "SettingsModel.h"

// Defines

// Types

namespace AVX3
{
    class AdjustmentScreen : public MenuScreen
    {
    public:
        /// Construct the AdjustmentScreen
        ///
        AdjustmentScreen();

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Configure the Adjustment Screen with the selected Adjustment
        ///
        void Configure( SettingsModel::BaseAdjustment& selectedAdjustment );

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

        // Keep all the ViewModels private
        AdjustmentViewModel _adjustmentViewModel;

        SettingsModel::BaseAdjustment* _pselectedAdjustment;

    };
}
