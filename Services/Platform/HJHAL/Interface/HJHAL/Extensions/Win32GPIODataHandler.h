/// A DataHandler for Win32 which uses a PipeDriver to send and receive GPIO PipeMessages.
/// All Win32GPIODrivers read/write from/to this to get/set their value.
///
#pragma once

// Includes
#include <stdint.h>

#include "IPCProtocol/Protocol.h"
#include "Win32DataHandlerBase.h"

// Defines

// Types
namespace HamJet::Drivers
{
class Win32GPIODataHandler : public Win32ChannelBasedDataHandler< HamJet::Protocols::IPCProtocol::IOPinMessage,
                                                             HamJet::Protocols::BaseProtocol::MessageFormat::IOPin,
                                                             // Keep this aligned with `PinCapacity` below
                                                             110,
                                                             true >
{
public:
    using Win32ChannelBasedDataHandler::Win32ChannelBasedDataHandler;

    // Needs to be aligned with above, and needs to be bigger than the largest (HWMap::InputPinCount + HWMap::OutputPinCount)
    // - checked with a Code-Gen'ed static_assert() in the HAL.
    static constexpr uint32_t PinCapacity = 110;

    bool Read( uint16_t port, uint16_t pin, bool& reading );
    void Write( uint16_t port, uint16_t pin, bool active );
};

}
