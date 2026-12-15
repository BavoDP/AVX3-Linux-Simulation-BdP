/// Linux implementation of an NVDriver.
/// This is achieved not by writing directly to some non-volatile storage
/// device, but by writing and reading to and from the file.
///
#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/NVDriver.h"

// Defines

// Types

namespace HamJet::Drivers
{
class LinuxNVDriver : public NVDriver
{
public:
    LinuxNVDriver( uint32_t capacity, const char* pfileName );

    /// @see NVDriver::Erase
    ///
    uint32_t Erase( uint32_t address, uint32_t count ) override;

    /// @see NVDriver::Write
    ///
    uint32_t Write( uint32_t address, const uint8_t* pbuffer, uint32_t count ) override;

    /// @see NVDriver::Read
    ///
    uint32_t Read( uint32_t address, uint8_t* pbuffer, uint32_t count ) override;

    /// @see NVDriver::Verify
    ///
    bool Verify( uint32_t address, const uint8_t* pbuffer, uint32_t count ) override;

    /// @see NVDriver::Capacity
    ///
    uint32_t Capacity() const override { return _capacity; }

    /// @see NVDriver::CheckDevice
    ///
    bool CheckDevice() override;

private:
    /// Open and get the handle for the file associated with this driver
    /// Desired access may be any of the Linux access specifiers
    /// The ones used here are O_WRONLY and O_RDONLY
    ///
    int32_t OpenFile( uint32_t desiredAccess, bool createIfNonExistent, bool* newFileCreated );

    static const uint8_t EraseValue = 0x00;
    const uint32_t _capacity;

    char* _filename;

    static constexpr uint32_t _VerifyBufferSize = 512;
    // A buffer used when verifying writes
    uint8_t _verifyBuffer[_VerifyBufferSize];
};
}

