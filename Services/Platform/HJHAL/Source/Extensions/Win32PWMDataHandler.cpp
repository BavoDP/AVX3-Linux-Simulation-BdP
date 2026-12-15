/// A DataHandler for Win32 which uses a PipeDriver to send and receive PWM PipeMessages.
/// All Win32PWMDrivers write to this to set PWM values.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/Win32PWMDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet {
namespace Drivers
{

bool Win32PWMDataHandler::ReadFrequency( uint16_t port, uint16_t channel, uint16_t& frequency )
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

bool Win32PWMDataHandler::ReadDutyCycle( uint16_t port, uint16_t channel, uint16_t& duty )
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

void Win32PWMDataHandler::Write( uint16_t port, uint16_t channel, bool enabled, uint16_t frequency, uint16_t duty )
{
    IPCProtocol::PWMMessage message{ port, channel, enabled, frequency, duty };
    Win32ChannelBasedDataHandler::Write( message );
}

}
}
