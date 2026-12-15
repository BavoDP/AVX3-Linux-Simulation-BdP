/// A mock implementation of a I2CMasterDriver for use in unit tests (in other projects).
///
/// The way this is meant to be used is that your Driver under test writes to the I2C, and you
/// then read out what it wrote and compare it against what you expected.
/// You can also pre-fill the I2C with some data to be read by the Device and check that it
/// responds in the expected way.
///
/// @file   MockI2CDriver.h
/// @date   14/09/2017
///

#ifndef __MOCKI2CDRIVER_H__
#define __MOCKI2CDRIVER_H__

#include <stdint.h>

#include "HJHAL/I2CMasterDriver.h"

#include "HamRTime/Collections/MinQueue.h"

namespace HamJet {
namespace Drivers
{
/// MasterI2CDriver mock implementation
///
class MockI2CDriver : public I2CMasterDriver
{
public:
    MockI2CDriver() = default;

    /// Write a block of data to a specified address/register of an I2C Device.
    ///
    /// @see I2CMasterDriver::Write
    ///
    bool Write( uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata ) override;

    /// Starts an asynchronous write to a specified address/register of an I2C Device.
    ///
    /// @see I2CMasterDriver::Write
    ///
    bool Write( uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback ) override;

    /// Read a block of data from a specified address/register of an I2C Device.
    ///
    /// @see I2CMasterDriver::Read
    ///
    bool Read( uint16_t address, uint32_t command, uint32_t ncommand, uint8_t* pdata, uint32_t ndata ) override;

    /// Starts an asynchronous read of a block of data from a specified address/register of an I2C Device.
    ///
    /// @see I2CMasterDriver::Read
    ///
    bool Read( uint16_t address, uint32_t command, uint32_t ncommand, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor2<void, uint8_t*, uint32_t>* pcallback ) override;

public:
    /// Mock Interface:
    static const uint32_t BufferSize = 64;

    HamJet::RTE::Collections::ByteMinQueue<BufferSize> RxData;
    HamJet::RTE::Collections::ByteMinQueue<BufferSize> TxData;

    /// Setting this to true means that all Writes and Reads will fail,
    /// with no data read or written
    ///
    bool I2CError = false;

};

} // namespace Drivers
} // namespace HamJet

#endif //__MOCKI2CDRIVER_H__