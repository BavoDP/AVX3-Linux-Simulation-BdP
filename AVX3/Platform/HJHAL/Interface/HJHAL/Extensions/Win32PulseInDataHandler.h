/// A DataHandler for Win32 which uses a PipeDriver to send and receive Pulse In PipeMessages.
/// All Win32PulseInDrivers read from this to get Pulse In values.
///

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
// Capacity >= num PulseIn in use
class Win32PulseInDataHandler : public Win32ChannelBasedDataHandler< HamJet::Protocols::IPCProtocol::PulseInMessage,
                                                            HamJet::Protocols::BaseProtocol::MessageFormat::PulseIn,
                                                            4,
                                                            true >
{
public:
    using Win32ChannelBasedDataHandler::Win32ChannelBasedDataHandler;

    bool ReadFrequency( uint16_t port, uint16_t channel, uint32_t& frequency );
    bool ReadDutyCycle( uint16_t port, uint16_t channel, uint16_t& dutyCycle );
};

}
}
