/// A mock uPDriver for use in unit tests.
///
/// @file   MockuPDriver.h
/// @date   06/05/2016
///

#pragma once

#include <stdint.h>
#include <string.h>

#include "HJHAL/uPDriver.h"

namespace HamJet {
namespace Drivers
{
class MockuPDriver : public uPDriver
{
public:
    /// uPDriver mock implementation
    MockuPDriver();

    /// @see uPDriver::Reset
    ///
    void Reset(HamJet::Types::HJTypes::ResetType type) override;

    /// @see uPDriver::SetResetBootDelay
    ///
    void SetResetBootDelay( uint16_t delayMultiplier ) override { (void)delayMultiplier; }

    /// @see uPDriver::FeedWatchdog
    ///
    void FeedWatchdog() override;

    /// @see uPDriver::Delay
    ///
    void Delay(uint16_t usec) override;

    /// @see uPDriver::GetTimerWidth
    ///
    TimerWidth GetTimerWidth() const override { return TimerWidth::Full; }

    /// @see uPDriver::GetTickCount
    ///
    uint16_t GetTickCount() override;

    /// @see uPDriver::GetFullTickCount
    ///
    uint32_t GetFullTickCount() override;

    /// @see uPDriver::GetDeviceGUID
    ///
    uint32_t GetDeviceGUID() override { return 0xBADC0DE; }

    /// @see uPDriver::LeaveWritePinBootInstruction
    ///
    void LeaveWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool state ) override
    {
        (void)portIndex; (void)pinIndex; (void)state;
    }

    /// @see uPDriver::ReadWritePinBootInstruction
    ///
    bool ReadWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool& state ) override
    {
        (void)portIndex; (void)pinIndex; (void)state; return false;
    }

    /// @see uPDriver::CalibrateTemperature
    ///
    HamJet::Types::HJTypes::TemperatureBipolar CalibrateTemperature( int32_t adcReading ) override
    {
        (void)adcReading;
        return 0;
    }

private:
    uint32_t _mockedTickCount;
    uint32_t _resetCount;
public:
    // Mock control functions
    void SetMockedTickCount(uint16_t tickCount);

    /// Get the count of times Reset has been called since the last time the count was reset.
    ///
    uint32_t ResetCount() { return _resetCount; }

    /// Reset the count of times Reset has been called.
    ///
    void ResetResetCount() { _resetCount = 0; }

};
}
}
