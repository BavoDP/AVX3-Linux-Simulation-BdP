/// Base class definition for I2C Master Driver.
///
/// This provides an interface to both 'Blocking' and
/// 'Non-blocking' (interrupt or DMA-driven) operations.
/// Some drivers may not implement all of the functions
/// (some may only implement the 'Blocking' operations).
///
/// @file   I2CMasterDriver.h
/// @date   24/08/2015
///

#ifndef __I2CMASTERDRIVER_H__
#define __I2CMASTERDRIVER_H__

// Includes
#include <stdint.h>
#include "HamRTime/Patterns/Functor.h"


// Defines

// Types

/// Generic I2C Master-only Driver interface. The actual implementation is made
/// available elsewhere.
///
namespace HamJet {
namespace Drivers
{
struct I2CFrame
{
    I2CFrame() :
        Address( 0 ),
        Command( 0 ),
        CommandLength( 0 ),
        DataLength( 0 )
    { }

    I2CFrame(uint16_t address, uint32_t command, uint32_t commandLength) :
        Address( address ),
        Command( command ),
        CommandLength( commandLength ),
        DataLength( 0 )
    { }

    // Note: this number can be increased if we expect to read/write more
    // than 8 bytes in an i2c transaction.
    static const uint32_t DataCapacity = 8;

    uint16_t Address;
    uint32_t Command;
    uint32_t CommandLength;
    uint32_t DataLength;
    uint8_t Data[DataCapacity];
};

class I2CMasterDriver
{
public:
    /// Available standard Bit-Rates. Note that any speed you want within these
    /// ranges is allowed.
    /// According to the I2C specification:
    /// "The speed grades (standard mode: 100 kbit/s, full speed: 400 kbit/s,
    /// fast mode: 1 mbit/s, high speed: 3,2 Mbit/s) are MAXIMUM ratings.
    /// Compliant hardware guaranties that it can handle transmission speed UP
    /// TO the maximum clock rate specified by the mode.
    /// This does not imply that a transmission may not take place at any lower
    /// speed or even at a somewhat variable bit rate." [Emphasis added]
    enum BitRate : uint32_t
    {
        /// A slow speed for use in development/testing
        Slow = 10000,
        /// 'Standard' Bit-Rate = 100KBps
        Standard = 100000,
        /// 'Fast-Mode' Bit-Rate = 400KBps
        FastMode = 400000,
        /// 'High-Speed Mode' Bit Rate = 3.4MBps
        HighSpeedMode = 3400000,
        /// 'Fast-Mode Plus' Bit Rate = 1MBps
        FastModePlus = 1000000,
        /// 'Ultra-Fast Mode' Bit Rate = 5MBps
        UltraFastMode = 5000000,

        DefaultBitRate = Standard
    };

    /// Bit-flags of Configuration options. Presented as an Enum.
    enum Config : uint16_t
    {
        Normal      = 0x0000,
        SMBus       = 0x0001,
        EnablePEC   = 0x0002,

        // Default = Normal I2C (Non-SMBus) with no PEC.
        DefaultConfig   = 0x0000
    };

    /// I2C Address value that indicates a 10-bit Address. Add this to the
    /// 'address' value passed in to Read() and Write() to indicate a 10-bit
    /// address.
    static const uint16_t Address10Bit = 0x7800;
    static const uint16_t Address10BitMask = 0x7C00;

    /// See the SMBus Specification
    static const uint32_t SMBusBlockTransferMaxBytes = 32;

    I2CMasterDriver() :
        WritesCompleted(0),
        WritesFailed(0),
        ReadsCompleted(0),
        ReadsFailed(0),
        Recoveries(0)
    { }

    /// Write a block of data to a specified address/register of an I2C Device.
    ///
    /// @param  address     I2C Address of device to write to
    /// @param  command     Command/Register/Memory Address within device
    /// @param  ncommand    Number of bytes in Command/Register/Memory Address
    /// @param  pdata       Pointer to Data to be written
    /// @param  ndata       Number of bytes to write
    ///
    /// @return             True on successful transfer, otherwise False
    ///
    virtual bool Write(uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata) = 0;

    /// Starts an asynchronous write to a specified address/register of an I2C Device.
    ///
    /// @param  address     I2C Address of device to write to
    /// @param  command     Command/Register/Memory Address within device
    /// @param  ncommand    Number of bytes in Command/Register/Memory Address
    /// @param  pdata       Pointer to Data to be written
    /// @param  ndata       Number of bytes to write
    /// @param  pcallback   Function to call on write completion. Takes a boolean as an argument
    ///                     and this indicates whether the write was successful or not.
    ///
    /// @return             True on successful start of asynchronous write, otherwise False
    ///
    virtual bool Write(uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) = 0;

    /// Read a block of data from a specified address/register of an I2C Device.
    ///
    /// @param  address     I2C Address of device to read from
    /// @param  command     Command/Register/Memory Address within device
    /// @param  ncommand    Number of bytes in Command/Register/Memory Address
    /// @param  pdata       Pointer to buffer for Data that is read
    /// @param  ndata       Number of bytes to read
    ///
    /// @return             True on successful transfer, otherwise False
    ///
    virtual bool Read(uint16_t address, uint32_t command, uint32_t ncommand, uint8_t* pdata, uint32_t ndata) = 0;

    /// Starts an asynchronous read of a block of data from a specified address/register of an I2C Device.
    ///
    /// @param  address     I2C Address of device to read from
    /// @param  command     Command/Register/Memory Address within device
    /// @param  ncommand    Number of bytes in Command/Register/Memory Address
    /// @param  ndata       Number of bytes to read
    /// @param  pcallback   Function to call on read completion. Takes a pointer to the data and the data length
    ///                     as arguments. If the read fails the pointer will be nullptr, otherwise it will point to
    ///                     the data that was read.
    ///
    /// @return             True on successful start of asynchronous read, otherwise False
    ///
    virtual bool Read(uint16_t address, uint32_t command, uint32_t ncommand, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor2<void, uint8_t*, uint32_t>* pcallback) = 0;

    // Potentially-useful Diagnostics - may or may not be supported by various Driver implementations
    // PENDING:(WLF:) These are very preliminary and are currently ONLY supported by the STM32F4xx
    // I2CMasterDriver. If/When they get rolled out further we could look to make Diagnostics for
    // them too.
    uint32_t WritesCompleted;
    uint32_t WritesFailed;
    uint32_t ReadsCompleted;
    uint32_t ReadsFailed;
    uint32_t Recoveries;

protected:
    static const uint16_t _ReadBit = 1;
    static const uint16_t _WriteBit = 0;

};
}
}

#endif // __I2CMASTERDRIVER_H__
