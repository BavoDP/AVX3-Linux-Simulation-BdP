/// A DataHandler for Linux which uses a PipeDriver to send GPIO PipeMessages.
/// All LinuxGPIODrivers read/write from/to this to get/set their value.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxGPIODataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet {
namespace Drivers
{


bool LinuxGPIODataHandler::Read( uint16_t port, uint16_t pin, bool& reading )
{
    auto* pmessage = FindReading( port, pin );
    if ( pmessage == nullptr )
    {
        // No reading in list!
        return false;
    }
    reading = pmessage->IsSet;
    return true;
}

void LinuxGPIODataHandler::Write( uint16_t port, uint16_t pin, bool active )
{
    IPCProtocol::IOPinMessage message{ port, pin, active };
    LinuxChannelBasedDataHandler::Write( message );
}

}
}
