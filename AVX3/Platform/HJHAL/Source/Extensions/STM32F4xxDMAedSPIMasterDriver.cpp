/// A SPI driver that uses DMA for the transfer.
/// Extends the Blocking SPI Master Driver implementation.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxDMAedSPIMasterDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F4xx.h"

#include "HamRTime/Diagnostics/Debug.h"

using HamJet::Drivers::STM32F4xxDMAedSPIMasterDriver;


// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef SPI1
#undef SPI2
#undef SPI3
#undef SPI4
#undef SPI5

namespace
{
    using Port = HamJet::Drivers::STM32F4xxDMAedSPIMasterDriver::Port;

    constexpr uint_fast8_t DMARxChannel( Port port )
    {
        switch (port)
        {
        case Port::SPI1:
            return STM32F4xxDMAedSPIMasterDriver::SPI1DMARxChannel;
        case Port::SPI2:
            return STM32F4xxDMAedSPIMasterDriver::SPI2DMARxChannel;
        case Port::SPI3:
            return STM32F4xxDMAedSPIMasterDriver::SPI3DMARxChannel;
        case Port::SPI4:
            return STM32F4xxDMAedSPIMasterDriver::SPI4DMARxChannel;
        case Port::SPI5:
            return STM32F4xxDMAedSPIMasterDriver::SPI5DMARxChannel;
        default:
            return UINT8_MAX;
        }
    }

    constexpr uint_fast8_t DMATxChannel( Port port )
    {
        switch (port)
        {
        case Port::SPI1:
            return STM32F4xxDMAedSPIMasterDriver::SPI1DMATxChannel;
        case Port::SPI2:
            return STM32F4xxDMAedSPIMasterDriver::SPI2DMATxChannel;
        case Port::SPI3:
            return STM32F4xxDMAedSPIMasterDriver::SPI3DMATxChannel;
        case Port::SPI4:
            return STM32F4xxDMAedSPIMasterDriver::SPI4DMATxChannel;
        case Port::SPI5:
            return STM32F4xxDMAedSPIMasterDriver::SPI5DMATxChannel;
        default:
            return UINT8_MAX;
        }
    }

    constexpr uint_fast8_t DMARxStream( Port port )
    {
    switch (port)
    {
    case Port::SPI1:
            return STM32F4xxDMAedSPIMasterDriver::SPI1DMARxStream;
    case Port::SPI2:
            return STM32F4xxDMAedSPIMasterDriver::SPI2DMARxStream;
    case Port::SPI3:
            return STM32F4xxDMAedSPIMasterDriver::SPI3DMARxStream;
        case Port::SPI4:
            return STM32F4xxDMAedSPIMasterDriver::SPI4DMARxStream;
         case Port::SPI5:
            return STM32F4xxDMAedSPIMasterDriver::SPI5DMARxStream;
    default:
            return UINT8_MAX;
    }
    }

    constexpr uint_fast8_t DMATxStream( Port port )
    {
        switch (port)
        {
        case Port::SPI1:
            return STM32F4xxDMAedSPIMasterDriver::SPI1DMATxStream;
        case Port::SPI2:
            return STM32F4xxDMAedSPIMasterDriver::SPI2DMATxStream;
        case Port::SPI3:
            return STM32F4xxDMAedSPIMasterDriver::SPI3DMATxStream;
        case Port::SPI4:
            return STM32F4xxDMAedSPIMasterDriver::SPI4DMATxStream;
        case Port::SPI5:
            return STM32F4xxDMAedSPIMasterDriver::SPI5DMATxStream;
        default:
            return UINT8_MAX;
        }
    }
}



// Class Implementation

/// STM32F4xxDMAedSPIMasterDriver Constructor
///
STM32F4xxDMAedSPIMasterDriver::STM32F4xxDMAedSPIMasterDriver(STM32F4xxBlockingSPIMasterDriver::Port port,
                                         uint32_t bitRate,
                                         SPIMasterDriver::Config config /*=SPIMasterDriver::Config::DefaultConfig*/,
                                         uint16_t crcPolynomial /*=DefaultCRCPolynomial*/) :
    STM32F4xxBlockingSPIMasterDriver( port, bitRate, config, crcPolynomial ),
    _dmaRx( DMARxStream( port ), DMARxChannel( port ),
                _dataLength <= 8 ? STM32F4xxDMADriver::XferSize8bit : STM32F4xxDMADriver::XferSize16bit,
            false, false, &(_spiBase.DR), &_dmaTransferComplete ),
    _dmaTx( DMATxStream( port ), DMATxChannel( port ),
                _dataLength <= 8 ? STM32F4xxDMADriver::XferSize8bit : STM32F4xxDMADriver::XferSize16bit,
            false, true, &(_spiBase.DR), nullptr),
    _pcallback( nullptr ),
    _dmaTransferComplete(this, &STM32F4xxDMAedSPIMasterDriver::DMATransferCompleteHandler)
{
}

uint32_t STM32F4xxDMAedSPIMasterDriver::TxRx(uint32_t data, uint16_t delay_usec /*= 0*/)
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

void STM32F4xxDMAedSPIMasterDriver::Tx(uint32_t data)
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

uint32_t STM32F4xxDMAedSPIMasterDriver::Rx(uint32_t data /*= 0xFFFFFFFF*/, uint16_t delay_usec /*= 0*/)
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


bool STM32F4xxDMAedSPIMasterDriver::Tx(const uint8_t* pdata, uint32_t ndata,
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

    // Enable SPI DMA
    _spiBase.CR2 |= (SPI_CR2_TXDMAEN | SPI_CR2_RXDMAEN);

    // Enable DMA Streams - DO RX FIRST!!!
    _dmaRx.Start(STM32F4xxDMADriver::PriorityMedium, false, &_dummyRx, ndata / ((_dataLength / 9) + 1) );
    _dmaTx.Start(STM32F4xxDMADriver::PriorityLow, true, const_cast<uint8_t*>(pdata), ndata / ((_dataLength / 9) + 1) );

    // Success!
    return true;
}

bool STM32F4xxDMAedSPIMasterDriver::Rx(uint8_t* pdata, uint32_t ndata,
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

    // Enable SPI DMA
    _spiBase.CR2 |= (SPI_CR2_TXDMAEN | SPI_CR2_RXDMAEN);

    // Enable DMA Streams - DO RX FIRST!!!
    _dmaRx.Start(STM32F4xxDMADriver::PriorityMedium, true, pdata, ndata / ((_dataLength / 9) + 1) );
    _dmaTx.Start(STM32F4xxDMADriver::PriorityLow, false, const_cast<uint16_t*>(&_DummyTx), ndata / ((_dataLength / 9) + 1) );

    // Success!
    return true;
}

bool STM32F4xxDMAedSPIMasterDriver::TxRx(const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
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

    // Enable SPI DMA
    _spiBase.CR2 |= (SPI_CR2_TXDMAEN | SPI_CR2_RXDMAEN);

    // Enable DMA Streams - DO RX FIRST!!!
    _dmaRx.Start(STM32F4xxDMADriver::PriorityMedium, true, prxData, ndata / ((_dataLength / 9) + 1) );
    _dmaTx.Start(STM32F4xxDMADriver::PriorityLow, true, const_cast<uint8_t*>(ptxData), ndata / ((_dataLength / 9) + 1) );

    // Success!
    return true;
}


void STM32F4xxDMAedSPIMasterDriver::DMATransferCompleteHandler(uint_fast8_t dmaStream)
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
