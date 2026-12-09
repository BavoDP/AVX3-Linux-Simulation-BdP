///
/// An ISO11783 FrameMaker that makes a single frame from a PDU to be sent over CAN.
///

// Includes
#include "ISO11783Comms/FrameMaker.h"

#include "HJDataLinkComms/CANFramePool.h"

#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Comms;
using namespace HamJet::Protocols::ISO11783Protocol;


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace ISO11783
{
    // Types

    // External Functions & Data

    // Global data

    // Local data

    // Constant data

    // Local Functions

    // Class Implementation

    /// Convert the encoded PDU parameter group data into a single CAN frame.
    /// The CAN frame is claimed from the global TXCANFrameBufferPool.
    ///
    bool FrameMaker::ProcessPDU(PDUBuffer& pduBuffer)
    {
        bool pduProcessed = false;

        if (pduBuffer.PDUContent.EncodedParameterGroupLength() <= 8)
        {
            // Make a dummy Frame on the stack so we can use the Identifier with
            // our Scavenging Claim...
            CANFrame frame( pduBuffer.PDUContent.Priority(),
                            pduBuffer.PDUContent.PGN(),
                            pduBuffer.PDUContent.DestinationAddress(),
                            pduBuffer.PDUContent.SourceAddress());

            // -:ISOFMTXCFBOWNERCLAIM:- Search on this text to find all matching un-claims...
            DataLink::CANFrameBuffer* pframeBuffer = DataLink::TXCANFramePool::Claim( frame.Identifier() );
            if ( pframeBuffer != nullptr )
            {
                pframeBuffer->CANContent.SetIdentifier(frame.Identifier());
                pframeBuffer->CANContent.SetData( pduBuffer.PDUContent.EncodedParameterGroup(), (uint8_t)pduBuffer.PDUContent.EncodedParameterGroupLength() );
                pframeBuffer->CANContent.SetTimeStamp(pduBuffer.PDUContent.Timestamp());
                pduProcessed = _frameBufferQueue.Enqueue(*pframeBuffer);

                // -:ISOFMTXCFBOWNERCLAIM:- Frame is either in the Queue, or it wouldn't fit.
                // Either way, we're done with it here...
                pframeBuffer->ReleaseClaim();
            }
        }

        return pduProcessed;

    } // ProcessPDU

}
}
}
