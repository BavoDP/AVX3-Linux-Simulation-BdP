///
/// An ISO11783 FrameMaker that makes a single frame from a PDU to be sent over CAN.
///

#pragma once

// Includes
#include "HamRTime/Compatibility.h"

#include "HamRTime/Collections/BufferQueue.h"
#include "HJDataLinkComms/CANFrameBuffer.h"
#include "ISO11783Comms/PDUBuffer.h"


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace ISO11783
{
    // Types

    /// A base FrameMaker that makes a single frame from a PDU to be sent over CAN.
    ///
    class FrameMaker
    {
    public:
        /// Create a new base FrameMaker
        ///
        FrameMaker( HamJet::Comms::DataLink::CANFrameBufferQueue& frameBufferQueue) :
            _frameBufferQueue( frameBufferQueue )
            { }

        /// Convert the encoded PDU parameter group data into a single CAN frame.
        /// The CAN frame is claimed from the global CANFrameBufferPool.
        ///
        /// @param pduBuffer  The PDU to convert into CAN framebuffers. This is expected to contain an
        ///             encoded block of parameter group data and meta data to construct the
        ///             CAN Identifier.
        ///
        /// @return  True if the PDU was successfully converted, False otherwise.
        ///
        bool ProcessPDU(PDUBuffer& pduBuffer);

    private:
        HamJet::RTE::Collections::BufferQueue <HamJet::Comms::DataLink::CANFrameBuffer>& _frameBufferQueue;
    };

    // Global data

    // Functions

}
}
}
