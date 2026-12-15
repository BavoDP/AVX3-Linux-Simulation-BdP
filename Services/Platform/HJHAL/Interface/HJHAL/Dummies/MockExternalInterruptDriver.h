/// A mock implementation of a ExternalInterruptDriver for use in unit tests
///
#pragma once

#include <stdint.h>

#include "HJHAL/ExternalInterruptDriver.h"
#include "HamRTime/Collections/MinQueue.h"

namespace HamJet {
namespace Drivers
{
class MockExternalInterruptDriver : public ExternalInterruptDriver
{
public:
    // ExternalInterruptDriver mock implementation
    MockExternalInterruptDriver() : _pinterruptFunctor{nullptr} {};

    /// @see ExternalInterruptDriver:Read
    /// Not implemented. Feel free to implement on demand!
    ///
    bool Read( uint32_t channel, bool& reading ) const override { return false; };

    /// @see ExternalInterruptDriver:Arm
    ///
    bool Arm( uint32_t channel, const ExternalInterruptFunctor& function ) override;

    /// @see ExternalInterruptDriver:Disarm
    ///
    bool Disarm( uint32_t channel ) override;

    /// @see ExternalInterruptDriver:SetIRQPriority
    /// Not implemented. Feel free to implement on demand!
    ///
    void SetIRQPriority( uint32_t channel, uint8_t preemptionPriority, uint8_t subPriority ) override {};

    /// @see ExternalInterruptDriver:Capacity
    ///
    uint32_t Capacity() const override { return _Capacity; };

    /// Trigger an interrupt on a given channel
    /// If the channel is armed, the callback functor for that channel will be called.
    ///
    void Trigger( uint32_t channel ) const;

private:
    static const uint32_t _Capacity = 16;

    /// Mock Interrupt:
    const ExternalInterruptFunctor* _pinterruptFunctor[_Capacity];
};

}
}
