/// Linux implementation of PulseOut Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/PulseOutDriver.h"
#include "LinuxPulseOutDataHandler.h"

// Types
namespace HamJet {
namespace Drivers
{
/// Interface to the Linux Pulse Out Driver implementation.
///
class LinuxPulseOutDriver : public PulseOutDriver
{
public:
    /// LinuxPulseOutDriver Constructor
    ///
    /// @param  port            The port number for this driver
    /// @param  dataHandler     Data handler that serves this Driver
    ///
    LinuxPulseOutDriver( uint32_t port, LinuxPulseOutDataHandler& dataHandler );

    bool SetFrequency(int32_t freq = INT32_MAX) override;

    bool SetSequence(const uint16_t* psequence = nullptr, uint_fast8_t seqLength = 0) override;

private:
    uint16_t _port;
    LinuxPulseOutDataHandler& _dataHandler;

};

}
}