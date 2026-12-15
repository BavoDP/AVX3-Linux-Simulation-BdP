/// A PDUForge is used to turn PDUs (Protocol Data Units) into CAN frames and
/// turn CAN frames into PDUs using a particular protocol depending on the size
/// of the PDU.
///
/// This base PDUForge converts PDUs into single CAN frames and converts single
/// CAN frames into PDUs. If the data field in a PDU is 8 bytes or less then it
/// will be directly mapped into a CANFrame for sending, otherwise it will be
/// ignored.
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "ISO11783Comms/PDUForge.h"
#include "ISO11783Protocol/Protocol.h"


using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Comms;
using namespace HamJet::Protocols::ISO11783Protocol;


namespace HamJet::Comms::ISO11783
{
    // Class Implementation

    /// Process a PDU, create a single CAN frame-buffer from it and store
    /// it in the frameBufferQueue to be returned by a call to
    /// NextFrameBufferToSend().
    ///
    bool PDUForge::ProcessPDU( PDUBuffer& pduBuffer )
    {
        bool processedOk = false;
        if ( pduBuffer.PDUContent.EncodedParameterGroupLength() <= PDU::MaxSingleFramePDULength )
        {
            processedOk = _frameMaker.ProcessPDU( pduBuffer );
        }
        else if ( pduBuffer.PDUContent.DestinationAddress() != Address::AddressGlobal )
        {
            // Start new CM transfer
            processedOk = _connectedModeOriginator.Send( pduBuffer );
        }
        else
        {
            // Not processable...
        }

        if ( !processedOk )
        {
            // Unsupported PDU - Only Single-Frame PDUs and non-broadcast Connected-Mode PDUs are supported by ISO11783::PDUForge
            Trace::WriteLine( "Unable to make frame from PDU" );
        }
        return processedOk;
    }


    /// Process a received CAN frame-buffer and convert it into a PDU so that it can be processed
    /// by the application.
    ///
    PDUBuffer* PDUForge::ProcessFrameBuffer( DataLink::CANFrameBuffer& frameBuffer )
    {
        PDUBuffer* ppduBuffer = nullptr;

        if ( frameBuffer.CANContent.PGN() == PGNTransportProtocolDataTransfer )
        {
            if ( _connectedModeReceiver.HandleDataTransferMessage( frameBuffer ) )
            {
                ppduBuffer = _connectedModeReceiver.GetPDU();
            }
        }
        else if ( frameBuffer.CANContent.PGN() == PGNConnectionModeRequestToSend )
        {
            // *All* of the Connection Management messages have the same PGN, so this branch
            // catches:
            //   - PGNConnectionModeRequestToSend
            //   - PGNConnectionModeClearToSend
            //   - PGNEndOfMessageAck
            //   - PGNConnectionAbort
            //   - PGNBroadcastAnnounceMessage (not used)
            _connectedModeReceiver.HandleConnectionManagementMessage( frameBuffer );
            _connectedModeOriginator.HandleConnectionManagementMessage( frameBuffer );
        }
        else if ( _pduMaker.ProcessFrameBuffer( frameBuffer ) )
        {
            // Check we managed to get our PDUMaker as it is "new"
            ppduBuffer = _pduMaker.GetPDU();
        }
        else
        {
            // frame-buffer not able to be processed.
        }

        return ppduBuffer;
    }

    bool PDUForge::ConnectedModeInProgress() const
    {
        bool inProgress = ( ( _connectedModeReceiver.GetState() != ConnectedModeReceiverSTM::State::Idle ) ||
                            ( _connectedModeOriginator.GetState() != ConnectedModeOriginatorSTM::State::Idle ) );

        return inProgress;
    }

}
