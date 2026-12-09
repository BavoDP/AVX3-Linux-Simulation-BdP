/// Base class definition for ConstantCurrent Driver.
///
///

#pragma once

// Includes
#include "HamRTime/ErrorNo.h"

#include <stdint.h>


// Types

namespace HamJet::Drivers
{
    /// Generic driver interface for devices providing a constant current.
    /// The actual implementation is made available elsewhere.
    ///
    class ConstantCurrentDriver
    {
    public:

        enum class ChannelProperty
        {
            /// Get the actual measured current.
            MeasuredCurrent,
            /// Get the minimum current that can be set.
            MinimumCurrent,
            /// Get the maximum current that can be set.
            MaximumCurrent,
            /// Get state of dither enabled
            DitherEnabled,
            /// Get dither amplitude
            DitherAmplitude
        };

        struct ChannelConfig
        {
            uint16_t Kp;
            uint16_t Ki;
            uint16_t PWMFrequency;
            uint16_t DitherFrequency;
        };

        /// Initialise error status
        ConstantCurrentDriver() :
            _status( ErrorOK )
        { }

        /// Configure a specific channel
        ///
        /// @param  channel     ConstantCurrent channel to configure
        /// @param  pconfig     Pointer to channel configuration values - if nullptr, this will
        ///                     revert the channel to its default configuration
        ///
        /// @return             ErrorOK if the config was successfully set, otherwise an error code.
        ///
        virtual ErrorNo ConfigureChannel( uint16_t channel, const ChannelConfig* pconfig ) = 0;

        /// Set the current demand on a specific channel
        ///
        /// @param  channel     ConstantCurrent channel to set demand on
        /// @param  milliAmps   Current demand in mA
        ///
        /// @return             ErrorOK if the Current was successfully set, otherwise an error code.
        ///
        virtual ErrorNo SetCurrentDemand( uint16_t channel, uint16_t milliAmps ) = 0;

        /// Enable/Disable current dithering
        ///
        /// @param  channel     The Channel to set dithering on
        /// @param  enable      True to enable dithering, false to disable
        ///
        virtual void SetDitherEnabled( uint16_t channel, bool enable ) = 0;

        /// Set the dither amplitude for a channel
        ///
        /// @param  channel             The Channel to configure dithering on
        /// @param  peakToPeakMilliAmps Peak to peak dither amplitude in mA
        ///
        virtual void SetDitherAmplitude( uint16_t channel, uint16_t peakToPeakMilliAmps ) = 0;

        /// Get a property of a channel
        ///
        /// @param  channel     The Channel to get info about
        /// @param  property    Type of property to retrieve - e.g. current value
        /// @param  out         On successful completion will contain the value
        ///                     for the type of property requested (e.g. current in mA)
        ///
        /// @return             ErrorOK if the property was successfully received, otherwise an error code.
        ///
        virtual ErrorNo GetChannelProperty( uint16_t channel, ChannelProperty property, uint16_t& out ) = 0;

        /// Reinitialise the device. This is necessary as it is necessary to
        /// re-initialise some constant current devices after the MUX changes channels.
        ///
        virtual ErrorNo Reinitialise() { return ErrorOK; };

        /// The high level status of this driver. Used to report initialisation and run-time errors.
        ///
        virtual ErrorNo Status() const { return _status; }

    protected:
        ErrorNo _status;
    };

}
// namespace HamJet::Drivers
