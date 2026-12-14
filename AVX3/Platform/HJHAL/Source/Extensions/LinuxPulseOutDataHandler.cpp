/// A DataHandler for Linux which uses a PipeDriver to send PulseOut PipeMessages.
/// All LinuxCaptureDrivers read/write from/to this to get/set their value.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxPulseOutDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Arithmetic.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::RTE::Math;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;


namespace HamJet::Drivers
{
void LinuxPulseOutDataHandler::SetFrequency( uint16_t port, int32_t frequency )
{
    IPCProtocol::PulseOutMessage message{ port, frequency };
    LinuxPortBasedDataHandler::Write( message );
}

void LinuxPulseOutDataHandler::SetSequence( uint16_t port, const uint16_t* psequence, uint_fast8_t length )
{
    // The PulseOut Sequence is currently not used in a simulation context. Previously we were sending a PulseOutMessage
    // each time the sequence was assigned, which caused a significant amount of extra network traffic for no benefit.
    // So the Sequence property has been removed from the PulseOutMessage type, and is no longer assigned in this function.
}
}
