/// A DataHandler for Linux which uses a PipeDriver to send PulseOut messages.
///

// Includes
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
// Capacity >= num PulseOut in use
class LinuxPulseOutDataHandler : public LinuxPortBasedDataHandler< HamJet::Protocols::IPCProtocol::PulseOutMessage,
                                                            HamJet::Protocols::BaseProtocol::MessageFormat::PulseOut,
                                                            3,
                                                            false >
{
public:
    using LinuxPortBasedDataHandler::LinuxPortBasedDataHandler;

    void SetFrequency( uint16_t port, int32_t frequency );

    void SetSequence( uint16_t port, const uint16_t* psequence, uint_fast8_t length );
};

}
}
