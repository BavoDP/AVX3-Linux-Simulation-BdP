/// A DataHandler for Linux which uses a PipeDriver to send and receive Capture PipeMessages.
/// All LinuxCaptureDrivers read from this to get Capture values.
///

// Includes
#include "HJHAL/Extensions/LinuxCaptureDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;

using namespace HamJet::RTE::Diagnostics;

namespace HamJet {
namespace Drivers
{
    bool LinuxCaptureDataHandler::ReadNumberOfCounts( uint16_t port, uint16_t channel, uint16_t& numberofCounts )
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

    bool LinuxCaptureDataHandler::ReadCounts( uint16_t port, uint16_t channel, uint16_t*& counts )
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
