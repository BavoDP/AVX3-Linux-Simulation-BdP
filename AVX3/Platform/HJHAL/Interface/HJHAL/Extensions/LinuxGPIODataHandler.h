/// A DataHandler for Linux which uses a PipeDriver to send and receive GPIO PipeMessages.
/// All LinuxGPIODrivers read/write from/to this to get/set their value.
///
#pragma once

// Includes
#include <stdint.h>

#include "IPCProtocol/Protocol.h"
#include "LinuxDataHandlerBase.h"

// Defines

// Types
namespace HamJet::Drivers
{
class LinuxGPIODataHandler : public LinuxChannelBasedDataHandler< HamJet::Protocols::IPCProtocol::IOPinMessage,
                                                             HamJet::Protocols::BaseProtocol::MessageFormat::IOPin,
                                                             // Keep this aligned with `PinCapacity` below
                                                             110,
                                                             true >
{
public:
    using LinuxChannelBasedDataHandler::LinuxChannelBasedDataHandler;

    // Needs to be aligned with above, and needs to be bigger than the largest (HWMap::InputPinCount + HWMap::OutputPinCount)
    // - checked with a Code-Gen'ed static_assert() in the HAL.
    static constexpr uint32_t PinCapacity = 110;

    bool Read( uint16_t port, uint16_t pin, bool& reading );
    void Write( uint16_t port, uint16_t pin, bool active );
};

}
