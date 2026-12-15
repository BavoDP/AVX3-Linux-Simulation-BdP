///
/// This PDUMaker makes PDUs from single CAN frames.
///
/// @file   PDUMaker.h
/// @date   21/08/2015
///

#ifndef __PDUMAKER_H__
#define __PDUMAKER_H__

// Includes
#include "HamRTime/Compatibility.h"

#include "HJDataLinkComms/CANFrameBuffer.h"

#include "ISO11783Comms/PDUBuffer.h"


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace ISO11783
{
    // Types

    /// This PDUMaker makes a PDU from a single CAN framebuffer.
    ///
    class PDUMaker
    {
    public:
        /// Create a new PDUMaker
        ///
        PDUMaker() : 
            _ppduBuffer( nullptr ),
            _pdusUnfetched( 0 )
        { }

        /// Convert a CAN frame into a PDU.
        /// The PDU is claimed from the global PDUPool.
        ///
        /// @param frameBuffer  The CAN framebuffer to process.
        ///
        bool ProcessFrameBuffer(HamJet::Comms::DataLink::CANFrameBuffer& frameBuffer);

        /// Get the PDU that has been built from the CAN framebuffer.
        ///
        /// @return  A completed PDU if there is one available, False otherwise.
        ///
        PDUBuffer* GetPDU();

        // Metrics
        /// Number of times a PDU was missed due to not being able to claim a PDUBuffer
        uint16_t PDUsUnfetched() const { return _pdusUnfetched; }

    private:
        PDUBuffer* _ppduBuffer;

        // Metrics
        /// Number of times a PDU was missed due to not being able to claim a PDUBuffer
        uint16_t _pdusUnfetched;
    };

    // Global data

    // Functions

}   // namespace ISO11783
}   // namespace Comms
}   // namespace HamJet

#endif // __PDUMAKER_H__
