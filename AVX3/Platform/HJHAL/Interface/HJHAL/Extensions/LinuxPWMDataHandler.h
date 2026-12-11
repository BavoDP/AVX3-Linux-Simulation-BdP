/// A DataHandler for Linux which uses a PipeDriver to send and receive PWM PipeMessages.
/// All LinuxPWMDrivers write to this to set PWM values.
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
// Capacity >= num PWM in use
class LinuxPWMDataHandler : public LinuxChannelBasedDataHandler< HamJet::Protocols::IPCProtocol::PWMMessage,
                                                                 HamJet::Protocols::BaseProtocol::MessageFormat::PWM,
                                                                 40,
                                                                 true >
{
public:
    using LinuxChannelBasedDataHandler::LinuxChannelBasedDataHandler;

    bool ReadFrequency( uint16_t port, uint16_t channel, uint16_t& frequency );
    bool ReadDutyCycle( uint16_t port, uint16_t channel, uint16_t& duty );
    void Write( uint16_t port, uint16_t channel, bool enabled, uint16_t frequency, uint16_t duty );
};

}
}
