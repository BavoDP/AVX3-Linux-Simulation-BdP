/// A mock implementation of a NVDriver for use in unit tests (in other projects).
///
#pragma once

#include <stdint.h>

#include "HJHAL/NVDriver.h"

// Defines
namespace HamJet::Drivers
{
class MockNVDriver : public NVDriver
{
public:
    MockNVDriver();

    /// @see NVDriver::Erase
    ///
    uint32_t Erase(uint32_t address, uint32_t count) override;

    /// @see NVDriver::Write
    ///
    uint32_t Write(uint32_t address, const uint8_t* pbuffer, uint32_t count) override;

    /// @see NVDriver::Read
    ///
    uint32_t Read(uint32_t address, uint8_t* pbuffer, uint32_t count) override;

    /// @see NVDriver::Verify
    ///
    bool Verify( uint32_t address, const uint8_t* pbuffer, uint32_t count ) override
    {
        bool valid = _simulateVerifyFailCount == 0;
        if ( _simulateVerifyFailCount > 0 )
        {
            _simulateVerifyFailCount--;
        }
        return valid;
    }

    /// @see NVDriver::Capacity
    ///
    uint32_t Capacity() const override { return StorageSize; };

    /// @see NVDriver::CheckDevice
    ///
    /// CheckDevice can be mocked to return whatever you want.
    /// For now just return true.
    ///
    bool CheckDevice() override { return true; }

    // Simulation of a Power Failure Scenario
    void PowerFailAfterXBytes( uint32_t byteCount );
    void ReinitializePower();

    // Simulation of a Verification Failure Scenario -
    // the next `count` calls to Verify will fail
    void SetVerifyFailCount( uint32_t count ) { _simulateVerifyFailCount = count; }

private:
    static const uint8_t EraseValue = 0x00;
    static const uint32_t StorageSize = 1024*128;

    uint8_t _storage[StorageSize];

    bool _simulatePowerFailure = false;
    uint32_t _powerFailByteCount = 0;

    uint32_t _simulateVerifyFailCount = 0;
};
}
