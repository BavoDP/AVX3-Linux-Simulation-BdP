/// A DataHandler for Linux which uses a PipeDriver to send and receive ConstantCurrent PipeMessages.
/// All LinuxConstantCurrentDrivers write to this to set ConstantCurrent values.
///
#pragma once

// Includes
#include <stdint.h>
#include "IPCProtocol/Protocol.h"
#include "LinuxDataHandlerBase.h"

#pragma once


// Types
namespace HamJet::Drivers
{

    // Capacity >= num ConstantCurrent in use
    class LinuxConstantCurrentDataHandler : public LinuxChannelBasedDataHandler<HamJet::Protocols::IPCProtocol::ConstantCurrentMessage,
                                                                                HamJet::Protocols::BaseProtocol::MessageFormat::ConstantCurrent,
                                                                                4,
                                                                                false>
    {
    public:
        using LinuxChannelBasedDataHandler::LinuxChannelBasedDataHandler;

        void Write( uint16_t port, uint16_t channel, uint16_t currentMilliAmps );
    };

}
// namespace HamJet::Drivers
