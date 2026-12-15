/// Requests a PGN from a target.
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
/// Requests a PGN from a target with automatic retransmission.
///
/// This class is done as a library that is driven by the user to
/// reduce any run time memory or CPU usage.  This means that the user
/// must hook in the requestor in a certain way.
///
/// The using class must handle receiving the response message and
/// must call Done() when it is received.
///
class Requestor : public GroupFunction
{
public:
    /// Create a new idle requestor. Call Start() to start it.
    Requestor();

    /// Start a request running against a node.  Note that the
    /// supplied command fields must be usable for the life of the
    /// request as they may be sent multiple times.
    ///
    /// @param pgn      the PGN to request
    /// @param port     the PDUBufferPort to send the request on
    /// @param networkPortReference   the network port reference to run against
    /// @param address  the address to run against
    /// @param pfields  optional fields to send in the function
    /// @param timeout  the retransmit timeout to use
    ///
    void Start( uint32_t pgn,
                HamJet::Comms::ISO11783::IPDUBufferPort& port, uint32_t networkPortReference,
                HamJet::Protocols::ISO11783Protocol::Address address,
                HamJet::Protocols::BaseProtocol::BaseParameterPairs* pfields = nullptr,
                uint16_t timeout =RetransmitTime );

protected:
    virtual void Send();
};

}
}
}
// namespace HamJet::Comms::NMEA2000
