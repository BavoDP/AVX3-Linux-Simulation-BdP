/// STM32F3xx implementation of USART Driver.
///
/// @file   STM32F3xxUSARTDriver.cpp
/// @date   10/03/2015
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F3xxUSARTDriver.h"
#include "HJHAL/Extensions/STM32F3xxuPClockDriver.h"
#include "HJHAL/Extensions/STM32F3xxuPDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F3xx.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/OSAL.h"

#include "HJDataUtilities/BitArithmetic.h"


// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef USART1
#undef USART2
#undef USART3
#undef UART4
#undef UART5

using HamJet::Drivers::STM32F3xxUSARTDriver;
using HamJet::RTE::Blocking::ISettable;


// Local data
STM32F3xxUSARTDriver* STM32F3xxUSARTDriver::_pusart1;
STM32F3xxUSARTDriver* STM32F3xxUSARTDriver::_pusart2;
STM32F3xxUSARTDriver* STM32F3xxUSARTDriver::_pusart3;
STM32F3xxUSARTDriver* STM32F3xxUSARTDriver::_puart4;
STM32F3xxUSARTDriver* STM32F3xxUSARTDriver::_puart5;


// External Functions

extern "C"
{
// 'C' ISR Vectors

void USART1_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F3xxUSARTDriver::_pusart1->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(USART1_IRQHandler, USART1_ISR)

void USART2_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F3xxUSARTDriver::_pusart2->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(USART2_IRQHandler, USART2_ISR)

void USART3_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F3xxUSARTDriver::_pusart3->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(USART3_IRQHandler, USART3_ISR)

void UART4_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F3xxUSARTDriver::_puart4->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(UART4_IRQHandler, UART4_ISR)

void UART5_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F3xxUSARTDriver::_puart5->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(UART5_IRQHandler, UART5_ISR)

}   // extern "C"


// Local Functions

// Class Implementation

/// STM32F3xxUSARTDriver Constructor
///
STM32F3xxUSARTDriver::STM32F3xxUSARTDriver(STM32F3xxUSARTDriver::Port port,
                                        HamJet::RTE::Blocking::ISettable* prxEvent,
                                        uint32_t baudRate,
                                        HamJet::RTE::Collections::BaseMinQueue<uint8_t>& rxBuffer,
                                        HamJet::RTE::Collections::BaseMinQueue<uint8_t>& txBuffer,
                                        USARTDriver::Config config /*=USARTDriver::Config::DefaultConfig*/)
    : USARTDriver(prxEvent),
      _usartBase(*(USARTRegisters*)static_cast<uint32_t>(port)),
      _rxBuffer(rxBuffer),
      _txBuffer(txBuffer),
      _rxOverrunBucket(_LeakyBucketIncrement, _LeakyBucketDecrement),
      _txOverrunBucket(_LeakyBucketIncrement, _LeakyBucketDecrement),
      _receiveErrorBucket(_LeakyBucketIncrement, _LeakyBucketDecrement)
{
    // This USART Driver supports these errors...
    RxOverruns = 0;
    ReceiveErrors = 0;;
    TxOverruns = 0;

    IRQn_Type irqChannel;
    uint32_t clock;

    if (port == Port::USART1)
    {
        // USART1 is on High-Speed APB2 (PCLK2)
        // Enable USART1 clock
        RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
        // Reset USART1 Peripheral
        RCC->APB2RSTR = RCC_APB2RSTR_USART1RST;
        RCC->APB2RSTR = 0;

        irqChannel = USART1_IRQn;
        clock = STM32F3xxuPClockDriver::GetInstance()->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK2);
        // Save the 'this' pointer for ISRs to use
        _pusart1 = this;
    }
    else
    {
        // All the other USARTs are on APB1
        uint32_t bit = 0;

        if (port == Port::USART2)
        {
            bit = RCC_APB1RSTR_USART2RST;
            irqChannel = USART2_IRQn;
            // Save the 'this' pointer for ISRs to use
            _pusart2 = this;
        }
        else if (port == Port::USART3)
        {
            bit = RCC_APB1RSTR_USART3RST;
            irqChannel = USART3_IRQn;
            // Save the 'this' pointer for ISRs to use
            _pusart3 = this;
        }
        else if (port == Port::UART4)
        {
            bit = RCC_APB1RSTR_UART4RST;
            irqChannel = UART4_IRQn;
            // Save the 'this' pointer for ISRs to use
            _puart4 = this;
        }
        else if (port == Port::UART5)
        {
            bit = RCC_APB1RSTR_UART5RST;
            irqChannel = UART5_IRQn;
            // Save the 'this' pointer for ISRs to use
            _puart5 = this;
        }
        else
        {
            _DEBUG_ASSERT_(false);
            irqChannel = NonMaskableInt_IRQn;
        }
        // Enable USARTx clock
        RCC->APB1ENR |= bit;
        // Reset USARTx Peripheral
        RCC->APB1RSTR = bit;
        RCC->APB1RSTR = 0;
        clock = STM32F3xxuPClockDriver::GetInstance()->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK1);
    }
    // Enable the USARTx Interrupt
    NVIC_SetPriority(irqChannel, NVIC_EncodePriority(STM32F3xxuPDriver::NVICPriorityGrouping, _PrePriority, _SubPriority));
    NVIC_EnableIRQ(irqChannel);

    // Configure the USART
    // -------------------
    bool over8 = false;
    _usartBase.BRR = DetermineBRR(clock, baudRate, over8);
    _usartBase.CR3 = DetermineCR3(config);
    _usartBase.CR2 = DetermineCR2(config);
    _usartBase.CR1 = DetermineCR1(config, over8);

    // Enable the USART
    // ----------------
    _usartBase.CR1 |= USART_CR1_UE;
}


/// Read up to the specified number of bytes from the USART input buffer.
/// If there are less than the requested number of bytes available - the
/// driver reads what is there and returns immediately.
int STM32F3xxUSARTDriver::Read(uint8_t* pbuffer, uint32_t count)
{
    uint32_t got = 0;
    while (count > got && !_rxBuffer.IsEmpty())
    {
        *pbuffer++ = *_rxBuffer.Tail();
        _rxBuffer.Dequeue();
        ++got;
    }
    return got;
}

/// Write the specified number of bytes to the USART output buffer and send.
/// If less than the specified number of bytes can be written - the driver
/// writes what it can and returns immediately.
int STM32F3xxUSARTDriver::Write(const uint8_t* pbuffer, uint32_t count)
{
    auto result = _txBuffer.Add(pbuffer, count);

    // Kick the USART into action by enabling the USART 'Transmit Empty'
    // interrupt. If we're already tx'ing this will have no effect...
    _usartBase.CR1 |= USART_CR1_TXEIE;

    // Tx Over-run - Record
    if (result < count)
    {
        TxOverruns += (count - result);
        _txOverrunBucket.Increment();
    }
    else
    {
        // No tx overrun - empty the bucket a bit
        _txOverrunBucket.Decrement();
    }
    return result;
}

/// Check the receive data buffer for available bytes to read.
bool STM32F3xxUSARTDriver::HasReceiveData()
{
    return !_rxBuffer.IsEmpty();
}

/// Flush the USART output buffer. This will block until ALL queued data has
/// been sent and the output buffer is empty.
void STM32F3xxUSARTDriver::Flush()
{
    // Poll the TXE Interrupt Enable bit to detect when Tx gets turned off (it
    // gets turned off in the ISR when the Tx Q is empty).
    // DO NOT poll the _txBuffer Queue!!! GCC just can't help itself from
    // optimising the repeated polls out for the Release build - and you end
    // up ALWAYS hitting the Watchdog here...
    while ((_usartBase.CR1 & USART_CR1_TXEIE) != 0)
    {
        ;
    }
    // The count-out value is arbitrary - all we really need is a delay
    // to allow the last byte to be clocked out (which MUST be shorter
    // than the Watchdog Timeout)
    for (uint32_t countout = 0; ((_usartBase.ISR & USART_ISR_TC) == 0) && (countout < 500); countout++)
    {
        ;
    }
}

bool STM32F3xxUSARTDriver::SetBaudRate(uint32_t baudRate)
{
    // Not Implemented.
    _DEBUG_ASSERT_(false);
    return false;
}

uint32_t STM32F3xxUSARTDriver::AvailableTxSpace()
{
    return _txBuffer.Available();
}

bool STM32F3xxUSARTDriver::HasFault() const
{
    return ( _txOverrunBucket.IsFaulty() || _rxOverrunBucket.IsFaulty() || _receiveErrorBucket.IsFaulty()  );
}


uint32_t STM32F3xxUSARTDriver::DetermineBRR(uint32_t clock, uint32_t baud, bool& over8Required)
{
    if ((clock / baud) >= 16)
    {
        over8Required = false;
        return clock / baud;
    }
    _DEBUG_ASSERT_(((2 * clock) / baud) >= 16);
    over8Required = true;
    uint32_t usartDiv = (2 * clock) / baud;
    return ((usartDiv & 0x000F) >> 1) + (usartDiv & 0xFFF0);
}

uint32_t STM32F3xxUSARTDriver::DetermineCR1(USARTDriver::Config config, bool over8)
{
    // Driver Enable times = 0 (not used)
    // Default Oversampling = 16 x
    // Character Match is DISABLED
    // Mute Mode is DISABLED (Rx'er in active mode permanently)
    // USART not able to wake up the MCU from Stop mode
    // Default Word Length = 1 Start, 8 Data
    // Default Parity = None
    // Default Rx and Tx ENABLED (and the Rx Interrupt)
    uint32_t cr1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;

    if (over8)
    {
        cr1 |= USART_CR1_OVER8;
    }

    // Now disable the Rx and/or Tx bits we don't want
    if ((config & Config::TransferMode) == Config::RxOnlySimplex)
    {
        // Rx ONLY - disable Tx
        cr1 &= ~USART_CR1_TE;
    }
    else if ((config & Config::TransferMode) == Config::TxOnlySimplex)
    {
        // Tx ONLY - disable Rx
        cr1 &= ~(USART_CR1_RE | USART_CR1_RXNEIE);
    }
    else
    {
    }

    if ((config & Config::DataBits) == Config::DataBits7)
    {
        cr1 |= USART_CR1_M1;
    }
    else if ((config & Config::DataBits) == Config::DataBits9)
    {
        cr1 |= USART_CR1_M0;
    }
    else
    {
    }

    if ((config & Config::Parity) != Config::ParityOff)
    {
        cr1 |= USART_CR1_PCE;
        // Default ('0') is for EVEN parity - check if we need ODD
        if ((config & Config::Parity) == Config::ParityOdd)
        {
            cr1 |= USART_CR1_PS;
        }
    }

    return cr1;
}

uint32_t STM32F3xxUSARTDriver::DetermineCR2(USARTDriver::Config config)
{
    // Node Address is un-used
    // Rx'er Timeout = Disabled
    // Auto Baud Rate Mode = Disabled
    // No Binary Data, Tx Pin, or Rx Pin inversion
    // Tx and Rx pins NOT swapped
    // LIN Mode = OFF
    // Default Data Direction = LSBit First
    // Default STOP = 1 stop bit
    // Default CLKEN = SCLK disabled
    // Default CPOL = Idle Low
    // Default CPHA = Data capture on 1st edge
    // Default LBCL = Don't output last bit clock pulse
    uint32_t cr2 = 0;

    if ((config & Config::StopBits) == Config::StopBits1Half)
    {
        cr2 |= USART_CR2_STOP;
    }
    else if ((config & Config::StopBits) == Config::StopBits2)
    {
        cr2 |= USART_CR2_STOP_1;
    }
    else
    {
    }

    if ((config & Config::SynchronousMode) != 0)
    {
        cr2 |= USART_CR2_CLKEN;
        if ((config & Config::ClockLastBit) != 0)
        {
            cr2 |= USART_CR2_LBCL;
        }
        if ((config & Config::ClockModeCPHA) != 0)
        {
            cr2 |= USART_CR2_CPHA;
        }
        if ((config & Config::ClockModeCPOL) != 0)
        {
            cr2 |= USART_CR2_CPOL;
        }
    }

    if ((config & Config::MSBitFirst) != 0)
    {
        cr2 |= USART_CR2_MSBFIRST;
    }

    return cr2;
}

uint32_t STM32F3xxUSARTDriver::DetermineCR3(USARTDriver::Config config)
{
    // Overrun Error is ENABLED
    // Hardware Flow Control = None
    // No DMA, IrDA, Smartcard, or any fancy stuff
    // Default Transfer Mode = Full Duplex
    uint32_t cr3 = 0;

    if ((config & Config::TransferMode) == Config::HalfDuplex)
    {
        // Can't combine Single-Wire Half-Duplex and Synchronous Mode (CLKEN).
        // See the STM32F3xx Reference Manual.
        // PENDING:(WLF:) REQUIRE??? Or ASSERT???
        _TRACE_ASSERT_((config & Config::SynchronousMode) == 0);
        cr3 |= USART_CR3_HDSEL;
    }

    return cr3;
}


void STM32F3xxUSARTDriver::IsrFunc()
{
    USART_TypeDef& base = _usartBase;
    uint32_t status = base.ISR;

    // See what caused the IRQ
    if ((status & USART_ISR_ORE) != 0)
    {
        // Rx'er Over-run
        ++RxOverruns;
        _rxOverrunBucket.Increment();
        // Clear the ORE bit by writing '1' to ORECF
        base.ICR |= USART_ICR_ORECF;
        // PENDING:(WLF:) Do we need to clear the flag again??? Or does it auto-clear???
        // The manual is unclear...
    }
    if ((status & (USART_ISR_NE | USART_ISR_FE | USART_ISR_PE)) != 0)
    {
        // Rx'er Error
        ++ReceiveErrors;
        _receiveErrorBucket.Increment();
        // Clear the errant bit(s) by writing '1' to ORECF
        base.ICR |= (status & (USART_ISR_NE | USART_ISR_FE | USART_ISR_PE));
        // PENDING:(WLF:) Do we need to clear the flags again??? Or do they auto-clear???
        // The manual is unclear...
    }
    // Check for RXNE doesn't need to be conditioned by RXNEIE as it's only set when we
    // actually have to do something
    if ((status & USART_ISR_RXNE) != 0)
    {
        // Rx'er Not Empty (something has been received)
        // Read the data to clear the interrupt
        uint16_t data = base.RDR;

        if (!_rxBuffer.IsFull())
        {
            *_rxBuffer.Head() = (uint8_t)data;
            _rxBuffer.Enqueue();
            ++ReceivedBytes;
            _rxOverrunBucket.Decrement();
            _receiveErrorBucket.Decrement();
        }
        else
        {
            // Over-run - Record.
            // PENDING:(WLF:) Should this be a different error counter???
            // We're using RxOverruns for 2 things...
            ++RxOverruns;
            _receiveErrorBucket.Increment();
        }

        ISettable::SafeSet(_prxEvent);
    }

    // Have to condition the TXE check with CR1:TXEIE as it's set by default
    // They are in Bit7 of ISR and CR1 respectively
    if (((status & USART_ISR_TXE) & base.CR1) != 0)
    {
        if (_txBuffer.IsEmpty())
        {
            // Disable the Interrupt as the TXE bit stays set
            base.CR1 &= ~USART_CR1_TXEIE;
        }
        else
        {
            // Send the next byte from the queue
            base.TDR = *_txBuffer.Tail();
            _txBuffer.Dequeue();
            ++SentBytes;
        }
        // Don't need to clear the Transmit interrupt.
        // It should have been cleared by a write to the DR register, or the
        // interrupt disabled.
        // AND THE ISR TXE BIT IS READ-ONLY ANYWAY!!!! RTFM - Section 27.7.8
    }
}
