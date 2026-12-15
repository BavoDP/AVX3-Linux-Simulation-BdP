/// A DataHandler for Win32 which uses a PipeDriver to send ADC PipeMessages.
/// All Win32ADCDrivers read/write from/to this to get/set their value.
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

    // Interface class
    class IWin32ADCDataHandler
    {
    public:
        virtual bool Read( uint16_t port, uint16_t channel, uint16_t& reading ) = 0;
    };

    // Capacity >= num ADC in use
    // _numReadings >= numADCs
    // PCU-v2 has 66. We're in Simulation so memory is cheap.
    // PENDING: We could just use a std::vector...
    class Win32ADCDataHandler : public Win32ChannelBasedDataHandler<HamJet::Protocols::IPCProtocol::ADCMessage,
                                                                    HamJet::Protocols::BaseProtocol::MessageFormat::ADC,
                                                                    128,
                                                                    true >,
                                                                    public IWin32ADCDataHandler
    {
    public:
        using Win32ChannelBasedDataHandler::Win32ChannelBasedDataHandler;

        bool Read( uint16_t port, uint16_t channel, uint16_t& reading ) override;

    };

}
// namespace HamJet::Drivers
