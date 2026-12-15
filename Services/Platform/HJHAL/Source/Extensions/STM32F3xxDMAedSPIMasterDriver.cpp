/// A SPI driver that uses DMA for the transfer.
/// Extends the Blocking SPI Master Driver implementation.
///

// Includes
#include <stdint.h>


#include "HJHAL/Extensions/STM32F3xxDMAedSPIMasterDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F3xx.h"

#include "HamRTime/Diagnostics/Debug.h"

using HamJet::Drivers::STM32F3xxDMAedSPIMasterDriver;


// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef SPI1
#undef SPI2
#undef SPI3

namespace
{
    using Port = HamJet::Drivers::STM32F3xxDMAedSPIMasterDriver::Port;

    constexpr uint_fast8_t DMARxChannel( Port port )
    {
        switch (port)
        {
        case Port::SPI1:
            return STM32F3xxDMAedSPIMasterDriver::SPI1DMARxChannel;
        case Port::SPI2:
            return STM32F3xxDMAedSPIMasterDriver::SPI2DMARxChannel;
        case Port::SPI3:
            return STM32F3xxDMAedSPIMasterDriver::SPI3DMARxChannel;
        default:
            return UINT8_MAX;
        }
    }

    constexpr uint_fast8_t DMATxChannel( Port port )
    {
        switch (port)
        {
        case Port::SPI1:
            return STM32F3xxDMAedSPIMasterDriver::SPI1DMATxChannel;
        case Port::SPI2:
            return STM32F3xxDMAedSPIMasterDriver::SPI2DMATxChannel;
        case Port::SPI3:
            return STM32F3xxDMAedSPIMasterDriver::SPI3DMATxChannel;
        default:
            return UINT8_MAX;
        }
    }
}


// Class Implementation

/// STM32F3xxDMAedSPIMasterDriver Constructor
///
STM32F3xxDMAedSPIMasterDriver::STM32F3xxDMAedSPIMasterDriver( STM32F3xxBlockingSPIMasterDriver::Port port,
                                                              uint32_t bitRate,
                                                              SPIMasterDriver::Config config /*=SPIMasterDriver::Config::DefaultConfig*/,
                                                              uint16_t crcPolynomial /*=DefaultCRCPolynomial*/ ) :
    STM32F3xxBlockingSPIMasterDriver( port, bitRate, config, crcPolynomial ),
    _dmaRx( DMARxChannel( port ),
            _dataLength <= 8 ? STM32F3xxDMADriver::TransferSize8bit : STM32F3xxDMADriver::TransferSize16bit,
            false, false, &(_spiBase.DR), &_dmaTransferComplete ),
    _dmaTx( DMATxChannel( port ),
            _dataLength <= 8 ? STM32F3xxDMADriver::TransferSize8bit : STM32F3xxDMADriver::TransferSize16bit,
            false, true, &(_spiBase.DR), nullptr),
    _pcallback( nullptr ),
    _dmaTransferComplete(this, &STM32F3xxDMAedSPIMasterDriver::DMATransferCompleteHandler)
{
}

uint32_t STM32F3xxDMAedSPIMasterDriver::TxRx(uint32_t data, uint16_t delay_usec /*= 0*/)
{
    // PENDING(WLF:) We can't indicate failure here - At some point we should adjust the base
    // SPIMasterDriver interface so that Tx(), Rx(), and TxRx() return bool for success/failure.
    // For now, we BLOCK - this is the BLOCKING function after all...
    while ( _pcallback != nullptr )
    {
        ;
    }
    return STM32F3xxBlockingSPIMasterDriver::TxRx( data, delay_usec );
}

void STM32F3xxDMAedSPIMasterDriver::Tx(uint32_t data)
{
    // PENDING(WLF:) We can't indicate failure here - At some point we should adjust the base
    // SPIMasterDriver interface so that Tx(), Rx(), and TxRx() return bool for success/failure.
    // For now, we BLOCK - this is the BLOCKING function after all...
    while ( _pcallback != nullptr )
    {
        ;
    }
    STM32F3xxBlockingSPIMasterDriver::Tx( data );
}

uint32_t STM32F3xxDMAedSPIMasterDriver::Rx(uint32_t data /*= 0xFFFFFFFF*/, uint16_t delay_usec /*= 0*/)
{
    // PENDING(WLF:) We can't indicate failure here - At some point we should adjust the base
    // SPIMasterDriver interface so that Tx(), Rx(), and TxRx() return bool for success/failure.
    // For now, we BLOCK - this is the BLOCKING function after all...
    while ( _pcallback != nullptr )
    {
        ;
    }
    return STM32F3xxBlockingSPIMasterDriver::Rx( data, delay_usec );
}


bool STM32F3xxDMAedSPIMasterDriver::Tx(const uint8_t* pdata, uint32_t ndata,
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
    _pcallback = pcallback;

    _dmaRx.Reset();
    _dmaTx.Reset();

    // NOTE that the order of operations is slightly different to the F4 version of this driver here, and in the RX and TxRx methods below.
    // The F4 version enables the Rx and TX DMA at the same time, then enables the DMA streams.
    // Doing it that way does seem to work on the F3 too, but the F3 Reference Manual explictly says to
    // do it in this order - see page 976 of
    // \\hamtech\Controls\Datasheets, Downloads & Updates\SEMICONDUCTORS\ST\STM32\STM32F303xx_RM_Rev10.pdf
    // The equivalent part of the F4 manual doesn't tell you what order to do it in.

    // Enable SPI DMA Rx
    _spiBase.CR2 |= SPI_CR2_RXDMAEN;

    // Enable DMA Streams - DO RX FIRST!!!
    _dmaRx.Start(STM32F3xxDMADriver::PriorityMedium, false, &_dummyRx, ndata / ((_dataLength / 9) + 1) );
    _dmaTx.Start(STM32F3xxDMADriver::PriorityLow, true, const_cast<uint8_t*>(pdata), ndata / ((_dataLength / 9) + 1) );

    // Enable SPI DMA Tx
    _spiBase.CR2 |= SPI_CR2_TXDMAEN;

    // Success!
    return true;
}

bool STM32F3xxDMAedSPIMasterDriver::Rx(uint8_t* pdata, uint32_t ndata,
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

    _pcallback = pcallback;

    _dmaRx.Reset();
    _dmaTx.Reset();

    // Enable SPI DMA Rx
    _spiBase.CR2 |= SPI_CR2_RXDMAEN;


    // Enable DMA Streams - DO RX FIRST!!!
    _dmaRx.Start(STM32F3xxDMADriver::PriorityMedium, true, pdata, ndata / ((_dataLength / 9) + 1) );
    _dmaTx.Start(STM32F3xxDMADriver::PriorityLow, false, const_cast<uint16_t*>(&_DummyTx), ndata / ((_dataLength / 9) + 1) );

    // Enable SPI DMA Tx
    _spiBase.CR2 |= SPI_CR2_TXDMAEN;

    // Success!
    return true;
}

bool STM32F3xxDMAedSPIMasterDriver::TxRx(const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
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

    _pcallback = pcallback;

    _dmaRx.Reset();
    _dmaTx.Reset();

    // Enable SPI DMA Rx
    _spiBase.CR2 |= SPI_CR2_RXDMAEN;

    // Enable DMA Streams - DO RX FIRST!!!
    _dmaRx.Start(STM32F3xxDMADriver::PriorityMedium, true, prxData, ndata / ((_dataLength / 9) + 1) );
    _dmaTx.Start(STM32F3xxDMADriver::PriorityLow, true, const_cast<uint8_t*>(ptxData), ndata / ((_dataLength / 9) + 1) );

    // Enable SPI DMA Tx
    _spiBase.CR2 |= SPI_CR2_TXDMAEN;

    // Success!
    return true;
}


void STM32F3xxDMAedSPIMasterDriver::DMATransferCompleteHandler(uint_fast8_t dmaStream)
{
    (void)dmaStream;

    // Disable SPI DMA
    _spiBase.CR2 &= ~(SPI_CR2_TXDMAEN | SPI_CR2_RXDMAEN);
    // Disable DMA Streams - These functions DO NOT BLOCK OR WAIT!
    _dmaRx.Reset();
    _dmaTx.Reset();
    // We're now all done! It should be safe to de-assert the CS line
    if ( _pcallback != nullptr )
    {
        auto pcallback = _pcallback;
        _pcallback = nullptr;
        // NOTE:- These transfers NEVER fail as far as I know.
        // We ALWAYS succeed once we've started...
        (*pcallback)( true );
    }
}
