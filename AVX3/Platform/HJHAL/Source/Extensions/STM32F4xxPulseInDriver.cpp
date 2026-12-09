/// STM32F4xx implementation of Pulse In Driver.
/// Current implementation requires input signal(s) connected to timer channel(s).
/// This can be extended to take input signal from an interrupt capable GPIO pin. See bA2 PulseInDriver for more detail.
///
/// PENDING: not all timer ports and channels are tested. Use with caution.
///

// Includes
#include "HJHAL/Extensions/STM32F4xxPulseInDriver.h"

// Must include this one after STM32F4xxPulseInDriver.h
#include "HJ_STM32F4xx.h"

#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Debug.h"

#include "HJDataUtilities/BitArithmetic.h"

using namespace HamJet::Drivers;

// Defines
// Un-define Rowley's Port mapping as it interferes with our Port enum
#undef TIM1
#undef TIM2
#undef TIM3
#undef TIM4
#undef TIM5
#undef TIM8


// Types

// External data

// Local data
STM32F4xxPulseInDriver* STM32F4xxPulseInDriver::_ppulseIn1;
STM32F4xxPulseInDriver* STM32F4xxPulseInDriver::_ppulseIn2;
STM32F4xxPulseInDriver* STM32F4xxPulseInDriver::_ppulseIn3;
STM32F4xxPulseInDriver* STM32F4xxPulseInDriver::_ppulseIn4;
STM32F4xxPulseInDriver* STM32F4xxPulseInDriver::_ppulseIn5;
STM32F4xxPulseInDriver* STM32F4xxPulseInDriver::_ppulseIn8;


// Constant data

// Global data

// Macros

// External Functions

extern "C"
{
    // 'C' ISR Vectors
    void TIM1_CC_ISR( void )
    {
        // This is needed 'cos of nested interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxPulseInDriver::_ppulseIn1->IsrFunc();
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in 'STM32F40_41xx.vec'
    CREATE_ALIAS( TIM1_CC_IRQHandler, TIM1_CC_ISR )

    void TIM2_ISR( void )
    {
        // This is needed 'cos of nested interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxPulseInDriver::_ppulseIn2->IsrFunc();
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in 'STM32F40_41xx.vec'
    CREATE_ALIAS( TIM2_IRQHandler, TIM2_ISR )

    void TIM3_ISR( void )
    {
        // This is needed 'cos of nested interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxPulseInDriver::_ppulseIn3->IsrFunc();
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in 'STM32F40_41xx.vec'
    CREATE_ALIAS( TIM3_IRQHandler, TIM3_ISR )

    void TIM4_ISR( void )
    {
        // This is needed 'cos of nested interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxPulseInDriver::_ppulseIn4->IsrFunc();
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in 'STM32F40_41xx.vec'
    CREATE_ALIAS( TIM4_IRQHandler, TIM4_ISR )

    void TIM5_ISR( void )
    {
        // This is needed 'cos of nested interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxPulseInDriver::_ppulseIn5->IsrFunc();
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in 'STM32F40_41xx.vec'
    CREATE_ALIAS( TIM5_IRQHandler, TIM5_ISR )

    void TIM8_CC_ISR( void )
    {
        // This is needed 'cos of nested interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxPulseInDriver::_ppulseIn8->IsrFunc();
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in 'STM32F40_41xx.vec'
    CREATE_ALIAS( TIM8_CC_IRQHandler, TIM8_CC_ISR )

}


// Local Functions

// Class Implementation

STM32F4xxPulseInDriver::STM32F4xxPulseInDriver( enum Port port,
                                                uint_fast8_t channelMask,
                                                uint_fast8_t invertMask ) :
    STM32F4xxTimerDriver( port, _status ),
    _ChannelMask( channelMask ),
    _InvertMask( invertMask )
{
    if ( ( _status == ErrorNo::ErrorOK ) &&
         ConfigureTimer( port, _peripheralInputFrequency, channelMask, 0 ) )
    {
        // Good to go!
        _status = ErrorOK;
    }
    else
    {
        // Invalid Device configuraion - this will disable all calls to the Driver
        _status = ErrorInvalidDevice;
    }
}

bool STM32F4xxPulseInDriver::ConfigureTimer( enum Port port, uint32_t timClk, uint32_t useMask, uint32_t invertMask )
{
    // Not used here.
    (void)invertMask;

    bool configOK = true;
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
    _timRegisters.PSC = (timClk / _TimerFrequency ) - 1;

    // Configure the individual channels of this (General-Purpose) Timer
    for (uint_fast8_t ccrIndex = 0; ccrIndex < NumChannelsPerTimer; ccrIndex++)
    {
        if (((0x01 << ccrIndex) & useMask) != 0)
        {
            // Determine which CCMR
            volatile uint32_t* pTIMxCCMRx = (ccrIndex < 2) ? &(_timRegisters.CCMR1) : &(_timRegisters.CCMR2);

            // Input Capture Mode configuration
            // First, disable the CCR
            _timRegisters.CCER &= ~(TIM_CCER_CC1E << (ccrIndex * 4));

            // Second, clear the entire Mode Register section
            *pTIMxCCMRx &= ~(0x00FF << ((ccrIndex & 1) * 8));
            // Now set to Input, with no tricky pin mapping
            *pTIMxCCMRx |= (1 << BIT_POSN(TIM_CCMR1_CC1S)) << ((ccrIndex & 1) * 8);

            // Rising edge first
            SetEdgeTrigger( ccrIndex, true );

            // Enable interrupt
            _timRegisters.DIER |= TIM_DIER_CC1IE << ccrIndex;

            // Enable Timer Interrupt with default priority
            switch ( port )
            {
            case Port::TIM1:
                NVIC_EnableIRQ( TIM1_CC_IRQn );
                _ppulseIn1 = this;
                break;
            case Port::TIM2:
                NVIC_EnableIRQ( TIM2_IRQn );
                _ppulseIn2 = this;
                break;
            case Port::TIM3:
                NVIC_EnableIRQ( TIM3_IRQn );
                _ppulseIn3 = this;
                break;
            case Port::TIM4:
                NVIC_EnableIRQ( TIM4_IRQn );
                _ppulseIn4 = this;
                break;
            case Port::TIM5:
                NVIC_EnableIRQ( TIM5_IRQn );
                _ppulseIn5 = this;
                break;
            case Port::TIM8:
                NVIC_EnableIRQ( TIM8_CC_IRQn );
                _ppulseIn8 = this;
                break;
            default:
                configOK = false;
                break;
            }

            // Set the Capture Compare Enable Bit
            _timRegisters.CCER |= TIM_CCER_CC1E << (ccrIndex * 4);
        }
    }
    // Turn the timer ON and leave it ON.
    // Note that multiple Input Captures may share the same Timer, but the
    // Timer cannot be used for anything else (such as PWM or HwTimer).
    _timRegisters.CR1 |= TIM_CR1_CEN;

    return configOK;
}

uint32_t STM32F4xxPulseInDriver::Period( uint_fast8_t channelIndex )
{
    uint32_t period = 0;
    if ( !_pulseInChannels[channelIndex].AgeTimer.IsExpired() &&
         ( _pulseInChannels[channelIndex].PositiveWidth != 0 ) &&
         ( _pulseInChannels[channelIndex].NegativeWidth != 0 ) )
    {
        period = _pulseInChannels[channelIndex].PositiveWidth + _pulseInChannels[channelIndex].NegativeWidth;
    }
    return period;
}

void STM32F4xxPulseInDriver::SetEdgeTrigger( uint_fast8_t channelIndex, bool raising )
{
    _pulseInChannels[channelIndex].Rising = raising;
    if ( !_pulseInChannels[channelIndex].Rising )
    {
        _timRegisters.CCER |= TIM_CCER_CC1P << ( channelIndex * 4 );
    }
    else
    {
        _timRegisters.CCER &= ~( TIM_CCER_CC1P << ( channelIndex * 4 ) );
    }
}


// 'channel' can be 1-4, which needs to be mapped to our index
bool STM32F4xxPulseInDriver::Frequency( uint32_t channel, uint32_t& frequency )
{
    if ( (channel < 1) || (NumChannelsPerTimer < channel) ||
         (((1 << (channel - 1)) & _ChannelMask) == 0) )
    {
        // Illegal Channel - abort and signal failure
        _status = ErrorNo::ErrorIllegal;
        return false;
    }
    // Our internal channel is index 0 based.
    uint32_t channelIndex = channel - 1;

    bool readOK = false;
    uint32_t period = Period( channelIndex );
    if ( _status != ErrorInvalidDevice )
    {
        // what's the supported range with 100kHz clock?
        frequency = (period > 0uL) ? _TimerFrequency / period : 0uL;
        readOK = true;
    }

    return readOK;
}

// 'channel' can be 1-4, which needs to be mapped to our index
bool STM32F4xxPulseInDriver::DutyCycle( uint32_t channel, uint16_t& dutyCycle )
{
    if ( (channel < 1) || (NumChannelsPerTimer < channel) ||
         (((1 << (channel - 1)) & _ChannelMask) == 0) )
    {
        // Illegal Channel - abort and signal failure
        _status = ErrorNo::ErrorIllegal;
        return false;
    }
    // Our internal channel is index 0 based.
    uint32_t channelIndex = channel - 1;

    bool readOK = false;
    uint32_t period = Period( channelIndex );
    if ( _status != ErrorInvalidDevice )
    {
        if ( period > 0uL )
        {
            uint_fast16_t dutyWidth = ( ( ( 1 << channelIndex ) & _InvertMask ) == 0 )
                                      ? _pulseInChannels[channelIndex].PositiveWidth
                                      : _pulseInChannels[channelIndex].NegativeWidth;

            // Scale to 0x0000 - 0xFFFF
            dutyCycle = (uint16_t)((uint32_t)dutyWidth * (uint32_t)BaseFSD / period);
        }
        else
        {
            dutyCycle = 0u;
        }
        readOK = true;
    }

    return readOK;
}

void STM32F4xxPulseInDriver::IsrFunc()
{
    // Record what channel(s) to handle
    uint_fast8_t interruptMask = ( ( _timRegisters.SR & ( TIM_SR_CC4IF + TIM_SR_CC3IF + TIM_SR_CC2IF + TIM_SR_CC1IF ) ) >> BIT_POSN(TIM_SR_CC1IF) );
    // Filter out the un-used ones
    uint_fast8_t checkMask = interruptMask & _ChannelMask;

    uint_fast16_t tickCount = _timRegisters.CNT;
    for ( uint_fast8_t ccrIndex = 0; ccrIndex < NumChannelsPerTimer; ccrIndex++ )
    {
        if ( ( ( 0x01 << ccrIndex ) & checkMask ) != 0 )
        {
            if ( !_pulseInChannels[ccrIndex].AgeTimer.IsActive() )
            {
                // Haven't had any data before or last pulse expired.
                // Sync the PreviousTickCount and start recording from the next width.
                // Nothing to do here...
            }
            else
            {
                // Signal width
                uint_fast16_t width = 0;
                // Handle timer counter wrap.
                if ( tickCount < _pulseInChannels[ccrIndex].PreviousTickCount )
                {
                    // Plus 1 because counter starts from 0
                    width = ( UINT16_MAX - _pulseInChannels[ccrIndex].PreviousTickCount ) + tickCount + 1;
                }
                else
                {
                    width = tickCount - _pulseInChannels[ccrIndex].PreviousTickCount;
                }

                /// _____          _____
                /// |    |         |    |
                /// |    |         |    |
                /// |    |_________|    |_________
                /// <- p-><-  n  -><- p-><-  n  ->
                if ( _pulseInChannels[ccrIndex].Rising )
                {
                    _pulseInChannels[ccrIndex].NegativeWidth = width;
                }
                else
                {
                    _pulseInChannels[ccrIndex].PositiveWidth = width;
                }
            }

            // Toggle trigger edge
            SetEdgeTrigger( ccrIndex, !_pulseInChannels[ccrIndex].Rising );

            _pulseInChannels[ccrIndex].PreviousTickCount = tickCount;
            _pulseInChannels[ccrIndex].AgeTimer.Start( _SignalTimeoutInMs );
        }
    }

    // Clear interrupt flags
    _timRegisters.SR = 0;
}
