/// Diagnostics for an individual ADC Channel
///

#pragma once

// Includes
#include <stdint.h>


// Types

namespace HamJet::Drivers
{

struct ADCChannelDiagnostics
{
    /// The last reading on this ADC channel.
    /// Values > ADCDriver::BaseFSD (UINT16_MAX [65535]) indicate an error with the last reading, or that no reading has occurred.
    ///
    int32_t LastReadValue = INT32_MAX;
};

}
// namespace HamJet::Drivers
