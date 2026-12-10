/// STM32F4xx implementation of Non-Blocking (interrupt-driven) SPI Master Driver.
/// Extends the Blocking SPI Master Driver implementation.
///
#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxBlockingSPIMasterDriver.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
    /// Interface to the SPI Master implementation.
    ///
    class STM32F4xxSPIMasterDriver : public STM32F4xxBlockingSPIMasterDriver
    {
    public:

        /// STM32F4xxSPIMasterDriver Constructor
        ///
        /// @param port          SPI peripheral to use
        /// @param bitRate       Bit rate of the data
        /// @param config        Configuration of the type of the driver
        /// @param crcPolynomial The polynomial for the CRC
        ///
        STM32F4xxSPIMasterDriver(STM32F4xxBlockingSPIMasterDriver::Port port,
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
        // used for de-asserting the CS line, or starting another asynchronous operation on the
        // same device...

        /// @see SPIMasterDriver::Tx
        bool Tx(const uint8_t* pdata, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) override;
        /// @see SPIMasterDriver::Rx
        bool Rx(uint8_t* pdata, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) override;
        /// @see SPIMasterDriver::TxRx
        bool TxRx(const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) override;

    private:
        bool StartTransfer( const void* pdata );

        const uint8_t* _pasyncTxData;
        uint8_t* _pasyncRxData;
        uint32_t _asyncCount;
        HamJet::RTE::Patterns::IFunctor1<void, bool>* _pcallback;

        static const uint32_t _InterruptPrePriority = 0;
        static const uint32_t _InterruptSubPriority = 0;

    public:
        // These members are public only for access from ISRs.

        /// Instance-specific IRQ handler.
        void GlobalIsrFunc(STM32F4xxBlockingSPIMasterDriver::Port port);

        /// Store a pointer to this object statically for access from the ISRs.
        static STM32F4xxSPIMasterDriver* pSPI1;
        static STM32F4xxSPIMasterDriver* pSPI2;
        static STM32F4xxSPIMasterDriver* pSPI3;
        static STM32F4xxSPIMasterDriver* pSPI4;
        static STM32F4xxSPIMasterDriver* pSPI5;
        static STM32F4xxSPIMasterDriver* pSPI6;
    };

}
}


// Global data

// Macros

// Functions

