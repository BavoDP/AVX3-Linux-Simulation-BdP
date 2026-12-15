/// STM32F3xx implementation of PulseOut Driver.
/// Initially based off STM32F1xxPulseOutDriver.h which was written for BA2

#pragma once

// Includes
#include "HJHAL/PulseOutDriver.h"
#include "HJHAL/Extensions/STM32F3xxGPIODriver.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    // Forward Declaration of Register Structures
    struct TIMRegisters;
    struct GPIORegisters;

    /// Interface to the PulseOut implementation.
    ///
    class STM32F3xxPulseOutDriver : public PulseOutDriver
    {
    public:
        enum class TIMPort : uint32_t
        {
            // Pulse out unavailable on TIM1,2, 3, 4, 6, 7, 8 and 20 on STM32F303VE
            // This is because they are either advanced timers or on APB1 which is lower speed
            // TIM15
            TIM15 = 0x40014000,
            // TIM16
            TIM16 = 0x40014400,
            // TIM17
            TIM17 = 0x40014800,
        };

        /// STM32F3xxPulseOutDriver Constructor
        STM32F3xxPulseOutDriver( enum STM32F3xxGPIODriver::Port gpioPort, enum TIMPort timPort, uint_fast8_t gpioPinNumber, bool isInverted );

        bool SetFrequency(int32_t milliHertz = INT32_MAX) override;

        bool SetSequence(const uint16_t * psequence = nullptr, uint_fast8_t seqLength = 0) override;

        void ISRMatch();

    private:
        void Step();
        void SetNextISR();

        static constexpr uint_fast8_t _MaxInstances = 3;
        static STM32F3xxPulseOutDriver* _pinstances[_MaxInstances];

        // as 0.1 PulseOut
        bool _stopped;
        // This used to be volatile. Dropping it because it is used within the ISR only
        int8_t _count;
        // Frequency in milliHertz
        int32_t _frequency;
        uint32_t _sequenceScale = 1;

        // Pulse spacings, ratiometric, first one is ON...
        // Maximum frequency range is achieved if the sequence is scaled down by the lowest common denominator.
        static const uint_fast8_t _MaxSequenceLength = 8;
        uint16_t _sequence[_MaxSequenceLength];

        // Elements in Sequence
        uint8_t _pulseCount = 0;

        // Sum of above Sequence
        uint16_t _sequenceLength = 1;

        // Maximum value in Sequence
        uint16_t _sequenceMaximum = 1;

        volatile uint32_t _remainingTime;

        // ISR Priorities (Priority 0 = highest; 15 = lowest)
        static const uint32_t _PrePriority = 2;
        static const uint32_t _SubPriority = 3;

        static const uint16_t _TimeCompensation = 150;

        struct GPIORegisters& _ioBase;

        struct TIMRegisters& _timBase;

        uint8_t _gpioPin;
        bool _isInverted;

        // All Pulse Outs use the same clock, so we can have this
        // as a static rather than per instance
        static uint32_t _tickleTime;

    public:
        static STM32F3xxPulseOutDriver* Instance( uint_fast8_t index)
        {
            if (index < _MaxInstances )
            {
                return _pinstances[index];
            }
            return nullptr;
        }
    };
}
}