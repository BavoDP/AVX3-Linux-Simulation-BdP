/// A DataHandler for Win32 which uses a PipeDriver to send and receive DAC PipeMessages.
/// All Win32DACDrivers read/write from/to this to get/set their value.
///
#pragma once

// Includes
#include <stdint.h>
#include "IPCProtocol/Protocol.h"
#include "Win32DataHandlerBase.h"

#pragma once

// Defines

// Types
namespace HamJet {
namespace Drivers
{
// Capacity >= num DAC in use
// PLEv2 has up to 18 (including Expansion Boards). We're in Simulation so memory is cheap.
class Win32DACDataHandler : public Win32ChannelBasedDataHandler< HamJet::Protocols::IPCProtocol::DACMessage,
                                                            HamJet::Protocols::BaseProtocol::MessageFormat::DAC,
                                                            24,
                                                            false >
{
public:
    using Win32ChannelBasedDataHandler::Win32ChannelBasedDataHandler;

    void Set( uint16_t port, uint16_t channel, uint16_t value );

};

}
}
