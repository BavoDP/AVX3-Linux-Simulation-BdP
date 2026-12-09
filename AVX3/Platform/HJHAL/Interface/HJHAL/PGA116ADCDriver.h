/// Driver for the SPI-based PGA116 mux'ed Programmable Gain Amplifier.
/// It masquerades as an ADC Driver.
///

#pragma once

// Includes
#include "HJHAL/ADCDriver.h"
#include "HJHAL/SPIMasterDriver.h"
#include "HJHAL/GPIODriver.h"

#include "HJHAL/HAL.h"


// Types

namespace HamJet::Drivers
{
    class PGA116ADCDriver : public ADCDriver
    {
    public:
        /// Initialises the driver
        PGA116ADCDriver( SPIMasterDriver& spi, GPIODriver& csPort, uint32_t csPin, ADCDriver& voutADCDriver, uint16_t voutChannel );

        /// @see ADCDriver::Reinitialise() for additional details
        ///
        bool Reinitialise() override;

        /// Read a Channel with a specified Gain value
        /// The HAL 'channel' indicates a Gain + Channel Number combo (see 'MakeChannel()')
        /// We have 10 Channels with 8 different Gains - so a combination of 80 "Channel IDs"
        ///
        /// @see ADCDriver::Read
        ///
        bool Read( uint16_t channel, int32_t& reading ) override;

        /// @see ADCDriver::ReadBurst
        ///
        bool ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count ) override;

        /// @see ADCDriver::Read
        ///
        bool Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback ) override;


        /// Report the maximum Voltage reading capability of the ADC Device.
        /// @see ADCDriver::MaximumVoltage
        ///
        HamJet::Types::HJTypes::Voltage MaximumVoltage() const override { return _voutADCDriver.MaximumVoltage(); }

        /// Report the full-scale voltage of a specified channel.
        /// For this driver we have to factor in the channel Gain.
        /// @see ADCDriver::FullScaleVoltage()
        ///
        HamJet::Types::HJTypes::VoltageBipolarLong FullScaleVoltage( uint_fast16_t channel ) const override;


        /// Get the FSD value of this type of ADC.
        /// @see ADCDriver::FSD()
        ///
        uint16_t FSD() const override { return _voutADCDriver.FSD(); }

        /// Translate an ADC Channel + a Gain into a complete HAL "Channel ID" suitable for passing into Read()
        /// The HAL 'channel' indicates a Gain + Channel Number combo
        /// We have 10 Channels with 8 different Gains - so a combination of 80 "Channel IDs"
        ///
        static HamJet::Drivers::HWMap::ADCChannel MakeChannel( HamJet::Drivers::HWMap::ADCChannel adcChannel,
                                                               HamJet::Types::HJTypes::Gain gain );

        /// @see ADCDriverDiagnostics::ChannelDiagnostics
        const ADCChannelDiagnostics* ChannelDiagnostics( uint16_t channel ) const override;

    private:
        enum Gain : uint16_t
        {
            X1 = 0,
            X2 = 1,
            X4 = 2,
            X8 = 3,
            X16 = 4,
            X32 = 5,
            X64 = 6,
            X128 = 7,
        };

        static constexpr uint_fast16_t _ChannelCapacity = 10;

        /// Create the Command to set the chip to a given Channel + Gain combo.
        static uint16_t MakeWriteCommand( uint16_t channel );

        /// Attempt to set the chip to a given Channel + Gain combo.
        bool SelectChannel( uint16_t channel );

        /// Write a 16 bit Command to the chip.
        bool SendCommand( uint16_t command );

        /// Get a 16 bit Response from the chip.
        bool ReadResponse( uint16_t& response );

        /// @see ADCDriverDiagnostics::SetChannelDiagnostics
        ///
        void SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status ) override;

        SPIMasterDriver& _spiDriver;
        GPIODriver& _csPortDriver;
        uint32_t _csPin;
        ADCDriver& _voutADCDriver;
        uint16_t _voutChannel;

        // Don't store Diagnostics for EVERY combination of Channel + Gain - only one for each of the Mux Input Channels.
        // NOTE that these automagically default to an Invalid value (@see ADCChannelDiagnostics).
        ADCChannelDiagnostics _channelDiagnostics[_ChannelCapacity];
    };

}
// namespace HamJet::Drivers
