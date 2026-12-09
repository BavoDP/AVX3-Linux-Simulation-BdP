/// STM32F4xx implementation of PulseIn Driver.
/// Current implementation requires input signal(s) connected to timer channel(s).
/// This can be extended to take input signal from an interrupt capable GPIO pin. See bA2 PulseInDriver for more detail.
///
/// PENDING: not all timer ports and channels are tested. Use with caution.
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJHAL/PulseInDriver.h"
#include "HJHAL/Extensions/STM32F4xxTimerDriver.h"

namespace HamJet {
namespace Drivers
{

    /// Interface to the PulseIn implementation.
    ///
    class STM32F4xxPulseInDriver : public PulseInDriver, public STM32F4xxTimerDriver
    {
    public:
        /// STM32F4xxPulseInDriver Constructor
        ///
        STM32F4xxPulseInDriver( enum Port port, uint_fast8_t channelMask, uint_fast8_t invertedMask );

        /// See PulseInDriver::Frequency
        ///
        bool Frequency( uint32_t channel, uint32_t& frequency ) override;

        /// See PulseInDriver::DutyCycle
        ///
        bool DutyCycle( uint32_t channel, uint16_t& dutyCycle ) override;

        /// This is a 16-bit Pulse In
        uint16_t FSD() const override { return 0xFFFF; }

    private:

        struct PulseInChannel
        {
            uint8_t Channel;
            bool Rising;
            uint16_t PositiveWidth;
            uint16_t NegativeWidth;
            uint16_t PreviousTickCount;
            HamJet::RTE::Timing::ExpiryTimer AgeTimer;

            PulseInChannel():
                Channel(0),
                Rising( true ),
                PositiveWidth(0),
                NegativeWidth( 0 ),
                PreviousTickCount( 0 ),
                AgeTimer()
            {
            }
        };

        /// @ See STM32F4xxTimerDriver::ConfigureTimer
        /// Configures a TIM1, TIM2-5 and TIM8 timer for Input Capture. The masks must be right-justified
        /// for this set of channels.
        ///
        bool ConfigureTimer( enum Port port, uint32_t timClk, uint_fast8_t useMask, uint_fast8_t invertMask ) override;

        /// Get the period in clock count
        ///
        uint32_t Period( uint_fast8_t channelIndex );

        /// Set the edge trigger
        ///
        void SetEdgeTrigger( uint_fast8_t channelIndex, bool raising );

        const uint8_t _ChannelMask;
        const uint8_t _InvertMask;

        PulseInChannel _pulseInChannels[NumChannelsPerTimer];

    public:
        // These members are public only for access from ISRs.
        void IsrFunc();

        // Store a pointer to these objects statically for access from the ISRs.
        static STM32F4xxPulseInDriver* _ppulseIn1;
        static STM32F4xxPulseInDriver* _ppulseIn2;
        static STM32F4xxPulseInDriver* _ppulseIn3;
        static STM32F4xxPulseInDriver* _ppulseIn4;
        static STM32F4xxPulseInDriver* _ppulseIn5;
        static STM32F4xxPulseInDriver* _ppulseIn8;
    };

}
}