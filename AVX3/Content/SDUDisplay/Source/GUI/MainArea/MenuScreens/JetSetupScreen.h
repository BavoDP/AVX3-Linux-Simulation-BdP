/// Class to manage the Jet Setup Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "JetSetupViewModel.h"

#include "SettingsModel.h"

// Defines

// Types

namespace AVX3
{
    class JetSetupScreen : public MenuScreen
    {
    public:
        /// Construct the JetSetupScreen
        ///
        JetSetupScreen( ExitHandler* pexit );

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

        /// Notify other classes that this menu has exited
        ///
        /// @attribute Trigger(JetSetupScreenExit, Function)
        ///
        void JetSetupScreenExit();

        // Mid point text
        const char* _SteeringMidPointText = "Dead Ahead";
        const char* _ReverseMidPointText = "Zero Speed";

        /// @see MenuScreen::HandleNavUp()
        ///
        void HandleNavUp() override;

        /// @see MenuScreen::HandleNavSelect()
        ///
        void HandleNavSelect() override;

        /// @see MenuScreen::HandleNavDown()
        ///
        void HandleNavDown() override;

        ExitHandler& _exit;
        JetSetupViewModel _jetSetupViewModel;
    };
}
