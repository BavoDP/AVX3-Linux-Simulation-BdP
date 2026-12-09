/// Class to manage the Adjustment List Screen in the MainScreen area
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
    class AdjustmentListScreen : public MenuScreen
    {
    public:
        using ExitToAdjustmentHandler = void( SettingsModel::BaseAdjustment& selectedAdjustment );
        using ExitToSelectionListHandler = void( SettingsModel::SelectionList& selection );

        /// Construct the AdjustmentListScreen
        ///
        AdjustmentListScreen( ExitToAdjustmentHandler* pexitToAdjustment, ExitToSelectionListHandler pexitToSelectionList );

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Configure the AdjustmentListScreen with the selected AdjustmentCategory
        ///
        void Configure( SettingsModel::SettingCategory& selectedAdjustmentCategory );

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
        ExitToSelectionListHandler& _exitToSelectionList;

        // Sized to fit the largest possible Adjustment Category
        ListViewModel<SettingsModel::SettingCategory::MaximumSettingsCount> _adjustmentListViewModel;

        SettingsModel::SettingCategory* _pselectedSettingCategory;

    };
}
