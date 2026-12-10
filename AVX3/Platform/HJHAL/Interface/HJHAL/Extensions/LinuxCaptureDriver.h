/// Linux implementation of a CaptureDriver.
///

#pragma once

// Includes
#include "HJHAL/CaptureDriver.h"
#include "HJHAL/Extensions/LinuxCaptureDataHandler.h"

#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Patterns/Functor.h"

#include <stdint.h>

// Defines

// Types

/// LinuxCapture device driver. Uses a LinuxCaptureDataHandler to send pipe messages with the demand.
/// In reality the Capture device will probably be connected by SPI, but for Linux just define a CaptureMessage IPC message type
///
namespace HamJet {
namespace Drivers
{
    class LinuxCaptureDriver : public CaptureDriver
    {
    public:
        /// Constructor
        ///
        /// @param  port             Port number for this driver
        /// @param  dataHandler      Capture data handler that serves this Driver
        ///
        LinuxCaptureDriver(uint16_t port, LinuxCaptureDataHandler& dataHandler );

        /// Read the most recent 'count' intervals for the specified channel of
        /// the Capture Device. The latest interval will be stored at presults[0].
        ///
        /// @param  channel     Channel number. Mapping of this number to
        ///                     a physical timer input is implementation-dependent.
        /// @param  presults    Pointer to storage for results. Must have at least 'count' elements.
        /// @param  count       Number of readings to take.
        ///
        /// @return             Number of readings actually returned in presults[]
        ///
        uint_fast8_t Read(uint16_t channel, uint16_t* presults, uint_fast8_t count) const override;

        /// Total number of pulses received. Will wrap to 0 on an overflow.
        ///
        uint32_t Received(uint16_t channel) const override;

    private:

        uint16_t _port;
        LinuxCaptureDataHandler& _dataHandler;

    };
}
}
