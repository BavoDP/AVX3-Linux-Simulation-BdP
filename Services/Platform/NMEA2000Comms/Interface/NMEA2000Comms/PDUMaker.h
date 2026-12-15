///
/// This PDUMaker makes PDUs from frames sent using the NMEA2000
/// fast-packet protocol.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Compatibility.h"
#include "HamRTime/Timing/ExpiryTimer.h"

#include "HJDataLinkComms/CANFrameBuffer.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "NMEA2000Comms/FastPacket.h"


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace NMEA2000
{
    // Types

    /// This PDUMaker makes PDUs using the NMEA2000 fast-packet protocol.
    ///
    class PDUMaker
    {
    public:
        static const uint32_t FastPacketProcessingTimeoutInMilliseconds = 750;

        /// Create a new NMEA2000 PDUMaker
        ///
        PDUMaker( FastPacketFormat fastPacketFormat ) :
            _ppduBuffer( nullptr ),
            _fastPacket( fastPacketFormat ),
            _expectedDataSize( 0 ),
            _remainingDataSize( 0 ),
            _pdusUnfetched( 0 )
        { }

        /// Convert a CAN Frame Buffer into a PDU using NMEA2000 fast-packet
        /// protocol.
        /// The PDU is claimed from the global PDUPool.
        ///
        /// @param frameBuffer  The CAN Frame Buffer to process.
        ///
        bool ProcessFrameBuffer( HamJet::Comms::DataLink::CANFrameBuffer& frameBuffer );

        /// Get a PDU that has been built up using the NMEA2000 fast-packet
        /// protocol using multiple CAN frames.
        ///
        /// @return  A fully populated PDU if there is one available, False otherwise.
        ///
        HamJet::Comms::ISO11783::PDUBuffer* GetPDU();

        /// Abort the current fast-packet session. This will release a partial PDU back to the
        /// PDU pool and reset the PDU maker state.
        ///
        void Abort();

        bool RxSessionHasExpired();

        // Metrics
        /// Number of times a PDU was missed due to not being able to claim a PDUBuffer
        uint16_t PDUsUnfetched() const { return _pdusUnfetched; }

        FastPacketFormat Format() const { return _fastPacket.Format(); }

    private:
        // This pointer is 'nullptr' when the PDUMaker is not busy assembling a Fast-Packet
        HamJet::Comms::ISO11783::PDUBuffer* _ppduBuffer;
        FastPacket _fastPacket;
        uint8_t _expectedDataSize;
        uint8_t _remainingDataSize;

        HamJet::RTE::Timing::ExpiryTimer _expiryTimer;

        // Metrics
        /// Number of times a PDU was missed due to not being able to claim a PDUBuffer
        uint16_t _pdusUnfetched;

        /// Clear the sequence number, expected data size, remaining data size and frame count.
        ///
        void Reset();

        void AddFrameDataToPDU( HamJet::Comms::DataLink::CANFrameBuffer& frameBuffer, uint8_t frameDataCapacity );

        /// Copy the data from a CAN frame into the PDU. The interface
        /// allows insertion of data into a particular place in the
        /// PDU.
        ///
        /// @param pduDataIndex  The location in the PDU to copy the
        ///                      data into.
        /// @param frameBuffer The CAN frame supplying the data.
        /// @param frameDataIndex The location in the CAN frame to copy the data from.
        /// @param frameBytesToCopy The number of bytes to copy from the CAN frame.
        ///
        void CopyDataToPDU(uint8_t pduDataIndex,
                       HamJet::Comms::DataLink::CANFrameBuffer& frameBuffer,
                       uint8_t frameDataIndex,
                       uint8_t frameBytesToCopy );
    };

    // Global data

    // Functions

}
}
}
