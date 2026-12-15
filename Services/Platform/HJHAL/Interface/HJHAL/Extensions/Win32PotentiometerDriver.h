/// Win32 implementation of Potentiometer Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/PotentiometerDriver.h"
#include "HJHAL/Extensions/Win32PotentiometerDataHandler.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
class Win32PotentiometerDriver : public PotentiometerDriver
{
public:
    Win32PotentiometerDriver( uint16_t port, Win32PotentiometerDataHandler& dataHandler );

    ///
    /// @see    PotentiometerDriver::Enable()
    ///
    bool Enable( uint16_t channel, bool enable ) override;

    ///
    /// @see    PotentiometerDriver::Set()
    ///
    bool Set( uint16_t channel, uint16_t value ) override;

    ///
    /// @see    PotentiometerDriver::Commit()
    ///
    bool Commit( uint16_t channel, uint16_t value ) override;

    ///
    /// @see    PotentiometerDriver::Flush()
    ///
    void Flush() override;

    ///
    /// @see    PotentiometerDriver::FSD()
    ///
    uint16_t FSD() const override { return 0xFFFF; }

    ///
    /// @see    PotentiometerDriver::ChannelCapacity()
    ///
    uint32_t ChannelCapacity() const override { return 16; }

private:
    uint16_t _port;
    Win32PotentiometerDataHandler& _dataHandler;
    uint16_t _disabledChannels;
};

}
}
// namespace HamJet::Drivers

// Global data

// Macros

// Functions
