///
/// A BusPort is used to Fetch from and Send frames to a CAN bus via a CAN driver
/// It contains a CANFrameBuffer send queue which is used to enforce sending of
/// frames in CAN identifier priority order. It stores frames when the driver is
/// full.
///
/// @file   BusPort.cpp
/// @date   06/10/2015
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Timing/SystemTick.h"

#include "BaseProtocol/CANFrame.h"

#include "HJProtocol/Protocol.h"

#include "HJHAL/CANDriver.h"

#include "HJDataLinkComms/ICANFrameBufferPort.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "HJDataLinkComms/BusPort.h"

using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Drivers;

namespace HamJet {
namespace Comms {
namespace DataLink
{
    // Functions

    /// Create a new BusPort
    ///
    BusPort::BusPort( HamJet::Drivers::CANDriver& canDriver, uint32_t sendQueueCapacity ) :
        _canDriver( canDriver ),
        _fetched(0),
        // NOTE: It is possible to have more frames queued here than there are in the Tx Pool.
        // This is 'cos of 'Bridging' (which uses a reference to a CANFrameBuffer from the RXCANFramePool - unless
        // it's also proxy'ing...)
        _sendQueue( sendQueueCapacity )
    {
        // Pass the CANFrameBuffer send queue to the CANFramePool
        // to make it available to scavenge CANFrameBuffers from it if a claim is
        // made for a CANFrameBuffer and the pool is empty. Also can be used
        // for scavenging CANFrameBuffers that are too old and releasing them back
        // the CANFrameBuffer pool.
        //
        TXCANFramePool::AddScavengeQueue( _sendQueue );
    }

    BusPort::BusPort( HamJet::Drivers::CANDriver& canDriver ) :
        BusPort( canDriver, TXCANFramePool::DefaultCapacity )
    { }

    /// @see ICANFrameBufferPort::Send
    /// NOTE that it is up to the caller to release the claim on the Buffer.
    ///
    bool BusPort::Send( CANFrameBuffer& frameBuffer )
    {
        CANFrameBuffer* pframeBufferToSend = &frameBuffer;
        bool frameSentOk = true;

        if (_sendQueue.Count() > 0)
        {
            // The prioritised send queue is not empty - so add the FrameBuffer to
            // be sent to the queue, and set the FrameBuffer to be sent to the one
            // at the HEAD of the queue. This will ensure the highest priority, youngest
            // frame is sent.
            //
            if ( !_sendQueue.Enqueue( *pframeBufferToSend ) )
            {
                // FrameBuffer could not be queued - so the queue is full and this
                // FrameBuffer is lower priority than all the those filling the queue.
                // This is counted by the send queue 'RejectedQueueCount'.
                frameSentOk = false;
            }
            else
            {
                // FrameBuffer queued successfully - High-tide mark is tracked
                // by the Queue itself...
            }
            // Re-direct to the highest-priority Frame (which may still be the one
            // we were passed in)
            pframeBufferToSend = _sendQueue.Peek();
        }

        if (_canDriver.Send( pframeBufferToSend->CANContent ))
        {
            // The frame has been successfully passed to the driver and is being
            // sent. If it is stored on the send queue - remove it and release the buffer...
            if (_sendQueue.Count() > 0)
            {
                CANFrameBuffer* pcheck = _sendQueue.Dequeue( true );
                // Check that what we sent is what we dequeued
                _DEBUG_ASSERT_( pcheck == pframeBufferToSend );
            }
        }
        else
        {
            // The CAN Driver is full.
            // If the send queue is empty then the FrameBuffer is not already
            // on the send queue so enqueue it, otherwise the FrameBuffer is still
            // on the send queue. It will be sent when the CAN Driver empties out.
            //
            if (_sendQueue.Count() == 0)
            {
                // Enqueue should not fail as the send queue is empty.
                // High-tide mark is tracked by the Queue itself...
                _DEBUG_ASSERT_( _sendQueue.Enqueue( *pframeBufferToSend ) );
            }
        }
        return frameSentOk;
    }

    /// @see ICANFrameBufferPort::Fetch
    ///
    CANFrameBuffer* BusPort::Fetch()
    {
        CANFrameBuffer* pframeBuffer = nullptr;

        if ( _canDriver.HasFramesToFetch() )
        {
            // The CANDriver has CAN frames to fetch so claim a CANFrameBuffer
            // to store the CAN frame and pass the frame to the driver to
            // be populated with the received CAN data.
            //
            // -:BPRXCFBOWNERCLAIM:- Search on this text to find all matching un-claims...
            pframeBuffer = RXCANFramePool::Claim();

            if ( pframeBuffer != nullptr )
            {
                if ( _canDriver.Fetch( pframeBuffer->CANContent ) )
                {
                    pframeBuffer->CANContent.SetSourceCANPort( (uint8_t)PortID );
                    // Count fetch success
                    _fetched++;
                }
                else
                {
                    // -:BPRXCFBOWNERCLAIM:- Nothing in the CAN! Release the claim made above...
                    pframeBuffer->ReleaseClaim();
                    pframeBuffer = nullptr;
                }
            }
            else
            {
                //PENDING:(WLF:-CSR-:) Decide what to do about this... Delete or re-instate...
                // This was causing a problem in HWVCmdTunneler, but that has been fixed by
                // switching to instant Buffer release (instead of garbage-collected)...
                // ALSO exists in GuardedBusPort::Fetch()...
                //// Unable to claim a CANFrameBuffer but we want to consume the
                //// CAN frame data in the driver anyway (and count it as dropped)
                //// so that when we do claim a CANFrameBuffer we are getting the
                //// newest CAN frame data to put into it.
                ////
                //CANFrame frame;

                //if ( _canDriver.Fetch( frame ) )
                //{
                //    Dropped++;
                //}
            }
        }
        // Either 'nullptr' or a fetched Frame - caller is responsible for releasing
        // the claim on the Buffer once they've finished with it
        return pframeBuffer;
    }

    /// @see ICANFrameBufferPort::Flush
    ///
    void BusPort::Flush()
    {
        CANFrameBuffer* pframeBufferToSend = _sendQueue.Peek();

        while (pframeBufferToSend != nullptr)
        {
            if ( _canDriver.Send( pframeBufferToSend->CANContent ) )
            {
                // The frame has been successfully passed to the driver and is being
                // sent. It came from the send queue so remove it before releasing
                // it to the CANFrameBuffer pool
                // NOTE - this will return 'pframeBufferToSend' PROVIDED THAT the send Queue
                // is only ever manipulated from one Thread!
                CANFrameBuffer* pcheck = _sendQueue.Dequeue(true);
                _DEBUG_ASSERT_( pcheck == pframeBufferToSend );

                // Check for another...
                pframeBufferToSend = _sendQueue.Peek();
            }
            else
            {
                // The CAN driver is full - Forget about flushing for now!
                pframeBufferToSend = nullptr;
            }
        }
    }

    /// @see ICANFrameBufferPort::HasFrameBuffersToFetch
    ///
    bool BusPort::HasFrameBuffersToFetch() const
    {
        return _canDriver.HasFramesToFetch();
    }

    /// @see ICANFrameBufferPort::HasFrameBuffersToSend
    ///
    bool BusPort::HasFrameBuffersToSend() const
    {
        return (_sendQueue.Count() > 0);
    }

    /// @see ICANFrameBufferPort::HasCommsConnected
    ///
    bool BusPort::HasCommsConnected() const
    {
        return false;
    }

    void BusPort::DumpCounters() const
    {
        Trace::WriteLine( "Bus Port" );
        Trace::WriteLine( "  Fetched        %u", FramesFetched() );
        Trace::WriteLine( "  Sent           %u", FramesSent() );
        Trace::WriteLine( "  Unsent         %d", FramesUnsent() );
        Trace::WriteLine( "  Unfetched      %d", FramesUnfetched() );
        Trace::WriteLine( "  QueueLength    %u", _sendQueue.Count() );
        Trace::WriteLine( "  MaxQueueLength %u", _sendQueue.MaxQueuedCount() );
        Trace::WriteLine( "" );
    }

    void BusPort::GetCounters( HamJet::Protocols::HJProtocol::PortCounters& counters ) const
    {
        // Store counters in message for higher layers to use
        counters.Fetched = FramesFetched();
        counters.Sent = FramesSent();
        counters.Unsent = FramesUnsent();
        counters.Unfetched = FramesUnfetched();
    }

}
}
}
