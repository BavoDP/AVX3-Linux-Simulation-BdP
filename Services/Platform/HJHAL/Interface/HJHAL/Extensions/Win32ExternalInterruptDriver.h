/// Win32 implementation of External Interrupt Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/ExternalInterruptDriver.h"
#include "HJHAL/Extensions/Win32ExternalInterruptDataHandler.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
class Win32ExternalInterruptDriver : public ExternalInterruptDriver
{
public:
    enum Config: uint16_t
    {
        PinMask = 0x000F,
        PortMask = 0x00F0,
        RisingEdge = 0x8000,
        FallingEdge = 0x4000,
        BothEdges = 0xC000
    };

    /// Win32ExternalInterruptDriver Constructor.
    /// Creates all External Interrupts as initially disarmed.
    ///
    /// @param  pconfigs    Array of specific Port/Pin configurations to use
    /// @param  nconfigs    Number of elements in pconfigs
    /// @param  dataHandler interrupt data handler that serves this Driver
    ///
    Win32ExternalInterruptDriver( Config* pconfigs, uint32_t nconfigs, Win32ExternalInterruptDataHandler& dataHandler );

    /// @see ExternalInterruptDriver::Read
    bool Read( uint32_t channel, bool& reading ) const override;
    /// @see ExternalInterruptDriver::Arm
    bool Arm( uint32_t channel, const ExternalInterruptFunctor& function ) override;
    /// @see ExternalInterruptDriver::Disarm
    bool Disarm( uint32_t channel ) override;

    /// @see ExternalInterruptDriver::SetIRQPriority
    void SetIRQPriority( uint32_t channel, uint8_t preemptionPriority, uint8_t subPriority ) override;

    /// @see ExternalInterruptDriver::Capacity
    uint32_t Capacity() const override { return MaxExternalInterrupts; }

    /// Max number of External Interrupts.
    /// Win32 has 16.
    static const uint32_t MaxExternalInterrupts = 16;

private:
    struct externalInterrupts
    {
        bool PinState;
        bool IsRisingEdge;
        bool IsFallingEdge;
        uint8_t Port;
    };

    externalInterrupts _interrupts[MaxExternalInterrupts];

public:
    Win32ExternalInterruptDataHandler& _dataHandler;
};
}
}