/// Win32 implementation of PulseOut Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/PulseOutDriver.h"
#include "Win32PulseOutDataHandler.h"

// Types
namespace HamJet {
namespace Drivers
{
/// Interface to the Win32 Pulse Out Driver implementation.
///
class Win32PulseOutDriver : public PulseOutDriver
{
public:
    /// Win32PulseOutDriver Constructor
    ///
    /// @param  port            The port number for this driver
    /// @param  dataHandler     Data handler that serves this Driver
    ///
    Win32PulseOutDriver( uint32_t port, Win32PulseOutDataHandler& dataHandler );

    bool SetFrequency(int32_t freq = INT32_MAX) override;

    bool SetSequence(const uint16_t* psequence = nullptr, uint_fast8_t seqLength = 0) override;

private:
    uint16_t _port;
    Win32PulseOutDataHandler& _dataHandler;

};

}
}