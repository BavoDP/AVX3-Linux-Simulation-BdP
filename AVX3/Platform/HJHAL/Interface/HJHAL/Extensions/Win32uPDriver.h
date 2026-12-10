/// Win32 implementation of uPDriver
///

#pragma once

// Includes
#include <stdint.h>
//#include <windows.h>

#include "HJHAL/uPDriver.h"


// Types

namespace HamJet::Drivers
{
    class Win32uPDriver : public uPDriver
    {
    public:
        /// Win32uPDriver Constructor
        ///
        Win32uPDriver();

        void Reset( HamJet::Types::HJTypes::ResetType type ) override;
        void SetResetBootDelay( uint16_t delayMultiplier ) override { (void)delayMultiplier; }
        void FeedWatchdog() override;
        TimerWidth GetTimerWidth() const override { return TimerWidth::Full; }
        void Delay( uint16_t usec ) override;
        uint16_t GetTickCount() override;
        uint32_t GetFullTickCount() override;
        uint32_t GetDeviceGUID() override { return _deviceGUID; }
        // Not Supported:
        void LeaveWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool state ) override { }
        bool ReadWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool& state ) override { return false; }
        HamJet::Types::HJTypes::TemperatureBipolar CalibrateTemperature( int32_t adcReading ) override;
        // Defaulted:
        // void SetInternalADCReference( HamJet::Types::HJTypes::Voltage referenceV )
        // HamJet::Types::HJTypes::Voltage InternalADCReference()

    private:
        /// Return the raw tick count in microseconds as a double.
        double GetTickCountDouble();

        double _pcFreq;
        LONGLONG _initTime;

        uint32_t _deviceGUID = 0xBADC0DE;
    };

}
// namespace HamJet::Drivers
