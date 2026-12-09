///
/// Interface definition for PDU Buffer port classes that send and fetch PDU Buffers.
///

#pragma once

// Includes
#include <stdint.h>

#include "ISO11783Comms/PDUBuffer.h"

namespace HamJet {
namespace Comms {
namespace ISO11783
{
/// Interface definition for PDUBufferPort classes that send and fetch PDU Buffers.
///
struct IPDUBufferPort
{
    /// @return  True if the framePort reports that there are frames available to fetch
    ///          or if the loopback queue contains PDUs, False otherwise.
    ///
    virtual bool HasDataToFetch() = 0;

    /// @return  True if the framePort has connected since last time this was called,
    ///          False otherwise.
    ///
    virtual bool HasCommsConnected() = 0;

    /// Fetch a single PDU by fetching a frame from the frame port and using it to make a PDU.
    ///
    /// @return  A PDU that has been made from a fetched frame or set of frames from the framePort.
    ///          If a complete PDU is not able to be made from the fetched frame then it returns null.
    ///
    virtual HamJet::Comms::ISO11783::PDUBuffer* Fetch() = 0;

    /// Send a single PDU by converting it into frames and then sending the frames via the
    /// frame port.
    ///
    /// @param  pduBuffer  The PDU to send. This should contain an encoded parameter group along with
    ///              the transmit priority of that parameter group and if appropriate the destination
    ///              address for the parameter group. The source address will be set to the current
    ///              claimed address by this function.
    ///
    virtual bool Send( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer ) = 0;

    /// Send a single PDU on a specific address by converting it into frames and then sending the
    /// frames via the frame port.
    ///
    /// @param  pduBuffer      The PDU to send. This should contain an encoded parameter group along with
    ///                        the transmit priority of that parameter group and if appropriate the destination
    ///                        address for the parameter group. The source address will be set to the current
    ///                        claimed address by this function.
    /// @param  sourceAddress  The address that the PDU is sent from. This breaks the address claim process
    ///                        and sends on the specified address regardless of who has claimed it.
    ///
    virtual bool SendFrom( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer,
                           HamJet::Protocols::ISO11783Protocol::Address sourceAddress ) = 0;

};

}
}
}
