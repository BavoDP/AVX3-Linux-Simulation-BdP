/// Win32 implementation of a Win32Capture Driver.
///

// Includes
#include "HJHAL/Extensions/Win32CaptureDriver.h"

#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"

#include <stdint.h>
#include <cstring>

using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE;


// Defines

// Types

namespace HamJet {
namespace Drivers
{
    Win32CaptureDriver::Win32CaptureDriver( uint16_t port, Win32CaptureDataHandler& dataHandler ) :
        _port(port),
        _dataHandler(dataHandler)
    {
        _status = ErrorOK;
    }


    uint_fast8_t Win32CaptureDriver::Read(uint16_t channel, uint16_t* presults, uint_fast8_t count ) const
    {
        if ( (count == 0) || (count > UINT16_MAX) || (_status != ErrorOK) )
        {
            _DEBUG_ASSERT_(false);
            return 0;
        }

        uint16_t ncountsRxed = 0;
        uint16_t* pcountsRxed = nullptr;
        if ( _dataHandler.ReadNumberOfCounts( _port, channel, ncountsRxed ) &&
             _dataHandler.ReadCounts( _port, channel, pcountsRxed ) &&
            pcountsRxed != nullptr && ncountsRxed > 0 )
        {
            ncountsRxed = Math::Min( ncountsRxed, (uint16_t)count , (uint16_t)Protocols::IPCProtocol::CaptureMessage::CountsCapacity );
            for ( uint_fast8_t i = 0; i < ncountsRxed; i++ )
            {
                presults[i] = pcountsRxed[i];
            }
        }
        return (uint_fast8_t)ncountsRxed;
    }

    /// Total number of pulses received. Will wrap to 0 on an overflow.
    ///
    uint32_t Win32CaptureDriver::Received(uint16_t channel) const
    {
        if ( _status != ErrorOK)
        {
            _DEBUG_ASSERT_(false);
            return 0;
        }
        static uint16_t ncountsRxed = 0;
        (void)_dataHandler.ReadNumberOfCounts( _port, channel, ncountsRxed );
        return (uint32_t)ncountsRxed;
    }
}
}
// namespace HamJet::Drivers
