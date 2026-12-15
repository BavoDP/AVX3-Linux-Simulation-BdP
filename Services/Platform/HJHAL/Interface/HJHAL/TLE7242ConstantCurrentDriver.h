/// Driver for the SPI base TLE7242 Solenoid Driver IC.
/// It masquerades as a ConstantCurrentDriver.
///
///
#pragma once

// Includes
#include "HJHAL/ConstantCurrentDriver.h"
#include "HJHAL/SPIMasterDriver.h"
#include "HJHAL/GPIODriver.h"

// Types
namespace HamJet::Drivers
{
    class TLE7242ConstantCurrentDriver : public ConstantCurrentDriver
    {
    public:

        // PENDING: TODO!!!  Could actually work in 16 or 32 bit
        /// Create a TLE7242 Constant Current IC Driver that uses an SPI device.
        /// Note that the SPI driver must be configured for
        /// datalength = 8, and
        /// clockmode = 0 or 3
        ///
        /// @param  spi                 SPI peripheral device driver
        /// @param  csPort              GPIO Port driver for the IO pin
        ///                             connected to the devices CS# line
        /// @param  csPin               The Chip Select pin number
        /// @param  enPort              GPIO Port driver for the IO pin
        ///                             connected to the devices ENABLE line
        /// @param  enPin               The Enable pin number
        /// @param  rstPort             GPIO Port driver for the IO pin
        ///                             connected to the devices RESET# line
        /// @param  rstPin              The Reset pin number
        /// @param  syncPort            GPIO Port driver for the IO pin
        ///                             connected to the devices PHASE_SYNC line
        /// @param  syncPin             The PHASE_SYNC pin number
        ///
        /// @param  rSense              The sense resistor value used on all
        ///                             channels in mOhm (e.g. 100 = 0R1)
        ///
        /// @param  clk                 The clock frequency in Hz
        ///
        TLE7242ConstantCurrentDriver( SPIMasterDriver& spi,
                                      GPIODriver& csPort, uint32_t csPin,
                                      GPIODriver& enPort, uint32_t enPin,
                                      GPIODriver& rstPort, uint32_t rstPin,
                                      GPIODriver& syncPort, uint32_t syncPin,
                                      uint32_t rSense,
                                      uint32_t clk );

        /// @see ConstantCurrentDriver::ConfigureChannel
        ///
        ErrorNo ConfigureChannel( uint16_t channel, const ChannelConfig* pconfig ) override;

        /// @see ConstantCurrentDriver::SetCurrentDemand
        ///
        ErrorNo SetCurrentDemand( uint16_t channel, uint16_t milliAmps ) override;

        /// @see ConstantCurrentDriver::SetDitherEnabled
        /// NOTE: Need to call SetCurrentDemand after changing dithering to apply changes to IC
        ///
        void SetDitherEnabled( uint16_t channel, bool enable ) override;

        /// @see ConstantCurrentDriver::SetDitherAmplitude
        /// NOTE: Need to call SetCurrentDemand after changing dithering to apply changes to IC
        ///
        void SetDitherAmplitude( uint16_t channel, uint16_t peakToPeakMilliAmps ) override;

        /// @see ConstantCurrentDriver::GetChannelProperty
        ///
        ErrorNo GetChannelProperty( uint16_t channel, ChannelProperty property, uint16_t& out ) override;

        /// Re-initialise the device.
        /// This is exposed as it is necessary to re-initialise the TLE7242 chip after the MUX changes channels
        ///
        ErrorNo Reinitialise() override;

    private:
        /// Each TLE7242 has four driver output channels
        static const uint16_t _NumChannels = 4;

        // Fixed Delays
        /// Delay needed to hold the device in reset long enough for registers to reset.
        /// This does not seem to be specified in the Datasheet - Found by trial and error that 2 ms min is required.
        /// PENDING: For ticket #5678 this delay is being increased as a possible solution for the issue.
        static const uint16_t ResetDelay_us = 3000;
        // Need a delay after the device has come out of reset & been enabled, before initialising the device
        /// This does not seem to be specified in the Datasheet - Found by trial and error that 2 ms min is required.
        static const uint16_t ReInitialiseDelay_us = 2500;
        /// Experience has shown us a delay is required between initializing and PHASE_SYNC'ing.
        /// Not defined in the Datasheet - Experience has taught us 250 is too small and 500 works
        static const uint16_t SYNCDelay_us = 500;
        /// Not defined in the Datasheet - PHASE_SYNC is supposed to be rising-edge triggered, and 10 us seems to work just fine
        static const uint16_t SYNCPulseWidth_us = 10;
        /// Need to make sure chip is deselected long enough between messages.
        /// Minimum of 450 ns (Refer Datasheet 5.6.3 and 5.6.14).
        static const uint16_t CSDelay_us = 1;

        /// Fixed Phase for each channel (in degrees 0-359)
        static const uint16_t _ChannelPhase[_NumChannels];
        /// Default Channel Configuration
        static const ChannelConfig _DefaultChannelConfig;

        /// Minimum current in mA
        static constexpr uint16_t _MinCurrent = 0;
        /// Maximum current in mA
        /// Calculated according to Rsense
        uint16_t _maxCurrent;
        /// Channel frequency range from datasheet is 50-4000 Hz (DS 4.2.6)
        static constexpr uint16_t _MinPWMFrequency = 50;
        static constexpr uint16_t _MaxPWMFrequency = 4000;

        ChannelConfig _channelConfig[_NumChannels];

        struct TLE7242ChannelRuntime
        {
            uint16_t DitherAmplitude;
            uint16_t DitherSteps;
            bool DitherEnabled;
        };
        TLE7242ChannelRuntime _channelRuntime[_NumChannels];

        SPIMasterDriver& _spiDriver;
        GPIODriver& _csPortDriver;
        const uint32_t _CSPin;
        GPIODriver& _enPortDriver;
        const uint32_t _ENPin;
        GPIODriver& _rstPortDriver;
        const uint32_t _RSTPin;
        GPIODriver& _syncPortDriver;
        const uint32_t _SYNCPin;

        // Sense resistor value in mOhms (100 = 0R1) - Assumes same Rsense on all channels
        const uint16_t _Rsense;
        const uint32_t _Fclk;

        void ResetTLE7242();
        ErrorNo InitialiseTLE7242();
        ErrorNo InitialiseChannel( uint16_t channel );

        ErrorNo ReadChannelCurrent( uint16_t channel, uint16_t& readI );

        uint32_t CreateMessageHeader( uint32_t rw, uint32_t msgId, uint32_t channel ) const;
        bool SPIWriteReadTLE7242( uint32_t message, uint32_t* presponse = nullptr ) const;

        uint16_t SetpointCurrentConversion( uint16_t Ispma, uint16_t rsense ) const;
        uint16_t DitherAmplitudeConversion( uint16_t peakToPeakMilliAmps, uint16_t rsense, uint16_t ditherSteps ) const;
        uint16_t ReadCurrentConversion( uint32_t readCurrent ) const;

        uint16_t PWMDivFromFrequency( uint16_t frequency ) const;
        uint16_t PhaseSyncOffsetFromDegrees( uint16_t phase ) const;
        uint16_t DitherStepsFromFrequency( uint16_t ditherFrequency, uint16_t pwmFrequency ) const;
    };

}
// namespace HamJet::Drivers
