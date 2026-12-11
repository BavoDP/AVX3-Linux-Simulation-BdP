/// A DataHandler for Linux which uses a PipeDriver to send and receive Potentiometer PipeMessages.
/// All LinuxPotentiometerDrivers read/write from/to this to get/set their value.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxPotentiometerDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet {
namespace Drivers
{
void LinuxPotentiometerDataHandler::Set( uint16_t port, uint16_t channel, uint16_t value )
{
    IPCProtocol::PotentiometerMessage message( port, channel, value );
    LinuxChannelBasedDataHandler::Write( message );
}

}
}
