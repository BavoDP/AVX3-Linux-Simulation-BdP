/// STM32F3xx implementation of uP Clock Driver.
/// NOTE that this is inherits from a 'Highlander' class.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/uPClockDriver.h"

#include "HamRTime/Collections/StaticMap.h"

// Types

namespace HamJet {
namespace Drivers
{
    /// Interface to the uP Clock implementation.
    ///
    class STM32F3xxuPClockDriver : public uPClockDriver
    {
    public:
        enum ClockId : uint32_t
        {
            SYSCLK = 0,
            HCLK,
            PCLK1,
            PCLK2,
            ADC12,
            ADC34,

            ClockIdCount
        };

        /// STM32F3xxuPClockDriver Constructor
        ///
        /// @param  oscFreq         Hardware Oscillator Frequency (in Hz)
        /// @param  externalIsXtal  External oscillator is a Crystal or Ceramic resonator
        /// @param  pclocks         Array of specific Clock Frequencies (in MHz) to configure
        /// @param  nclocks         Number of elements in pclocks
        ///
        STM32F3xxuPClockDriver(uint32_t oscFreq, bool externalIsXtal, uint32_t* pclocks, uint32_t nclocks);

        virtual uint32_t GetClock(uint32_t clockId) const;

        static const uint32_t HSIFreq = 8000000;
        static const uint32_t MinHSEFreq = 4000000;
        static const uint32_t MaxHSEFreq = 32000000;

    private:
        static const uint32_t _MinPLLCLKFreq = 16000000;
        static const uint32_t _MaxPLLCLKFreq = 72000000;
        static const uint32_t _MaxHCLKFreq = 72000000;
        static const uint32_t _MaxPCLK2Freq = 72000000;
        static const uint32_t _MaxPCLK1Freq = 36000000;

        using PrescalerValueMap = RTE::Collections::StaticMap<uint32_t, uint32_t>;

        static const PrescalerValueMap _HCLKPrescalerMap[];
        static const PrescalerValueMap _PCLKPrescalerMap[];
        static const PrescalerValueMap _ADCPrescalerMap[];

        // These are just too hard to calculate on-the-fly when someone asks for
        // the ADC Clock - spend 8 bytes saving them for easy access...
        uint32_t _adc12Prescaler;
        uint32_t _adc34Prescaler;
    };
}
}


