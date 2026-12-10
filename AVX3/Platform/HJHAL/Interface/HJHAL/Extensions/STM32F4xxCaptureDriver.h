/// STM32F4xx implementation of Input Capture Driver.
///

#pragma once

// Includes
#include "HJHAL/CaptureDriver.h"
#include "HJHAL/Extensions/STM32F4xxTimerDriver.h"
#include "HamRTime/Patterns/Functor.h"


// Defines

// Types

/// Interface to the Input Capture implementation.
///
namespace HamJet::Drivers
{
    class STM32F4xxCaptureDriver : public CaptureDriver, public STM32F4xxTimerDriver
    {

    public:
        /// STM32F4xxCaptureDriver Constructor.
        ///
        /// "Inverted" means capture is on FALLING edge.
        /// Non-Inverted = capture on RISING edge.
        ///
        /// @param  port            Port that this driver uses
        /// @param  channelMask     Bit-mask of Capture channels to initialise. See the
        ///                         file header comment for mapping.
        /// @param  invertedMask    Bit-mask of used channels that are 'Inverted'.
        ///
        STM32F4xxCaptureDriver(enum Port port, uint_fast8_t channelMask, uint_fast8_t invertedMask );

        ~STM32F4xxCaptureDriver()
        {
            delete[] _pcaptureChannels;
        };

        virtual uint32_t Read(uint16_t channel, uint16_t* presults, uint_fast8_t count) const override;

        virtual uint32_t Received(uint16_t channel) const override;

        /// The maximum number of intervals is one less than the buffer depth
        /// (due to the fencepost thing). E.g. A buffer depth of 25 gives
        /// maximum intervals of 24.
        static constexpr uint_fast8_t BufferDepth = 25;

        /// By forcing the max count to be BufferDepth/2, we don't have to stop the
        /// DMA while we do this (the tail won't get over-written while we're using it)
        static constexpr uint_fast8_t MaxRead = (BufferDepth / 2);

        struct CaptureChannel
        {
            // 'Channel' is the Timer Channel (i.e. the CCR number [CCR1, CCR2, etc.])
            uint8_t Channel;
            uint8_t DMAStream;
            uint8_t DMAChannel;
            volatile uint32_t* pDMA_NDTR;
            uint32_t Received;
            uint16_t Data[BufferDepth];

            CaptureChannel() :
                // '0' marks as a "Free Channel"
                Channel( 0 )
            { }
        };

    private:
        /// Configures a TIM1-5 timer for Input Capture. The masks must be right-justified
        /// for this set of channels.
        bool ConfigureTimer( enum Port port, uint32_t timClk, uint_fast8_t useMask, uint_fast8_t invertMask ) override;

        /// Returns the current pulse count for the specified channel of
        /// the Capture Device, modulo the device's buffer depth.
        ///
        uint32_t PulseCount(uint16_t channel) const;

        /// Finds the object for the specified channel. Can also be used to find
        /// a free channel by passing in '0'
        CaptureChannel* FindChannel(uint16_t channel) const;

        // DMA callback function and functor
        HamJet::RTE::Patterns::Functor<STM32F4xxCaptureDriver, void, uint_fast8_t> _dmaTransferComplete;
        void DMATransferCompleteHandler(uint_fast8_t dmaStream);

        CaptureChannel* _pcaptureChannels;
        uint8_t _numChannels;

    };
}
// namespace HamJet::Drivers
