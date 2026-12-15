/// STM32F4xx implementation of Blocking SPI Master Driver.
///
#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/SPIMasterDriver.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
    /// Interface to the SPI Master implementation.
    ///
    class STM32F4xxBlockingSPIMasterDriver : public SPIMasterDriver
    {
    public:

        // SPI 1-3 are available on STM32F405xx and STM32F469xx
        // SPI 4-6 are not available on STM32F405xx
        enum class Port : uint32_t
        {
            SPI1 = 0x40013000,
            SPI2 = 0x40003800,
            SPI3 = 0x40003C00,
            SPI4 = 0x40013400,
            SPI5 = 0x40015000,
            SPI6 = 0x40015400,
        };

        /// STM32F4xxBlockingSPIMasterDriver Constructor
        ///
        /// @param port          SPI peripheral to use
        /// @param bitRate       Bit rate of the data
        /// @param config        Configuration of the type of the driver
        /// @param crcPolynomial The polynomial for the CRC
        ///
        STM32F4xxBlockingSPIMasterDriver(STM32F4xxBlockingSPIMasterDriver::Port port,
                                         uint32_t bitRate,
                                         SPIMasterDriver::Config config =SPIMasterDriver::Config::DefaultConfig,
                                         uint16_t crcPolynomial =DefaultCRCPolynomial);

        void Tx(uint32_t data) override;
        uint32_t Rx(uint32_t data = 0xFFFFFFFF, uint16_t delay_usec = 0) override;
        uint32_t TxRx(uint32_t data, uint16_t delay_us = 0) override;

        // Asynchronous (non-blocking) variants not implemented in this Driver
        bool Tx(const uint8_t* pdata, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) override
        { return false; }
        bool Rx(uint8_t* pdata, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) override
        { return false; }
        bool TxRx(const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) override
        { return false; }

    protected:
        static const uint32_t PortCapacity = 3;
        static const uint16_t DefaultCRCPolynomial = 7;

        uint32_t FullDuplexTxRx(uint32_t data, uint16_t delay_usec);
        void HalfDuplexTx(uint32_t data);
        uint32_t HalfDuplexRx();

        struct SPIRegisters& _spiBase;
        uint16_t _transferMode;
    };

}
}


// Global data

// Macros

// Functions

