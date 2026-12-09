/// Class to manage the Lamp Test Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "LampTestViewModel.h"
#include "LampTester.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "NMEA2000Comms/Commander.h"
#include "AVX3Protocol/Protocol.h"

// Defines

// Types

namespace AVX3
{
    class LampTestScreen : public MenuScreen
    {
    public:
        /// Construct the LampTestScreen
        ///
        LampTestScreen();

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Call to cancel any running test. Returns true if a test was canceled.
        /// Is only public so that MainAreaManager can cancel the test when a user navigates away from the screen.
        ///
        bool CancelRunningTest();

        void SetLampTestIsAvailable( bool value );

    private:
        static const bool _Trace = true;

        /// Start a Lamp Test for the specified duration (in Seconds).
        /// This triggers a command to the Node's Leader.
        /// Use a value of '0' to cancel any running Test.
        ///
        bool StartTest( uint_fast8_t seconds );

        /// @see MenuScreen::HandleNavUp()
        ///
        void HandleNavUp() override;

        /// @see MenuScreen::HandleNavSelect()
        ///
        void HandleNavSelect() override;

        /// @see MenuScreen::HandleNavDown()
        ///
        void HandleNavDown() override;

        LampTestViewModel _lampTestViewModel;

        LampTester::Duration _lampTestDuration;
        bool _lampTestIsAvailable;
        HamJet::RTE::Timing::ExpiryTimer _lampTestTimer;

        HamJet::Comms::NMEA2000::Commander _commander;
        HamJet::Protocols::AVX3Protocol::LampTestParameterPairs _lampTestFields;

    };
}
