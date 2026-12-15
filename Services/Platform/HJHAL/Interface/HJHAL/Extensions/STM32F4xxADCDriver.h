/// STM32F4xx implementation of ADC Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/ADCDriver.h"
#include "HamRTime/Compatibility.h"
#include "HamRTime/Collections/StaticMap.h"


// Types

namespace HamJet::Drivers
{
    /// Interface to the ADC implementation.
    ///
    class STM32F4xxADCDriver : public ADCDriver
    {
    public:

        enum class Port : uint32_t
        {
            ADC1 = 0x40012000,
            ADC2 = 0x40012100,
            ADC3 = 0x40012200
        };

        /// STM32F4xxADCDriver Constructor
        ///
        /// @param  port        ADC peripheral to use
        /// @param  sampleTime  Time interval (in nanoseconds) for the sample time.
        ///                     The same time is used for every channel.
        ///
        STM32F4xxADCDriver( enum Port port, uint32_t sampleTime );

        /// @see    ADCDriver::Reinitialise() for additional details
        ///
        bool Reinitialise() override;

        bool Read( uint16_t channel, int32_t& reading ) override;
        bool ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count ) override;
        /// Asynchronous read is not supported in this driver.
        bool Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback ) override;


        /// Report the maximum Voltage reading capability of the ADC Device.
        /// NOTE that for this "Internal" ADC this will come from the parent uP, and is the same for ALL channels.
        ///
        /// @see    ADCDriver::MaximumVoltage()
        ///
        HamJet::Types::HJTypes::Voltage MaximumVoltage() const override;


        /// Get the FSD value of this type of ADC.
        /// STM32F4xx is a 12-bit ADC.
        /// @see    ADCDriver::FSD()
        ///
        uint16_t FSD() const override { return 0x0FFF; }

        /// @see ADCDriverDiagnostics::ChannelDiagnostics()
        ///
        const ADCChannelDiagnostics* ChannelDiagnostics( uint16_t channel ) const override;

    protected:
        // 0 - 15 = External;
        // 16 = Internal Temp. Sensor
        // 17 = Internal VREFINT
        // 18 = Internal Temp. Sensor
        static const uint_fast16_t _ChannelCapacity = 19;
        /// NOTE that for the VREFINT channel, we don't actually return the ADC count for that channel.
        /// We actually use the VREFINT channel to allow us to measure the VDDA voltage, and this channel
        /// effectively returns a count of VDDA / 2.
        /// Thus the actual VDDA supply can be measured by:
        ///     VDDA_actual = VDDA_nominal * ChannelVrefint_reading * 2 / ADCDriver::BaseFSD
        /// Refer to the F3 Reference Manual (Sect 15.3.32 Monitoring the internal voltage reference) and Datasheet
        /// for more details.
        /// Make sure you use the F3 Reference as the F4 one is... lacking in this area (WALOS).
        /// The F3 and F4 Data-sheets specify the respective locations of the VREFINT_CAL register.
        static const uint_fast16_t _ChannelVrefint = 17;

        struct ADCRegisters& _adcBase;

        // Use a Concurrent Trap for each of regular & injected channel access
        uint8_t _regularTrapFlag = 0;
        uint8_t _injectedTrapFlag = 0;

        // This is a 12-bit unsigned ADC - normalise to 16-bit (with special processing for the Temperature channel)
        int32_t NormaliseReading( uint16_t channel, uint16_t adcValue );

        /// @see ADCDriverDiagnostics::SetChannelDiagnostics
        ///
        void SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status ) override;

    private:
        typedef HamJet::RTE::Collections::StaticMap<uint16_t, uint8_t> SampleTimeRegisterMap;
        static const SampleTimeRegisterMap _sampleTimeRegisterMap[];

        ADCChannelDiagnostics _channelDiagnostics[_ChannelCapacity];
    };

}
// namespace HamJet::Drivers
