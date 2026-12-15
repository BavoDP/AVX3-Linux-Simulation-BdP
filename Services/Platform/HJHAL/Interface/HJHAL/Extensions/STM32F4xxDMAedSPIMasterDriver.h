/// A SPI driver that uses DMA for the transfer.
/// Extends the Blocking SPI Master Driver implementation.
///
#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxBlockingSPIMasterDriver.h"
#include "HJHAL/Extensions/STM32F4xxDMADriver.h"


// Defines

// Types

namespace HamJet::Drivers
{
    /// Interface to the SPI Master implementation.
    ///
    class STM32F4xxDMAedSPIMasterDriver : public STM32F4xxBlockingSPIMasterDriver
    {
    public:

        /// STM32F4xxDMAedSPIMasterDriver Constructor
        ///
        /// @param port          SPI peripheral to use
        /// @param bitRate       Bit rate of the data
        /// @param config        Configuration of the type of the driver
        /// @param crcPolynomial The polynomial for the CRC
        ///
        STM32F4xxDMAedSPIMasterDriver(STM32F4xxBlockingSPIMasterDriver::Port port,
                                 uint32_t bitRate,
                                 SPIMasterDriver::Config config =SPIMasterDriver::Config::DefaultConfig,
                                 uint16_t crcPolynomial =DefaultCRCPolynomial);

        // Blocking operations are exactly as per the Blocking implementation,
        // but with a check that an Asynchronous operation is not in progress.

        /// @see SPIMasterDriver::Tx
        void Tx(uint32_t data) override;
        /// @see SPIMasterDriver::Rx
        uint32_t Rx(uint32_t data = 0xFFFFFFFF, uint16_t delay_usec = 0) override;
        /// @see SPIMasterDriver::TxRx
        uint32_t TxRx(uint32_t data, uint16_t delay_us = 0) override;

        // Asynchronous (non-blocking) variants all expect non-null 'pcallback' parameters.
        // We rely on that to know that a transfer is in progress - AND we expect this to be
        // used for de-asserting the CS line...

        /// @see SPIMasterDriver::Tx
        bool Tx(const uint8_t* pdata, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) override;
        /// @see SPIMasterDriver::Rx
        bool Rx(uint8_t* pdata, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) override;
        /// @see SPIMasterDriver::TxRx
        bool TxRx(const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) override;

        // Refer to this spreadsheet for details of AVX3 DMA Allocations:
        // \\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2016-04 Schematic Reviews\Work\AVX3-DMA-Allocations.xlsx

        // WARNING! The Rx uses the same stream as SPI4, and the Tx the same stream as SPI5,
        // so you can't DMA SPI1 if you have either SPI4 or SPI5 DMAed
        static const uint_fast8_t SPI1DMARxStream = 8;
        static const uint_fast8_t SPI1DMARxChannel = 3;
        static const uint_fast8_t SPI1DMATxStream = 11;
        static const uint_fast8_t SPI1DMATxChannel = 3;

        static const uint_fast8_t SPI2DMARxStream = 3;
        static const uint_fast8_t SPI2DMARxChannel = 0;
        static const uint_fast8_t SPI2DMATxStream = 4;
        static const uint_fast8_t SPI2DMATxChannel = 0;

        static const uint_fast8_t SPI3DMARxStream = 0;
        static const uint_fast8_t SPI3DMARxChannel = 0;
        static const uint_fast8_t SPI3DMATxStream = 7;
        static const uint_fast8_t SPI3DMATxChannel = 0;

        // WARNING! The Rx uses the same stream as SPI1, and the Tx the same stream as SPI5,
        // so you can't DMA SPI4 if you have either SPI1 or SPI5 DMAed
        // Luckily we don't need to do that anywhere... yet!
        static const uint_fast8_t SPI4DMARxStream = 8;
        static const uint_fast8_t SPI4DMARxChannel = 4;
        static const uint_fast8_t SPI4DMATxStream = 12;
        static const uint_fast8_t SPI4DMATxChannel = 5;

        // WARNING! The Tx the same stream as SPI4, so you can't DMA SPI5 if you have SPI4 DMAed
        // Luckily we don't need to do that anywhere... yet!
        static const uint_fast8_t SPI5DMARxStream = 13;
        static const uint_fast8_t SPI5DMARxChannel = 7;
        static const uint_fast8_t SPI5DMATxStream = 12;
        static const uint_fast8_t SPI5DMATxChannel = 2;

    private:
        STM32F4xxDMADriver _dmaRx;
        STM32F4xxDMADriver _dmaTx;
        const uint16_t _DummyTx = 0xFFFF;
        uint16_t _dummyRx;


        HamJet::RTE::Patterns::IFunctor1<void, bool>* _pcallback;

        // DMA callback function and functor
        HamJet::RTE::Patterns::Functor<STM32F4xxDMAedSPIMasterDriver, void, uint_fast8_t> _dmaTransferComplete;
        void DMATransferCompleteHandler(uint_fast8_t dmaStream);
    };

}

