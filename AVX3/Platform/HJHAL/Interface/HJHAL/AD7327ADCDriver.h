/// Driver for the SPI-based AD7327 ADC.
///

#pragma once

// Includes
#include "HJHAL/ADCDriver.h"
#include "HJHAL/SPIMasterDriver.h"
#include "HJHAL/GPIODriver.h"


// Types
namespace HamJet::Drivers
{
    class AD7327ADCDriver : public ADCDriver
    {
    public:
        /// AD7327ADCDriver Constructor
        ///
        /// @param  spi                 SPI peripheral device driver
        /// @param  csPort              GPIO Port driver for the IO pin connected to the devices /SS line
        /// @param  csPin               The Chip Select pin channel
        /// @param  fullScaleVoltage    The highest range the device will support. Must be 10 V (with internal 2.5 V reference or
        ///                             12 V (with an external 3 V reference and >= 12 V power). Defaults to 10 V
        ///
        AD7327ADCDriver( SPIMasterDriver& spi, GPIODriver& csPort, uint32_t csPin,
                         HamJet::Types::HJTypes::Voltage fullScaleVoltage = HamJet::Types::HJTypes::Voltage::FromConstant( 10 ) );

        /// @see ADCDriver::Reinitialise() for additional details
        ///
        bool Reinitialise() override;

        /// @see ADCDriver::Read
        ///
        bool Read( uint16_t channel, int32_t& reading ) override;

        /// Not implemented for this driver
        /// @see ADCDriver::ReadBurst
        ///
        bool ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count ) override;

        /// Not implemented for this driver
        /// @see ADCDriver::Read
        ///
        bool Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback ) override;

        /// @see  ADCDriver::ConfigureInput()
        ///
        bool ConfigureInput( uint16_t channel, HamJet::Types::HJTypes::Voltage maxVoltage, bool isBipolar ) override;

        /// Report the maximum Voltage reading capability of the ADC Device.
        /// Not all channels may have this range tho' - for this device each channel can be configured to a specific range.
        /// @see ADCDriver::MaximumVoltage()
        ///
        HamJet::Types::HJTypes::Voltage MaximumVoltage() const override
        {
            if ( _UsingExtendedRanges )
            {
                return HamJet::Types::HJTypes::Voltage::FromConstant( 12 );
            }
            return HamJet::Types::HJTypes::Voltage::FromConstant( 10 );
        }

        /// Report the full-scale voltage of a specified channel.
        /// Channel-dependent for this driver.
        ///
        /// @see ADCDriver::FullScaleVoltage()
        ///
        HamJet::Types::HJTypes::VoltageBipolarLong FullScaleVoltage( uint_fast16_t channel ) const override;

        /// Get the FSD value of this type of ADC.
        /// AD7327 is a 12-bit + sign ADC (i.e. 13-bit signed).
        /// NOTE that some channels of this ADC operate in a *signed* mode, so the *range* is actually the ( FSD * 2 ) + 1.
        /// I.e.    100% = 0x00000FFF => 0x00007FFF, 0% = 0x00000000, -100% = 0xFFFFF000 => 0xFFFF8000.
        /// However, just to be difficult, the unsigned channel (0-10/12 V) operates in a UNIPOLAR mode where:
        ///         100% = 0x00001FFF => 0x00007FFF, 0% = 0x00000000.
        /// Again the *range* is still ( FSD * 2 ) + 1.
        ///
        /// We still report the FSD as the REAL FSD of the device, which is 0xFFF (12 bits).
        /// Some magic code in ADCDriver will take care of the rest...
        ///
        /// @see ADCDriver::FSD()
        ///
        uint16_t FSD() const override { return 0xFFF; }

        /// @see ADCDriver::SignBitPosition()
        ///
        uint8_t SignBitPosition() const override { return 13u; }

        /// Special handling on the unsigned channel where it needs to be denormalised to ( FSD * 2 + 1 )
        ///
        /// @see ADCDriver::DenormaliseADCReading()
        ///
        int32_t DenormaliseADCReading( uint16_t channel, int32_t reading ) const override;

        /// @see ADCDriverDiagnostics::ChannelDiagnostics()
        ///
        const ADCChannelDiagnostics* ChannelDiagnostics( uint16_t channel ) const override;

    private:
        /// This is a BIPOLAR ADC - so the *range* is BaseFSD (i.e. 100% = 00007FFF, -100% = 0xFFFF8000)
        ///
        /// @see ADCDriver::IsBipolar()
        ///
        bool IsBipolar() const final { return true; }

        static const uint_fast16_t _ChannelCapacity = 8;

        /// Create the command to read the value of the given channel from the chip.
        ///
        static uint16_t MakeReadCommand( uint16_t channel, bool useExternalReference, bool usingUnipolarRange );

        enum class RangeRegister : uint8_t
        {
            RR1 = 0x1,
            RR2 = 0x2
        };
        /// Create the command to set up the given range register.
        /// Invalid values will have no effect.
        ///
        static uint16_t MakeRangeRegisterCommand( RangeRegister rangeRegister, const uint8_t ( &channelRanges )[_ChannelCapacity] );

        /// Write a 16 bit command to the chip.
        /// Returns the response and sets the given bool to the result of the operation.
        ///
        uint16_t WriteCommand( uint16_t command, bool& success );

        /// @see ADCDriverDiagnostics::SetChannelDiagnostics
        ///
        void SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status ) override;

        SPIMasterDriver& _SPIDriver;
        GPIODriver& _CSPortDriver;
        const uint32_t _CSPin;
        // If a 3 V reference is applied to the REFIN / OUT pin, the AD7327 can accept a true bipolar +/-12 V analog input.
        // Minimum +/-12 V VDD and VSS supplies are required for the +/-12 V input range.
        // When a 3 V reference is selected, the ranges are +/-12 V, +/-6 V, +/-3 V, and 0 V to +12 V.
        const bool _UsingExtendedRanges;

        uint8_t _channelRanges[_ChannelCapacity];

        /// Diagnostics
        ///
        ADCChannelDiagnostics _channelDiagnostics[_ChannelCapacity];
    };

}
// namespace HamJet::Drivers
