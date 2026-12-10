/// A uPDriver for Linux
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/uPDriver.h"

// Defines

// Types

// Global data

// Macros

// Functions

namespace HamJet {
namespace Drivers
{
class LinuxuPDriver : public uPDriver
{
public:
    /// LinuxuPDriver Constructor
    ///
    LinuxuPDriver();

    /// @see uPDriver::Reset
    ///
    /// Note that this implementation will map all ResetTypes into some
    /// exit code category, interpreted by the Monitor app as being:
    /// Normal, SoftwareReset: "intended reset",
    /// ToBoot: "reset to service mode",
    /// Others: "unintended reset"
    ///
    void Reset( HamJet::Types::HJTypes::ResetType type ) override;

    /// @see uPDriver::SetResetBootDelay
    /// Not used in this implementation
    void SetResetBootDelay(uint16_t delayMultiplier) override { (void)delayMultiplier; }

    /// @see uPDriver::FeedWatchdog
    ///
    void FeedWatchdog() override;

    /// @see upDriver::GetTimerWidth
    ///
    TimerWidth GetTimerWidth() const override { return TimerWidth::Full; }

    /// @see upDriver::Delay
    ///
    /// PENDING: Not implemented
    ///
    void Delay( uint16_t usec ) override;

    /// @see upDriver::GetTickCount
    ///
    uint16_t GetTickCount() override;

    /// @see upDriver::GetTickCount
    ///
    uint32_t GetFullTickCount() override;

    /// @see upDriver::GetDeviceGUID
    ///
    /// PENDING: GUID setting not implemented
    ///
    uint32_t GetDeviceGUID() override { return _deviceGUID; }

    /// @see upDriver::LeaveWritePinBootInstruction
    ///
    /// Not Supported
    ///
    void LeaveWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool state ) override { }

    /// @see upDriver::ReadWritePinBootInstruction
    ///
    /// Not Supported
    ///
    bool ReadWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool& state ) override { return false; }

    /// @see uPDriver::CalibrateTemperature
    ///
    /// Not Supported
    ///
    HamJet::Types::HJTypes::TemperatureBipolar CalibrateTemperature( int32_t adcReading ) override { (void)adcReading; return 0; }

private:
    /// Return the raw tick count in microseconds as a double.
    double GetTickCountDouble();

    // Find the reason the device was reset and populate the LastReset field.
    void ReadResetType();

    uint32_t _deviceGUID = 0xBADC0DE;

public:
    /// Signal handler for SIGALRM, will be called when the watchdog is not fed
    ///
    static void WatchdogNotFed( int32_t signal );
};
}
}
