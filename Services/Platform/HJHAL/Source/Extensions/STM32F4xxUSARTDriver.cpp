/// STM32F4xx implementation of UART Driver.
///
/// @file   STM32F4xxUSARTDriver.cpp
/// @date   03/08/2015
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxUSARTDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F4xx.h"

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
#undef USART6
#undef UART7
#undef UART8

using HamJet::Drivers::STM32F4xxUSARTDriver;
using HamJet::RTE::Blocking::ISettable;


// Local data
STM32F4xxUSARTDriver* STM32F4xxUSARTDriver::_pusart1;
STM32F4xxUSARTDriver* STM32F4xxUSARTDriver::_pusart2;
STM32F4xxUSARTDriver* STM32F4xxUSARTDriver::_pusart3;
STM32F4xxUSARTDriver* STM32F4xxUSARTDriver::_puart4;
STM32F4xxUSARTDriver* STM32F4xxUSARTDriver::_puart5;
STM32F4xxUSARTDriver* STM32F4xxUSARTDriver::_pusart6;
STM32F4xxUSARTDriver* STM32F4xxUSARTDriver::_puart7;
STM32F4xxUSARTDriver* STM32F4xxUSARTDriver::_puart8;


static uint8_t rev4[16] =
{
    0x0, 0x8, 0x4, 0xC,
    0x2, 0xA, 0x6, 0xE,
    0x1, 0x9, 0x5, 0xD,
    0x3, 0xB, 0x7, 0xF
};


// External Functions

extern "C"
{
// 'C' ISR Vectors

void USART1_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxUSARTDriver::_pusart1->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(USART1_IRQHandler, USART1_ISR)

void USART2_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxUSARTDriver::_pusart2->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(USART2_IRQHandler, USART2_ISR)

void USART3_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxUSARTDriver::_pusart3->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(USART3_IRQHandler, USART3_ISR)

void UART4_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxUSARTDriver::_puart4->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(UART4_IRQHandler, UART4_ISR)

void UART5_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxUSARTDriver::_puart5->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(UART5_IRQHandler, UART5_ISR)

void USART6_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxUSARTDriver::_pusart6->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(USART6_IRQHandler, USART6_ISR)

void UART7_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxUSARTDriver::_puart7->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(UART7_IRQHandler, UART7_ISR)

void USART8_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxUSARTDriver::_puart8->IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(UART8_IRQHandler, USART8_ISR)

}   // extern "C"


// Local Functions

// Class Implementation

/// STM32F4xxUSARTDriver Constructor
///
STM32F4xxUSARTDriver::STM32F4xxUSARTDriver(STM32F4xxUSARTDriver::Port port,
                                        HamJet::RTE::Blocking::ISettable* prxEvent,
                                        uint32_t baudRate,
                                        RTE::Collections::BaseMinQueue<uint8_t>& rxBuffer,
                                        RTE::Collections::BaseMinQueue<uint8_t>& txBuffer,
                                        USARTDriver::Config config /*=USARTDriver::Config::DefaultConfig*/)
    : USARTDriver(prxEvent),
      _usartBase(*(USARTRegisters*)static_cast<uint32_t>(port)),
      _rxBuffer( rxBuffer ),
      _txBuffer( txBuffer ),
      _rxOverrunBucket(_LeakyBucketIncrement, _LeakyBucketDecrement),
      _txOverrunBucket(_LeakyBucketIncrement, _LeakyBucketDecrement),
      _receiveErrorBucket(_LeakyBucketIncrement, _LeakyBucketDecrement),
      _msBitFirst(false)
{
    // This USART Driver supports these errors...
    RxOverruns = 0;
    ReceiveErrors = 0;
    TxOverruns = 0;

    IRQn_Type irqChannel;

    if (port == Port::USART1)
    {
        // USART1 is on High-Speed APB2 (PCLK2)
        // Enable USART1 clock
        RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
        // Reset USART1 Peripheral
        RCC->APB2RSTR = RCC_APB2RSTR_USART1RST;
        RCC->APB2RSTR = 0;

        irqChannel = USART1_IRQn;
        // Save the 'this' pointer for ISRs to use
        _pusart1 = this;
    }
    else if (port == Port::USART6)
    {
        // USART6 is on High-Speed APB2 (PCLK2)
        // Enable USART6 clock
        RCC->APB2ENR |= RCC_APB2ENR_USART6EN;
        // Reset USART6 Peripheral
        RCC->APB2RSTR = RCC_APB2RSTR_USART6RST;
        RCC->APB2RSTR = 0;

        irqChannel = USART6_IRQn;
        // Save the 'this' pointer for ISRs to use
        _pusart6 = this;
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
        else if (port == Port::UART7)
        {
            bit = RCC_APB1RSTR_UART7RST;
            irqChannel = UART7_IRQn;
            // Save the 'this' pointer for ISRs to use
            _puart7 = this;
        }
        else if (port == Port::UART8)
        {
            bit = RCC_APB1RSTR_UART8RST;
            irqChannel = UART8_IRQn;
            // Save the 'this' pointer for ISRs to use
            _puart8 = this;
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
    }
    // Enable the USARTx Interrupt
    NVIC_SetPriority(irqChannel, NVIC_EncodePriority(STM32F4xxuPDriver::NVICPriorityGrouping, _PrePriority, _SubPriority));
    NVIC_EnableIRQ(irqChannel);

    // Configure the USART
    // -------------------
    _usartBase.CR3 = DetermineCR3(config);
    _usartBase.CR2 = DetermineCR2(config);
    _usartBase.CR1 = DetermineCR1(config);

    // SetBaudRate controls the OVER8 bit in CR1
    SetBaudRate(baudRate);

    if ((config & Config::MSBitFirst) != 0)
    {
        _msBitFirst = true;
    }

    // Enable the USART
    // ----------------
    _usartBase.CR1 |= USART_CR1_UE;
}

bool STM32F4xxUSARTDriver::HasFault() const
{
    return ( _txOverrunBucket.IsFaulty() || _rxOverrunBucket.IsFaulty() || _receiveErrorBucket.IsFaulty()  );
}

bool STM32F4xxUSARTDriver::SetBaudRate(uint32_t baudRate)
{
    STM32F4xxUSARTDriver::Port port = static_cast<STM32F4xxUSARTDriver::Port>((uint32_t)&_usartBase);
    uint32_t clock;

    if (port == Port::USART1)
    {
        // USART1 is on High-Speed APB2 (PCLK2)
        clock = STM32F4xxuPClockDriver::GetInstance()->GetClock(STM32F4xxuPClockDriver::ClockId::PCLK2);
    }
    else if (port == Port::USART6)
    {
        // USART6 is on High-Speed APB2 (PCLK2)
        clock = STM32F4xxuPClockDriver::GetInstance()->GetClock(STM32F4xxuPClockDriver::ClockId::PCLK2);
    }
    else
    {
        // All the other USARTs are on APB1 (PCLK1)
        clock = STM32F4xxuPClockDriver::GetInstance()->GetClock(STM32F4xxuPClockDriver::ClockId::PCLK1);
    }

    bool over8 = false;
    _usartBase.BRR = DetermineBRR(clock, baudRate, over8);

    if (over8)
    {
        // Oversampling by 8, set the OVER8 bit
        _usartBase.CR1 |= USART_CR1_OVER8;
    }
    else
    {
        // Oversampling by 16, clear the OVER8 bit
        _usartBase.CR1 &= ~USART_CR1_OVER8;
    }

    return true;
}

uint32_t STM32F4xxUSARTDriver::AvailableTxSpace()
{
    return _txBuffer.Available();
}

/// Read up to the specified number of bytes from the USART input buffer.
/// If there are less than the requested number of bytes available - the
/// driver reads what is there and returns immediately.
int STM32F4xxUSARTDriver::Read(uint8_t* pbuffer, uint32_t count)
{
    uint32_t got = 0;
    while (count > got && !_rxBuffer.IsEmpty())
    {
        *pbuffer++ = *_rxBuffer.Tail();
        _rxBuffer.Dequeue();
        ++got;
    }

    if (_msBitFirst)
    {
        for (uint32_t i=0; i < got; i++)
        {
            pbuffer[i] = (rev4[pbuffer[i] & 0x0F] << 4 | rev4[pbuffer[i] >> 4]);
        }
    }
    return got;
}

/// Write the specified number of bytes to the USART output buffer and send.
/// If less than the specified number of bytes can be written - the driver
/// writes what it can and returns immediately.
int STM32F4xxUSARTDriver::Write(const uint8_t* pbuffer, uint32_t count)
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
bool STM32F4xxUSARTDriver::HasReceiveData()
{
    return !_rxBuffer.IsEmpty();
}

/// Flush the USART output buffer. This will block until ALL queued data has
/// been sent and the output buffer is empty.
void STM32F4xxUSARTDriver::Flush()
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
    for (uint32_t countout = 0; ((_usartBase.SR & USART_SR_TC) == 0) && (countout < 500); countout++)
    {
        countout++;
    }
}


uint32_t STM32F4xxUSARTDriver::DetermineBRR(uint32_t clock, uint32_t baud, bool& over8Required)
{
    uint32_t temp;
    uint32_t integerDivider;
    uint32_t fractionalDivider;
    uint8_t oversamplingRate;

    // Determine if we use 16x oversampling or 8x oversampling
    if ((clock / baud) >= 16)
    {
        over8Required = false;
        oversamplingRate = 16;
    }
    else
    {
        over8Required = true;
        oversamplingRate = 8;
    }
    _DEBUG_ASSERT_(((2 * clock) / baud) >= 16);

    // Determine the integer part
    // USARTDIV = clock / (8*(2 - over8)*baud), over8 = 0 for x16 and 1 for x8
    integerDivider = (25 * clock) / ((oversamplingRate / 4) * baud);
    temp = (integerDivider / 100) << 4;

    // Determine the fractional part
    fractionalDivider = integerDivider - (100 * (temp >> 4));
    temp |= ((((fractionalDivider * oversamplingRate) + 50) / 100)) & 0x0F;

    // Write to USART BRR
    return (uint16_t)temp;
}

uint32_t STM32F4xxUSARTDriver::DetermineCR1(USARTDriver::Config config)
{
    // Default Oversampling = 16x, the Over8 bit is now controlled in SetBaudrate()
    // Default Word Length = 1 Start, 8 Data
    // Wakeup method = Idle Line
    // Default Parity = None
    // Default Rx and Tx ENABLED (and the Rx Interrupt)
    // Mute Mode is DISABLED (Rx'er in active mode permanently)
    uint32_t cr1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;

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

    // Set number of data bits to 9 (Default is 8)
    if ((config & Config::DataBits) == Config::DataBits9)
    {
        cr1 |= USART_CR1_M;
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

uint32_t STM32F4xxUSARTDriver::DetermineCR2(USARTDriver::Config config)
{
    // LIN Mode = OFF
    // Default STOP = 1 stop bit
    // Default CLKEN = SCLK disabled
    // Default CPOL = Idle Low
    // Default CPHA = Data capture on 1st edge
    // Default LBCL =  Don't output last bit clock pulse
    uint32_t cr2 = 0;

    if ((config & Config::StopBits) == Config::StopBits1Half)
    {
        cr2 |= USART_CR2_STOP;
    }
    else if ((config & Config::StopBits) == Config::StopBitsHalf)
    {
        cr2 |= USART_CR2_STOP_0;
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

    return cr2;
}

uint32_t STM32F4xxUSARTDriver::DetermineCR3(USARTDriver::Config config)
{
    // Hardware Flow Control = None
    // No DMA, IrDA, Smartcard, or any fancy stuff
    // Default Transfer Mode = Full Duplex
    uint32_t cr3 = 0;

    if ((config & Config::TransferMode) == Config::HalfDuplex)
    {
        // Can't combine Single-Wire Half-Duplex and Synchronous Mode (CLKEN).
        // See the STM32F4xx Reference Manual.
        // PENDING:(WLF:) REQUIRE??? Or ASSERT???
        _TRACE_ASSERT_((config & Config::SynchronousMode) == 0);
        cr3 |= USART_CR3_HDSEL;
    }

    return cr3;
}


void STM32F4xxUSARTDriver::IsrFunc()
{
    USART_TypeDef& base = _usartBase;
    uint32_t status = base.SR;

    // See what caused the IRQ
    if ((status & USART_SR_ORE) != 0)
    {
        // Rx'er Over-run
        ++RxOverruns;
        _rxOverrunBucket.Increment();
        if ((status & USART_SR_RXNE) == 0)
        {
            // Read the data to clear the ORE bit
            volatile unused_uint16_t data = base.DR;
        }
        // Otherwise, the ORE bit gets cleared by the RXNE handling below
    }
    if ((status & USART_SR_PE) != 0)
    {
        // The Reference Manual says the PE flag is cleared by a read from SR followed by a read or write from DR,
        // but that the software must wait for the RXNE flag to be set before doing so.
        // This has not been tested at all as though the PEIE is set, none of the USARTs we use are configured to use parity.
        ++ReceiveErrors;
        _receiveErrorBucket.Increment();
        // This bit will be cleared by the RXNE handling below
    }
    if ((status & (USART_SR_NE | USART_SR_FE)) != 0)
    {
        // Rx'er Error
        ++ReceiveErrors;
        _receiveErrorBucket.Increment();
        // These bits get cleared by the RXNE handling below
    }
    // Check for RXNE doesn't need to be conditioned by RXNEIE as it's only set when we
    // actually have to do something
    if ((status & USART_SR_RXNE) != 0)
    {
        // Rx'er Not Empty (something has been received)
        // Read the data to clear the interrupt
        uint16_t data = base.DR;

        if (!_rxBuffer.IsFull())
        {
            *_rxBuffer.Head() = (uint8_t)data;
            _rxBuffer.Enqueue();
            ++ReceivedBytes;
            // Successfully rx'ed bytes so decrement the leaky buckets
            _rxOverrunBucket.Decrement();
            _receiveErrorBucket.Decrement();
        }
        else
        {
            // Over-run - Record.
            // PENDING:(WLF:) Should this be a different error counter???
            // We're using RxOverruns for 2 things...
            ++RxOverruns;
            _rxOverrunBucket.Increment();
        }

        ISettable::SafeSet(_prxEvent);
    }

    // Have to condition the TXE check with CR1:TXEIE as it's set by default
    // They are in Bit7 of SR and CR1 respectively
    if (((status & USART_SR_TXE) & base.CR1) != 0)
    {
        if (_txBuffer.IsEmpty())
        {
            // Disable the Interrupt as the TXE bit stays set
            base.CR1 &= ~USART_CR1_TXEIE;
        }
        else
        {
            // Send the next byte from the queue
            uint8_t txByte = *_txBuffer.Tail();
            if (_msBitFirst)
            {
                txByte = (rev4[txByte & 0x0F] << 4 | rev4[txByte >> 4]);
            }
            base.DR = txByte;
            _txBuffer.Dequeue();
            ++SentBytes;
        }
        // Don't need to clear the Transmit interrupt.
        // It should have been cleared by a write to the DR register, or the
        // interrupt disabled.
        // AND THE SR TXE BIT IS READ-ONLY ANYWAY!!!!
    }
}
