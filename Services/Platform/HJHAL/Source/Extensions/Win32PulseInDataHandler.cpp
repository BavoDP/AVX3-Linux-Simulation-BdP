/// A DataHandler for Win32 which uses a PipeDriver to send and receive Pulse In PipeMessages.
/// All Win32PulseInDrivers read from this to get Pulse In values.
///

// Includes
#include "HJHAL/Extensions/Win32PulseInDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet {
namespace Drivers
{
bool Win32PulseInDataHandler::ReadFrequency( uint16_t port, uint16_t channel, uint32_t& frequency )
{
    auto* pmessage = FindReading( port, channel );
    if ( pmessage == nullptr )
    {
        // No reading in list!
        return false;
    }
    frequency = pmessage->Frequency;
    return true;
}

bool Win32PulseInDataHandler::ReadDutyCycle( uint16_t port, uint16_t channel, uint16_t& duty )
{
    auto* pmessage = FindReading( port, channel );
    if ( pmessage == nullptr )
    {
        // No reading in list!
        return false;
    }
    duty = pmessage->DutyCycle;
    return true;
}

}
}
