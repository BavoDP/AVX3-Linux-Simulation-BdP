/// Driver for the I2C-based ISL28023 output monitor
/// It masquerades as an ADC Driver.
///

#pragma once

// Includes
#include "HJHAL/ADCDriver.h"
#include "HJHAL/I2CMasterDriver.h"
#include "HJHAL/GPIODriver.h"
#include "HamRTime/Collections/StaticMap.h"


// Types

namespace HamJet::Drivers
{
    class ISL28023ADCDriver : public ADCDriver
    {
    public:
        // The ADC channels provided by an ISL28023 chip
        enum class Channel : uint16_t
        {
            READ_VBUS = 0,          // 16-bit unsigned value; 1mV / bit
            READ_VSENSE = 1,        // 16-bit signed value; scaled to 1 uV / bit
            READ_VBUS_AUX = 2,      // 16-bit unsigned value; scaled to 1 mV / bit
            READ_VSENSE_AUX = 3,    // 16-bit signed value; scaled to 1 uV / bit
            READ_TEMP = 4,          // 16-bit signed value; scaled to 0.1 degrees C / bit
            Count
        };

        // The alert GPIO output pins provided by an ISL28023 chip
        enum Alert : uint16_t
        {
            None = 0,
            OutputEnable = 1 << 0,
            ActiveLow = 1 << 1,
            ActiveHigh = 1 << 2,
            OverVoltage = 1 << 3,
            OverTemp = 1 << 4,
            UnderVoltage = 1 << 5,
            OVOTPassThrough = 1 << 6,
            UVPassThrough = 1 << 7,
        };

        enum AlertFilterTime : uint8_t
        {
            FilterTime0us = 0,
            FilterTime2us = 1,
            FilterTime4us = 2,
            FilterTime8us = 3,
        };

        enum VbusThresholdRange60V : uint8_t
        {
            VBUS_48V = 0,
            VBUS_24V = 1,
            VBUS_12V = 2,
            VBUS_5V = 3,
            VBUS_3V3 = 4,
            VBUS_2V5 = 5,
        };

        /// ISL28023ADCDriver Constructor
        /// NOTE: Have not set this up for configuration of all the threshold detection
        /// that is available i.e current threshold is not implemented
        ///
        /// @param  i2c             I2C peripheral device driver
        /// @param  i2cAddress      I2C Address of the ISL2802 device
        /// @param  alert1Config    Configuration of alert1 output
        /// @param  alert2Config    Configuration of alert2 output
        /// @param  selectOverTemp    Selection of Over voltage or OverTemp alert, false select Over Voltage
        /// @param  voltageRange    Configuration of voltage range
        /// @param  overThresholdPercent    Configuration of over voltage/temp threshold 0-125%
        /// @param  underVThresholdPercent    Configuration of under voltage threshold 0-100%
        /// @param  overVoltageFilterTime    over voltage filter time
        /// @param  underVoltageFilterTime    under voltage filter time
        ///
        ISL28023ADCDriver( I2CMasterDriver& i2c, uint16_t i2cAddress, Alert alert1Config, Alert alert2Config,
                           bool selectOverTemp = false, VbusThresholdRange60V voltageRange = VbusThresholdRange60V::VBUS_48V,
                           uint8_t overThresholdPercent = 125, uint8_t underVThresholdPercent = 0,
                           AlertFilterTime overVoltageFilterTime = AlertFilterTime::FilterTime0us,
                           AlertFilterTime underVoltageFilterTime = AlertFilterTime::FilterTime0us );

        /// @see    ADCDriver::Reinitialise() for additional details
        ///
        bool Reinitialise() override;

        /// @see    ADCDriver::Read() for additional details
        ///
        /// @return true for success; false for failure.  In the case false, reading will contain the error code
        ///     ErrorDefaulted - chip is communicating, but due to power failure, a conversion is not yet available.
        ///                      retry read after 2.048 ms.
        ///     ErrorDevice - unable to communicate with chip (either chip is defective or it is not being powered)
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
        /// We can actually go above this to the full 65.535 V - but 65.5 V should be enough for anybody...
        /// Not all channels have this range tho' - for this device the range is specific to the channel.
        /// @see    ADCDriver::MaximumVoltage()
        ///
        HamJet::Types::HJTypes::Voltage MaximumVoltage() const override
        {
            return HamJet::Types::HJTypes::Voltage::Maximum;
        }

        /// Report the full-scale voltage of a specified channel.
        /// For this device the range is specific to the channel.
        /// @see    ADCDriver::FullScaleVoltage()
        ///
        HamJet::Types::HJTypes::VoltageBipolarLong FullScaleVoltage( uint_fast16_t channel ) const override;


        /// Get the FSD value of this type of ADC.
        /// ISL28023 is a 16-bit ADC.
        /// @see    ADCDriver::FSD()
        ///
        uint16_t FSD() const override { return 0xFFFF; }

        /// Note that this only applies when the channel is in signed mode.
        /// When in unsigned mode, the raw reading is unsigned 16-bit.
        /// @see ADCDriver::SignBitPosition()
        ///
        uint8_t SignBitPosition() const override { return 16u; }

        /// @see ADCDriverDiagnostics::ChannelDiagnostics()
        ///
        const ADCChannelDiagnostics* ChannelDiagnostics( uint16_t channel ) const override;

    protected:
        /// 'IsBipolar()' will essentially have no effect as this is natively a 16-bit ADC - but it is correct(ish) to call it a Bipolar ADC...
        bool IsBipolar() const override { return true; }

    private:
        /// Initialise the device. This is necessary on initial power-up and
        /// if the output that the chip is monitoring is temporarily shorted
        /// which will cause the chip to reset.
        ///

        void ReadConfig( uint8_t* pdata, uint32_t dataLength );
        void ReadFinished( uint8_t* pdata, uint32_t dataLength );
        void WriteConfigureExternalClockRegister( bool success );
        void WriteForceFeedthroughAlertRegister( bool success );
        void WriteOverVoltageThresholdRegister( bool success );
        void WriteUnderVoltageThresholdRegister( bool success );
        void WriteConfigureInterruptsRegister( bool success );
        void WriteAlertMaskRegister( bool success );
        void WriteAlert2MaskRegister( bool success );
        void WriteConfigFinished( bool success );

        I2CMasterDriver& _i2cDriver;
        uint16_t _I2CAddress;

        // Maps channels to the ISL28023 Registers and info about how to read the channel
        struct RegisterInfo
        {
            uint8_t RegisterIndex;
            bool IsSigned;
            uint8_t ScalingMultiplier;
            uint8_t ScalingDivisor;
            HamJet::Types::HJTypes::VoltageBipolarLong FullScaleV;
        };

        using RegisterAddressMap = HamJet::RTE::Collections::StaticMap<Channel, RegisterInfo>;
        static const RegisterAddressMap RegisterMap[];

        static const uint8_t _MaxRetryCount = 3;
        uint8_t _retryCount;

        static const uint16_t _OverVoltageFullScaleMax = 125;
        static const uint16_t _UnderVoltageFullScaleMax = 100;
        static const uint16_t _VoltageFullScaleFactor = 0x3F;

        // cached register values for periodic re-init
        uint8_t _dpmModeConfigRegister;
        uint8_t _externalclockConfigRegister;
        uint8_t _forceFeedthroughAlertRegister;
        uint8_t _overVoltageThresholdRegister[2];
        uint8_t _underVoltageThresholdRegister;
        uint8_t _interruptConfigRegister[2];
        uint8_t _alertStatusVoltageRegister;
        uint8_t _alert2StatusVoltageRegister;

        uint16_t _channel;
        HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>* _pcallback;

        HamJet::RTE::Patterns::Functor<ISL28023ADCDriver, void, uint8_t*, uint32_t> _readConfigCallback;
        HamJet::RTE::Patterns::Functor<ISL28023ADCDriver, void, uint8_t*, uint32_t> _readFinishedCallback;
        HamJet::RTE::Patterns::Functor<ISL28023ADCDriver, void, bool> _writeConfigureExternalClockRegister;
        HamJet::RTE::Patterns::Functor<ISL28023ADCDriver, void, bool> _writeForceFeedthroughAlertRegister;
        HamJet::RTE::Patterns::Functor<ISL28023ADCDriver, void, bool> _writeOverVoltageThresholdRegister;
        HamJet::RTE::Patterns::Functor<ISL28023ADCDriver, void, bool> _writeUnderVoltageThresholdRegister;
        HamJet::RTE::Patterns::Functor<ISL28023ADCDriver, void, bool> _writeConfigureInterruptsRegister;
        HamJet::RTE::Patterns::Functor<ISL28023ADCDriver, void, bool> _writeAlertMaskRegister;
        HamJet::RTE::Patterns::Functor<ISL28023ADCDriver, void, bool> _writeAlert2MaskRegister;
        HamJet::RTE::Patterns::Functor<ISL28023ADCDriver, void, bool> _writeConfigFinishedCallback;

        ADCChannelDiagnostics _channelDiagnostics[(uint32_t)Channel::Count];
    };

}
// namespace HamJet::Drivers
