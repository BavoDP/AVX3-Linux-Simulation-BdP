///
/// A Win32 implementation of a pipe driver used for sending raw bytes
/// over pipe(s).
///
/// This implementation actually writes these bytes into a file, as this is a more conveinient simulation.
/// Note you cannot read back from this file.
///
/// This driver is required as we want the same HAL Model item (a "WriteOnly" PipeDriver) to be created in Linux as a PipeDriver with no RX capability,
/// and in Win32 to be a PipeDriver that outputs to a file for debugging. If we no longer need this functionality (or implement another way to achieve it),
/// this driver should be changed to take a pointer to an NVDriver on construction, and be renamed PipeOverNVDriver. Then the job of stacking it up can be done
/// by HAL, and this driver can be used on all platforms!
///
/// @file   Win32PipeToFileDriver.h
/// @date   21/06/2017
///

#ifndef __WIN32PIPETOFILEDRIVER_H__
#define __WIN32PIPETOFILEDRIVER_H__

// Includes
#include "HJHAL/PipeDriver.h"
#include "HJHAL/Extensions/Win32NVDriver.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
class Win32PipeToFileDriver : public PipeDriver
{
public:
    /// Constructor
    ///
    /// @param  pfilename   Pipe name
    ///
    Win32PipeToFileDriver( const char* pfilename );

    /// This driver cannot read
    ///
    /// @see PipeDriver::Read
    ///
    uint32_t Read( uint8_t* pbuffer, uint32_t count ) final { return 0; }
    
    /// @see PipeDriver::Write
    ///
    uint32_t Write( const uint8_t* pbuffer, uint32_t count ) override;

    /// @see PipeDriver::Flush
    ///
    void Flush() override;

    /// This driver cannot receive data
    ///
    /// @see PipeDriver::HasReceiveData
    ///
    bool HasReceiveData() final { return false; }

    /// This driver has no Rx Buffer.
    ///
    /// @see PipeDriver::GetRxSize
    ///
    uint32_t GetRxSize() const final { return 0; };

    /// @see PipeDriver::GetTxSize
    ///
    uint32_t GetTxSize() const override { return _TxBuffSize; };

private:
    // TXBuffer isn't used but this is good enough
    static const uint32_t _TxBuffSize = 2048;

    // Use an NV Driver to simulate a Pipe
    Win32NVDriver _file;
    // This buffer size just has to be big enough to be useful
    static const uint32_t _RollingBufferSize = 16384;
    uint32_t _bufferAddress;
};

// Global data

// Macros

// Functions

} // namespace Drivers
} // namespace HamJet

#endif // __WIN32PIPETOFILEDRIVER_H__
