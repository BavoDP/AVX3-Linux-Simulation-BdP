/// A DataHandler for Linux which uses a PipeDriver to send AAC PipeMessages.
/// All LinuxAACDrivers read/write from/to this to get/set their value.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxAACDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;

namespace HamJet {
namespace Drivers
{

void LinuxAACDataHandler::Configure( uint16_t port, uint16_t channel, uint16_t mode, bool enable )
{
    IPCProtocol::AACMessage message{ port, channel, mode, enable };
    LinuxChannelBasedDataHandler::Write( message );
}

}
}
