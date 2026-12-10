///
/// Interface definition for FramePort classes that send and fetch CAN frames.
///
/// @file   IFramePort.h
/// @date   17/04/2015
///

#ifndef __ICANFRAMEBUFFERPORT_H__
#define __ICANFRAMEBUFFERPORT_H__

// Includes
#include <stdint.h>
#include "HJHAL/HAL.h"
#include "HJDataLinkComms/CANFrameBuffer.h"
#include "HJDataLinkComms/CANFrameBufferPortDiagnostics.h"
#include "HJProtocol/Protocol.h"

namespace HamJet {
namespace Comms {
namespace DataLink
{
    /// Interface definition for CANFrameBufferPort classes that send and fetch CAN framebuffers.
    ///
    struct ICANFrameBufferPort : public CANFrameBufferPortDiagnostics
    {
        /// Initialises the CANFrameBufferPort counters
        ICANFrameBufferPort() :
            PortID( static_cast<HamJet::Drivers::HWMap::CANPort>(HamJet::Drivers::HWMap::PortNone) )
        {
        }

        /// Send a single CANFrame Buffer via the underlying transport.
        /// NOTE that it is up to the caller to release the claim on the Buffer.
        ///
        /// @param frameBuffer  CANFrame Buffer to send.
        ///
        /// @return  True if framebuffer accepted, false if all unable to send
        ///
        virtual bool Send( CANFrameBuffer& frameBuffer ) = 0;

        /// Fetch a single CAN framebuffer containing a CAN frame from the CAN driver.
        ///
        /// @return  The fetched CAN framebuffer containing a CAN frame fetched from
        ///          the CAN driver if one was available, Null otherwise.
        ///
        virtual CANFrameBuffer* Fetch() = 0;

        /// Send CAN framebuffers that are stored in the send queue until the driver
        /// is full.
        ///
        virtual void Flush() = 0;

        /// @return  True if there are framebuffers in the send queue to send, False otherwise.
        ///
        virtual bool HasFrameBuffersToSend() const = 0;

        /// @return  True if there are framebuffers to fetch, False otherwise.
        ///
        virtual bool HasFrameBuffersToFetch() const = 0;

        /// @return  True if the port has connected since the last call to this
        /// function, False otherwise. This is a one shot flag.
        ///
        virtual bool HasCommsConnected() const = 0;

        /// Debug print the counters for testing purposes
        ///
        virtual void DumpCounters() const = 0;

        /// ID of the port
        HamJet::Drivers::HWMap::CANPort PortID;

    };

} // DataLink
} // Comms
} // HamJet

// Global data

// Macros

// Functions

#endif // __ICANFRAMEBUFFERPORT_H__
