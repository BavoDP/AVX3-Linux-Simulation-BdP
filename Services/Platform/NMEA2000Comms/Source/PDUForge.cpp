///
/// A PDUForge is used to turn PDUs (Protocol Data Units) into CAN frames and
/// turn CAN frames into PDUs using a particular protocol depending on the size
/// of the PDU.
///
/// If the data field in a PDU is 8 bytes or less then it will be directly mapped into
/// a CANFrame for sending.
///
/// If the data field in a PDU is between 9 bytes and 223 bytes then it will be
/// de-constructed into frames for sending and reconstructed at the destination using
/// NMEA2000 Fast-packet process.
///
/// If the data field in a PDU is between 224 bytes and 256 bytes then it will be
/// de-constructed into frames for sending and reconstructed at the destination using
/// ISO11783 Multi-packet process.
///

// Includes
#include "HamRTime/Diagnostics/Trace.h"

#include "HJDataLinkComms/CANFrameBuffer.h"

#include "HJDataLinkComms/CANFramePool.h"

#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Protocol/Protocol.h"
#include "ISO11783Protocol/CANFrame.h"

#include "NMEA2000Comms/PDUForge.h"


using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Comms;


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

    /// Process a PDU and create one or more CAN frames from it. These CAN frames
    /// may be sent via an ICANFrameBufferPort.
    ///
    bool PDUForge::ProcessPDU( ISO11783::PDUBuffer& pduBuffer )
    {
        bool processedOk = false;

        if ( ( pduBuffer.PDUContent.IsFastPacket() ) &&
             ( pduBuffer.PDUContent.EncodedParameterGroupLength() < ISO11783::PDU::MaxFastPacketPDULength ) &&
             ( _fastPacketFrameMaker.Format() != FastPacketFormat::Disabled ) )
        {
            processedOk =_fastPacketFrameMaker.ProcessPDU( pduBuffer );
            if ( !processedOk )
            {
                Trace::WriteLine( "FAST: Unable to make frames from PDU. PGN=%u, Length=%u, Destination=%d",
                                  pduBuffer.PDUContent.PGN(),
                                  pduBuffer.PDUContent.EncodedParameterGroupLength(),
                                  pduBuffer.PDUContent.DestinationAddress() );
            }
        }
        else
        {
            processedOk = ISO11783::PDUForge::ProcessPDU( pduBuffer );
        }
        return processedOk;
    }


    /// Process a CAN Frame Buffer and convert it into a PDU or if it is a fast-packet
    /// CAN frame then pass it to the fast-packet PDU maker to be used to
    /// build up a PDU using the NMEA2000 fast-packet protocol.
    ///
    ISO11783::PDUBuffer* PDUForge::ProcessFrameBuffer( DataLink::CANFrameBuffer& frameBuffer )
    {
        ISO11783::PDUBuffer* ppduBuffer = nullptr;

        // Currently a Data Page of 1 means that it is for a Fast-Packet PDU - this may need revisiting...
        if ( ( frameBuffer.CANContent.DataPage() == 1 ) &&
             ( _fastPacketPDUMaker.Format() != FastPacketFormat::Disabled ) )
        {
            if ( _fastPacketPDUMaker.ProcessFrameBuffer( frameBuffer ) )
            {
                ppduBuffer = _fastPacketPDUMaker.GetPDU();
            }
        }
        else
        {
            ppduBuffer = ISO11783::PDUForge::ProcessFrameBuffer(frameBuffer);
        }

        return ppduBuffer;
    }


    /// Check the Fast-Packet PDU Maker to determine if the receive session needs to be
    /// timed out. If a valid frame has not been received within 750ms then the session
    /// needs to be aborted.
    ///
    void PDUForge::CheckFastPacketRxTimeout()
    {
        // Check we managed to get our Fast-Packet PDUMaker as it is "new"
        if ( _fastPacketPDUMaker.RxSessionHasExpired() )
        {
            _fastPacketPDUMaker.Abort();
        }
    }

    /// Tick the Fast-Packet Frame Maker to determine if another batch of Fast-Packet
    /// frames should be sent. We send these in periodic batches to avoid:
    ///     a) requiring a LARGE amount of Frame Buffers
    ///     b) flooding the bus with our Fast-Packets
    ///     c) falling foul of the Bus Guardians
    ///
    void PDUForge::TickFastPacketTx()
    {
        _fastPacketFrameMaker.Tick();
    }

}
}
}
