///
/// The CANFrame Pool provides a way of managing a Pool of CANFrame Buffers
/// needed for the Comms Stack.
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Collections/ScavengingBufferPool.h"
#include "HJDataLinkComms/CANFrameBuffer.h"


// Defines & Macros

// Types

// Forward-declare the Unit Test classes so we can be friends :-)
// Need to forward-declare as they are not in this namespace.
// Required so Unit Tests can be forced to clean up after themselves.
class TestBusBridge;
class TestBusPort;
class TestGuardedBusPort;


namespace HamJet::Comms::DataLink
{
    /// The CANFramePools provides a way of managing a Pool of CANFrameBuffers
    /// needed for the Comms Stack. Separate Pools are maintained for RX and TX.
    /// The philosophy behind this split is to use the RX Pool to hold information coming from external events
    /// (including bridging and tunneling),
    /// and use the TX Pool only for internally generated messages.
    /// The TXPool can scavenge from the SendQueue of other ports if required.
    ///

    class RXCANFramePool
    {
    public:
        static const uint32_t DefaultCapacity = 10;         //WLF:-CSR-: TEMPORARY???

        template<uint32_t Capacity = DefaultCapacity>
        using Implementation = HamJet::RTE::Collections::BufferPoolN<CANFrameBuffer, Capacity>;

        static CANFrameBuffer* Claim();

        static void DisplayMetrics( const char* title = nullptr );

        static uint32_t MaxClaimedCount();

        static uint32_t RejectedClaimCount();
    };

    class TXCANFramePool
    {
    public:
        // Most nodes only need one or two in normal operation
        static const uint32_t DefaultCapacity = 10;         //WLF:-CSR-: TEMPORARY???
        static const uint32_t DefaultScavengeQueues = 2;    //WLF:-CSR-: TEMPORARY???

        template<uint32_t BufferPoolCapacity = DefaultCapacity, uint32_t ScavengeQueueCapacity = DefaultScavengeQueues>
        using Implementation = HamJet::RTE::Collections::ScavengingBufferPool<CANFrameBuffer, BufferPoolCapacity, ScavengeQueueCapacity>;

        /// Periodic cleanup handler to recover old stale buffers.
        /// Must be static so that the code generation works.
        /// Must be Main Tick as the Scavenge Queues should only ever be
        /// manipulated by a single Thread.
        ///
        /// @attribute Handler(MainTick, 50)
        ///
        static void Cleanup();

        static CANFrameBuffer* Claim();

        static CANFrameBuffer* Claim( uint32_t ranking );

        static void AddScavengeQueue( HamJet::RTE::Collections::SortedBufferQueue<CANFrameBuffer>& scavengeQueue );

        static void DisplayMetrics( const char* title = nullptr );

        static uint32_t MaxClaimedCount();

        static uint32_t RejectedClaimCount();
    };

    // Global data

    // Functions

}
// namespace HamJet::Comms::DataLink
