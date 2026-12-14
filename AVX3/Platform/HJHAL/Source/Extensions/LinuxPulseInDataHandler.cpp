/// A DataHandler for Linux which uses a PipeDriver to send and receive Pulse In PipeMessages.
/// All LinuxPulseInDrivers read from this to get Pulse In values.
///

// Includes
#include "HJHAL/Extensions/LinuxPulseInDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet {
namespace Drivers
{
bool LinuxPulseInDataHandler::ReadFrequency( uint16_t port, uint16_t channel, uint32_t& frequency )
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

bool LinuxPulseInDataHandler::ReadDutyCycle( uint16_t port, uint16_t channel, uint16_t& duty )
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
