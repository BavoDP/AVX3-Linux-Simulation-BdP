/// A mock PDUBufferPort for use in UnitTests
///
/// @file   MockCANDriver.h
/// @date   11/08/2016
///

// Includes
#include "ISO11783Comms/Dummies/MockPDUBufferPort.h"

using namespace HamJet::Comms::ISO11783;

PDUBuffer* MockPDUBufferPort::LastSentPDU = nullptr;
uint32_t MockPDUBufferPort::CountSent = 0;

bool MockPDUBufferPort::HasDataToFetch()
{
    return false;
}

/// @return  True if the framePort has connected since last time this was called,
///          False otherwise.
///
bool MockPDUBufferPort::HasCommsConnected()
{
    return true;
}

/// Fetch a single PDU by fetching a frame from the frame port and using it to make a PDU.
///
/// @return  A PDU that has been made from a fetched frame or set of frames from the framePort.
///          If a complete PDU is not able to be made from the fetched frame then it returns null.
///
HamJet::Comms::ISO11783::PDUBuffer* MockPDUBufferPort::Fetch()
{
    return nullptr;
}

/// Send a single PDU by converting it into frames and then sending the frames via the
/// frame port.
///
/// @param  pduBuffer  The PDU to send. This should contain an encoded parameter group along with
///              the transmit priority of that parameter group and if appropriate the destination
///              address for the parameter group. The source address will be set to the current
///              claimed address by this function.
///
bool MockPDUBufferPort::Send( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer )
{
    LastSentPDU = &pduBuffer;
    // -:MOCKPDUBUFFERUSERCLAIM:- Make sure it doesn't disappear just yet...
    pduBuffer.RegisterClaim();
    CountSent++;
    return true;
}

bool MockPDUBufferPort::SendFrom( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer, HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    (void)sourceAddress;
    return Send(pduBuffer);
}
