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

#pragma once

// Includes

#include "HJDataLinkComms/CANFrameBuffer.h"
#include "ISO11783Comms/PDUBuffer.h"

#include "ISO11783Comms/PDUForge.h"

#include "NMEA2000Comms/FrameMaker.h"
#include "NMEA2000Comms/PDUMaker.h"


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace NMEA2000
{
    // Types


    /// A PDUForge is used to turn PDUs (Protocol Data Units) into CAN frames and
    /// turn CAN frames into PDUs using a particular protocol depending on the size
    /// of the PDU.
    ///
    class PDUForge : public HamJet::Comms::ISO11783::PDUForge
    {
    public:
        /// Create a new NMEA2000 PDUForge
        /// Default to HJ Fast Packet Format as NMEA2000 compliance is the special case for external Networks.
        ///
        PDUForge( HamJet::Comms::ISO11783::IParameterGroupSendFunctor& sendFunctor,
                  HamJet::Comms::ISO11783::IConnectedModeActivityFunctor* pconnectedModeActivityFunctor = nullptr,
                  uint32_t txQueueCapacity = HamJet::Comms::DataLink::TXCANFramePool::DefaultCapacity,
                  FastPacketFormat fastPacketFormat = FastPacketFormat::HJ ) :
            ISO11783::PDUForge( sendFunctor, pconnectedModeActivityFunctor, txQueueCapacity ),
            _fastPacketFrameMaker( _frameBufferQueue, fastPacketFormat ),
            _fastPacketPDUMaker( fastPacketFormat )
        {
        }

        /// Process a PDU and create one or more CAN frames from it. These CAN frames
        /// may be sent via an ICANFrameBufferPort.
        ///
        /// @param pduBuffer  A PDU to convert into CANFrameBuffer(s).
        ///
        /// @return  True if the PDU has been converted into CANFrameBuffer(s), False otherwise.
        ///
        bool ProcessPDU( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer ) override;

        /// Process a CANFramebuffer and convert it into a PDU or process a set of CAN Frames
        /// and convert them into a PDU using the NMEA2000 fast-packet protocol.
        ///
        /// @param frameBuffer  The CAN Frame Buffer to convert.
        ///
        HamJet::Comms::ISO11783::PDUBuffer* ProcessFrameBuffer( HamJet::Comms::DataLink::CANFrameBuffer& frameBuffer ) override;

        /// Check the Fast-Packet PDU Maker to determine if the receive session needs to be
        /// timed out. If a valid frame has not been received within 750ms then the session
        /// needs to be aborted.
        ///
        void CheckFastPacketRxTimeout();

        /// Tick the Fast-Packet Frame Maker to determine if another batch of Fast-Packet
        /// frames should be sent. We send these in periodic batches to avoid:
        ///     a) requiring a LARGE amount of Frame Buffers
        ///     b) flooding the bus with our Fast-Packets
        ///     c) falling foul of the Bus Guardians
        ///
        void TickFastPacketTx();

        // Metrics
        /// Number of times a PDU was missed due to not being able to claim a PDUBuffer
        uint16_t PDUsUnfetched() const override { return ISO11783::PDUForge::PDUsUnfetched() + _fastPacketPDUMaker.PDUsUnfetched(); }

    private:
        HamJet::Comms::NMEA2000::FrameMaker _fastPacketFrameMaker;
        HamJet::Comms::NMEA2000::PDUMaker _fastPacketPDUMaker;

    };

    // Global data

    // Functions

}
}
}
