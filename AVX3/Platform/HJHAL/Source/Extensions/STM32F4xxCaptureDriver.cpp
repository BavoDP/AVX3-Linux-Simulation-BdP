/// STM32F4xx implementation of Input Capture Driver.
///

// Includes

#include "HJHAL/Extensions/STM32F4xxCaptureDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"
#include "HJHAL/Extensions/STM32F4xxDMADriver.h"

// Must include this one after STM32F4xxCaptureDriver.h
#include "HJ_STM32F4xx.h"

#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Math;
using namespace HamJet::Drivers;

// Defines
// Un-define Rowley's Port mapping as it interferes with our Port enum
#undef TIM1
#undef TIM2
#undef TIM3
#undef TIM4
#undef TIM5
#undef TIM8


// Class Implementation

/// STM32F4xxCaptureDriver Constructor
///
STM32F4xxCaptureDriver::STM32F4xxCaptureDriver( enum Port port,
                                                uint_fast8_t channelMask,
                                                uint_fast8_t invertedMask ) :
    STM32F4xxTimerDriver( port, _status ),
    _dmaTransferComplete(this, &STM32F4xxCaptureDriver::DMATransferCompleteHandler),
    _numChannels(0)
{
    if ( ( _status == ErrorNo::ErrorOK ) &&
         ConfigureTimer( port, _peripheralInputFrequency, channelMask, invertedMask ) )
    {
        // Good to go!
        _status = ErrorOK;
    }
    else
    {
        _status = ErrorIllegal;
    }
}

/// Read the last 'count' periods from the Capture Device.
/// @see    CaptureDriver::Read()
///
uint_fast8_t STM32F4xxCaptureDriver::Read(uint16_t channel, uint16_t* presults, uint_fast8_t count) const
{
    if ( ( count == 0 ) || ( count > MaxRead ) || ( _status != ErrorOK ) )
    {
        _DEBUG_ASSERT_(false);
        return 0;
    }

    CaptureChannel* pchannel = FindChannel(channel);

    if ( pchannel == nullptr )
    {
        _DEBUG_ASSERT_(false);
        return 0;
    }

    uint_fast8_t index = BufferDepth - *( pchannel->pDMA_NDTR);

    if ( count > Received( channel ) )
    {
        count = Received(channel);
    }

    // Index currently points at 'head' - I.e. next location to be written to
    // Point it at the last bit if data we got
    if (index == 0)
    {
        index = BufferDepth;
    }
    index--;
    for (uint_fast8_t i = 0; i < count; i++)
    {
        // Read the first capture point
        *presults = pchannel->Data[index];
        // Index the previous
        if (index == 0)
        {
            index = BufferDepth;
        }
        index--;
        // Subtract the previous capture point from the first
        // This then becomes the first point for the next reading
        *presults -= pchannel->Data[index];
        presults++;
    }

    return count;
}

/// Get the running count of the number of pulses seen on a channel,
/// modulo the buffer depth.
/// @see    CaptureDriver::PulseCount()
///
uint_fast8_t STM32F4xxCaptureDriver::PulseCount(uint16_t channel) const
{
    CaptureChannel* pchan = FindChannel(channel);
    if (pchan == nullptr)
    {
        _DEBUG_ASSERT_(false);
        return 0;
    }
    uint_fast8_t count =  BufferDepth - *(pchan->pDMA_NDTR);
    return count;
}


STM32F4xxCaptureDriver::CaptureChannel* STM32F4xxCaptureDriver::FindChannel(uint16_t channel) const
{
    for (CaptureChannel* pchannel = _pcaptureChannels; pchannel < (_pcaptureChannels + _numChannels); pchannel++)
    {
        if (pchannel->Channel == channel)
        {
            return pchannel;
        }
    }
    _DEBUG_ASSERT_(false);
    return nullptr;
}

bool STM32F4xxCaptureDriver::ConfigureTimer( enum Port port, uint32_t timClk, uint32_t useMask, uint32_t invertMask )
{
    if ( (useMask & ((1 << NumChannelsPerTimer) - 1)) == 0 )
    {
        // WTF???
        return false;
    }

    // Clock Division = 0 (fDTS = fCK_INT)
    // Auto-Reload Preload = NOT buffered
    // Edge-Aligned mode
    // Direction = UP
    // One Pulse Mode = Off
    // Update Request can be anything
    // Update Event = Enabled
    // Counter Disabled (for now)
    _timRegisters.CR1 = 0;

    // TI1 is TIMx:CH1 (NO Xor-ing)
    // Master Mode  = RESET
    // CCDS = DMA on CCx event
    _timRegisters.CR2 = 0;

    // Free-Running Period
    _timRegisters.ARR = 0xFFFFu;
    // Scale to Input Capture Frequency
    // Equation see ST_STM32F405xx_RefMan - Rev 11 - Section 18.4.11
    _timRegisters.PSC = (timClk / Frequency) - 1;

    _numChannels = Min( CountSetBits( useMask ), NumChannelsPerTimer );
    // Allocate memory for the capture data USING NEW
    // We have thought about this, and there isn't a better way of doing it!
    // The other options would be:
    // a) Just make this array size 4 (the max number of channels)
    //    - this wastes 192 Bytes if only one channel is used
    // b) Have this array defined in generated code
    //    - doesn't fit the AVX3 model
    _pcaptureChannels = new CaptureChannel[_numChannels]();

    // Configure the individual channels of this (General-Purpose) Timer
    for (uint_fast8_t ccrIndex = 0; ccrIndex < NumChannelsPerTimer; ccrIndex++)
    {
        if (((0x01 << ccrIndex) & useMask) != 0)
        {
            // Determine which CCMR
            volatile uint32_t* pTIMxCCMRx = (ccrIndex < 2) ? &(_timRegisters.CCMR1) : &(_timRegisters.CCMR2);
            // Determine which CCR
            volatile uint32_t* pTIMxCCRx = (volatile uint32_t*)&_timRegisters.CCR1 + ccrIndex;

            // I/O was initialised in HAL::Init()
            // ... Including any necessary IO re-map

            // Input Capture Mode configuration
            // First, disable the CCR
            _timRegisters.CCER &= ~(TIM_CCER_CC1E << (ccrIndex * 4));

            // Second, clear the entire Mode Register section
            *pTIMxCCMRx &= ~(0x00FF << ((ccrIndex & 1) * 8));
            // Now set to Input, with no tricky pin mapping
            *pTIMxCCMRx |= (1 << BIT_POSN(TIM_CCMR1_CC1S)) << ((ccrIndex & 1) * 8);
            // I/P Filter samples at fCK_INT, length N=8; No prescaler (capture every valid transition)
            *pTIMxCCMRx |= (3 << BIT_POSN(TIM_CCMR1_IC1F)) << ((ccrIndex & 1) * 8);

            // Configure DMA Stream (16-Bit; Circular; Peripheral->Memory; NO ISR)
            // Determine the DMA stream
            uint32_t portNum = PortNumber( port );
            uint_fast8_t dmaStream = DMAStreamMap[portNum -1][ccrIndex];
            uint_fast8_t dmaChannel = DMAChannelMap[portNum -1][ccrIndex];
            // Not all timer CCRs have a DMA - if this channel doesn't have a DMA, the DMA driver will
            // catch it as the DMA stream and channel will be out of range.
            STM32F4xxDMADriver* pdma = new STM32F4xxDMADriver(dmaStream, dmaChannel,
                                                            STM32F4xxDMADriver::XferSize16bit, true, false,
                                                             pTIMxCCRx, &_dmaTransferComplete);
            // Find a free buffer
            CaptureChannel* pchannel = FindChannel(0);
            pchannel->Received = 0;
            pchannel->Channel = ccrIndex + 1;
            pchannel->DMAStream = dmaStream;
            pchannel->DMAChannel = dmaChannel;
            // Pending: NCF: this is pretty ugly, everywhere else outside of the DMA driver
            // there is no knowledge of DMA1 and DMA2 (they appear as one big combined DMA).
            // Also, where the split between the DMAs is should also be privy to the DMA driver.
            // This was taken from the STM32F10x driver, so its in there too!
            // PENDING:(NE) - Agree. Probably makes sense to expose either the NDTR value or the DMA_Stream_TypeDef
            if (dmaStream > 7)
            {
                pchannel->pDMA_NDTR = (uint32_t*)&(DMA2_Streamx[dmaStream - 8].NDTR);
            }
            else
            {
                pchannel->pDMA_NDTR = (uint32_t*)&(DMA1_Streamx[dmaStream].NDTR);
            }
            // Priority = Medium
            // Memory Increment = ENABLED
            // Memory base Address = Capture Buffer
            // Transfer Count = Capture Buffer Depth
            pdma->Start(STM32F4xxDMADriver::PriorityMedium, true, pchannel->Data, BufferDepth);

            // Enable DMA Request
            _timRegisters.DIER |= TIM_DIER_CC1DE << ccrIndex;

            // "Inverted" means trigger on FALLING edge - Non-Inverted = RISING edge
            if (((0x01 << ccrIndex) & invertMask) != 0)
            {
                // IS inverted
                _timRegisters.CCER |= TIM_CCER_CC1P << (ccrIndex * 4);
            }
            else
            {
                // Active High
                _timRegisters.CCER &= ~(TIM_CCER_CC1P << (ccrIndex * 4));
            }
            // Set the Capture Compare Enable Bit
            _timRegisters.CCER |= TIM_CCER_CC1E << (ccrIndex * 4);
        }
    }
    // Turn the timer ON and leave it ON.
    // Note that multiple Input Captures may share the same Timer, but the
    // Timer cannot be used for anything else (such as PWM or HwTimer).
    _timRegisters.CR1 |= TIM_CR1_CEN;

    return true;
}


void STM32F4xxCaptureDriver::DMATransferCompleteHandler(uint_fast8_t dmaStream)
{
    for (CaptureChannel* pchannel = _pcaptureChannels; pchannel < (_pcaptureChannels + _numChannels); pchannel++)
    {
        if (pchannel->DMAStream == dmaStream)
        {
            pchannel->Received += BufferDepth;
        }
    }
}

uint32_t STM32F4xxCaptureDriver::Received(uint16_t channel) const
{
    if (_status != ErrorOK)
    {
        _DEBUG_ASSERT_(false);
        return 0;
    }

    CaptureChannel* pchannel = FindChannel(channel);

    if (pchannel == nullptr)
    {
        _DEBUG_ASSERT_(false);
        return 0;
    }
    return pchannel->Received + PulseCount(channel);
}
