/// A DataHandler for Linux which uses a PipeDriver to send DAC PipeMessages.
/// All LinuxDACDrivers read/write from/to this to get/set their value.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxDACDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet {
namespace Drivers
{

void LinuxDACDataHandler::Set( uint16_t port, uint16_t channel, uint16_t value )
{
    IPCProtocol::DACMessage message(port, channel, value);
    LinuxChannelBasedDataHandler::Write( message );
}

}
}
