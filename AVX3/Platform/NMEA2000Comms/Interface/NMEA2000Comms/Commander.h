/// Commands a PGN on a target.
///

#pragma once

// Includes
#include "NMEA2000Comms/GroupFunction.h"
#include "ISO11783Comms/IPDUBufferPort.h"


// Types
namespace HamJet {
namespace Comms {
namespace NMEA2000
{
/// Commands a PGN on a target with automatic retransmission.
///
/// See GroupFunction::DispatchSuccess and
/// GroupFunction::DispatchError for how to detect completion.
///
class Commander : public GroupFunction
{
public:
    /// Create a new idle commander. Call Start() to start it.
    Commander();

    /// Start a command running against a node.  Note that the
    /// supplied command fields must be usable for the life of the
    /// request as they may be sent multiple times.
    ///
    /// @param pgn      the PGN to command
    /// @param port     The PDUBufferPort to send the command on
    /// @param networkPortReference   the network port reference to run against
    /// @param address  the address to run against
    /// @param pfields  fields to send in the function
    /// @param timeout  the retransmit timeout to use
    ///
    void Start( uint32_t pgn,
                HamJet::Comms::ISO11783::IPDUBufferPort& port, uint32_t networkPortReference,
                HamJet::Protocols::ISO11783Protocol::Address address,
                HamJet::Protocols::BaseProtocol::BaseParameterPairs* pfields,
                uint16_t timeout =RetransmitTime );

protected:
    virtual void Send();
};

}
}
}
// namespace HamJet::Comms::NMEA2000
