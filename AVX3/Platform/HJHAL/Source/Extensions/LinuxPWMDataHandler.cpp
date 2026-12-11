/// A DataHandler for Linux which uses a PipeDriver to send and receive PWM PipeMessages.
/// All LinuxPWMDrivers write to this to set PWM values.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxPWMDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet {
namespace Drivers
{

bool LinuxPWMDataHandler::ReadFrequency( uint16_t port, uint16_t channel, uint16_t& frequency )
{
    auto* pmessage = FindReading( port, channel );
    if ( pmessage == nullptr )
    {
        // No reading in list!
        return false;
    }
    frequency = pmessage->Frequency;
    return true;
}

bool LinuxPWMDataHandler::ReadDutyCycle( uint16_t port, uint16_t channel, uint16_t& duty )
{
    auto* pmessage = FindReading( port, channel );
    if ( pmessage == nullptr )
    {
        // No reading in list!
        return false;
    }
    duty = pmessage->Duty;
    return true;
}

void LinuxPWMDataHandler::Write( uint16_t port, uint16_t channel, bool enabled, uint16_t frequency, uint16_t duty )
{
    IPCProtocol::PWMMessage message{ port, channel, enabled, frequency, duty };
    LinuxChannelBasedDataHandler::Write( message );
}

}
}
