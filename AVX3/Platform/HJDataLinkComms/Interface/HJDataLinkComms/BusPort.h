///
/// A BusPort is used to Fetch from and Send frames to a CAN bus via a CAN driver
/// It contains a CANFrameBuffer send queue which is used to enforce sending of
/// frames in CAN identifier priority order. It stores frames when the driver is
/// full.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/HAL.h"
#include "HJHAL/CANDriver.h"
#include "HJProtocol/Protocol.h"

#include "HJDataLinkComms/ICANFrameBufferPort.h"
#include "HJDataLinkComms/BusPortDiagnostics.h"
#include "HamRTime/Collections/SortedBufferQueue.h"
#include "HJDataLinkComms/CANFramePool.h"


// Defines & Macros

// Types

// Forward-declare the Unit Test classes so we can be friends :-)
// Need to forward-declare as they are not in this namespace.
class TestBusPort;
class TestBusBridge;
class TestGuardedBusPort;


namespace HamJet {
namespace Comms {
namespace DataLink
{
    /// A BusPort is used to Fetch from and Send frames to a CAN bus via a CAN driver
    /// It contains a CANFrameBuffer send queue which is used to enforce sending of
    /// frames in CAN identifier priority order. It stores frames when the driver is
    /// full.
    ///
    class BusPort : public ICANFrameBufferPort, public BusPortDiagnostics
    {
    public:
        /// Create a new BusPort with a specified send queue capacity
        ///
        BusPort( HamJet::Drivers::CANDriver& canDriver, uint32_t sendQueueCapacity );

        /// Create a new BusPort
        ///
        BusPort( HamJet::Drivers::CANDriver& canDriver );

        /// @see ICANFrameBufferPort::Send
        ///
        bool Send( CANFrameBuffer& frameBuffer ) override;

        /// @see ICANFrameBufferPort::Fetch
        ///
        CANFrameBuffer* Fetch() override;

        /// @see ICANFrameBufferPort::Flush
        ///
        void Flush() override;

        /// @see ICANFrameBufferPort::HasFrameBuffersToFetch
        ///
        bool HasFrameBuffersToFetch() const override;

        /// @see ICANFrameBufferPort::HasFrameBuffersToSend
        ///
        bool HasFrameBuffersToSend() const override;

        /// @see ICANFrameBufferPort::HasCommsConnected
        ///
        bool HasCommsConnected() const override;

        /// CANFrameBufferPortDiagnostics:

        /// @see CANFrameBufferPortDiagnostics::FramesFetched
        ///
        uint32_t FramesFetched() const override { return _fetched; }

        /// @see CANFrameBufferPortDiagnostics::FramesSent
        ///
        uint32_t FramesSent() const override { return _canDriver.Transmitted; }

        /// @see CANFrameBufferPortDiagnostics::FramesUnsent
        ///
        uint16_t FramesUnsent() const override { return _sendQueue.RejectedQueueCount(); }

        /// @see CANFrameBufferPortDiagnostics::FramesUnfetched
        ///
        uint16_t FramesUnfetched() const override { return _canDriver.ReceivedAndQueued - _fetched; }

        /// BusPortDiagnostics:

        /// @see BusPortDiagnostics::SendQueueCount
        ///
        uint32_t SendQueueCount() const override { return _sendQueue.Count(); }

        /// @see BusPortDiagnostics::SendQueueMaximum
        ///
        uint32_t SendQueueMaximum() const override{ return _sendQueue.MaxQueuedCount(); }

        /// @see BusPortDiagnostics::SendQueueDiscarded
        ///
        uint32_t SendQueueDiscarded() const override { return _sendQueue.DiscardedCount(); }

        /// Returns the capacity of the send queue
        ///
        uint32_t SendQueueCapacity() const { return _sendQueue.Capacity(); }

        /// @see ICANFrameBufferPort::DumpCounters
        ///
        void DumpCounters() const override;

        /// Populate the given PortCounters message for this BusPort.
        /// Does not set the PortID!
        ///
        void GetCounters( HamJet::Protocols::HJProtocol::PortCounters& counters ) const;

    protected:
        HamJet::Drivers::CANDriver& _canDriver;

        // Metrics
        uint32_t _fetched;

    private:
        HamJet::RTE::Collections::SortedBufferQueue<CANFrameBuffer> _sendQueue;

        // Give the Unit Test classes deep access...
        friend class ::TestBusPort;
        friend class ::TestBusBridge;
        friend class ::TestGuardedBusPort;
    };


    // Global data

    // Macros

    // Functions

}
}
}
