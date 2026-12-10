/// A DataHandler for Linux which uses a PipeDriver to send ADC PipeMessages.
/// All LinuxADCDrivers read/write from/to this to get/set their value.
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

    // Interface class
    class ILinuxADCDataHandler
    {
    public:
        virtual bool Read( uint16_t port, uint16_t channel, uint16_t& reading ) = 0;
    };

    // Capacity >= num ADC in use
    // _numReadings >= numADCs
    // PCU-v2 has 66. We're in Simulation so memory is cheap.
    // PENDING: We could just use a std::vector...
    class LinuxADCDataHandler : public LinuxChannelBasedDataHandler<HamJet::Protocols::IPCProtocol::ADCMessage,
                                                                    HamJet::Protocols::BaseProtocol::MessageFormat::ADC,
                                                                    128,
                                                                    true >,
                                                                    public ILinuxADCDataHandler
    {
    public:
        using LinuxChannelBasedDataHandler::LinuxChannelBasedDataHandler;

        bool Read( uint16_t port, uint16_t channel, uint16_t& reading ) override;

    };

}
// namespace HamJet::Drivers
