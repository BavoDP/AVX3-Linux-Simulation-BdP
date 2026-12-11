/// A DataHandler for Linux which uses a PipeDriver to send and receive AAC PipeMessages.
/// All LinuxAACDrivers read/write from/to this to get/set their value.
///
#pragma once

// Includes
#include <stdint.h>

#include "IPCProtocol/Protocol.h"
#include "LinuxDataHandlerBase.h"


// Types
namespace HamJet::Drivers
{
    // _ReadingCapacity >= num AAC in use
    class LinuxAACDataHandler :  public LinuxChannelBasedDataHandler<HamJet::Protocols::IPCProtocol::AACMessage,
                                                                     HamJet::Protocols::BaseProtocol::MessageFormat::AAC,
                                                                     3,
                                                                     false>
    {
    public:
        using LinuxChannelBasedDataHandler::LinuxChannelBasedDataHandler;

        void Configure( uint16_t port, uint16_t channel, uint16_t mode, bool enable );
    };

}
// namespace HamJet::Drivers
