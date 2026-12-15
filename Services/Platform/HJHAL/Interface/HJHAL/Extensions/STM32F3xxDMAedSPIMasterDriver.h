/// A SPI driver that uses DMA for the transfer.
/// Extends the Blocking SPI Master Driver implementation.
///
#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F3xxBlockingSPIMasterDriver.h"
#include "HJHAL/Extensions/STM32F3xxDMADriver.h"


// Defines

// Types

namespace HamJet::Drivers
{
    /// Interface to the SPI Master implementation.
    ///
    class STM32F3xxDMAedSPIMasterDriver : public STM32F3xxBlockingSPIMasterDriver
    {
    public:

        /// STM32F4xxDMAedSPIMasterDriver Constructor
        ///
        /// @param port          SPI peripheral to use
        /// @param bitRate       Bit rate of the data
        /// @param config        Configuration of the type of the driver
        /// @param crcPolynomial The polynomial for the CRC
        ///
        STM32F3xxDMAedSPIMasterDriver( STM32F3xxBlockingSPIMasterDriver::Port port,
                                       uint32_t bitRate,
                                       SPIMasterDriver::Config config = SPIMasterDriver::Config::DefaultConfig,
                                       uint16_t crcPolynomial = DefaultCRCPolynomial );

        // Blocking operations are exactly as per the Blocking implementation,
        // but with a check that an Asynchronous operation is not in progress.

        /// @see SPIMasterDriver::Tx
        void Tx( uint32_t data ) override;
        /// @see SPIMasterDriver::Rx
        uint32_t Rx( uint32_t data = 0xFFFFFFFF, uint16_t delay_usec = 0 ) override;
        /// @see SPIMasterDriver::TxRx
        uint32_t TxRx( uint32_t data, uint16_t delay_us = 0 ) override;

        // Asynchronous (non-blocking) variants all expect non-null 'pcallback' parameters.
        // We rely on that to know that a transfer is in progress - AND we expect this to be
        // used for de-asserting the CS line...

        /// @see SPIMasterDriver::Tx
        bool Tx( const uint8_t* pdata, uint32_t ndata,
                 HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback ) override;
        /// @see SPIMasterDriver::Rx
        bool Rx( uint8_t* pdata, uint32_t ndata,
                 HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback ) override;
        /// @see SPIMasterDriver::TxRx
        bool TxRx( const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
                   HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback ) override;

        static const uint_fast8_t SPI1DMARxChannel = 2;
        // WARNING! This uses the same stream as USART3_RX, so you can't have SPI1 and USART3
        // DMAed on the same device. Luckily we don't need to do that anywhere... yet!
        static const uint_fast8_t SPI1DMATxChannel = 3;

        // WARNING! This uses the same stream as USART2_RX, so you can't have SPI1 and USART2
        // DMAed on the same device. Luckily we don't need to do that anywhere... yet!
        static const uint_fast8_t SPI2DMARxChannel = 4;
        static const uint_fast8_t SPI2DMATxChannel = 5;

        static const uint_fast8_t SPI3DMARxChannel = 8;
        static const uint_fast8_t SPI3DMATxChannel = 9;

    private:
        STM32F3xxDMADriver _dmaRx;
        STM32F3xxDMADriver _dmaTx;
        const uint16_t _DummyTx = 0xFFFF;
        uint16_t _dummyRx;

        HamJet::RTE::Patterns::IFunctor1<void, bool>* _pcallback;

        // DMA callback function and functor
        HamJet::RTE::Patterns::Functor<STM32F3xxDMAedSPIMasterDriver, void, uint_fast8_t> _dmaTransferComplete;
        void DMATransferCompleteHandler( uint_fast8_t dmaStream );

    };

}

