/// STM32F3xx implementation of a DMAed Rx USART Driver.
///
/// @file   STM32F3xxDMAedRxUSARTDriver.cpp
/// @date   14/12/2016
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F3xxDMAedRxUSARTDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F3xx.h"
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

// Local data

// External Functions

// Local Functions

// Class Implementation


namespace HamJet {
namespace Drivers
{
    /// STM32F3xxDMAedRxUSARTDriver Constructor
    ///
    STM32F3xxDMAedRxUSARTDriver::STM32F3xxDMAedRxUSARTDriver(STM32F3xxUSARTDriver::Port port,
        uint32_t baudRate,
        HamJet::RTE::Collections::BaseMinQueue<uint8_t>& rxBuffer,
        HamJet::RTE::Collections::BaseMinQueue<uint8_t>& txBuffer,
        USARTDriver::Config config /*=USARTDriver::Config::DefaultConfig*/)
        : STM32F3xxUSARTDriver(port, nullptr, baudRate, rxBuffer, txBuffer, config)
    {
        // Disable the USART after setup by base constructor
        _usartBase.CR1 &= ~USART_CR1_UE;

        uint_fast8_t rxDMAChannel;

        switch (port)
        {
        case Port::USART1:
            // Save the 'this' pointer for ISRs to use
            _pusart1 = this;
            rxDMAChannel = 5;
            break;
        case Port::USART2:
            // Save the 'this' pointer for ISRs to use
            _pusart2 = this;
            rxDMAChannel = 6;
            break;
        case Port::USART3:
            // Save the 'this' pointer for ISRs to use
            _pusart3 = this;
            rxDMAChannel = 3;
            break;
        case Port::UART4:
            // Save the 'this' pointer for ISRs to use
            _puart4 = this;
            rxDMAChannel = 10; // Channel 2.3
            break;
        default:
            // DMA not supported on this USART or illegal USART
            rxDMAChannel = 0;
            _DEBUG_ASSERT_(false);
            break;
        }

        _pdmaRx = new STM32F3xxDMADriver(rxDMAChannel, STM32F3xxDMADriver::TransferSize8bit, true, false, &(_usartBase.RDR));
        if (rxDMAChannel < 8)
        {
            _pdmaRxCNDTR = (volatile uint32_t*)&(DMA1_Channelx[rxDMAChannel - 1].Channel.CNDTR);
        }
        else
        {
            _pdmaRxCNDTR = (volatile uint32_t*)&(DMA2_Channelx[rxDMAChannel - 8].Channel.CNDTR);
        }

        // Use base config for CR1 but disable interrupts
        _usartBase.CR1 &= ~(USART_CR1_EOBIE | USART_CR1_RTOIE | USART_CR1_CMIE | USART_CR1_PEIE |
                            USART_CR1_TXEIE | USART_CR1_TCIE | USART_CR1_RXNEIE | USART_CR1_IDLEIE);

        // Use base config for CR2

        // Use base config for CR3 and
        // DMA = On for Rx
        // Generate Interrupt on FE, ORE, or NE
        _usartBase.CR3 |= USART_CR3_DMAR | USART_CR3_EIE;

        // Start the Rx DMA stream
        // The head of the MinQueue is passed straight into CMAR, and "count" is passed straight into CNDTR.
        // It will write into the MinQueue's memory directly, and it's up to us to call AdvanceTo later to catch up.
        // We have to add one extra here for it to work correctly, which is the actual size of the MinQueue's buffer.
        _pdmaRx->Start(STM32F3xxDMADriver::PriorityVeryHigh, true, _rxBuffer.Head(), _rxBuffer.Capacity() + 1);

        // Enable USART
        _usartBase.CR1 |= USART_CR1_UE;

        /// With DMA we lose the ability to count the number of bytes
        // received, because we don't know how many times it's wrapped,
        // so set ReceivedBytes to UINT32_MAX
        ReceivedBytes = UINT32_MAX;

    }


    int STM32F3xxDMAedRxUSARTDriver::Read(uint8_t* pbuffer, uint32_t count)
    {
        // Artificially set the head to wherever the DMA is up to
        // As we added one when passing it in to Start, add one here too.
        _rxBuffer.AdvanceTo(_rxBuffer.Capacity() + 1 - *_pdmaRxCNDTR);

        // Read from _rxBuffer as usual
        return STM32F3xxUSARTDriver::Read(pbuffer, count);

    }

    bool STM32F3xxDMAedRxUSARTDriver::HasReceiveData()
    {
        // Artificially set the head to wherever the DMA is up to
        // As we added one when passing it in to Start, add one here too.
        _rxBuffer.AdvanceTo(_rxBuffer.Capacity() + 1 - *_pdmaRxCNDTR);

        bool received = !_rxBuffer.IsEmpty();

        if (received)
        {
            // In the non DMAed driver we increment these in the ISR
            // but in the DMAed version we don't have an RX interrupt.
            _receiveErrorBucket.Decrement();
            _rxOverrunBucket.Decrement();
        }

        return received;
    }

    void STM32F3xxDMAedRxUSARTDriver::IsrFunc()
    {
        // Create a local copy of _usartBase as this speeds things up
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

}
}
