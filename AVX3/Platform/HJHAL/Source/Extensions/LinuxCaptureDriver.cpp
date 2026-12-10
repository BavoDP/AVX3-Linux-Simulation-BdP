/// Linux implementation of a LinuxCapture Driver.
///

// Includes
#include "HJHAL/Extensions/LinuxCaptureDriver.h"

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
    LinuxCaptureDriver::LinuxCaptureDriver( uint16_t port, LinuxCaptureDataHandler& dataHandler ) :
        _port(port),
        _dataHandler(dataHandler)
    {
        _status = ErrorOK;
    }


    uint_fast8_t LinuxCaptureDriver::Read(uint16_t channel, uint16_t* presults, uint_fast8_t count ) const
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
    uint32_t LinuxCaptureDriver::Received(uint16_t channel) const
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
