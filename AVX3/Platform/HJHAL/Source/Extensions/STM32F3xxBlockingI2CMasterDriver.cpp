/// STM32F3xx implementation of I2C Master Driver.
///
/// NOTE: This implementation is BLOCKING - i.e. calls to Read and Write will
/// return at the end of the transaction.
///
/// @file   STM32F3xxBlockingI2CMasterDriver.cpp
/// @date   20/01/2016
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F3xxBlockingI2CMasterDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F3xx.h"
// Access to the Clock Driver for setting frequencies and bit-rates
#include "HJHAL/Extensions/STM32F3xxuPClockDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

using HamJet::Drivers::STM32F3xxBlockingI2CMasterDriver;


// Defines & Macros
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef I2C1
#undef I2C2
#undef I2C3

/// Low-level I2C helper macros
#define I2C_SET_NBYTES(port, n) (port).CR2 |= (I2C_CR2_NBYTES & (n << 16)) // 0x00FF0000
#define I2C_START(port)         (port).CR2 |= I2C_CR2_START;
#define I2C_STOP(port)          (port).CR2 |= I2C_CR2_STOP;
#define I2C_WRITE(port, byte)   (port).TXDR = (uint8_t)(byte);
#define I2C_READ(port)          (uint8_t)(port).RXDR;
#define I2C_PEC_ON(port)        (port).CR1 |= I2C_CR1_PECEN;

// Set address in 7 bit mode, SADD bits 7:1.
#define I2C_CR2_ADDR7 0xFE
#define I2C_SET_ADDR_7(port, addr)   (port).CR2 |= ((I2C_CR2_ADDR7) & (addr << 1))
// Set address in 10 bit mode, SADD bits 9:0
#define I2C_SET_ADDR_10(port, addr)  (port).CR2 |= ((I2C_CR2_SADD) & (addr))

#define GIGA ((uint32_t)1000 * 1000 * 1000)


// Class Implementation

/// STM32F3xxBlockingI2CMasterDriver Constructor
///
STM32F3xxBlockingI2CMasterDriver::STM32F3xxBlockingI2CMasterDriver(
            enum Port port,
            uint32_t bitRate /*=I2CMasterDriver::BitRate::DefaultBitRate*/,
            I2CMasterDriver::Config config /*=I2CMasterDriver::Config::DefaultConfig*/)
    : _i2cBase(*(struct I2CRegisters*)port), _bitRate(bitRate), _config(config)
{
    // STM32F3 can only go up to 'Fast Mode Plus'
    _DEBUG_ASSERT_(bitRate <= BitRate::FastModePlus);

    uint32_t apb1Mask;
    uint32_t cfgr3Mask;

    switch (port)
    {
    case Port::I2C1:
        apb1Mask = RCC_APB1ENR_I2C1EN;
        cfgr3Mask = RCC_CFGR3_I2C1SW;
        break;
    case Port::I2C2:
        apb1Mask = RCC_APB1ENR_I2C2EN;
        cfgr3Mask = RCC_CFGR3_I2C2SW;
        break;
#ifdef RCC_APB1ENR_I2C3EN
// Most F3s we have do have I2C3, but the F3 Discovery does not...
// PENDING: Note that HJ_STM32F303xx.h, included by this file) #defines STM32F303xE
// which means that RCC_APB1ENR_I2C3EN will ALWAYS be defined, unless using a special
// project configuration (which currently doesn't exist in the HJAL component)
    case Port::I2C3:
        apb1Mask = RCC_APB1ENR_I2C3EN;
        cfgr3Mask = RCC_CFGR3_I2C3SW;
        break;
#endif
    default:
        // Invalid I2C register base
        _DEBUG_ASSERT_(false);
        break;
    }
    // Set the clock source to SYSCLK
    RCC->CFGR3 |= cfgr3Mask;
    // Enable I2Cx peripheral
    RCC->APB1ENR |= apb1Mask;
    // Reset the peripheral
    RCC->APB1RSTR = apb1Mask;
    RCC->APB1RSTR = 0;

    Reset();
}


bool STM32F3xxBlockingI2CMasterDriver::Write
        (uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata)
{
    if ((address & Address10Bit) == Address10Bit)
    {
        // 10-bit addressing not supported yet - feel free to write it!
        _DEBUG_ASSERT_(false);
    }
    _TRACE_ASSERT_(pdata != nullptr || ndata == 0);

    // For some reason, this saves code space. I admit I don't know why...
    I2CRegisters& i2cPort = _i2cBase;
    volatile uint32_t& isr = (i2cPort.ISR);
    volatile uint32_t dummy;

    // Small delay here as multiple calls to write/read one after the other will report the bus as busy
    // PENDING: FB: What should the timeout be?
    uint32_t count = 0;
    while (((isr & I2C_ISR_BUSY) != 0) && count < 1000)
    {
        count++;
    }

    if ((isr & I2C_ISR_BUSY) != 0)
    {
        if (!Recover())
        {
            return false;
        }
    }

    bool success = true;
    // Set mode to WRITE
    // NOTE that AUTOEND = 1, so STOP will be sent automagically...
    i2cPort.CR2 = I2C_CR2_AUTOEND;
    // Send 'Command' + 'Data' NBYTES
    // PENDING: more than 255 byte send not supported yet
    if ((_config & Config::SMBus) != 0)
    {
        // A Block Read or Write is allowed to transfer a maximum of 32 data
        // bytes. This does NOT include the PEC byte.
        // See the SMBus spec (ver 2.0; sect 5.5.7) if you don't believe me...
        _DEBUG_ASSERT_(ndata <= SMBusBlockTransferMaxBytes);
        if (ndata > 2)
        {
            // SMBus Block Write - The first byte is the data length.
            // Extra byte for 'Byte Count' byte
            ndata++;
        }
    }
    if ((_config & Config::EnablePEC) != 0)
    {
        // Extra byte for PEC
        _DEBUG_ASSERT_((ncommand + ndata + 1) <= 255);
        I2C_SET_NBYTES(i2cPort, (ncommand + ndata + 1));
        i2cPort.CR2 |= I2C_CR2_PECBYTE;
    }
    else
    {
        _DEBUG_ASSERT_((ncommand + ndata) <= 255);
        I2C_SET_NBYTES(i2cPort, (ncommand + ndata));
    }
    // Set Device Address (7 bit)
    I2C_SET_ADDR_7(i2cPort, address);
    // Send START
    I2C_START(i2cPort);
    // Wait for EV1
    success = WaitForStatus(isr, I2C_ISR_TXE);
    // 'success' will be false if we didn't get an ACK to the Address
    // Send Command/Register/Memory Address byte(s) - if any
    while (success && ncommand > 0)
    {
        I2C_WRITE(i2cPort, (uint8_t)command);
        command /= 0x100;
        ncommand--;
        // Wait for EV1
        success = WaitForStatus(isr, I2C_ISR_TXE);
    }
    if (success && (_config & Config::SMBus) != 0 && ndata > 2)
    {
        // SMBus Block Write - The first byte is the data length.
        // See the SMBus spec (ver 2.0; sect 5.5.7) if you don't believe me...
        I2C_WRITE(i2cPort, ndata);
        success = WaitForStatus(isr, I2C_ISR_TXE);
        ndata--;
    }
    // Loop writing Data and waiting for EV8 (TXE=1 or BTF=1)
    while (success && ndata > 0)
    {
        I2C_WRITE(i2cPort, *pdata);
        pdata++;
        ndata--;
        success = WaitForStatus(isr, I2C_ISR_TXE);
    }
    if (success && (_config & Config::EnablePEC) != 0)
    {
        // PEC Byte sent automatically
    }
    if (!success)
    {
        Reset();
    }
    return success;
}

bool STM32F3xxBlockingI2CMasterDriver::Read
        (uint16_t address, uint32_t command, uint32_t ncommand, uint8_t* pdata, uint32_t ndata)
{
    if ((address & Address10BitMask) == Address10Bit)
    {
        // 10-bit addressing not supported yet - feel free to write it!
        _DEBUG_ASSERT_(false);
    }
    // Check that the 7-bit address is not going to be misinterpreted as the
    // first half of a 10-bit address
    _DEBUG_ASSERT_((address & (Address10BitMask >> 8)) != (Address10Bit >> 8));
    // Check for stupid values
    _TRACE_ASSERT_(pdata != nullptr && ndata > 0);

    // For some reason, this saves code space. I admit I don't know why...
    I2CRegisters& i2cPort = _i2cBase;
    volatile uint32_t& isr = (i2cPort.ISR);

    // Small delay here as multiple calls to write/read one after the other will report the bus as busy
    // PENDING: FB: What should the timeout be?
    uint32_t count = 0;
    while (((isr & I2C_ISR_BUSY) != 0) && count < 1000)
    {
        count++;
    }

    if ((isr & I2C_ISR_BUSY) != 0)
    {
        if (!Recover())
        {
            return false;
        }
    }

    bool success = true;
    // Set mode to WRITE
    // NOTE that AUTOEND = 0, so STOP will be sent only when we tell it to...
    i2cPort.CR2 = 0;
    // Send 'Command' NBYTES
    // PENDING: more than 255 byte send not supported yet
    _DEBUG_ASSERT_((ncommand) <= 255);
    I2C_SET_NBYTES(i2cPort, (ncommand));
    // Set Device Address (7 bit)
    I2C_SET_ADDR_7(i2cPort, address);
    // Kick off the transmit by sending I2C start
    I2C_START(i2cPort);

    // Wait for EV1 (TXIS/TXE=1)
    success = WaitForStatus(isr, I2C_ISR_TXE);
    // Send Command/Register/Memory Address byte(s) - if any
    while (success && ncommand > 0)
    {
        I2C_WRITE(i2cPort, (uint8_t)command);
        command /= 0x100;
        ncommand--;
        // Wait for EV2 (TXIS/TXE=1)
        success = WaitForStatus(isr, I2C_ISR_TXE);
    }
    if (success)
    {
        // We have sent our command...
        success = WaitForStatus(isr, I2C_ISR_TC);
    }
    if (success)
    {
        // Trigger a RESTART:
        // Set mode to READ
        // NOTE that AUTOEND = 0, so STOP will be sent only when we tell it to...
        i2cPort.CR2 = I2C_CR2_RD_WRN;
        // Read 'Data' NBYTES
        // PENDING: more than 255 byte read not supported yet
        if ((_config & Config::SMBus) != 0)
        {
            // A Block Read or Write is allowed to transfer a maximum of 32 data
            // bytes. This does NOT include the PEC byte.
            // See the SMBus spec (ver 2.0; sect 5.5.7) if you don't believe me...
            _DEBUG_ASSERT_(ndata <= SMBusBlockTransferMaxBytes);
            if (ndata > 2)
            {
                // SMBus Block Read - The first byte is the data length.
                // Extra byte for 'Byte Count' byte
                ndata++;
            }
        }
        if ((_config & Config::EnablePEC) != 0)
        {
            // Extra byte for PEC
            _DEBUG_ASSERT_((ndata + 1) <= 255);
            I2C_SET_NBYTES(i2cPort, (ndata + 1));
            i2cPort.CR2 |= I2C_CR2_PECBYTE;
        }
        else
        {
            _DEBUG_ASSERT_((ndata) <= 255);
            I2C_SET_NBYTES(i2cPort, (ndata));
        }
        // Set Device Address (7 bit)
        I2C_SET_ADDR_7(i2cPort, address);
        // Send (repeated) START
        I2C_START(i2cPort);
        success = WaitForStatus(isr, I2C_ISR_TXE);
    }
    if (success && (_config & Config::SMBus) != 0 && ndata > 2)
    {
        // SMBus Block Read - The first byte is the data length.
        // See the SMBus spec (ver 2.0; sect 5.5.7) if you don't believe me...
        success = WaitForStatus(isr, I2C_ISR_RXNE);
        if (success)
        {
            uint8_t byteCount = I2C_READ(i2cPort);
            success = byteCount < ndata;
            ndata--;
        }
    }
    // Loop waiting for EV7 (RXNE=1) and reading Data
    while (success && ndata > 0)
    {
        success = WaitForStatus(isr, I2C_ISR_RXNE);
        if (success)
        {
            *pdata = I2C_READ(i2cPort);
            pdata++;
            ndata--;
        }
        if (ndata == 0 && (_config & Config::EnablePEC) != 0)
        {
            // Got last Data byte - read the PEC byte
            success = WaitForStatus(isr, I2C_ISR_RXNE);
            if (success)
            {
                volatile uint8_t pec = i2cPort.PECR;
                pec = i2cPort.RXDR;
                //PENDING:(WLF:) Wot to do with Rx'ed PEC??? Anything???
                success = ((i2cPort.ISR & I2C_ISR_PECERR) == 0);
                i2cPort.ICR = I2C_ICR_PECCF;
            }
        }
    }
    if (success)
    {
        // Transfer complete
        success = WaitForStatus(isr, I2C_ISR_TC);
    }
    if (success)
    {
        I2C_STOP(i2cPort);
    }
    // If there was an error - Try and recover
    if (!success)
    {
        Reset();
    }
    return success;
}


/// Reset the I2C interface.
void STM32F3xxBlockingI2CMasterDriver::Reset() const
{
    // For some reason, this saves code space. I admit I don't know why...
    I2CRegisters& i2cPort = _i2cBase;

    // Initialise the I2C Port as:
    //  - Baud Rate = 10, 100,  400 or  1000 KBit/s
    //             slow | std | fast | fast-plus
    //  - Clock Stretching = Disabled (Applies to Slave only)
    //  - Acknowledge = Enabled
    //  - No DMA or Interrupts
    //  - SMBus and PEC according to Configuration

    // First disable the I2C & Do a Software Reset of the I2C to clear any stray
    // BUSY condition
    i2cPort.CR1 &= ~I2C_CR1_PE;
    i2cPort.CR1 = I2C_CR1_SWRST;
    // Wait for the BUSY bit to become clear
    WaitForStatus(i2cPort.ISR, 0, I2C_ISR_BUSY);
    // Take the I2C out-of-reset but don't enable yet
    i2cPort.CR1 = 0;

    // Find our clock (by default uses HSI, but our switch in the constructor sets it to use SYSCLK)
    // The register however is clocked by pclk1
    uPClockDriver* rcc = STM32F3xxuPClockDriver::GetInstance();
    uint32_t pclk1 = rcc->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK1);
    uint32_t sysclk = rcc->GetClock(STM32F3xxuPClockDriver::ClockId::SYSCLK);
    uint32_t i2cclk = sysclk;

    // Configure filtering
    // Configure TIMINGR to match the I2C/SMB spec

    // Check limits as specified in Datasheet
    // #define MEGA ((uint32_t)1000 * 1000)
    //_DEBUG_ASSERT_(i2cclk >= (2 * MEGA) && i2cclk <= (42 * MEGA));
    uint32_t presc;
    uint32_t Tpresc; // ns
    // t * (SCLL+1) = Tscll and so on
    uint32_t scll;
    uint32_t sclh;
    i2cPort.TIMINGR = 0;

    // PENDING: No guarantee these calculations actually work:
    if (_bitRate <= BitRate::Standard)
    {
        // ...for Standard mode <= 100KHz
        // Sm Mode : Tscll / Tsclh = 1
        // Desired Tscl = 1000000000 / bitRate nanoseconds
        // Desired Tscll and Tsclh in nanoseconds = Tscl/2
        presc = 1;
        Tpresc = ((presc + 1) * GIGA) / (i2cclk); // ns

        scll = (GIGA / (Tpresc * 2 * _bitRate)) - 1;
        sclh = (GIGA / (Tpresc * 2 * _bitRate)) - 1;

        // Handmade config for std 100kHz, 72MHz SYS, 100ns rise, 100ns fall:
        // presc = 1;
        // scll = 204;
        // sclh = 141;
    }
    else if (_bitRate <= BitRate::FastMode)
    {
        // Cannot have SMBus Mode AND 400Kbps together...
        _DEBUG_ASSERT_((_config & Config::SMBus) == 0);
        // ...for fast mode (100KHz < speed <= 400KHz)
        // FmMode : Tlow / Thigh = 2
        // Desired Tscll in nanoseconds = 2 * Tscl/3
        // Desired Tsclh in nanoseconds = Tscl/3
        presc = 0;
        Tpresc = ((presc + 1) * GIGA) / (i2cclk); // ns
        scll = ((2 * GIGA) / (Tpresc * 3 * _bitRate)) - 1;
        sclh = (GIGA / (Tpresc * 3 * _bitRate)) - 1;
    }
    else if (_bitRate <= BitRate::FastModePlus)
    {
        // Cannot have SMBus Mode AND 1Mbps together...
        _DEBUG_ASSERT_((_config & Config::SMBus) == 0);
        // ...for fast mode plus (400KHz < speed <= 1000KHz)
        // FmMode : Tlow / Thigh = 2
        // Desired Tscll in nanoseconds = 2 * Tscl/3
        // Desired Tsclh in nanoseconds = Tscl/3
        presc = 0;
        Tpresc = ((presc + 1) * GIGA)/(i2cclk); // ns
        scll = ((2 * GIGA) / (Tpresc * 3 * _bitRate)) - 1;
        sclh = (GIGA / (Tpresc * 3 * _bitRate)) - 1;
    }
    else
    {
        // invalid mode specified
        _DEBUG_ASSERT_(false);
    }
    // check calculations vs spec 28.4.2 and size
    // Filtering delay max 260 ns (for analogue filter)
    uint32_t Tfilter = 260;
    _DEBUG_ASSERT_(GIGA / i2cclk < ((Tpresc * scll) - Tfilter)/4);
    _DEBUG_ASSERT_(GIGA / i2cclk < (Tpresc * sclh));
    _DEBUG_ASSERT_(GIGA / pclk1 < (4 * (Tpresc * (scll + sclh)))/3);
    _DEBUG_ASSERT_(presc <= 0xF);
    _DEBUG_ASSERT_(scll <= 0xFF);
    _DEBUG_ASSERT_(sclh <= 0xFF);
    // set the register
    i2cPort.TIMINGR |= (presc << 28) & I2C_TIMINGR_PRESC;
    i2cPort.TIMINGR |= (scll << 0) & I2C_TIMINGR_SCLL;
    i2cPort.TIMINGR |= (sclh << 8) & I2C_TIMINGR_SCLH;
    i2cPort.TIMINGR |= (1 << 16) & I2C_TIMINGR_SDADEL;
    i2cPort.TIMINGR |= (12 << 20) & I2C_TIMINGR_SCLDEL;

    // Configure other options
    if ((_config & Config::SMBus) != 0)
    {
        // Any special SMBus config goes here if required...
    }
    if ((_config & Config::EnablePEC) != 0)
    {
        // Enable PEC
        i2cPort.CR1 |= I2C_CR1_PECEN;
    }
    // Configure the filters (analogue not off (ie on), digital off)
    i2cPort.CR1 &= ~I2C_CR1_ANFOFF;
    i2cPort.CR1 |= ((0x0 << 8) & I2C_CR1_DNF);
    // Leave DMA and interrupts disabled
    // Enable the I2C peripheral
    i2cPort.CR1 |= I2C_CR1_PE;
}

/// Attempt to recover the I2C Bus from a Slave that is holding the SDA line
/// low waiting for more Clocks.
bool STM32F3xxBlockingI2CMasterDriver::Recover() const
{
    // PENDING:(WLF:) Not implemented yet - requires close-to-the-metal
    // manipulation of GPIO pins - including configuration...
    _DEBUG_ASSERT_(false);

    return true;
}

/// Wait for a particular bit or mask to be set/clear in I2C Device SRx
/// register.
bool STM32F3xxBlockingI2CMasterDriver::WaitForStatus(volatile uint32_t& statusReg, uint16_t status, uint16_t mask /*=0*/)
{
    uint32_t timeout = 10000;

    mask = (mask == 0) ? status : mask;

    // Wait for it to have the correct value
    while ((statusReg & mask) != status && --timeout != 0)
    {
    }
    // We could Assert on this - but instead we may try to recover...
    return (timeout != 0);
}

// Asynchronous write is not supported
bool STM32F3xxBlockingI2CMasterDriver::Write(uint16_t address, uint32_t command, uint32_t ncommand,
    const uint8_t* pdata, uint32_t ndata, HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback)
{
    (void)address;
    (void)command;
    (void)ncommand;
    (void)pdata;
    (void)ndata;
    (void)pcallback;
    _DEBUG_ASSERT_(false);
    return false;
}

// Asynchronous read is not supported
bool STM32F3xxBlockingI2CMasterDriver::Read(uint16_t address, uint32_t command, uint32_t ncommand,
    uint32_t ndata, HamJet::RTE::Patterns::IFunctor2<void, uint8_t*, uint32_t>* pcallback)
{
    (void)address;
    (void)command;
    (void)ncommand;
    (void)ndata;
    (void)pcallback;
    _DEBUG_ASSERT_(false);
    return false;
}