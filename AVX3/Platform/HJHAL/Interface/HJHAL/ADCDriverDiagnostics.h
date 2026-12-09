/// Diagnostics interface for ADC Driver.
///

#pragma once

// Includes
#include <stdint.h>
#include "ADCChannelDiagnostics.h"
#include "HamRTime/ErrorNo.h"


// Types

namespace HamJet::Drivers
{

class ADCDriverDiagnostics
{
public:

    ADCDriverDiagnostics()
    {
    }

    /// Get the FSD value of this specific type of ADC.
    /// Used for scaling normalised ADC Driver readings back to the 'raw' value from the specific device.
    /// E.g A 12-bit ADC has FSD of 0x0FFF.
    ///
    /// @return             Full-Scale Deflection value of specific ADC
    ///
    virtual uint16_t FSD() const { return 0; }

    /// The high level status of this driver.
    /// Used to report initialisation and run-time errors.
    ///
    /// @return             Status of the driver
    ///
    virtual ErrorNo Status() const { return ErrorDefaulted; }

    /// Get the ADCChannelDiagnostics for the specified channel.
    /// If the channel does not exist, should return nullptr
    ///
    virtual const ADCChannelDiagnostics* ChannelDiagnostics( uint16_t channel ) const { return nullptr; }

protected:
    /// Update the Diagnostics to be returned by ChannelDiagnostics
    /// If the channel does not exist, should not attempt update
    /// If the driver status is not OK, should set an obvious error value, e.g.; INT32_MAX, INT16_MAX, 0.
    ///
    virtual void SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status )
    {
        // Beware of the do-nothing virtual method!
    }

};

}
// namespace HamJet::Drivers
