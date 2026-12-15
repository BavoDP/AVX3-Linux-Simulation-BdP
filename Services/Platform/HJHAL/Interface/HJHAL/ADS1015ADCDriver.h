/// Driver for the I2C-based ADS1015 ADC
///

#pragma once

// Includes
#include "HJHAL/ADCDriver.h"
#include "HJHAL/I2CMasterDriver.h"
#include "HJTypes/Types.h"
#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Collections/StaticMap.h"


// Types

namespace HamJet::Drivers
{
    class ADS1015ADCDriver : public ADCDriver
    {
    public:
        /// ADS1015ADCDriver  Constructor
        ///
        /// @param  i2c               I2C peripheral device driver
        /// @param  i2cAddress        I2C Address of the PCA9655E device
        /// @param  sampleTime        Time interval (in nanoseconds) for the sample time.
        ///                           The same time is used for every channel.
        /// @param  fullScaleVoltage  Full Scale voltage. This sets the gain of the PGA used in the chip and must be one of the supported
        ///                           values of the device (+/-6.144 V; +/-4.096 V; +/-2.048 V; +/-1.024 V; +/-0.512 V; +/-0.256 V).
        ///                           All readings will be relative to this voltage, and note that this Driver only supports unipolar readings
        ///                           (>= 0 V).
        ///
        ADS1015ADCDriver( I2CMasterDriver& i2c, uint16_t i2cAddress, uint32_t sampleTime, HamJet::Types::HJTypes::Voltage fullScaleVoltage );

        /// @see    ADCDriver::Reinitialise() for additional details
        ///
        bool Reinitialise() override;

        /// @see    ADCDriver::Read() for additional details
        ///
        /// @return true for success; false for failure.  In the case false, reading will contain the error code
        ///
        bool Read( uint16_t channel, int32_t& reading ) override;

        /// @see    ADCDriver::Read() for additional details
        /// Start an asynchronous read from a single channel with the ADC Device.
        ///
        bool Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback ) override;

        /// @see    ADCDriver::ReadBurst()
        /// Take multiple singular readings from a single ADC channel with the ADC Device.
        ///
        bool ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count ) override;


        /// Report the maximum Voltage reading capability of the ADC Device.
        /// Corresponds to FSD.
        /// @see    ADCDriver::MaximumVoltage()
        ///
        HamJet::Types::HJTypes::Voltage MaximumVoltage() const override
        {
            return HamJet::Data::Utilities::Convert::TypeTo<HamJet::Types::HJTypes::Voltage>( _FullScaleVoltage );
        }

        /// Report the full-scale voltage of a specified channel.
        /// Same for ALL channels in this driver.
        /// @see    ADCDriver::FullScaleVoltage()
        ///
        HamJet::Types::HJTypes::VoltageBipolarLong FullScaleVoltage( uint_fast16_t channel ) const override
        {
            return channel < _ChannelCapacity ? _FullScaleVoltage
                                              : HamJet::Types::HJTypes::VoltageBipolarLong::Error;
        }


        /// Get the FSD value of this type of ADC.
        /// The ADS1015 is a 12-bit bipolar ADC, however this driver only supports single-ended (non differential) setups.
        /// So the reading is always positive, so it's essentially 11-bit.
        ///
        /// @see    ADCDriver::FSD()
        ///
        uint16_t FSD() const override { return 0x7FF; }

        /// @see    ADCDriverDiagnostics::ChannelDiagnostics()
        ///
        const ADCChannelDiagnostics* ChannelDiagnostics( uint16_t channel ) const override;

    private:
        /// Helper types
        ///
        enum RegisterAddress : uint16_t
        {
            Conversion = 0,
            Config = 1,
            LoThresh = 2,
            HiThresh = 3
        };

        enum ConfigRegisterBitDefinitions : uint16_t
        {
            OS = 0x8000,
            MUX = 0x7000,
            PGA = 0x0E00,
            MODE = 0x0100,
            DR = 0x00E0,
            COMP_MODE = 0x0010,
            COMP_POL = 0x0008,
            COMP_LAT = 0x0004,
            COMP_QUE = 0x0003
        };

        /// Static data
        ///
        typedef HamJet::RTE::Collections::StaticMap<uint32_t, uint8_t> SampleTimeRegisterMap;
        static const SampleTimeRegisterMap _sampleTimeRegisterMap[];

        typedef HamJet::RTE::Collections::StaticMap<uint16_t, uint8_t> FullScaleRangeRegisterMap;
        static const FullScaleRangeRegisterMap _fullScaleRangeRegisterMap[];

        static const uint_fast16_t _ChannelCapacity = 4;
        static const uint_fast8_t _MaxRetryCount = 3;

        static const uint32_t _ConversionTimeHeadroom = 500;

        /// Methods
        ///
        ErrorNo StartConversion( uint16_t channel );
        ErrorNo ReadConversion( uint16_t channel, uint16_t& rawReading );
        int32_t ProcessRawReading( uint16_t rawReading, uint16_t channel, ErrorNo result );
        void OnConversionDelayElapsed();

        /// @see ADCDriverDiagnostics::SetChannelDiagnostics
        ///
        void SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status ) override;

        /// Configuration
        ///
        I2CMasterDriver& _i2cDriver;
        const uint16_t _I2CAddress;
        uint16_t _config;
        const uint32_t _ConversionDelayMicroSeconds;
        // Store this as the 32-bit VoltageBipolarLong as we expect FullScaleVoltage() to get called a LOT more than MaximumVoltage()...
        const HamJet::Types::HJTypes::VoltageBipolarLong _FullScaleVoltage;

        /// State variables
        ///
        uint16_t _channel;
        uint8_t _retryCount;
        bool _conversionInProgress;

        /// Callbacks & timers
        ///
        HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>* _pcallback;
        HamJet::RTE::Patterns::Functor<ADS1015ADCDriver, void> _conversionDelayElapsedCallback;
        HamJet::RTE::Timing::Timer _conversionDelayTimer;

        /// Diagnostics
        ///
        ADCChannelDiagnostics _channelDiagnostics[_ChannelCapacity];
    };
}
// namespace HamJet::Drivers
