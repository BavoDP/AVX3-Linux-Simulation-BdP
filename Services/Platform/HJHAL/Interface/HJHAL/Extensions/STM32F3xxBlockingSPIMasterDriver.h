/// STM32F3xx blocking implementation of Blocking SPI Master Driver.
///
#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/SPIMasterDriver.h"


// Defines

// Types

namespace HamJet::Drivers
{
    /// Interface to the SPI Master implementation.
    ///
    class STM32F3xxBlockingSPIMasterDriver : public SPIMasterDriver
    {
    public:
        enum class Port : uint32_t
        {
            SPI1 = 0x40013000,
            SPI2 = 0x40003800,
            SPI3 = 0x40003C00,
            SPI4 = 0x40013C00
        };

        /// STM32F3xxBlockingSPIMasterDriver Constructor
        ///
        /// @param port          SPI peripheral to use
        /// @param bitRate       Bit rate of the data
        /// @param config        Configuration of the type of driver
        /// @param crcPolynomial The polynomial for the CRC
        ///
        STM32F3xxBlockingSPIMasterDriver(STM32F3xxBlockingSPIMasterDriver::Port port,
                                         uint32_t bitRate,
                                         SPIMasterDriver::Config config = SPIMasterDriver::Config::DefaultConfig,
                                         uint16_t crcPolynomial =DefaultCRCPolynomial);

        void Tx(uint32_t data) override;
        uint32_t Rx(uint32_t data = 0xFFFFFFFF, uint16_t delay_usec = 0) override;
        uint32_t TxRx(uint32_t data, uint16_t delay_usec = 0) override;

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
        static const uint32_t PortCapacity = 4;
        static const uint16_t DefaultCRCPolynomial = 7;

        uint32_t FullDuplexTxRx(uint32_t data, uint16_t delay_usec);
        void HalfDuplexTx(uint32_t data);
        uint32_t HalfDuplexRx();

        struct SPIRegisters& _spiBase;
        uint16_t _transferMode;
    };

}
