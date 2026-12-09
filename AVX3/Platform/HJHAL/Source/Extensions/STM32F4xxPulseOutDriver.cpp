/// STM32F4xx implementation of PulseOut Driver.
/// Initially based off STM32F3xxPulseOutDriver which was based off STM32F1xxPulseOutDriver.cpp which was written for BA2
///

// Includes
#include "HJHAL/Extensions/STM32F4xxPulseOutDriver.h"

// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F4xx.h"
// Access to the Clock Driver for setting frequencies and bit-rates
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/OSAL.h"
#include "HamRTime/Math/Math.h"

// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enums
#undef TIM9
#undef TIM10
#undef TIM11

#undef GPIOA
#undef GPIOB
#undef GPIOC
#undef GPIOD
#undef GPIOE
#undef GPIOF
#undef GPIOG
#undef GPIOH
#undef GPIOI

using HamJet::Drivers::STM32F4xxPulseOutDriver;
using HamJet::RTE::OSAL;
using namespace HamJet::RTE::Math;


// Local data
STM32F4xxPulseOutDriver* STM32F4xxPulseOutDriver::_pinstances[];

// Use 720000 as the default as it is PCLK2 / 100, which gives us the count requirement for 100Hz
uint32_t STM32F4xxPulseOutDriver::_tickleTime = 720000;


// External Functions

extern "C"
{
// 'C' ISR Vectors
void TIM9_ISR( void )
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    if ( STM32F4xxPulseOutDriver::Instance( 0 ) != nullptr )
    {
        STM32F4xxPulseOutDriver::Instance( 0 )->ISRMatch();
    }
    else
    {
        // Pulse out not set up for this timer
        _DEBUG_ASSERT_(false);
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS( TIM1_BRK_TIM9_IRQHandler, TIM9_ISR )

void TIM10_ISR( void )
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    if ( STM32F4xxPulseOutDriver::Instance( 1 ) != nullptr )
    {
        STM32F4xxPulseOutDriver::Instance( 1 )->ISRMatch();
    }
    else
    {
        // Pulse out not set up for this timer
        _DEBUG_ASSERT_( false );
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS( TIM1_UP_TIM10_IRQHandler, TIM10_ISR )

void TIM11_ISR( void )
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    if ( STM32F4xxPulseOutDriver::Instance( 2 ) != nullptr )
    {
        STM32F4xxPulseOutDriver::Instance( 2 )->ISRMatch();
    }
    else
    {
        // Pulse out not set up for this timer
        _DEBUG_ASSERT_( false );
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS( TIM1_TRG_COM_TIM11_IRQHandler, TIM11_ISR )
}


// Local Functions

// Class Implementation

STM32F4xxPulseOutDriver::STM32F4xxPulseOutDriver( enum STM32F4xxGPIODriver::Port gpioPort, enum TIMPort timPort,
                                                  uint_fast8_t gpioPinNumber, bool isInverted ) :
    STM32F4xxTimerDriver( static_cast<Port>( timPort ), _status ),
    _ioBase( *(struct GPIORegisters*)gpioPort ),
    _gpioPin( gpioPinNumber ),
    _isInverted( isInverted )
{
    if ( ( _status == ErrorNo::ErrorOK ) &&
         ConfigureTimer( static_cast<Port>( timPort ), _peripheralInputFrequency, 0, 0 ) )
    {
        // Good to go!
        _status = ErrorOK;
    }
    else
    {
        _status = ErrorIllegal;
    }
}


bool STM32F4xxPulseOutDriver::SetFrequency( int32_t milliHertz /*=INT32_MAX*/ )
{
    // If no freq value is given, assume that we want to keep the frequency the same as it was
    if ( milliHertz == INT32_MAX )
    {
        milliHertz = _frequency;
    }
    _DEBUG_ASSERT_( _sequenceLength > 0 );
    // Avoid a devide-by-zero from an evil sequence. This value defaults to '1' at construction.
    if ( _sequenceLength == 0 )
    {
        _sequenceLength = 1;
    }

    uPClockDriver* pclockDriver = STM32F4xxuPClockDriver::GetInstance();
    uint32_t apbPrescaler = ( RCC->CFGR & RCC_CFGR_PPRE2 ) >> BIT_POSN( RCC_CFGR_PPRE2 );

    // If apbPrescaler is 0b0xx then the prescaler is 1
    // We need clock as a uint64_t as we're about to multiply it and then divide it by UINT32_MAX
    uint64_t clock = 0;
    if ( ( apbPrescaler >> 2 ) == 0 )
    {
        clock = static_cast<uint64_t>( pclockDriver->GetClock(STM32F4xxuPClockDriver::ClockId::PCLK2) );
    }
    else
    {
        // Any prescaler other than 1 multiplies pclk by 2
        clock = static_cast<uint64_t>( pclockDriver->GetClock(STM32F4xxuPClockDriver::ClockId::PCLK2) ) * 2;
    }

    _tickleTime = clock / 100;
    uint32_t minimumFrequency = clock * 1000 * _sequenceMaximum / UINT32_MAX / _sequenceLength;

    if ( ( milliHertz == 0 ) || ( Abs( milliHertz ) < minimumFrequency ) || ( _pulseCount < 2 ) )
    {
        _stopped = true;
        _sequenceScale = 0;
    }
    else
    {
        _sequenceScale = ( ( clock * 10 * 1000 / Abs( milliHertz * _sequenceLength ) ) + 5 ) / 10;
        _stopped = ( _sequenceScale < ( _TimeCompensation+_TimeCompensation / 2 ) );
    }

    if ( _stopped )
    {
        _frequency = 0;
    }
    else
    {
        if ( milliHertz != _frequency )
        {
            _frequency = milliHertz;

            // Interrupt the current time interval if the RPM is a lot faster.
            uint32_t reducedtime = _sequenceScale * _sequenceMaximum;

            _remainingTime -= _timRegisters.CNT * _timRegisters.PSC + ( _timRegisters.PSC >> 1 );

            if ( _remainingTime > reducedtime )
            {
                _remainingTime = reducedtime;
            }
            // Otherwise, the _remainingTime remains the same - no else statement required
            SetNextISR();
        }
        // No else statement required as this means Frequency has already been set correctly
    }

    return !_stopped;
}


bool STM32F4xxPulseOutDriver::SetSequence( const uint16_t* psequence /*=nullptr*/, uint_fast8_t nsequence /*=0*/ )
{
    // These if statements are to account for the default values
    // If either default value is given, the sequence and number of pulses will remain the same as previous
    // Hence, no else statement required
    if ( psequence != nullptr && nsequence > 0 )
    {
        _pulseCount = Min( nsequence, _MaxSequenceLength );
        for ( uint_fast8_t i = 0; i < _pulseCount; i++ )
        {
            _sequence[i] = psequence[i];
        }
        _DEBUG_ASSERT_( _pulseCount >= 2 );
    }

    // Add up sequence length to help with scaling later
    _sequenceLength = 0;
    _sequenceMaximum = 0;

    for ( uint_fast8_t t = 0; t < _pulseCount; t++ )
    {
        _sequenceLength += _sequence[t];

        if ( psequence[t] > _sequenceMaximum )
        {
            _sequenceMaximum = _sequence[t];
        }
        // No else statement required as no change to SequenceMaximum otherwise
    }
    return ( _pulseCount >= 2 );
}


bool STM32F4xxPulseOutDriver::ConfigureTimer( enum Port port, uint32_t timClk, uint_fast8_t channelMask, uint_fast8_t invertedMask )
{
    // Not used - all we need to do here is set up the Interrupt and switch the thing ON!
    (void)timClk;
    (void)channelMask;
    (void)invertedMask;

    bool configOK = true;

    // Enable Interrupts,
    _timRegisters.DIER = TIM_DIER_CC1IE;

    switch ( port )
    {
        case Port::TIM9:
            // Enable IRQ Channel
            NVIC_SetPriority( TIM1_BRK_TIM9_IRQn, NVIC_EncodePriority( NVIC_GetPriorityGrouping(), _PrePriority, _SubPriority ) );
            NVIC_EnableIRQ( TIM1_BRK_TIM9_IRQn );
            // Generate pointer for ISR
            _pinstances[0] = this;
            break;
        case Port::TIM10:
            // Enable IRQ Channel
            NVIC_SetPriority( TIM1_UP_TIM10_IRQn, NVIC_EncodePriority( NVIC_GetPriorityGrouping(), _PrePriority, _SubPriority ) );
            NVIC_EnableIRQ( TIM1_UP_TIM10_IRQn );
            // Generate pointer for ISR
            _pinstances[1] = this;
            break;
        case Port::TIM11:
            // Enable IRQ Channel
            NVIC_SetPriority( TIM1_TRG_COM_TIM11_IRQn, NVIC_EncodePriority( NVIC_GetPriorityGrouping(), _PrePriority, _SubPriority ) );
            NVIC_EnableIRQ( TIM1_TRG_COM_TIM11_IRQn );
            // Generate pointer for ISR
            _pinstances[2] = this;
            break;
        default:
            configOK = false;
            break;
    }
    if ( configOK )
    {
        // Set the default sequence
        SetSequence();

        ISRMatch();

        // Turn the timer ON and leave it ON!
        _timRegisters.CR1 = TIM_CR1_CEN;
    }
    return configOK;
}


void STM32F4xxPulseOutDriver::Step()
{
    // Increment or Decrement and wrap counter
    if ( _frequency > 0 )
    {
        _count++;
        if ( _count >= _pulseCount )
        {
            _count = 0;
        }
        // No else statement required as Count continues to count up
    }
    else
    {
        _count--;
        if ( _count < 0 )
        {
            // Avoid an out-of-bounds access if -ve frequency is set with no sequemce
            _count = ( _pulseCount > 0 ) ? ( _pulseCount - 1 )
                                         : 0;
        }
        // No else statement required as Count continues to count down
    }

    // Set output pin (Absolute Method)
    // No else statement required as no need to turn on the pulse out if stopped
    if ( !_stopped )
    {
        // If count is an odd number => inactive state
        if ( _count & 0x01 )
        {
            // SET the Pin IF Inverted, otherwise RESET the Pin
            _ioBase.BSRR = 1 << ( _isInverted ? _gpioPin : ( _gpioPin + 16 ) );
        }
        // If count is an even number => active state)
        else
        {
            // RESET the Pin IF Inverted, otherwise SET the Pin
            _ioBase.BSRR = 1 << ( _isInverted ? ( _gpioPin + 16 ) : _gpioPin );
        }

        // Reload timer
        _remainingTime = _sequenceScale * _sequence[_count];
    }
    else
    {
        // 100 Hz Tickle time
        _remainingTime = _tickleTime;
    }
}

void STM32F4xxPulseOutDriver::SetNextISR()
{
    if ( _remainingTime > UINT16_MAX )
    {
        uint16_t remainingTimeSquareRoot = SquareRoot( _remainingTime );
        _timRegisters.PSC = remainingTimeSquareRoot;
        _timRegisters.CCR1 = remainingTimeSquareRoot;
        _timRegisters.CNT = 0;
    }
    else
    {
        _timRegisters.PSC = 0;
        _timRegisters.CCR1 = (uint16_t)_remainingTime - _TimeCompensation;
        _timRegisters.CNT = 0;
    }
    // Update registers
    _timRegisters.EGR |= 1 << BIT_POSN( TIM_EGR_UG );
}


void STM32F4xxPulseOutDriver::ISRMatch()
{
    Step();
    SetNextISR();
    _timRegisters.SR = 0;
}
