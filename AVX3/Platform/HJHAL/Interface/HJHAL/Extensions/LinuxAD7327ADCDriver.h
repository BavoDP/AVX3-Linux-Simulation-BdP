/// Linux implementation of the AD7327 ADC Driver.
/// Required so that we can change Channel ranges and report Voltages correctly.
///

#pragma once

// Includes
#include "LinuxADCDriver.h"


// Types

namespace HamJet::Drivers
{
    /// Linux implementation of AD7327 ADC Driver.
    /// Required so that we can change Channel ranges and report Voltages correctly.
    ///
    class LinuxAD7327ADCDriver : public LinuxADCDriver
    {
    public:
        LinuxAD7327ADCDriver( uint16_t port, ILinuxADCDataHandler& dataHandler,
                              HamJet::Types::HJTypes::Voltage fullScaleVoltage = HamJet::Types::HJTypes::Voltage::FromConstant( 10 ) );


        /// @see  ADCDriver::ConfigureInput()
        ///
        bool ConfigureInput( uint16_t channel, HamJet::Types::HJTypes::Voltage maxVoltage, bool isBipolar ) override;

        /// Report the full-scale voltage of a specified channel.
        /// THIS is where the magic happens!
        ///
        /// @see ADCDriver::FullScaleVoltage()
        HamJet::Types::HJTypes::VoltageBipolarLong FullScaleVoltage( uint_fast16_t channel ) const override;


        /// Get the FSD value of this type of ADC. Used for scaling different ADC resolutions to the resolution used by the application.
        /// This particular ADC is Bipolar so goes from -32768 (0xFFFF8000) to +32767 (0x00007FFF)
        ///
        uint16_t FSD() const override { return BaseFSD / 2; }

        /// Signed 16-bit ADC reading
        ///
        uint8_t SignBitPosition() const override { return 16u; }

    protected:
        /// This is a BIPOLAR ADC - so the *range* is BaseFSD (i.e. 100% = 00007FFF, -100% = 0xFFFF8000)
        ///
        /// @see ADCDriver::IsBipolar()
        ///
        bool IsBipolar() const final { return true; }

    private:
        static const uint_fast16_t _ChannelCapacity = 8;

        const bool _UsingExtendedRanges;
        HamJet::Types::HJTypes::VoltageBipolarLong _channelRanges[_ChannelCapacity];

    };

}
// namespace HamJet::Drivers
