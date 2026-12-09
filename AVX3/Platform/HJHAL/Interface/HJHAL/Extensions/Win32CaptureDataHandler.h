/// A DataHandler for Win32 which uses a PipeDriver to send and receive Capture PipeMessages.
/// All Win32CaptureDrivers read from this to get Capture values.
///

// Includes
#include <stdint.h>
#include "IPCProtocol/Protocol.h"
#include "Win32DataHandlerBase.h"


// Defines

// Types
namespace HamJet {
namespace Drivers
{
    class Win32CaptureDataHandler : public Win32ChannelBasedDataHandler< HamJet::Protocols::IPCProtocol::CaptureMessage,
                                                                         HamJet::Protocols::BaseProtocol::MessageFormat::Capture,
                                                                         4,
                                                                         true >
    {
    public:
        using Win32ChannelBasedDataHandler::Win32ChannelBasedDataHandler;

        bool ReadNumberOfCounts( uint16_t port, uint16_t channel, uint16_t& numberOfCounts );
        bool ReadCounts( uint16_t port, uint16_t channel, uint16_t*& counts );
    };

}
}
