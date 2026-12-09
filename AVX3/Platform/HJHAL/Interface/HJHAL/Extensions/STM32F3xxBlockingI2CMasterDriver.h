/// STM32F3xx implementation of I2C Master Driver.
///
/// NOTE: This implementation is BLOCKING - i.e. calls to Read and Write will
/// return at the end of the transaction.
///
/// @file   STM32F3xxBlockingI2CMasterDriver.h
/// @date   20/01/2016
///

#ifndef __STM32F3xxBLOCKINGI2CMASTERDRIVER_H__
#define __STM32F3xxBLOCKINGI2CMASTERDRIVER_H__

// Includes
#include <stdint.h>

#include "HJHAL/I2CMasterDriver.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
/// Interface to the I2C Master implementation.
///
class STM32F3xxBlockingI2CMasterDriver : public I2CMasterDriver
{
public:

    enum class Port : uint32_t
    {
        I2C1 = 0x40005400,
        I2C2 = 0x40005800,
        I2C3 = 0x40005C00
    };

    /// STM32F3xxBlockingI2CMasterDriver Constructor
    ///
    /// @param port     I2C peripheral to use
    /// @param bitRate  Bit rate of the data
    /// @param config   Configuration for all transfers on this port
    ///
    STM32F3xxBlockingI2CMasterDriver(
            enum Port port,
            uint32_t bitRate =I2CMasterDriver::BitRate::DefaultBitRate,
            I2CMasterDriver::Config config =I2CMasterDriver::Config::DefaultConfig);

    bool Write(uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata) override;
    bool Read(uint16_t address, uint32_t command, uint32_t ncommand, uint8_t* pdata, uint32_t ndata) override;

	// Asynchronous Write/Read are not supported in this driver.
    bool Write(uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) override;
    bool Read(uint16_t address, uint32_t command, uint32_t ncommand, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor2<void, uint8_t*, uint32_t>* pcallback) override;

private:
    static const uint32_t TotalNumOfPorts = 3;

    struct I2CRegisters& _i2cBase;
    /// Selected Bit-Rate. Held here as it's needed each time we Reset the I2C.
    uint32_t _bitRate;
    /// Selected Configuration. Held here as it's needed on each transaction.
    Config _config;

    /// Reset the I2C interface.
    void Reset() const;
    /// Attempt to recover the I2C Bus from a Slave that is holding the SDA line
    /// low waiting for more Clocks.
    bool Recover() const;
    /// Wait for a particular bit or mask to be set/clear in I2C Device SRx
    /// register.
    static bool WaitForStatus(volatile uint32_t& statusReg, uint16_t status, uint16_t mask =0);
};

} // namespace Drivers
} // namespace HamJet


// Global data

// Macros

// Functions

#endif // __STM32F4xxBLOCKINGI2CMASTERDRIVER_H__
