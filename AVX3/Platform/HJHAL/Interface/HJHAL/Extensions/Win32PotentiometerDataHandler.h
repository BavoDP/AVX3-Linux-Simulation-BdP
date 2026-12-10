/// A DataHandler for Win32 which uses a PipeDriver to send and receive Potentiometer PipeMessages.
/// All Win32PotentiometerDrivers read/write from/to this to get/set their value.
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
// Capacity >= num Potentiometer in use
class Win32PotentiometerDataHandler : public Win32ChannelBasedDataHandler< HamJet::Protocols::IPCProtocol::PotentiometerMessage,
                                                            HamJet::Protocols::BaseProtocol::MessageFormat::Potentiometer,
                                                            4,
                                                            false >
{
public:
    using Win32ChannelBasedDataHandler::Win32ChannelBasedDataHandler;

    void Set( uint16_t port, uint16_t channel, uint16_t value );
};

}
}
