/// A mock PDUBufferPort for use in UnitTests
///
/// @file   MockCANDriver.h
/// @date   11/08/2016
///

#ifndef __MOCKPDUBUFFERPORT_H__
#define __MOCKPDUBUFFERPORT_H__

// Includes
#include "ISO11783Comms/IPDUBufferPort.h"
#include "ISO11783Comms/PDUBuffer.h"

namespace HamJet {
namespace Comms {
namespace ISO11783
{
    class MockPDUBufferPort : public IPDUBufferPort
    {

        public:
            static PDUBuffer* LastSentPDU;
            static uint32_t CountSent;

            bool HasDataToFetch() override;

            /// @return  True if the framePort has connected since last time this was called,
            ///          False otherwise.
            ///
            bool HasCommsConnected() override;

            /// Fetch a single PDU by fetching a frame from the frame port and using it to make a PDU.
            ///
            /// @return  A PDU that has been made from a fetched frame or set of frames from the framePort.
            ///          If a complete PDU is not able to be made from the fetched frame then it returns null.
            ///          
            PDUBuffer* Fetch() override;

            /// Send a single PDU by converting it into frames and then sending the frames via the
            /// frame port.
            ///
            /// @param  pduBuffer  The PDU to send. This should contain an encoded parameter group along with
            ///              the transmit priority of that parameter group and if appropriate the destination
            ///              address for the parameter group. The source address will be set to the current
            ///              claimed address by this function.
            ///
            bool Send(PDUBuffer& pduBuffer) override;

            bool SendFrom( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer, 
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress ) override;
    };
} // namespace ISO11783
} // namespace Comms
} // namespace HamJet

#endif