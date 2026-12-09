/// Helper class defining constants for use in connected mode
///

#pragma once

#include "HamRTime/Patterns/Functor.h"
#include "BaseProtocol/IParameterGroup.h"
#include "ISO11783Protocol/Protocol.h"

#include <stdint.h>

namespace HamJet {
namespace Comms {
namespace ISO11783
{

class ConnectedModeDefinitions
{

public:

    /// Number of payload bytes per packet (Data Transfer message)
    ///
    static const uint32_t BytesPerPacket = 7;

    /// How many packets that an Originator can send in one go
    ///
    static const uint32_t MaximumPacketsSentPerCycle = 3;

    /// Number of packets to that receivers will allow the originator
    /// to send per CTS.
    /// This is not specified by ISO11783 - we are free to choose it.
    ///
    /// The time between sending packets allowed by a CTS is specified as
    /// 0 - 200 ms, so the Receiver must be willing and able to receive
    /// this many packets as a single burst.
    ///
    /// We choose to set this equal to the number of packets that the
    /// Originator will send in a single burst
    ///
    static const uint8_t PacketsPerCTS = MaximumPacketsSentPerCycle;

};

}
}
}
