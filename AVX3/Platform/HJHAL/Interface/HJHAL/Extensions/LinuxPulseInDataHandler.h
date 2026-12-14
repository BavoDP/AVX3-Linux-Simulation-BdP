/// A DataHandler for Linux which uses a PipeDriver to send and receive Pulse In PipeMessages.
/// All LinuxPulseInDrivers read from this to get Pulse In values.
///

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
// Capacity >= num PulseIn in use
class LinuxPulseInDataHandler : public LinuxChannelBasedDataHandler< HamJet::Protocols::IPCProtocol::PulseInMessage,
                                                            HamJet::Protocols::BaseProtocol::MessageFormat::PulseIn,
                                                            4,
                                                            true >
{
public:
    using LinuxChannelBasedDataHandler::LinuxChannelBasedDataHandler;

    bool ReadFrequency( uint16_t port, uint16_t channel, uint32_t& frequency );
    bool ReadDutyCycle( uint16_t port, uint16_t channel, uint16_t& dutyCycle );
};

}
}
