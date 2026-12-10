/// Win32 implementation of DAC Driver.
///
/// @file   Win32DACDriver.h
/// @date   03/06/2016
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/DACDriver.h"
#include "HJHAL/Extensions/Win32DACDataHandler.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
class Win32DACDriver : public DACDriver
{
public:
    Win32DACDriver( uint16_t port, Win32DACDataHandler& dataHandler );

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
    Win32DACDataHandler& _dataHandler;

    uint16_t _disabledChannels;
};
}
}

// Global data

// Macros

// Functions
