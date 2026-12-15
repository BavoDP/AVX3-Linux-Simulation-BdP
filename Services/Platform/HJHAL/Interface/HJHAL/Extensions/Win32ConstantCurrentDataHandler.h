/// A DataHandler for Win32 which uses a PipeDriver to send and receive ConstantCurrent PipeMessages.
/// All Win32ConstantCurrentDrivers write to this to set ConstantCurrent values.
///
#pragma once

// Includes
#include <stdint.h>
#include "IPCProtocol/Protocol.h"
#include "Win32DataHandlerBase.h"

#pragma once


// Types
namespace HamJet::Drivers
{

    // Capacity >= num ConstantCurrent in use
    class Win32ConstantCurrentDataHandler : public Win32ChannelBasedDataHandler<HamJet::Protocols::IPCProtocol::ConstantCurrentMessage,
                                                                                HamJet::Protocols::BaseProtocol::MessageFormat::ConstantCurrent,
                                                                                4,
                                                                                false>
    {
    public:
        using Win32ChannelBasedDataHandler::Win32ChannelBasedDataHandler;

        void Write( uint16_t port, uint16_t channel, uint16_t currentMilliAmps );
    };

}
// namespace HamJet::Drivers
