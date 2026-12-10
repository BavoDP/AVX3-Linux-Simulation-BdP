/// A DataHandler for Win32 which uses a PipeDriver to send and receive AAC PipeMessages.
/// All Win32AACDrivers read/write from/to this to get/set their value.
///
#pragma once

// Includes
#include <stdint.h>

#include "IPCProtocol/Protocol.h"
#include "Win32DataHandlerBase.h"


// Types
namespace HamJet::Drivers
{
    // _ReadingCapacity >= num AAC in use
    class Win32AACDataHandler :  public Win32ChannelBasedDataHandler<HamJet::Protocols::IPCProtocol::AACMessage,
                                                                     HamJet::Protocols::BaseProtocol::MessageFormat::AAC,
                                                                     3,
                                                                     false>
    {
    public:
        using Win32ChannelBasedDataHandler::Win32ChannelBasedDataHandler;

        void Configure( uint16_t port, uint16_t channel, uint16_t mode, bool enable );
    };

}
// namespace HamJet::Drivers
