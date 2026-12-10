/// A DataHandler for Win32 which uses a PipeDriver to send and receive ConstantCurrent PipeMessages.
/// All Win32ConstantCurrentDrivers write to this to set ConstantCurrent values.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/Win32ConstantCurrentDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet::Drivers
{

    void Win32ConstantCurrentDataHandler::Write( uint16_t port, uint16_t channel, uint16_t currentMilliAmps )
    {
        IPCProtocol::ConstantCurrentMessage message{ port, channel, currentMilliAmps };
        Win32ChannelBasedDataHandler::Write( message );
    }

}
// namespace HamJet::Drivers
