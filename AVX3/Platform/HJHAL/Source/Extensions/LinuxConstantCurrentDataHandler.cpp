/// A DataHandler for Linux which uses a PipeDriver to send and receive ConstantCurrent PipeMessages.
/// All LinuxConstantCurrentDrivers write to this to set ConstantCurrent values.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxConstantCurrentDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet::Drivers
{

    void LinuxConstantCurrentDataHandler::Write( uint16_t port, uint16_t channel, uint16_t currentMilliAmps )
    {
        IPCProtocol::ConstantCurrentMessage message{ port, channel, currentMilliAmps };
        LinuxChannelBasedDataHandler::Write( message );
    }

}
// namespace HamJet::Drivers
