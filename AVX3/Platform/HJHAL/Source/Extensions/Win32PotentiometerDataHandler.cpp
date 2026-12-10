/// A DataHandler for Win32 which uses a PipeDriver to send and receive Potentiometer PipeMessages.
/// All Win32PotentiometerDrivers read/write from/to this to get/set their value.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/Win32PotentiometerDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet {
namespace Drivers
{
void Win32PotentiometerDataHandler::Set( uint16_t port, uint16_t channel, uint16_t value )
{
    IPCProtocol::PotentiometerMessage message( port, channel, value );
    Win32ChannelBasedDataHandler::Write( message );
}

}
}
