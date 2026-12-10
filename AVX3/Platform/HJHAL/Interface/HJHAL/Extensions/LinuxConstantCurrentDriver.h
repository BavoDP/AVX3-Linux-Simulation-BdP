/// Linux implementation of a ConstantCurrent Driver.
///

#pragma once

// Includes
#include "HJHAL/ConstantCurrentDriver.h"
#include "HJHAL/Extensions/LinuxConstantCurrentDataHandler.h"

#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Patterns/Functor.h"

#include <stdint.h>

// Defines

// Types

/// LinuxConstantCurent device driver. Uses a LinuxConstantCurrentDataHandler to send pipe messages with the demand.
/// In reality the ConstantCurrent device will probably be connected by SPI,
/// but for Linux just define a ConstantCurrentMessage IPC message type
///
namespace HamJet::Drivers
{
    class LinuxConstantCurrentDriver : public ConstantCurrentDriver
    {
    public:
        /// Constructor
        ///
        /// @param  name             Device Name (used for identification on console only). Max length 50.
        /// @param  port             The Port number that this ConstantCurrent device is connected on
        /// @param  dataHandler      ConstantCurrent data handler that serves this Driver
        ///
        LinuxConstantCurrentDriver( const char* name, uint16_t port, LinuxConstantCurrentDataHandler& dataHandler );

        /// Configure a specific channel
        ///
        /// Not required in this Driver - always returns 'ErrorOK'
        ///
        ErrorNo ConfigureChannel( uint16_t channel, const ChannelConfig* config ) override { return ErrorOK; }

        /// Set the current demand
        ///
        /// @param  channel         ConstantCurrent channel to set demand on
        /// @param  milliAmps       Current demand in mA
        ///
        /// @return                 ErrorOK if the Current was successfully set, otherwise an error code.
        ///
        ErrorNo SetCurrentDemand( uint16_t channel, uint16_t milliAmps ) override;

        /// Enable/Disable current dithering
        ///
        /// @param  channel         The Channel to set dithering on
        /// @param  enable          True to enable dithering, false to disable
        ///
        void SetDitherEnabled( uint16_t channel, bool enable ) override;

        /// Set the dither amplitude for a channel
        ///
        /// @param  channel         The Channel to configure dithering on
        /// @param  peakToPeakMilliAmps   Peak to peak dither amplitude in mA
        ///
        void SetDitherAmplitude( uint16_t channel, uint16_t peakToPeakMilliAmps ) override;

        /// @see ConstantCurrentDriver::GetChannelProperty
        ///
        ErrorNo GetChannelProperty( uint16_t channel, ChannelProperty property, uint16_t& out ) override;

    private:
        static constexpr bool _Trace = false;

        // Support four driver output channels
        static const uint8_t _NumChannels = 4;

        /// Maximum current in mA
        static const uint16_t _MaxCurrent = 3000;
        /// Minimum current in mA
        static const uint16_t _MinCurrent = 0;

        void DisplayDemand();

        struct
        {
            uint16_t CurrentDemand;
            bool DitherEnabled;
            uint16_t DitherAmplitude;
        } _demands[_NumChannels];

        HamJet::RTE::Patterns::Functor<LinuxConstantCurrentDriver, void> _callback;
        HamJet::RTE::Timing::Timer _timer;

        // Interval in ms between  displaying demand (write to terminal)
        // Currently 5 s
        const int _displayInterval = 5000;
        char* _name;

        uint16_t _port;
        LinuxConstantCurrentDataHandler& _dataHandler;
    };

}
// namespace HamJet::Drivers
