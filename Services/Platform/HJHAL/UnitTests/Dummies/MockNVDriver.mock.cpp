/// A mock implementation of a NVDriver for use in unit tests (in other projects).
///

#include <stdint.h>
#include <string.h>

#include "HJHAL/Dummies/MockNVDriver.h"

using namespace HamJet::Drivers;

// NVDriver Mock Implementation

MockNVDriver::MockNVDriver()
{
    memset(_storage, EraseValue, StorageSize);
    _status = ErrorNo::ErrorOK;
}

uint32_t MockNVDriver::Erase(uint32_t address, uint32_t count)
{
    uint32_t bytesErased = 0;

    if ((address + count) > StorageSize)
    {
        count = StorageSize - address;
    }

    memset(&_storage[address], EraseValue, count);
    bytesErased = count;

    return bytesErased;
}

uint32_t MockNVDriver::Write(uint32_t address, const uint8_t* pbuffer, uint32_t count)
{
    uint32_t bytesWritten = 0;

    if ((address + count) > StorageSize)
    {
        count = StorageSize - address;
    }

    // Power Failure Simulation
    if (_simulatePowerFailure && (_powerFailByteCount < count))
    {
        count = _powerFailByteCount;
    }

    memcpy(&_storage[address], pbuffer, count);
    bytesWritten = count;

    return bytesWritten;
}

uint32_t MockNVDriver::Read(uint32_t address, uint8_t* pbuffer, uint32_t count)
{
    uint32_t bytesRead = 0;

    if ((address + count) > StorageSize)
    {
        count = StorageSize - address;
    }

    memcpy(pbuffer, &_storage[address], count);
    bytesRead = count;

    return bytesRead;
}

void MockNVDriver::PowerFailAfterXBytes(uint32_t byteCount)
{
    _simulatePowerFailure = true;
    _powerFailByteCount = byteCount;
}

void MockNVDriver::ReinitializePower()
{
    _simulatePowerFailure = false;
    _powerFailByteCount = 0x0;
}