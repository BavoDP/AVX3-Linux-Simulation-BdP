/// STM32F4xx implementation of uP Clock Driver.
/// NOTE that this is derived from a 'Highlander' class.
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
    class STM32F4xxuPClockDriver : public uPClockDriver
    {
    public:
        enum ClockId : uint32_t
        {
            SYSCLK = 0,
            HCLK,
            PCLK1,
            PCLK2,
            ADCCLK,

            ClockIdCount
        };

        /// STM32F4xxuPClockDriver Constructor
        ///
        /// @param  oscFreq         Hardware Oscillator Frequency (in Hz)
        /// @param  externalIsXtal  External oscillator is a Crystal or Ceramic resonator
        /// @param  pclocks         Array of specific Clock Frequencies (in MHz) to configure
        /// @param  nclocks         Number of elements in pclocks
        ///
        STM32F4xxuPClockDriver(uint32_t oscFreq, bool externalIsXtal, uint32_t* pclocks, uint32_t nclocks);

        virtual uint32_t GetClock(uint32_t clockId) const;

        static const uint32_t HSIFreq = 16000000;
        static const uint32_t MinHSEFreq = 4000000;
        static const uint32_t MaxHSEFreq = 26000000;

    private:

        static const uint32_t _MinPLLCLKFreq = 24000000;
        static const uint32_t _MaxPLLCLKFreq = 168000000;
        static const uint32_t _MaxHCLKFreq = 168000000;
        static const uint32_t _MaxPCLK2Freq = 84000000;
        static const uint32_t _MaxPCLK1Freq = 48000000;
        // Assuming VDDA = 2.4 to 3.6V
        // (see F4 Datasheet 5.3.20 - "12-bit ADC characteristics")
        static const uint32_t MaxADCCLKFreq = 36000000;

        using PrescalerValueMap = RTE::Collections::StaticMap<uint32_t, uint32_t>;

        static const PrescalerValueMap HCLKPrescalerMap[];
        static const PrescalerValueMap PCLKPrescalerMap[];
        // Microprocessor Output Clock
        static const PrescalerValueMap MCLKPrescalerMap[];
        static const PrescalerValueMap PLLPPrescalerMap[];
    };
}
}

