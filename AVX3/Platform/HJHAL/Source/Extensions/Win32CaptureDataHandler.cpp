/// A DataHandler for Win32 which uses a PipeDriver to send and receive Capture PipeMessages.
/// All Win32CaptureDrivers read from this to get Capture values.
///

// Includes
#include "HJHAL/Extensions/Win32CaptureDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;

using namespace HamJet::RTE::Diagnostics;

namespace HamJet {
namespace Drivers
{
    bool Win32CaptureDataHandler::ReadNumberOfCounts( uint16_t port, uint16_t channel, uint16_t& numberofCounts )
    {
        auto* pmessage = FindReading( port, channel );
        if ( pmessage == nullptr )
        {
            // No reading in list!
            return false;
        }

        numberofCounts += pmessage->NumberOfCounts;
        return true;
    }

    bool Win32CaptureDataHandler::ReadCounts( uint16_t port, uint16_t channel, uint16_t*& counts )
    {
        auto* pmessage = FindReading( port, channel );
        if ( pmessage == nullptr )
        {
            // No reading in list!
            return false;
        }
        counts = pmessage->Counts;
        return true;
    }

}
}
// namespace HamJet::Drivers
