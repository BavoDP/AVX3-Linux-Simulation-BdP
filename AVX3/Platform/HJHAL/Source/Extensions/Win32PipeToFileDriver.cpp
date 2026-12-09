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
/// @file   Win32PipeToFileDriver.cpp
/// @date   21/06/2017
///

// Includes
#include <windows.h>

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJHAL/Extensions/Win32PipeToFileDriver.h"
#include "HJHAL/Extensions/Win32NVDriver.h"

// Defines

// Types

// External data

// Local data
using namespace HamJet::RTE::Diagnostics;

namespace HamJet {
namespace Drivers
{

Win32PipeToFileDriver::Win32PipeToFileDriver( const char* pfilename ) :
    _file( _RollingBufferSize, pfilename ), _bufferAddress( 0 )
{
    // As we start with the buffer address at 0, erase the NV first
    // PENDING: If required we could seek to the first NULL and pick up where
    // we left off instead.
    _file.Erase( _bufferAddress, _RollingBufferSize );
}

uint32_t Win32PipeToFileDriver::Write( const uint8_t* pbuffer, uint32_t count )
{
    // A no-op must not wrap or erase an otherwise valid log.
    if ( ( pbuffer == nullptr ) || ( count == 0 ) )
    {
        return 0;
    }
    // Accept only the prefix that fits, preserving the existing oversized-write behaviour.
    if ( count > _RollingBufferSize )
    {
        count = _RollingBufferSize;
    }

    uint32_t bytesWritten = 0;
    // Rather than trying to exactly fill up the buffer by doing multiple writes,
    // just erase up to the end and start from the start again before we roll over.
    // This is easier and makes it easier to read the resulting file.
    if ( count > ( _RollingBufferSize - _bufferAddress ) )
    {
        // An exact fill leaves no tail. Subtracting an extra byte here would underflow.
        if ( _bufferAddress < _RollingBufferSize )
        {
            _file.Erase( _bufferAddress, _RollingBufferSize - _bufferAddress );
        }
        _bufferAddress = 0;
    }
    bytesWritten = _file.Write( _bufferAddress, pbuffer, count );
    _bufferAddress += bytesWritten;
    // Just to make it easier to figure out where the log is up to, write null to it
    // This will be overwritten with real data the next Write.
    // At exact capacity there is no room for a marker. The next nonempty write will wrap.
    if ( _bufferAddress < _RollingBufferSize )
    {
        (void)_file.Erase( _bufferAddress, 1 );
    }
    return bytesWritten;
}

void Win32PipeToFileDriver::Flush()
{
    // Do nothing
}

} // namespace Drivers
} // namespace HamJet
