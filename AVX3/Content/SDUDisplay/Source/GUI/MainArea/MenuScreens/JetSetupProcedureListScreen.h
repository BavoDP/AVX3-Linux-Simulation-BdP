/// Class to manage the Jet Setup Procedure List Screen in the MainScreen area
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
    class JetSetupProcedureListScreen : public MenuScreen
    {
    public:
        using ExitToMeasurementHandler = void( SettingsModel::JetMeasurement* pselectedMeasurement );

        /// Construct the JetSetupProcedureListScreen
        ///
        JetSetupProcedureListScreen( ExitToMeasurementHandler* pexitToMeasurement );

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Configure the screen for the selected propulsion line
        ///
        void Configure( HamJet::Types::HJTypes::PropulsionLineLocation location, SettingsModel::SettingCategory& selectedMeasurementProcedure );

    private:

        /// Notify other classes that this menu has selected the next screen
        ///
        /// @attribute Trigger(JetSetupProcedureListExitToJetSetup, Function)
        ///
        void JetSetupProcedureListExitToJetSetup( SettingsModel::Measurement& selectedMeasurement );

        /// Notify other classes that this menu has selected the next screen
        ///
        /// @attribute Trigger(JetSetupProcedureListExitToJetSetupSummary, Function)
        ///
        void JetSetupProcedureListExitToJetSetupSummary( SettingsModel::Measurement& selectedMeasurement );

        /// @see MenuScreen::HandleNavUp()
        ///
        void HandleNavUp() override;

        /// @see MenuScreen::HandleNavSelect()
        ///
        void HandleNavSelect() override;

        /// @see MenuScreen::HandleNavDown()
        ///
        void HandleNavDown() override;

        ExitToMeasurementHandler& _exitToMeasurement;
        ListViewModel<SettingsModel::SettingCategory::MaximumSettingsCount> _procedureListViewModel;

        SettingsModel::SettingCategory* _pselectedMeasurementProcedure;

    };
}

// Global data

// Macros

// Functions
