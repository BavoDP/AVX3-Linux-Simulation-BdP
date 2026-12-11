/// Linux implementation of DAC Driver.
///
/// @file   LinuxDACDriver.h
/// @date   03/06/2016
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/DACDriver.h"
#include "HJHAL/Extensions/LinuxDACDataHandler.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
class LinuxDACDriver : public DACDriver
{
public:
    LinuxDACDriver( uint16_t port, LinuxDACDataHandler& dataHandler );

    ///
    /// @see    DACDriver::Enable()
    ///
    void Enable( uint16_t channel, bool enable ) override;

    ///
    /// @see    DACDriver::Set()
    ///
    void Set( uint16_t channel, uint16_t value ) override;

    ///
    /// @see    DACDriver::Flush()
    ///
    void Flush() override;

    ///
    /// @see    DACDriver::FSD()
    ///
    uint16_t FSD() override { return 0xFFFF; }

private:
    uint16_t _port;
    LinuxDACDataHandler& _dataHandler;

    uint16_t _disabledChannels;
};
}
}

// Global data

// Macros

// Functions
