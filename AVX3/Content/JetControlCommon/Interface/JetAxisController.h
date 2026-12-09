/// Hydraulic Position Controller.
/// Effectively a "PD Loop" controller that determines what current to drive
/// to a solenoid coil controlling a hydraulic valve in order to achieve the
/// desired position, based on the existing position and how it is changing.
///
/// Imported from bA2 AxisController
///

#pragma once

// Includes
#include <stdint.h>

#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"
#include "HamRTime/Utilities/SlewRateLimiter.h"


// Defines

// Types

namespace AVX3
{
    /// A Position Control Loop that can be used to control hydraulics.
    ///
    class JetAxisController
    {
    public:
        /// Force the use of the constructor that specifies 'dt' and HAL interface.
        JetAxisController() = delete;

        /// Create a new JetAxisController.
        ///
        /// @param dt           Time between calls to Step() in ms
        /// @param plusChannel  Constant-Current Channel for the 'Plus' Coil
        /// @param minusChannel Constant-Current Channel for the 'Minus' Coil
        ///
        explicit JetAxisController( uint_fast8_t dt, HamJet::Drivers::HWMap::ConstantCurrentChannel plusChannel,
                                                     HamJet::Drivers::HWMap::ConstantCurrentChannel minusChannel );

        // Control Functions
        void Start() { _running = true; };
        void Stop() { _running = false; };
        bool IsRunning() const { return _running; };

        /// Step along the position controller. This will calculate the required solenoid drive current from the position error (unless the drive
        /// current is being overridden).
        /// Call periodically with 'dt' ms interval.
        /// Behaviour with OOR 'sp' or 'pv' values results in '0' current drive (unless overridden).
        ///
        /// @param sp           "Set-Point" - desired position of the plant
        /// @param pv           "Process-Variable" - current position of the plant
        /// @param dummyStep    'true' to calculate everything, but bypass actually writing drive currents to the Constant Current device
        ///
        void Step( HamJet::Types::HJTypes::Position sp, HamJet::Types::HJTypes::Position pv, bool dummyStep =false );

        /// Override the drive current to be applied to the solenoids. Will be applied at the next 'Step' and may (or may not) be slew-rate limited.
        /// The current will remain overridden until an `Override()` function is called with "Not Fitted" - at which point current determination
        /// will be returned to the position controller.
        /// NOTE that when turning the Override OFF current changes will ALWAYS be slew-rate limited when the position controller kicks back in.
        ///
        /// @param driveCurrent     Absolute current to set. Use "Not Fitted" or otherwise out-of-range to return control to the position controller.
        /// @param slewRateLimited  True to apply the standard slew-rate Limiting / False to bypass it.
        ///
        void Override( HamJet::Types::HJTypes::CurrentBipolar driveCurrent, bool slewRateLimited );

        /// Override the drive current to be applied to the solenoids. Will be applied at the next 'Step' and is ALWAYS slew-rate limited.
        /// The current will remain overridden until an `Override()` function is called with "Not Fitted" - at which point current determination
        /// will be returned to the position controller.
        /// NOTE that when turning the Override OFF current changes will ALWAYS be slew-rate limited when the position controller kicks back in.
        ///
        /// @param driveCurrent     Current to set as a %age of the available range (from the applicable Ideadband to Imax). Zero = 0 A.
        ///                         Use "Not Fitted" or otherwise out-of-range to return control to the position controller.
        ///
        void Override( HamJet::Types::HJTypes::PercentageShortBipolar driveCurrent );

        /// Read the current that is currently being driven on the Constant Current Outputs.
        /// NOTE that the response is Bipolar.
        ///
        /// @return     Value currently being driven
        ///
        HamJet::Types::HJTypes::CurrentBipolar DriveCurrent() const
        {
            return HamJet::Types::HJTypes::CurrentBipolar( static_cast<HamJet::Types::HJTypes::CurrentBipolar::BaseT>( _driveLimiter.Value() ) );
        }


        // Settings

        /// Sets the polarity of the Solenoid Drive
        void SetSolenoidPolarityInversion( HamJet::Types::HJTypes::Discrete solenoidPolarityInversion )
        {
            _solenoidPolarityInversion = solenoidPolarityInversion;
        }
        HamJet::Types::HJTypes::Discrete SolenoidPolarityInversion() { return _solenoidPolarityInversion; }

        /// Maximum current demand allowed by the controller
        HamJet::Types::HJTypes::Current Imax;
        /// Dead-band eliminator threshold. Currents above this get the dead-band added on.
        HamJet::Types::HJTypes::Current Ithreshold;
        /// Dead-band eliminator level for 'Plus' Coil. All drives have this minimum current added onto them.
        HamJet::Types::HJTypes::Current PlusIdeadband;
        /// Dead-band eliminator level for 'Minus' Coil. All drives have this minimum current added onto them.
        HamJet::Types::HJTypes::Current MinusIdeadband;
        /// Maximum Slew-Rate of solenoid drive current - "Current per dt Step"
        /// NOTE: Slew Limit may validly be 'Not Fitted' (which effectively means "not limited")
        HamJet::Types::HJTypes::Current IslewLimit;

        /// Position controller PID loop Proportional gain
        HamJet::Types::HJTypes::Gain Kp;
        /// Position controller PID loop Derivative gain
        HamJet::Types::HJTypes::Gain Kd;
        /// Derivative filter level. Normally 5 to 100 with lower values giving more filtering but a higher delay.
        /// This doesn't strictly need to be uint64 - uint32 would be OK.
        /// But it avoids lots of casting in the arithmetic to avoid overflow.
        uint64_t N;

    private:
        // Solenoid current Drive channels. Set at construction.
        // May be 'ChannelNone' for use by Unit Tests.
        const HamJet::Drivers::HWMap::ConstantCurrentChannel _plusChannel;
        const HamJet::Drivers::HWMap::ConstantCurrentChannel _minusChannel;

        /// Time between calls to Step() in ms. Set at construction.
        const uint8_t _dt;

        bool _running;

        /// Solenoid Drive Inversion
        HamJet::Types::HJTypes::Discrete _solenoidPolarityInversion;

        /// Externally controlled value of the Drive Current when bypassing the Position Controller.
        /// Used for Jet Set-up and Open-Loop Pulse Control.
        HamJet::Types::HJTypes::CurrentBipolar _driveOverride;

        /// We track drive current as a signed 32-bit value to avoid any overflow
        HamJet::RTE::Utilities::SlewRateLimiter<int32_t> _driveLimiter;

        /// The state variable for the error derivative filter
        int64_t _x;

    };

}
// namespace AVX3


// Global data

// Macros

// Functions
