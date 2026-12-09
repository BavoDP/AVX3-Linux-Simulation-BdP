/// A class to periodically report the Vessel Status
///

#pragma once

// Includes

// Defines

// Types
namespace AVX3
{
    class VesselStatusReporter
    {
    public:
        /// Sends the Vessel Status regularly at the default rate.
        /// PENDING: This currently changes very rarely and response
        /// is not time critical, so this could be sent at an even
        /// slower rate (such as 0.1Hz) and change detection added.
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick() { SendVesselStatus(); }

        /// Get whether Registration is Required.
        /// Lags the actual detection mechanism until the Vessel Status has been
        /// sent at least once, so that it is broadcast to handlers before the
        /// fault triggers the reminder.
        ///
        static bool RegistrationIsRequired();

    private:
        static void SendVesselStatus();

        static bool _registrationIsRequired;
    };
}
