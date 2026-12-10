/// Class to manage the Jet Setup Summary Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "JetSetupSummaryViewModel.h"

#include "SettingsModel.h"


// Types

namespace AVX3
{
    class JetSetupSummaryScreen : public MenuScreen
    {
    public:
        /// Construct the JetSetupSummaryScreen
        ///
        JetSetupSummaryScreen();

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Configure the screen with the selected measurement
        ///
        void Configure( const SettingsModel::JetMeasurement& jetMeasurement );

    private:
        static const bool _Trace = true;

        /// @see MenuScreen::HandleNavUp()
        ///
        void HandleNavUp() override;

        /// @see MenuScreen::HandleNavSelect()
        ///
        void HandleNavSelect() override;

        /// @see MenuScreen::HandleNavDown()
        ///
        void HandleNavDown() override;

        JetSetupSummaryViewModel _jetSetupSummaryViewModel;

        // The selected measurement
        SettingsModel::JetMeasurement* _pjetMeasurement;
    };
}
