/// Class to manage the Propulsion Adjustment List Screen in the MainScreen area
///
/// @file   PropulsionAdjustmentListScreen.h
/// @date   21/06/2019
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "ListViewModel.h"
#include "SettingsModel.h"

// Defines

// Types

namespace AVX3
{
    class PropulsionAdjustmentListScreen : public MenuScreen
    {
    public:
        using ExitToAdjustmentHandler = void( SettingsModel::BaseAdjustment& selectedAdjustment );

        /// Construct the AdjustmentListScreen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        PropulsionAdjustmentListScreen( ExitToAdjustmentHandler* pexitToAdjustment );

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Configure the screen for the selected propulsion line + role
        ///
        void Configure( HamJet::Types::HJTypes::PropulsionLineLocation location, HamJet::Types::HJTypes::JetRole role,
                        SettingsModel::SettingCategory& selectedAdjustmentCategory );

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

        ExitToAdjustmentHandler& _exitToAdjustment;
        // Sized to fit all the propulsion line Adjustments
        ListViewModel<PropulsionLineAdjustmentsRecord::NominalItemCount> _adjustmentListViewModel;

        SettingsModel::SettingCategory* _pselectedAdjustmentCategory;

    };
}

// Global data

// Macros

// Functions
