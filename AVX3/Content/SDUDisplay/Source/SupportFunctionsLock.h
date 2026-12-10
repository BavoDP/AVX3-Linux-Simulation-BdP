/// Class that manages the locked / unlocked state of the support functions
/// on the SDU that require the PIN code to be entered to use
///

#pragma once

// Includes
#include <stdint.h>
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Timing/ExpiryTimer.h"

// Defines

// Types

namespace AVX3
{
    class SupportFunctionsLock
    {
    public:

        /// Tick the SupportFunctionsLock to check for timer expiry
        ///
        /// @attribute Handler(CommandTick, 500)
        ///
        static void Tick();

        /// Check whether the Support functions are currently Locked,
        /// awaiting a call to Unlock with the correct Passcode
        ///
        static bool IsLocked() { return _locked; }

        /// Attempt to Unlock the Support functions with a given Passcode.
        /// Will return true if the Passcode was correct, false if not.
        ///
        /// FourDigitPin::NotFitted acts as a "master" key that the software can
        /// use to unlock the Support Lock. This is greater than four digits so
        /// can never be entered by a user.
        ///
        static bool Unlock( HamJet::Types::HJTypes::FourDigitPIN passcodeAttempt );

        /// Start the timer to Lock the Support functions.
        /// This timer will only really start once/if the SDU is not Overridden,
        /// to allow for support tools to keep Wifi open indefinitely.
        /// Once the Lock Timer expires, current operations will continue but further
        /// calls to Start or Stop will fail.
        ///
        static void StartLockTimer();

        /// Cancel the Lock timer.
        ///
        static void CancelLockTimer();

    private:
        // The time it takes for the Wifi Access Point to Lock after the timer starts
        // PENDING: Determine actual time.
        // For now: 30 minutes
        static const uint32_t _LockTime = ( 30 * 60 * 1000 );

        static bool _locked;

        // We need to track starting the Lock Timer as a demand, as it might not start
        // immediately depending on Membership and OperatingCondition state
        static bool _startLockTimer;
        static HamJet::RTE::Timing::ExpiryTimer _lockTimer;

    };
}
