/// Base class definition for External Interrupt Driver.
///
#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Patterns/Functor.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
    /// Generic External Interrupt Driver interface. The actual implementation is made
    /// available elsewhere.
    ///
    class ExternalInterruptDriver
    {
    public:

        typedef HamJet::RTE::Patterns::IFunctor1<void, uint32_t> ExternalInterruptFunctor;

        /// Initialise the Base driver
        ExternalInterruptDriver() = default;

        /// Take a single reading from a single External Interrupt pin as a Digital Input Device.
        ///
        /// @param  channel     External Interrupt number (0 = EXTI0, 7 = EXTI7, etc)
        /// @param  reading     On success, holds value read from Input Pin
        ///
        /// @return         'true' on success, 'false' on error
        ///
        virtual bool Read( uint32_t channel, bool& reading ) const = 0;

        /// "Arm" an External Interrupt to call the callback function every time it is triggered.
        /// Interrupt stays armed until it is explicitly disarmed. Note that it is OK to disarm from
        /// within the callback function.
        /// NOTE that the callback function is called UNDER INTERRUPT and MUST NOT wait or block, or
        /// do any kind of "busy-loop" operations. If those are required, use the callback to trigger
        /// an Event that wakes up a thread.
        ///
        virtual bool Arm( uint32_t channel, const ExternalInterruptFunctor& function ) = 0;

        /// Disarm an External Interrupt - no more callbacks will be made until it is re-armed.
        ///
        virtual bool Disarm( uint32_t channel ) = 0;

        /// Change the Interrupt priority. Implementation-dependent.
        ///
        virtual void SetIRQPriority( uint32_t channel, uint8_t preemptionPriority, uint8_t subPriority ) = 0;

        /// Return the maximum number (capacity) of External Interrupts for this Device.
        ///
        /// @return         Maximum number (capacity) of External Interrupts
        ///
        virtual uint32_t Capacity() const = 0;

    };

}
}
