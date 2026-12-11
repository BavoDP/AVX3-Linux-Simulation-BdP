/// A DataHandler for Linux which uses a PipeDriver to send and receive DAC PipeMessages.
/// All LinuxDACDrivers read/write from/to this to get/set their value.
///
#pragma once

// Includes
#include <stdint.h>
#include "IPCProtocol/Protocol.h"
#include "LinuxDataHandlerBase.h"

#pragma once

// Defines

// Types
namespace HamJet {
namespace Drivers
{
// Capacity >= num DAC in use
// PLEv2 has up to 18 (including Expansion Boards). We're in Simulation so memory is cheap.
class LinuxDACDataHandler : public LinuxChannelBasedDataHandler< HamJet::Protocols::IPCProtocol::DACMessage,
                                                            HamJet::Protocols::BaseProtocol::MessageFormat::DAC,
                                                            24,
                                                            false >
{
public:
    using LinuxChannelBasedDataHandler::LinuxChannelBasedDataHandler;

    void Set( uint16_t port, uint16_t channel, uint16_t value );

};

}
}
