/// A DataHandler for Win32 which uses a PipeDriver to send ADC PipeMessages.
/// All Win32ADCDrivers read/write from/to this to get/set their value.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/Win32ADCDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet::Drivers
{

    bool Win32ADCDataHandler::Read( uint16_t port, uint16_t channel, uint16_t& reading )
    {
        auto* pmessage = FindReading( port, channel );
        if ( pmessage == nullptr )
        {
            // No reading in list!
            return false;
        }
        reading = pmessage->Value;
        return true;
    }

}
// namespace HamJet::Drivers
