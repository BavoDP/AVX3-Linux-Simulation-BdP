/// InterlockOverrideMonitor - Monitors the Interlocks Override state
///

#pragma once

#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"

namespace AVX3
{
    class InterlockOverrideMonitor
    {
    public:
        static void Init( HamJet::Drivers::HWMap::InputPin interlockOverridePin );

        static bool IsInterlockOverrideActive();

    private:
        /// Private constructor as this is a static class
        InterlockOverrideMonitor() = delete;

        /// Updates the state of the given input pin
        static HamJet::Types::HJTypes::Discrete ReadInputState();

        static HamJet::Drivers::HWMap::InputPin _interlockOverridePin;
    };
}
