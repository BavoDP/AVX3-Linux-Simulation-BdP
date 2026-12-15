/// Win32 implementation of an NVDriver.
/// Unlike most of the other Win32 drivers, this does
/// not connect to a HWEmulator or CANBusEmulator but rather
/// writes and reads from a file directly.
///
#pragma once

// Includes
#include <stdint.h>
#include <windows.h>

#include "HJHAL/NVDriver.h"

// Defines

// Types

namespace HamJet::Drivers
{

class Win32NVDriver : public NVDriver
{
public:
    Win32NVDriver( uint32_t capacity, const char* pfileName );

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
    /// Desired access may be any of the Win32 access specifiers
    /// The ones used here are GENERIC_READ and GENERIC_WRITE
    ///
    HANDLE OpenFile( DWORD desiredAccess, bool createIfNonExistent );

    static const uint8_t EraseValue = 0x00;
    const uint32_t _capacity;

    char* _filename;

    static constexpr uint32_t _VerifyBufferSize = 512;
    // A buffer used when verifying writes
    uint8_t _verifyBuffer[_VerifyBufferSize];
};
}

