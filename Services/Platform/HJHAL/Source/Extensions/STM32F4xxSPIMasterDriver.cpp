/// STM32F4xx implementation of Non-Blocking (interrupt-driven) SPI Master Driver.
/// Extends the Blocking SPI Master Driver implementation.
///


// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxSPIMasterDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F4xx.h"

#include "HJHAL/uPDriver.h"

#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Debug.h"

using HamJet::Drivers::STM32F4xxSPIMasterDriver;


// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef SPI1
#undef SPI2
#undef SPI3
#undef SPI4
#undef SPI5
#undef SPI6


// External Functions
extern "C"
{
// 'C' ISR Vectors

void SPI1_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxSPIMasterDriver::pSPI1->GlobalIsrFunc(STM32F4xxSPIMasterDriver::Port::SPI1);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(SPI1_IRQHandler, SPI1_ISR)

void SPI2_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxSPIMasterDriver::pSPI2->GlobalIsrFunc(STM32F4xxSPIMasterDriver::Port::SPI2);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(SPI2_IRQHandler, SPI2_ISR)

void SPI3_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxSPIMasterDriver::pSPI3->GlobalIsrFunc(STM32F4xxSPIMasterDriver::Port::SPI3);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(SPI3_IRQHandler, SPI3_ISR)


void SPI4_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxSPIMasterDriver::pSPI4->GlobalIsrFunc(STM32F4xxSPIMasterDriver::Port::SPI4);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(SPI4_IRQHandler, SPI4_ISR)

void SPI5_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxSPIMasterDriver::pSPI5->GlobalIsrFunc(STM32F4xxSPIMasterDriver::Port::SPI5);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(SPI5_IRQHandler, SPI5_ISR)

void SPI6_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxSPIMasterDriver::pSPI6->GlobalIsrFunc(STM32F4xxSPIMasterDriver::Port::SPI6);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(SPI6_IRQHandler, SPI6_ISR)

}   // extern "C"


// Global Data
// NOTE that C++ guarantees these to be initialised to 'nullptr' - which is what we want
STM32F4xxSPIMasterDriver* STM32F4xxSPIMasterDriver::pSPI1;
STM32F4xxSPIMasterDriver* STM32F4xxSPIMasterDriver::pSPI2;
STM32F4xxSPIMasterDriver* STM32F4xxSPIMasterDriver::pSPI3;
STM32F4xxSPIMasterDriver* STM32F4xxSPIMasterDriver::pSPI4;
STM32F4xxSPIMasterDriver* STM32F4xxSPIMasterDriver::pSPI5;
STM32F4xxSPIMasterDriver* STM32F4xxSPIMasterDriver::pSPI6;


// Class Implementation

/// STM32F4xxSPIMasterDriver Constructor
///
STM32F4xxSPIMasterDriver::STM32F4xxSPIMasterDriver(STM32F4xxBlockingSPIMasterDriver::Port port,
                                         uint32_t bitRate,
                                         SPIMasterDriver::Config config /*=SPIMasterDriver::Config::DefaultConfig*/,
                                         uint16_t crcPolynomial /*=DefaultCRCPolynomial*/) :
    STM32F4xxBlockingSPIMasterDriver( port, bitRate, config, crcPolynomial ),
    _pasyncTxData( nullptr ), _pasyncRxData( nullptr ), _asyncCount( 0 ), _pcallback( nullptr )
{
    IRQn_Type irqChannel = NonMaskableInt_IRQn;

    switch (port)
    {
    case Port::SPI1:
        pSPI1 = this;
        irqChannel = SPI1_IRQn;
        break;
    case Port::SPI2:
        pSPI2 = this;
        irqChannel = SPI2_IRQn;
        break;
    case Port::SPI3:
        pSPI3 = this;
        irqChannel = SPI3_IRQn;
        break;
    // All the F4s that we use have SPI1-3, but only the F469 has SPI4-6
    case Port::SPI4:
        pSPI4 = this;
        irqChannel = SPI4_IRQn;
        break;
    case Port::SPI5:
        pSPI5 = this;
        irqChannel = SPI5_IRQn;
        break;
    case Port::SPI6:
        pSPI6 = this;
        irqChannel = SPI6_IRQn;
        break;
    default:
        break;
    }

    // ALWAYS enable the interrupts in the NVIC - we enable & disable them via the SPI CR2 register
    if ( irqChannel != NonMaskableInt_IRQn )
    {
        NVIC_SetPriority(irqChannel, NVIC_EncodePriority(STM32F4xxuPDriver::NVICPriorityGrouping, _InterruptPrePriority, _InterruptSubPriority));
        NVIC_EnableIRQ(irqChannel);
    }
}

uint32_t STM32F4xxSPIMasterDriver::TxRx(uint32_t data, uint16_t delay_usec /*= 0*/)
{
    // PENDING(WLF:) We can't indicate failure here - At some point we should adjust the base
    // SPIMasterDriver interface so that Tx(), Rx(), and TxRx() return bool for success/failure.
    // For now, we BLOCK - this is the BLOCKING function after all...
    while ( _pcallback != nullptr )
    {
        ;
    }
    return STM32F4xxBlockingSPIMasterDriver::TxRx( data, delay_usec );
}

void STM32F4xxSPIMasterDriver::Tx(uint32_t data)
{
    // PENDING(WLF:) We can't indicate failure here - At some point we should adjust the base
    // SPIMasterDriver interface so that Tx(), Rx(), and TxRx() return bool for success/failure.
    // For now, we BLOCK - this is the BLOCKING function after all...
    while ( _pcallback != nullptr )
    {
        ;
    }
    STM32F4xxBlockingSPIMasterDriver::Tx( data );
}

uint32_t STM32F4xxSPIMasterDriver::Rx(uint32_t data /*= 0xFFFFFFFF*/, uint16_t delay_usec /*= 0*/)
{
    // PENDING(WLF:) We can't indicate failure here - At some point we should adjust the base
    // SPIMasterDriver interface so that Tx(), Rx(), and TxRx() return bool for success/failure.
    // For now, we BLOCK - this is the BLOCKING function after all...
    while ( _pcallback != nullptr )
    {
        ;
    }
    return STM32F4xxBlockingSPIMasterDriver::Rx( data, delay_usec );
}


bool STM32F4xxSPIMasterDriver::Tx(const uint8_t* pdata, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback)
{
    if ( ( _pcallback != nullptr ) || ( _transferMode != Config::FullDuplex ) )
    {
        return false;
    }
    // Can't have a nullptr Callback 'cos we rely on that to know that a transfer
    // is in progress - ALSO we expect this to be used for de-asserting the CS line...
    _DEBUG_ASSERT_( pcallback != nullptr );
    // Check for stupidity...
    _TRACE_ASSERT_( ( pdata != nullptr ) && ( ndata >= ((_dataLength / 9) + 1) ) );
    // Set everything up...
    _pasyncTxData = pdata + ((_dataLength / 9) + 1);
    _pasyncRxData = nullptr;
    _asyncCount = ndata - ((_dataLength / 9) + 1);
    _pcallback = pcallback;

    // And GO!
    return StartTransfer( pdata );
}

bool STM32F4xxSPIMasterDriver::Rx(uint8_t* pdata, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback)
{
    if ( ( _pcallback != nullptr ) || ( _transferMode != Config::FullDuplex ) )
    {
        return false;
    }
    // Can't have a nullptr Callback 'cos we rely on that to know that a transfer
    // is in progress - ALSO we expect this to be used for de-asserting the CS line...
    _DEBUG_ASSERT_( pcallback != nullptr );
    // Check for stupidity...
    _TRACE_ASSERT_( ( pdata != nullptr ) && ( ndata >= ((_dataLength / 9) + 1) ) );
    // Set everything up...
    _pasyncTxData = nullptr;
    _pasyncRxData = pdata;
    _asyncCount = ndata - ((_dataLength / 9) + 1);
    _pcallback = pcallback;

    // And GO!
    uint32_t dummy = 0xFFFFFFFF;
    return StartTransfer( &dummy );
}

bool STM32F4xxSPIMasterDriver::TxRx(const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback)
{
    if ( ( _pcallback != nullptr ) || ( _transferMode != Config::FullDuplex ) )
    {
        return false;
    }
    // Can't have a nullptr Callback 'cos we rely on that to know that a transfer
    // is in progress - ALSO we expect this to be used for de-asserting the CS line...
    _DEBUG_ASSERT_( pcallback != nullptr );
    // Check for stupidity...
    _TRACE_ASSERT_( ( ptxData != nullptr ) && ( prxData != nullptr ) && ( ndata >= ((_dataLength / 9) + 1) ) );
    // Set everything up...
    _pasyncTxData = ptxData + ((_dataLength / 9) + 1);
    _pasyncRxData = prxData;
    _asyncCount = ndata - ((_dataLength / 9) + 1);
    _pcallback = pcallback;

    // And GO!
    return StartTransfer( ptxData );
}


bool STM32F4xxSPIMasterDriver::StartTransfer( const void* pdata )
{
    // Check for SPI Rx Buffer Empty && Tx Buffer Empty
    if ( ((_spiBase.SR & SPI_SR_RXNE) != 0) || ((_spiBase.SR & SPI_SR_TXE) == 0) )
    {
        return false;
    }

    if (_dataLength <= 8)
    {
        // Must access SPIx_DR register as 8-bit to avoid
        // two data frames being sent after the single
        // 16-bit access
        volatile uint8_t* dr = (volatile uint8_t*) &(_spiBase.DR);
        *dr = *((uint8_t*)pdata);
    }
    else
    {
        volatile uint16_t* dr = (volatile uint16_t*) &(_spiBase.DR);
        *dr = *((uint16_t*)pdata);
    }

    // Enable interrupts for: Tx buffer empty, Rx buffer not empty, Error
    // Frame format in SPI Motorola mode; Disable SS output; Disable DMA buffers: Tx, Rx
    _spiBase.CR2 = SPI_CR2_TXEIE | SPI_CR2_RXNEIE | SPI_CR2_ERRIE;

    // Success!
    return true;
}


void STM32F4xxSPIMasterDriver::GlobalIsrFunc(STM32F4xxSPIMasterDriver::Port port)
{
    // We don't use 'port'
    (void)port;

    SPI_TypeDef& base = _spiBase;
    uint32_t status = base.SR;

    // See what caused the IRQ
    // PENDING:(WLF:) These Errors are not expected in our use cases.
    // Implement as and when required...
    if ((status & SPI_SR_FRE) != 0)
    {
        // TI Frame-Format Error (only in TI or I2S Slave modes)
        // We ONLY use SPI Motorola mode
    }
    if ((status & SPI_SR_MODF) != 0)
    {
        // Master Mode Fault Event
    }
    if ((status & SPI_SR_CRCERR) != 0)
    {
        // CRC Error Flag
        // Cleared by writing '0'
        base.SR = base.SR & ~SPI_SR_CRCERR;
    }

    if ( ((status & SPI_SR_TXE) != 0) && ((base.CR2 & SPI_CR2_TXEIE) != 0) )
    {
        if ( _asyncCount != 0 )
        {
            if (_dataLength <= 8)
            {
                // Must access SPIx_DR register as 8-bit to avoid two data frames being sent after the single
                // 16-bit access
                volatile uint8_t* dr = (volatile uint8_t*) &(base.DR);
                uint8_t data = _pasyncTxData == nullptr ? 0xFF : *_pasyncTxData++;
                *dr = data;
            }
            else
            {
                volatile uint16_t* dr = (volatile uint16_t*) &(base.DR);
                uint16_t data = _pasyncTxData == nullptr ? 0xFFFF : *((uint16_t*)_pasyncTxData);
                if ( _pasyncTxData != nullptr )
                {
                    _pasyncTxData += 2;
                }
                *dr = data;
            }
        }
        else
        {
            // Disable the TXE Interrupt
            // We now wait for the RXNE Interrupt to tell us we have finished
            // clocking the last data out and it is safe to de-assert the CS line
            base.CR2 = SPI_CR2_RXNEIE | SPI_CR2_ERRIE;
        }
    }
    if ((status & (SPI_SR_RXNE | SPI_SR_OVR)) != 0)
    {
        bool success = true;

        // Data Received OR Receiver overrun
        if (_dataLength <= 8)
        {
            volatile uint8_t* dr = (volatile uint8_t*) &(base.DR);
            uint8_t data8 = *dr & ((1 << _dataLength) - 1);
            if ((status & SPI_SR_OVR) != 0)
            {
                // Receiver overrun - this is cleared by:
                // "a read operation on the SPI_DR register followed by a read access to the SPI_SR register."
                volatile uint32_t dummy = base.SR;
                // Cancel the current operation - this will trigger the Callback at the bottom
                _asyncCount = 0;
                success = false;
            }
            if ( _pasyncRxData != nullptr )
            {
                *_pasyncRxData++ = data8;
            }
        }
        else
        {
            volatile uint16_t* dr = (volatile uint16_t*) &(base.DR);
            uint16_t data16 = *dr & ((1 << _dataLength) - 1);
            if ((status & SPI_SR_OVR) != 0)
            {
                // Receiver overrun - this is cleared by:
                // "a read operation on the SPI_DR register followed by a read access to the SPI_SR register."
                volatile uint32_t dummy = base.SR;
                // Cancel the current operation - this will trigger the Callback at the bottom
                _asyncCount = 0;
                success = false;
            }
            if ( _pasyncRxData != nullptr )
            {
                *((uint16_t*)_pasyncRxData) = data16;
                _pasyncRxData += 2;
            }
            // Decrement by ONE byte if we haven't finished - a second decrement happens below for
            // the 1-byte-per-transfer case
            if ( _asyncCount > 0 )
            {
                _asyncCount--;
            }
        }
        // Decrement by ONE byte if we haven't finished
        if ( _asyncCount > 0 )
        {
            _asyncCount--;
        }
        else
        {
            // We-re finished - Disable all Interrupts
            base.CR2 = 0;
            // We're now all done! It should be safe to de-assert the CS line
            if ( _pcallback != nullptr )
            {
                auto callback = _pcallback;
                _pcallback = nullptr;
                (*callback)( success );
            }
        }
    }
}
