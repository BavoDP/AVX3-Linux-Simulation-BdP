///
/// A PDUForge is used to turn PDUs (Protocol Data Units) into CAN frames and
/// turn CAN frames into PDUs using a particular protocol depending on the size
/// of the PDU.
///
/// This base PDUForge converts PDUs into single CAN frames and converts single
/// CAN frames into PDUs, and also facilitates ISO11783 Connected Mode transfers
/// for larger PDUs. If the data field in a PDU is 8 bytes or less then it
/// will be directly mapped into a CANFrame for sending, otherwise a Connected Mode
/// transfer will be initiated, if possible.
///
/// PENDING - The way this PDU Forge currently uses the Connected Mode classes
/// means that at most *one* concurrent outgoing connection and *one*
/// concurrent incoming connection are supported (as long as the
/// ConnectedModeDatablockPool is at least size 2). If multiple concurrent
/// connections are required, some sort of manager class would be needed to
/// route Control and Data Transfer messages to the correct Originator /
/// Receiver - see bA2 CMManager.
///
///

#pragma once

// Includes
#include "HamRTime/Compatibility.h"

#include "HamRTime/Collections/BufferQueue.h"

#include "HamRTime/Patterns/Functor.h"

//for the CANFramePool::DefaultCapacity
#include "HJDataLinkComms/CANFramePool.h"
#include "ISO11783Comms/PDUBuffer.h"

#include "ISO11783Comms/PDUMaker.h"
#include "ISO11783Comms/FrameMaker.h"
#include "ISO11783Comms/ConnectedModeReceiverSTM.h"
#include "ISO11783Comms/ConnectedModeOriginatorSTM.h"


namespace HamJet::Comms::ISO11783
{
    // Types

    /// A PDUForge is used to turn PDUs (Protocol Data Units) into CAN frames and
    /// turn CAN frames into PDUs using a particular protocol depending on the size
    /// of the PDU.
    ///
    class PDUForge
    {
    public:
        /// Create a new PDUForge
        ///
        PDUForge( IParameterGroupSendFunctor& pgSendFunctor,
                  IConnectedModeActivityFunctor* pconnectedModeActivityFunctor = nullptr,
                  uint32_t txQueueCapacity = HamJet::Comms::DataLink::TXCANFramePool::DefaultCapacity ) :
            _frameBufferQueue( txQueueCapacity ),
            _frameMaker( _frameBufferQueue ),
            _pduMaker(),
            _connectedModeReceiver( pgSendFunctor, pconnectedModeActivityFunctor ),
            _connectedModeOriginator( pgSendFunctor )
        {
        }

        /// Process a PDU and create a single CAN frame buffer from it. This
        /// CAN frame buffer may be sent via an ICANFrameBufferPort.
        ///
        /// @param pduBuffer  A PDU to convert into a CAN frame-buffer.
        ///
        /// @return  True if the PDU has been converted into a CAN frame-buffer, False otherwise.
        ///
        virtual bool ProcessPDU( PDUBuffer& pduBuffer );

        /// Process a CAN frame-buffer and convert it into a PDU so that it can be processed
        /// by the application.
        ///
        /// @param frameBuffer  The CAN frame-buffer to convert.
        ///
        virtual PDUBuffer* ProcessFrameBuffer( HamJet::Comms::DataLink::CANFrameBuffer& frameBuffer );

        /// @return   The frame-buffer queue containing frame buffers created by decomposing PDUs.
        ///
        HamJet::Comms::DataLink::CANFrameBufferQueue& FrameBufferQueue()
        {
            return _frameBufferQueue;
        }

        /// Return true if connected mode is in progress
        ///
        virtual bool ConnectedModeInProgress() const;

        // Metrics
        /// Number of times a PDU was missed due to not being able to claim a PDUBuffer
        virtual uint16_t PDUsUnfetched() const { return _pduMaker.PDUsUnfetched(); }

    protected:
        /// Queue used to store frames until they are sent via an ICANFrameBufferPort
        ///
        HamJet::Comms::DataLink::CANFrameBufferQueue _frameBufferQueue;

        FrameMaker _frameMaker;
        PDUMaker _pduMaker;
        ConnectedModeReceiverSTM _connectedModeReceiver;
        ConnectedModeOriginatorSTM _connectedModeOriginator;
    };


    // Global data

    // Functions

}
