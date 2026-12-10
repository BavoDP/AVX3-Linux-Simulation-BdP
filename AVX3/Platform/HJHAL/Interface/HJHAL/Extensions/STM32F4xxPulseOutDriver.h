/// STM32F4xx implementation of PulseOut Driver.
/// Initially based off STM32F4xxPulseOutDriver which was based off STM32F1xxPulseOutDriver.h which was written for BA2
///
/// NOTE: MUST be on TIM9/10/11 ONLY! These are on the high-speed APB2 domain.
///

#pragma once

// Includes
#include "HJHAL/PulseOutDriver.h"
#include "HJHAL/Extensions/STM32F4xxTimerDriver.h"
#include "HJHAL/Extensions/STM32F4xxGPIODriver.h"


// Types

namespace HamJet::Drivers
{
    // Forward Declaration of Register Structures
    struct GPIORegisters;

    /// Interface to the PulseOut implementation.
    ///
    class STM32F4xxPulseOutDriver : public PulseOutDriver, public STM32F4xxTimerDriver
    {
    public:
        enum class TIMPort : uint32_t
        {
            // PulseOut only available on TIM9-11 on STM32F4xx
            // This is because they are General-Purpose Timers on the High-speed APB2 domain
            // TIM9
            TIM9  = (uint32_t)STM32F4xxTimerDriver::Port::TIM9,
            // TIM10
            TIM10 = (uint32_t)STM32F4xxTimerDriver::Port::TIM10,
            // TIM11
            TIM11 = (uint32_t)STM32F4xxTimerDriver::Port::TIM11,
        };

        /// STM32F4xxPulseOutDriver Constructor
        STM32F4xxPulseOutDriver( enum STM32F4xxGPIODriver::Port gpioPort, enum TIMPort timPort, uint_fast8_t gpioPinNumber, bool isInverted );

        bool SetFrequency( int32_t milliHertz = INT32_MAX ) override;

        bool SetSequence( const uint16_t* psequence = nullptr, uint_fast8_t nsequence = 0 ) override;

        void ISRMatch();

    private:
        /// @ See STM32F4xxTimerDriver::ConfigureTimer
        bool ConfigureTimer( enum Port port, uint32_t timClk, uint_fast8_t channelMask, uint_fast8_t invertedMask ) override;

        void Step();
        void SetNextISR();

        // This can go on pretty much any Timer you want, but we reserve TIM12-14 for PulseOut
        static constexpr uint_fast8_t _MaxInstances = 3;
        static STM32F4xxPulseOutDriver* _pinstances[_MaxInstances];

        // as 0.1 PulseOut
        bool _stopped;
        // This used to be volatile. Dropping it because it is used within the ISR only
        int8_t _count;
        // Elements in Sequence
        uint8_t _pulseCount = 0;
        // Sum of all values in the Sequence
        uint16_t _sequenceLength = 1;
        // Maximum value in Sequence
        uint16_t _sequenceMaximum = 1;

        // Frequency in milliHertz
        int32_t _frequency;
        uint32_t _sequenceScale = 1;

        // Pulse spacings, ratiometric, first one is ON...
        // Maximum frequency range is achieved if the sequence is scaled down by the lowest common denominator.
        static const uint_fast8_t _MaxSequenceLength = 8;
        uint16_t _sequence[_MaxSequenceLength];

        volatile uint32_t _remainingTime;

        // ISR Priorities (Priority 0 = highest; 15 = lowest)
        static const uint32_t _PrePriority = 2;
        static const uint32_t _SubPriority = 3;

        static const uint16_t _TimeCompensation = 150;

        struct GPIORegisters& _ioBase;
        uint8_t _gpioPin;
        bool _isInverted;

        // Required by STM32F4xxTimerDriver
        ErrorNo _status;

        // All Pulse Outs use the same APB clock, so we can have this as a static rather than per instance
        static uint32_t _tickleTime;

    public:
        // Public 'cos accessed from 'C' ISR...
        static STM32F4xxPulseOutDriver* Instance( uint_fast8_t index )
        {
            if ( index < _MaxInstances )
            {
                return _pinstances[index];
            }
            return nullptr;
        }
    };

}
// namespace HamJet::Drivers
