/// Local Availability Manager
///
/// Analogous to the Backup Availability Manager, but much simpler as Local is always available.
/// It requires 2-step activation.
///

#pragma once

//Includes
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    class LocalAvailabilityManager
    {
    public:
        /// @attribute Handler(OnOffButtonEvent, Function)
        ///
        static void HandleOnOffButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// Checks the timer for user confirmation
        ///
        /// @attribute Handler(CommandTick, 500)
        ///
        static void CheckUserConfirmationExpiry();

        /// Indicates whether the Local Control Panel is Active on this Propulsion-Line.
        ///
        static bool RequestingLocal() { return _requestingLocal; }

        /// This is called when something (either the LocalAvailabilityManager or something else, possibly the JetSetup menus)
        /// requires local. This invokes the confirmation dialog so that the user can confirm (or abort) before entering local.
        ///
        static void RequestLocalConfirmation();

    private:
        LocalAvailabilityManager();

        /// Handles navigate select button press
        ///
        static void HandleSelectButtonPress();

        /// Handles escape button press
        ///
        static void HandleEscapeButtonPress();

        static void StopAwaitingConfirmation();

        static void SetRequestingLocal( bool request );

        /// @attribute Trigger(RequestingLocalChanged, Function)
        ///
        static void RequestingLocalChanged();

        // Wait 20 seconds for confirmation of activation
        static constexpr uint32_t _ConfirmationWaitTime = 20000;

        static HamJet::RTE::Timing::ExpiryTimer _awaitingConfirmationTimer;
        static bool _requestingLocal;
    };

}
