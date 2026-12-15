/// STM32F4xx implementation of a DMAed Rx USART Driver.
///
/// @file   STM32F4xxDMAedRxUSARTDriver.cpp
/// @date   09/12/2016
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxDMAedRxUSARTDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F4xx.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE::Patterns;

// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef USART1
#undef USART2
#undef USART3
#undef UART4
#undef UART5
#undef USART6

// Local data
static uint8_t rev4[16] =
{
    0x0, 0x8, 0x4, 0xC,
    0x2, 0xA, 0x6, 0xE,
    0x1, 0x9, 0x5, 0xD,
    0x3, 0xB, 0x7, 0xF
};

// External Functions

// Local Functions

// Class Implementation


namespace HamJet::Drivers
{
    /// STM32F4xxDMAedRxUSARTDriver Constructor
    ///
    STM32F4xxDMAedRxUSARTDriver::STM32F4xxDMAedRxUSARTDriver(STM32F4xxUSARTDriver::Port port,
        uint32_t baudRate,
        HamJet::RTE::Collections::BaseMinQueue<uint8_t>& rxBuffer,
        HamJet::RTE::Collections::BaseMinQueue<uint8_t>& txBuffer,
        USARTDriver::Config config /*=USARTDriver::Config::DefaultConfig*/)
        : STM32F4xxUSARTDriver(port, nullptr, baudRate, rxBuffer, txBuffer, config)
    {
        // Disable the USART after setup by base constructor
        _usartBase.CR1 &= ~USART_CR1_UE;

        uint_fast8_t rxDMAStream;
        uint_fast8_t rxDMAChannel;

        // Note that streams 0-7 are DMA1 streams and 8-15 are streams 0-7 on DMA2
        switch (port)
        {
        case Port::USART1:
            // Save the 'this' pointer for ISRs to use
            _pusart1 = this;
            rxDMAStream = 10;
            rxDMAChannel = 4;
            break;
        case Port::USART2:
            // Save the 'this' pointer for ISRs to use
            _pusart2 = this;
            rxDMAStream = 5;
            rxDMAChannel = 4;
            break;
        case Port::USART3:
            // Save the 'this' pointer for ISRs to use
            _pusart3 = this;
            rxDMAStream = 1;
            rxDMAChannel = 4;
            break;
        case Port::UART4:
            // Save the 'this' pointer for ISRs to use
            _puart4 = this;
            rxDMAStream = 2;
            rxDMAChannel = 4;
            break;
        case Port::UART5:
            // Save the 'this' pointer for ISRs to use
            _puart5 = this;
            rxDMAStream = 0;
            rxDMAChannel = 4;
            break;
        case Port::USART6:
            // Save the 'this' pointer for ISRs to use
            _pusart6 = this;
            rxDMAStream = 9;
            rxDMAChannel = 5;
            break;
        default:
            // DMA not supported on this USART or illegal USART
            _DEBUG_ASSERT_(false);
            break;
        }

        _pdmaRx = new STM32F4xxDMADriver(rxDMAStream, rxDMAChannel, STM32F4xxDMADriver::XferSize8bit, true, false, &(_usartBase.DR));
        if (rxDMAStream < 8)
        {
            _pdmaRxNDTR = (volatile uint32_t*)&(DMA1_Streamx[rxDMAStream].NDTR);
        }
        else
        {
            _pdmaRxNDTR = (volatile uint32_t*)&(DMA2_Streamx[rxDMAStream - 8].NDTR);
        }

        // Use base config for CR1 but disable interrupts
        _usartBase.CR1 &= ~(USART_CR1_PEIE | USART_CR1_TXEIE | USART_CR1_TCIE | USART_CR1_RXNEIE | USART_CR1_IDLEIE);

        // Use base config for CR2

        // Use base config for CR3 and
        // DMA = On for Rx
        // Generate Interrupt on FE, ORE, or NE
        _usartBase.CR3 |= USART_CR3_DMAR | USART_CR3_EIE;

        // Start the Rx DMA stream
        // The head of the MinQueue is passed straight into CMAR, and "count" is passed straight into CNDTR.
        // It will write into the MinQueue's memory directly, and it's up to us to call AdvanceTo later to catch up.
        // We have to add one extra here for it to work correctly, which is the actual size of the MinQueue's buffer.
        _pdmaRx->Start(STM32F4xxDMADriver::PriorityVeryHigh, true, _rxBuffer.Head(), _rxBuffer.Capacity() + 1);

        // Enable USART
        _usartBase.CR1 |= USART_CR1_UE;

        // With DMA we lose the ability to count the number of bytes
        // received, because we don't know how many times it's wrapped,
        // so set ReceivedBytes to UINT32_MAX
        ReceivedBytes = UINT32_MAX;

    } // STM32F4xxDMAedRxUSARTDriver


    int STM32F4xxDMAedRxUSARTDriver::Read(uint8_t* pbuffer, uint32_t count)
    {
        // Artificially set the head to wherever the DMA is up to
        // As we added one when passing it in to Start, add one here too.
        _rxBuffer.AdvanceTo(_rxBuffer.Capacity() + 1 - *_pdmaRxNDTR);

        // Read from _rxData as usual
        return STM32F4xxUSARTDriver::Read(pbuffer, count);

    } // Read

    bool STM32F4xxDMAedRxUSARTDriver::HasReceiveData()
    {
        // Artificially set the head to wherever the DMA is up to
        // As we added one when passing it in to Start, add one here too.
        _rxBuffer.AdvanceTo(_rxBuffer.Capacity() + 1 - *_pdmaRxNDTR);

        bool received = !_rxBuffer.IsEmpty();

        if (received)
        {
            // In the non DMAed driver we increment these in the ISR
            // but in the DMAed version we don't have an RX interrupt.
            _receiveErrorBucket.Decrement();
            _rxOverrunBucket.Decrement();
        }
        return received;

    } // HasReceiveData

    void STM32F4xxDMAedRxUSARTDriver::IsrFunc()
    {
        USART_TypeDef& base = _usartBase;
        uint32_t status = base.SR;

        // See what caused the IRQ
        if ((status & USART_SR_ORE) != 0)
        {
            // Rx'er Over-run
            RxOverruns++;
            _rxOverrunBucket.Increment();
            if ((status & USART_SR_RXNE) == 0)
            {
                // Read the data to clear the ORE bit
                volatile unused_uint16_t data = base.DR;
            }
        }
        if ((status & USART_SR_PE) != 0)
        {
            // The Reference Manual says the PE flag is cleared by a read from SR followed by a read or write from DR,
            // but that the software must wait for the RXNE flag to be set before doing so.
            // This has not been tested at all as though the PEIE is set, none of the USARTs we use are configured to use parity.
            ReceiveErrors++;
            _receiveErrorBucket.Increment();
            if ((status & USART_SR_RXNE) != 0 )
            {
                // Read the data to clear these error bits
                volatile unused_uint16_t data = base.DR;
            }
        }
        if ((status & (USART_SR_NE | USART_SR_FE)) != 0)
        {
            // Rx'er Error
            ReceiveErrors++;
            _receiveErrorBucket.Increment();
            // Read the data to clear these error bits
            volatile unused_uint16_t data = base.DR;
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

    } // IsrFunc

}
