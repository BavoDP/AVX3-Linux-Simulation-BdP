///
/// The Datablock Pools provides a way of managing Pools of (Fast-Packet and
/// Connected Mode) Datablock Buffers needed for the Comms Stack.
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Collections/BufferPool.h"
#include "DatablockBuffer.h"


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace DataLink
{
    // Constant data

    // Types

    /// The FastPacketDatablockPool provides a way of managing a pool
    /// of Fast-Packet Datablock Buffers needed for the Comms stack.
    ///
    class FastPacketDatablockPool
    {
    public:
        //WLF:-CSR-: TEMPORARY??
        static const uint32_t DefaultCapacity = 5;

        template<uint32_t Capacity = DefaultCapacity>
        using Implementation = HamJet::RTE::Collections::BufferPoolN<FastPacketDatablockBuffer, Capacity>;

        static FastPacketDatablockBuffer* Claim();

        static void DisplayMetrics( const char* title = nullptr );

        static uint32_t MaxClaimedCount();

        static uint32_t RejectedClaimCount();
    };

    /// The ConnectedModeDatablockPool provides a way of managing a pool
    /// of Connected-Mode Datablock Buffers needed for the Comms stack.
    ///
    class ConnectedModeDatablockPool
    {
    public:
        static const uint32_t DefaultCapacity = 1;

        template<uint32_t Capacity = DefaultCapacity>
        using Implementation = HamJet::RTE::Collections::BufferPoolN<ConnectedModeDatablockBuffer, Capacity>;

        static ConnectedModeDatablockBuffer* Claim();

        static void DisplayMetrics( const char* title = nullptr );

        static uint32_t MaxClaimedCount();

        static uint32_t RejectedClaimCount();
    };


    // Global data

    // Functions

}
}
}
