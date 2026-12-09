///
/// An NMEA2000 FrameMaker makes frames from a PDU using the NMEA2000 fast-packet protocol.
///

// Includes
#include "NMEA2000Comms/FrameMaker.h"

#include "ISO11783Comms/PDU.h"

#include "HJDataLinkComms/CANFramePool.h"

#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::ISO11783;


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace NMEA2000
{
    // Types

    // External Functions & Data

    // Global data

    // Local data

    // Constant data

    // Local Functions

    // Class Implementation

    /// Break up the encoded PDU parameter group data into CAN frames using NMEA2000 fast-packet algorithm
    /// and store them in the frameBufferQueue. The CAN framebuffers are claimed from the global
    /// CANFrameBufferPool.
    ///
    bool FrameMaker::ProcessPDU(ISO11783::PDUBuffer& pduBuffer)
    {
        bool processedOk = false;

        if ((pduBuffer.PDUContent.EncodedParameterGroupLength() != 0) &&
            (pduBuffer.PDUContent.EncodedParameterGroupLength() <= PDU::MaxFastPacketPDULength))
        {
            if (_sendQueue.Enqueue(pduBuffer))
            {
                // Note that the first frame won't be sent until the next slot
                //  - ie until NetworkService calls FrameMamer::Tick, which happens
                // every 50 ms. Previously we called SendFastPacketFrames here to send
                // the first batch of frames, but that caused problems when sending from
                // command thread as two threads could be trying to send simultaneously.

                processedOk = true;
            }
        }
        return processedOk;
    } // ProcessPDU


    void FrameMaker::Tick()
    {
        // Reset the count and send the next batch
        _framesThisCycle = 0;
        SendFastPacketFrames();
    }


    void FrameMaker::SendFastPacketFrames()
    {
        if (_psending == nullptr)
        {
            // Not currently sending - Do we have anything in the queue?
            _psending = GetNextPDUBuffer();
        }
        while (_psending != nullptr && _framesThisCycle < _MaxFastPacketFramesPerCycle)
        {
            // -:NMEAFMTXCFBOWNERCLAIM:- Search on this text to find all matching un-claims...
            DataLink::CANFrameBuffer* pframeBuffer = DataLink::TXCANFramePool::Claim( _frameIdentifier );
            if (pframeBuffer == nullptr)
            {
                // We can't sit here forever waiting for the Pool to fill up...
                // The failure to claim a Buffer is counted by the Pool itself
                break;
            }
            const uint8_t* pnextData = _psending->PDUContent.EncodedParameterGroup();
            pnextData += _dataDone;

            pframeBuffer->CANContent.SetIdentifier(_frameIdentifier);
            pframeBuffer->CANContent.SetTimeStamp(_psending->PDUContent.Timestamp());

            uint_fast8_t frameIndex = 0;

            (pframeBuffer->CANContent).Data()[frameIndex++] = _fastPacket.GetFirstByte();
            if ( _fastPacket.IsFirstFrameOfMessage() )
            {
                (pframeBuffer->CANContent).Data()[frameIndex++] = (uint8_t)(_psending->PDUContent.EncodedParameterGroupLength());
            }
            uint_fast8_t frameCapacity = pframeBuffer->CANContent.DataCapacity - frameIndex;
            uint_fast8_t dataRemaining = _psending->PDUContent.EncodedParameterGroupLength() - _dataDone;
            uint_fast8_t bytesToCopy = (dataRemaining > frameCapacity ? frameCapacity : dataRemaining);

            for (uint_fast8_t i = 0; i < bytesToCopy; i++)
            {
                (pframeBuffer->CANContent).Data()[i + frameIndex] = *pnextData++;
            }

            (pframeBuffer->CANContent).SetDLC(frameIndex + bytesToCopy);

            if (_frameBufferQueue.Enqueue(*pframeBuffer))
            {
                _dataDone += bytesToCopy;
                if (_dataDone >= _psending->PDUContent.EncodedParameterGroupLength())
                {
                    // Success!!! Release the Queue's claim on the PDU Buffer and free it for re-use...
                    // -:NSPDUOWNERCLAIM:-
                    _psending->ReleaseClaim();
                    // Increment sequence number
                    _fastPacket.MessageCompleted();
                    // Look for another Fast-Packet message to send
                    _psending = GetNextPDUBuffer();
                }
                else
                {
                    _fastPacket.FrameProcessed();
                }
            }
            // -:NMEAFMTXCFBOWNERCLAIM:- Remove the initial Claim on the CANFrameBuffer - if it's in the Queue we don't need it any more...
            pframeBuffer->ReleaseClaim();
            // Count this attempt even if we failed to Enqueue the CANFrameBuffer
            // We can't sit here forever waiting for the Queue to empty...
            _framesThisCycle++;
        }
    }

    HamJet::Comms::ISO11783::PDUBuffer* FrameMaker::GetNextPDUBuffer()
    {
        // Get the next PDU to send (if any) but WITHOUT releasing the Queue's claim on it...
        // The claim is released AFTER we've finished sending (in SendFastPacketFrames())
        HamJet::Comms::ISO11783::PDUBuffer* pnext = _sendQueue.Dequeue();
        if (pnext != nullptr)
        {
            // Something to send! Set everything up ready for sending it...
            // Make a dummy Frame on the stack so we can save the Identifier for use with
            // our Scavenging Claim...
            HamJet::Protocols::ISO11783Protocol::CANFrame frame(pnext->PDUContent.Priority(),
                pnext->PDUContent.PGN(),
                pnext->PDUContent.DestinationAddress(),
                pnext->PDUContent.SourceAddress());

            _frameIdentifier = frame.Identifier();
            _fastPacket.Reset();
            _dataDone = 0;
        }
        return pnext;
    }

}
}   // namespace Comms
}   // namespace HamJet
