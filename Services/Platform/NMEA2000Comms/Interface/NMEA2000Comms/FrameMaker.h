/// An NMEA2000 FrameMaker makes frames from a PDU to be sent using the NMEA2000 fast-packet protocol.
///

#pragma once

// Includes
#include "HamRTime/Compatibility.h"

#include "HamRTime/Collections/BufferQueue.h"
#include "HJDataLinkComms/CANFrameBuffer.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "NMEA2000Comms/FastPacket.h"


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace NMEA2000
{
    // Types

    /// An NMEA2000 FrameMaker makes frames from a PDU to be sent using the NMEA2000 fast-packet protocol.
    ///
    class FrameMaker
    {
    public:
        /// Create a new NMEA2000 FrameMaker
        ///
        FrameMaker( HamJet::Comms::DataLink::CANFrameBufferQueue& frameBufferQueue,
                    FastPacketFormat fastPacketFormat ) :
            _frameBufferQueue( frameBufferQueue ),
            _sendQueue( _FastPacketSendQueueCapacity ),
            _fastPacket( fastPacketFormat ),
            _psending( nullptr ),
            _framesThisCycle( 0 )
            { }

        /// Break up the encoded PDU parameter group data into CAN frames using NMEA2000 fast-packet algorithm
        /// and store them in the frameBufferQueue. The CAN Frame Buffers are claimed from the global
        /// CANFrameBufferPool.
        ///
        /// @param pduBuffer  The PDU to convert. This is expected to contain an encoded block of parameter
        ///              group data and meta data to construct the CAN frame Identifier.
        ///
        /// @return  True if the PDU was processed successfully, False otherwise.
        ///
        bool ProcessPDU( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer );

        /// Call this periodically to send the next burst of Fast-Packet Frames. Fast-Packets
        /// are broken up into bursts to: reduce the bandwidth and avoid flooding the bus;
        /// reduce the load on the CAN Frame Pool; and stay on the good side of the Bus
        /// Guardians.
        ///
        void Tick();

        FastPacketFormat Format() const { return _fastPacket.Format(); }

    private:
        HamJet::Comms::DataLink::CANFrameBufferQueue& _frameBufferQueue;

        HamJet::Comms::ISO11783::PDUBufferQueue _sendQueue;
        static const uint32_t _FastPacketSendQueueCapacity = 3;

        FastPacket _fastPacket;
        HamJet::Comms::ISO11783::PDUBuffer* _psending;
        uint32_t _frameIdentifier;
        uint_fast8_t _dataDone;

        static const uint_fast8_t _MaxFastPacketFramesPerCycle = 3;
        uint_fast8_t _framesThisCycle;

        void SendFastPacketFrames();
        HamJet::Comms::ISO11783::PDUBuffer* GetNextPDUBuffer();
    };

    // Global data

    // Functions

}
}
}
