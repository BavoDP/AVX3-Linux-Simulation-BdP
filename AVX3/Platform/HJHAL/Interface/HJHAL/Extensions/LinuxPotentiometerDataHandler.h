/// A DataHandler for Linux which uses a PipeDriver to send and receive Potentiometer PipeMessages.
/// All LinuxPotentiometerDrivers read/write from/to this to get/set their value.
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
// Capacity >= num Potentiometer in use
class LinuxPotentiometerDataHandler : public LinuxChannelBasedDataHandler< HamJet::Protocols::IPCProtocol::PotentiometerMessage,
                                                            HamJet::Protocols::BaseProtocol::MessageFormat::Potentiometer,
                                                            4,
                                                            false >
{
public:
    using LinuxChannelBasedDataHandler::LinuxChannelBasedDataHandler;

    void Set( uint16_t port, uint16_t channel, uint16_t value );
};

}
}
