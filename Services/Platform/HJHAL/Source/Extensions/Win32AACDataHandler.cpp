/// A DataHandler for Win32 which uses a PipeDriver to send AAC PipeMessages.
/// All Win32AACDrivers read/write from/to this to get/set their value.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/Win32AACDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;

namespace HamJet {
namespace Drivers
{

void Win32AACDataHandler::Configure( uint16_t port, uint16_t channel, uint16_t mode, bool enable )
{
    IPCProtocol::AACMessage message{ port, channel, mode, enable };
    Win32ChannelBasedDataHandler::Write( message );
}

}
}
