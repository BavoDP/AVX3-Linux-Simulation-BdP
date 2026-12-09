/// STM32F3xx implementation of SPI Master Driver.
///
/// @file   STM32F3xxBlockingSPIMasterDriver.cpp
/// @date   20/02/2015
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F3xxBlockingSPIMasterDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F3xx.h"

#include "HJHAL/Extensions/STM32F3xxuPClockDriver.h"
#include "HJHAL/uPDriver.h"

#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Math.h"

#include "HJDataUtilities/BitArithmetic.h"


using HamJet::Drivers::STM32F3xxBlockingSPIMasterDriver;

/// STM32F3xxBlockingSPIMasterDriver Constructor
///
STM32F3xxBlockingSPIMasterDriver::STM32F3xxBlockingSPIMasterDriver(STM32F3xxBlockingSPIMasterDriver::Port port,
                                                                   uint32_t bitRate,
                                                                   SPIMasterDriver::Config config /*=SPIMasterDriver::Config::DefaultConfig*/,
                                                                   uint16_t crcPolynomial /*=DefaultCRCPolynomial*/)
    : _spiBase(*(struct SPIRegisters*)port)
{
    _TRACE_ASSERT_(((config & Config::CRCType) == Config::CRCDisabled) ||
                    ((config & Config::CRCType) == Config::CRC8Bit) ||
                    ((config & Config::CRCType) == Config::CRC16Bit));
    _TRACE_ASSERT_(crcPolynomial % 2);

    _dataLength = ((config & Config::DataBits) >> BIT_POSN<uint16_t>(Config::DataBits)) + 1;
    _TRACE_ASSERT_((_dataLength >= 4) && (_dataLength <= 16));

    _transferMode = config & Config::TransferMode;

    uint32_t baudScalar = 0;
    uPClockDriver* rcc = STM32F3xxuPClockDriver::GetInstance();
    if (&_spiBase == SPI1)
    {
        baudScalar = rcc->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK2) / bitRate;
    }
    else if (&_spiBase == SPI2)
    {
        baudScalar = rcc->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK1) / bitRate;
    }
    else if (&_spiBase == SPI3)
    {
        baudScalar = rcc->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK1) / bitRate;
    }
    else
    {
        _DEBUG_ASSERT_(false);
    }

    _TRACE_ASSERT_((baudScalar >= 2) && (baudScalar <= 256));
    _TRACE_ASSERT_(HamJet::RTE::Math::IsPowerOf2<uint32_t>(baudScalar));

    // I/O is initialised by a GPIO Driver
    // Any necessary IO re-map is also handled elsewhere

    if (&_spiBase == SPI1)
    {
        // Enable Peripheral Clock
        RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
        // Reset the Peripheral
        RCC->APB2RSTR |= RCC_APB2RSTR_SPI1RST;
        RCC->APB2RSTR &= ~RCC_APB2RSTR_SPI1RST;
    }
    else if (&_spiBase == SPI2)
    {
        // Enable Peripheral Clock
        RCC->APB1ENR |= RCC_APB1ENR_SPI2EN;
        // Reset the Peripheral
        RCC->APB1RSTR |= RCC_APB1RSTR_SPI2RST;
        RCC->APB1RSTR &= ~RCC_APB1RSTR_SPI2RST;
    }
    else if (&_spiBase == SPI3)
    {
        // Enable Peripheral Clock
        RCC->APB1ENR |= RCC_APB1ENR_SPI3EN;
        // Reset the Peripheral
        RCC->APB1RSTR |= RCC_APB1RSTR_SPI3RST;
        RCC->APB1RSTR &= ~RCC_APB1RSTR_SPI3RST;
    }
    else
    {
        _DEBUG_ASSERT_(false);
    }

    // Disable the SPI peripheral and clear the register
    _spiBase.CR1 = 0;

    // Data mode: User configured
    // CRC: User configured
    // Enable software slave management
    // Data endianness: User configured
    // Baud: User configured
    // Master mode (obviously, this is SPIMasterDriver!)
    // Clock mode: User configured

    _spiBase.CR1 = (((_transferMode == Config::HalfDuplex) << BIT_POSN(SPI_CR1_BIDIMODE)) & SPI_CR1_BIDIMODE) |
                   (((_transferMode == Config::HalfDuplex) << BIT_POSN(SPI_CR1_BIDIOE)) & SPI_CR1_BIDIOE) |
                   ((((config & Config::CRCType) != Config::CRCDisabled) << BIT_POSN(SPI_CR1_CRCEN)) & SPI_CR1_CRCEN) |
                   ((((config & Config::CRCType) == Config::CRC16Bit) << BIT_POSN(SPI_CR1_CRCL)) & SPI_CR1_CRCL) |
                   (((_transferMode == Config::RxOnlySimplex) << BIT_POSN(SPI_CR1_RXONLY)) & SPI_CR1_RXONLY) |
                   SPI_CR1_SSM |
                   SPI_CR1_SSI |
                   ((((config & Config::Endianness) == Config::LSBitFirst) << BIT_POSN(SPI_CR1_LSBFIRST)) & SPI_CR1_LSBFIRST) |
                   (((HamJet::RTE::Math::LogBase2(baudScalar) - 1) << BIT_POSN(SPI_CR1_BR)) & SPI_CR1_BR) |
                   SPI_CR1_MSTR |
                   (((config & Config::ClockModeCPOL) != 0) << BIT_POSN(SPI_CR1_CPOL)) |
                   (((config & Config::ClockModeCPHA) != 0) << BIT_POSN(SPI_CR1_CPHA));

    // FIFO reception threshold: User configured
    // Data size: User configured
    // Disable interrupts for: Tx buffer empty, Rx buffer not empty, Error,
    // Frame format in SPI Motorola mode (not SPI TI mode)
    // Disable NSS pulse between continuous transfers
    // Disable SS output
    // Disable DMA buffers: Tx, Rx

    _spiBase.CR2 = ((_dataLength <= 8) << BIT_POSN(SPI_CR2_FRXTH)) |
                   (((_dataLength - 1) << BIT_POSN(SPI_CR2_DS)) & SPI_CR2_DS);

    // CRC polynomial
    _spiBase.CRCPR = crcPolynomial;

    // Enable the SPI peripheral
    _spiBase.CR1 |= SPI_CR1_SPE;
}

/// Send/Receive a single piece of data through SPI.
/// All reads/writes are balanced to prevent FIFO filling.
/// @see    SPIMasterDriver::TxRx()
///

uint32_t STM32F3xxBlockingSPIMasterDriver::TxRx(uint32_t data, uint16_t delay_usec /* =0*/)
{
    switch (_transferMode)
    {
    case Config::FullDuplex:
        return FullDuplexTxRx(data, delay_usec);

    case Config::HalfDuplex:
        HalfDuplexTx(data);
        uPDriver::GetInstance()->Delay(delay_usec);
        return HalfDuplexRx();

    default:
        _DEBUG_ASSERT_(false);
        return 0;
    }
}

/// Send a single piece of data through SPI and discard the
/// received data.
/// All reads/writes are balanced to prevent FIFO filling.
/// Note no delay
/// @see    SPIMasterDriver::Tx()
///
void STM32F3xxBlockingSPIMasterDriver::Tx(uint32_t data)
{
    switch (_transferMode)
    {
    case Config::FullDuplex:
        (void)FullDuplexTxRx(data, 0);
        break;

    case Config::HalfDuplex:
        HalfDuplexTx(data);
        break;

    default:
        _DEBUG_ASSERT_(false);
        break;
    }
}

/// Receive a single piece of data through SPI.
/// All reads/writes are balanced to prevent FIFO filling.
/// @see    SPIMasterDriver::Rx()
///
uint32_t STM32F3xxBlockingSPIMasterDriver::Rx(uint32_t data /*= 0xFFFFFFFF*/, uint16_t delay_usec /* =0*/)
{
    switch (_transferMode)
    {
    case Config::FullDuplex:
        return FullDuplexTxRx(data, delay_usec);

    case Config::HalfDuplex:
        // If in half duplex mode the delay may be done here or by the caller between the Tx and Rx call
        // Doing it here allows the caller to not have to worry about the transfer mode
        uPDriver::GetInstance()->Delay(delay_usec);
        return HalfDuplexRx();

    default:
        _DEBUG_ASSERT_(false);
        return 0;
    }
}

uint32_t STM32F3xxBlockingSPIMasterDriver::FullDuplexTxRx(uint32_t data, uint16_t delay_usec)
{
    _DEBUG_ASSERT_((data >> _dataLength) == 0);

    // Wait for SPI Rx Buffer Empty
    while ((_spiBase.SR & SPI_SR_RXNE) != 0)
    {
        if (_dataLength <= 8)
        {
            volatile uint8_t* dr = (volatile uint8_t*) &(_spiBase.DR);
            volatile uint8_t dummy = *dr;
        }
        else
        {
            volatile uint16_t* dr = (volatile uint16_t*) &(_spiBase.DR);
            volatile uint16_t dummy = *dr;
        }
    }

    while ((_spiBase.SR & SPI_SR_TXE) == 0)
    {
    }

    if (_dataLength <= 8)
    {
        // Must access SPIx_DR register as 8-bit to avoid
        // two data frames being sent after the single
        // 16-bit access
        volatile uint8_t* dr = (volatile uint8_t*) &(_spiBase.DR);
        *dr = (uint8_t) data;
    }
    else
    {
        volatile uint16_t* dr = (volatile uint16_t*) &(_spiBase.DR);
        *dr = (uint16_t) data;
    }

    // Wait for SPI to complete transmission
    while ((_spiBase.SR & SPI_SR_BSY) != 0)
    {
    }

    // Do a delay (eg to wait for an SPI ADC device to perform its sample)
    uPDriver::GetInstance()->Delay(delay_usec);

    while ((_spiBase.SR & SPI_SR_RXNE) == 0)
    {
        // Wait for SPI Rx Buffer NOT Empty
    }

    // Return the received data
    if (_dataLength <= 8)
    {
        volatile uint8_t* dr = (volatile uint8_t*) &(_spiBase.DR);
        return *dr & ((1 << _dataLength) - 1);
    }
    else
    {
        volatile uint16_t* dr = (volatile uint16_t*) &(_spiBase.DR);
        return *dr & ((1 << _dataLength) - 1);
    }
}


void STM32F3xxBlockingSPIMasterDriver::HalfDuplexTx(uint32_t data)
{
    _DEBUG_ASSERT_((data >> _dataLength) == 0);

    // Wait for SPI Rx Buffer Empty
    while ((_spiBase.SR & SPI_SR_RXNE) != 0)
    {
        if (_dataLength <= 8)
        {
            volatile uint8_t* dr = (volatile uint8_t*) &(_spiBase.DR);
            volatile uint8_t dummy = *dr;
        }
        else
        {
            volatile uint16_t* dr = (volatile uint16_t*) &(_spiBase.DR);
            volatile uint16_t dummy = *dr;
        }
    }

    while ((_spiBase.SR & SPI_SR_TXE) == 0)
    {
    }

    _spiBase.CR1 |= SPI_CR1_BIDIOE;

    if (_dataLength <= 8)
    {
        // Must access SPIx_DR register as 8-bit to avoid
        // two data frames being sent after the single
        // 16-bit access
        volatile uint8_t* dr = (volatile uint8_t*) &(_spiBase.DR);
        *dr = (uint8_t) data;
    }
    else
    {
        volatile uint16_t* dr = (volatile uint16_t*) &(_spiBase.DR);
        *dr = (uint16_t) data;
    }

    // Wait for SPI to complete transmission
    while ((_spiBase.SR & SPI_SR_BSY) != 0)
    {
    }
}


uint32_t STM32F3xxBlockingSPIMasterDriver::HalfDuplexRx()
{
    uint32_t data;

    // Wait for SPI Rx Buffer Empty
    while ((_spiBase.SR & SPI_SR_RXNE) != 0)
    {
        if (_dataLength <= 8)
        {
            volatile uint8_t* dr = (volatile uint8_t*) &(_spiBase.DR);
            volatile uint8_t dummy = *dr;
        }
        else
        {
            volatile uint16_t* dr = (volatile uint16_t*) &(_spiBase.DR);
            volatile uint16_t dummy = *dr;
        }
    }

    while ((_spiBase.SR & SPI_SR_TXE) == 0)
    {
    }

    // Interrupts disabled here because of finicky MLX timing.
    // Documented in:
    // http://hamctl/trac/changeset/6132/Software
    // http://hamctl/trac/ticket/4317
    // http://hamctl-reviewboard/reviews/r/277/
    bool interruptsEnabled = HamJet::RTE::OSAL::DisableInterrupts();

    _spiBase.CR1 &= ~SPI_CR1_BIDIOE;

    while ((_spiBase.SR & SPI_SR_RXNE) == 0)
    {
        // Wait for SPI Rx Buffer NOT Empty
    }

    _spiBase.CR1 |= SPI_CR1_BIDIOE;

    HamJet::RTE::OSAL::RestoreInterrupts(interruptsEnabled);

    if (_dataLength <= 8)
    {
        volatile uint8_t* dr = (volatile uint8_t*) &(_spiBase.DR);
        uint8_t data8 = *dr & ((1 << _dataLength) - 1);
        data = data8;
    }
    else
    {
        volatile uint16_t* dr = (volatile uint16_t*) &(_spiBase.DR);
        uint16_t data16 = *dr & ((1 << _dataLength) - 1);
        data = data16;
    }

    // Return the received data
    return data;
}
