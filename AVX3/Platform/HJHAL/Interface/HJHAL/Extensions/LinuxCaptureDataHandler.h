/// A DataHandler for Linux which uses a PipeDriver to send and receive Capture PipeMessages.
/// All LinuxCaptureDrivers read from this to get Capture values.
///

// Includes
#include <stdint.h>
#include "IPCProtocol/Protocol.h"
#include "LinuxDataHandlerBase.h"


// Defines

// Types
namespace HamJet {
namespace Drivers
{
    class LinuxCaptureDataHandler : public LinuxChannelBasedDataHandler< HamJet::Protocols::IPCProtocol::CaptureMessage,
                                                                         HamJet::Protocols::BaseProtocol::MessageFormat::Capture,
                                                                         4,
                                                                         true >
    {
    public:
        using LinuxChannelBasedDataHandler::LinuxChannelBasedDataHandler;

        bool ReadNumberOfCounts( uint16_t port, uint16_t channel, uint16_t& numberOfCounts );
        bool ReadCounts( uint16_t port, uint16_t channel, uint16_t*& counts );
    };

}
}
