/// Base class definition for base uP Driver.
///
///
#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Patterns/Highlander.h"
#include "HJTypes/Types.h"


// Types
namespace HamJet::Drivers
{
    /// Generic base uP Driver interface. The actual implementation is made available elsewhere.
    /// NOTE that this is a 'Highlander' class.
    ///
    class uPDriver : public RTE::Patterns::Highlander<uPDriver>
    {
    public:
        enum class TimerWidth
        {
            Half = 16,
            Full = 32
        };

        /// All uPDriver implementations must set their 'TickCount' Frequency to 1MHz (for 1 tick = 1 us).
        static constexpr uint32_t TickFrequency = 1'000'000;
        /// All implementations of Delay must behave the same, even if the platform could support longer delays.
        /// Note that this will also need to change if the TickFrequency does.
        static constexpr uint16_t MaximumDelay = INT16_MAX;

        /// Call GetFullTickCount without as much fuss.
        /// @see uPDriver::GetFullTickCount for constraints.
        ///
        /// This is just a convenient wrapper for applications that *know* they're running on a uP with a 32-bit timer,
        /// or functionality that is safe to break on uPs with 16-bit timers.
        /// It's really just here to help ease the use of function pointer based dependency injection.
        ///
        static uint32_t Microseconds()
        {
            // Note that this will also return 0 if the full width tick count is not supported
            return uPDriver::Exists() ? uPDriver::Instance().GetFullTickCount()
                                      : 0;
        }

        /// Determine if the given ResetType value represents a Warm or Cold (re)start
        ///
        static inline bool ResetTypeIsWarm( HamJet::Types::HJTypes::ResetType type )
        {
            // All valid ResetTypes are considered Warm resets apart from Unknown, Normal and ToBoot
            return ( (uint32_t)type >= (uint32_t)HamJet::Types::HJTypes::ResetType::Watchdog ) &&
                   ( type != HamJet::Types::HJTypes::ResetType::ToBoot );
        };

        /// The most recent type of reset that occurred.
        static HamJet::Types::HJTypes::ResetType LastReset;

        /// Cause this product to reset using the given mechanism (if supported)
        ///
        virtual void Reset( HamJet::Types::HJTypes::ResetType type ) = 0;

        /// Sets the delay that will be enforced at RESET to allow the Boot-Loader to 'catch' the Node with a Boot message.
        /// Base delay is 500 ms and this will be multiplied by 'delayMultiplier'.
        /// A value of '0' means 'No Delay' (The Node cannot be put into Boot mode).
        ///
        virtual void SetResetBootDelay( uint16_t delayMultiplier ) = 0;

        /// Feed the watchdog so it doesn't reset the processor.
        ///
        virtual void FeedWatchdog() = 0;

        /// Get the width of the underlying timer for GetTickCount/GetFullTickCount and Delay.
        ///
        virtual TimerWidth GetTimerWidth() const = 0;

        /// Blocking micro-second delay function.
        /// The maximum delay is always limited to MaximumDelay.
        /// 32.767 ms is a very long time to block anyway, and if you really need more, just put it in a for loop...
        ///
        /// @param  usec        Delay in us
        ///
        virtual void Delay( uint16_t usec ) = 0;

        /// Get the tick count of the 16-bit counter.
        ///
        /// 1 tick = 1 us, with 32.767 ms range and 16-bit wrapping behaviour.
        /// Works whether the underlying timer is 16 or 32-bit.
        ///
        /// This function should be preferred unless a larger range is required.
        ///
        virtual uint16_t GetTickCount() = 0;

        /// Get the tick count of the full-range Timer, if available.
        ///
        /// 1 tick = 1 us, with 4294.967295 s range and 32-bit wrapping behaviour.
        /// Note that code that uses this function is not portable to uPs initialised with a 16-bit timer.
        /// If portability is required, use GetTickCount() instead.
        ///
        virtual uint32_t GetFullTickCount() = 0;

        /// Get a unique and consistent GUID for this device
        virtual uint32_t GetDeviceGUID() = 0;

        /// Leave an instruction for the Boot-Loader to initialize a GPIO Pin to the specified
        /// output state.
        /// Note that 'portIndex' is in terms of A:0, B:1, C:2 etc, NOT HWMap enum values, and
        /// 'state' is in raw pin level (i.e. - ALWAYS non-inverted).
        /// The Boot-Loader can only set native GPIO ports, it cannot use GPIO expander devices.
        /// The Boot-Loader will only do its default configuration of this pin.
        /// (For STM32 devices = output, push-pull, low speed, no pull-up/pull-down)
        ///
        virtual void LeaveWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool state ) = 0;

        /// Read an instruction for the Boot-Loader to initialize a GPIO Pin to the specified
        /// output state. Returns 'true' if the instruction exists, 'false' otherwise
        ///
        /// @see LeaveWritePinBootInstruction
        ///
        virtual bool ReadWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool& state ) = 0;

        /// Get the calibrated microprocessor temperature, according to the given (denormalised!) ADC reading.
        ///
        virtual HamJet::Types::HJTypes::TemperatureBipolar CalibrateTemperature( int32_t adcReading ) = 0;

        /// Set the reference voltage used for the internal ADCs.
        /// This allows calibration after initialisation (HJHAL is initialised VERY early - well before AVX3Calibration/Population, etc.)
        ///
        virtual void SetInternalADCReference( HamJet::Types::HJTypes::Voltage referenceV )
        { }

        /// Report the reference voltage used for the internal ADCs (if supported by the hardware).
        ///
        virtual HamJet::Types::HJTypes::Voltage InternalADCReference()
        {
            return HamJet::Types::HJTypes::Voltage::NotFitted;
        }

        /// 'Unlock' key that must be in a 'Command Reset Processor' Boot Message for the Reset-To-Boot to be actioned.
        /// Key is 5 ASCII readable bytes.
        static const char* ResetUnlockKey;
        static constexpr auto DoResetKey = "OFFON";
        /// Unlock exception key prefix. Followed by the node GUID which will be exempted from a Reset-To-Boot.
        static constexpr auto ResetExceptionKeyPrefix = "EX";

    protected:
        /// Magic Number required to force a 'Reset to Boot-Block'.
        /// Must match BOOT_RESET_MAGIC_NUMBER in "HJIdentity/CodeBlockHeader.h".
        static constexpr uint16_t BootResetMagicNumber = 0x6969;
        /// Multiplier used when resetting to Boot-Block to create a longer 'Boot Catch Time'.
        /// Multiplies standard 500 ms delay up to maximum of 63 (31.5 seconds).
        static constexpr uint16_t BootResetDelayMultiplier = 40;

    };

}
// namespace HamJet::Drivers
