/// STM32F4xx implementation of External Interrupt Driver.
///
#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/ExternalInterruptDriver.h"


// Types
namespace HamJet {
namespace Drivers
{
    /// Interface to the External Interrupt implementation.
    ///
    class STM32F4xxExternalInterruptDriver : public ExternalInterruptDriver
    {
    public:
        enum Config : uint16_t
        {
            PinMask     = 0x000F,
            PortMask    = 0x00F0,
            RisingEdge  = 0x8000,
            FallingEdge = 0x4000,
            BothEdges   = 0xC000
        };

        /// STM32F4xxExternalInterruptDriver Constructor.
        /// Creates all External Interrupts as initially disarmed.
        ///
        /// @param  pconfigs    Array of specific Port/Pin configurations to use
        /// @param  nconfigs    Number of elements in pconfigs
        ///
        STM32F4xxExternalInterruptDriver( Config* pconfigs, uint32_t nconfigs );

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
        /// STM32F4xx has 16.
        static const uint32_t MaxExternalInterrupts = 16;

    private:
        uint8_t _ports[MaxExternalInterrupts];

        static const uint8_t _IRQVectorMap[MaxExternalInterrupts];

    public:
        // These members are public only for access from ISRs.
        /// Store a pointer to this object statically for access from the ISRs.
        static STM32F4xxExternalInterruptDriver* pEXTI;
        const ExternalInterruptFunctor* pCallbacks[MaxExternalInterrupts];

    };

}
}
