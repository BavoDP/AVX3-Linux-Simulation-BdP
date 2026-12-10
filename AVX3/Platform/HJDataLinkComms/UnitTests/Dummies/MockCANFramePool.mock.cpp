/// A re-usable Mock of the CAN Frame (TX and RX) pools.
/// Any Unit Test project that fails to link due to missing this should build this file in their Dummies.
///

#include "HJDataLinkComms/CANFramePool.h"

namespace HamJet {
namespace Comms {
namespace DataLink
{
    /// CANFramePool
    CANFrameBuffer* RXCANFramePool::Claim()
    {
        // Note that this will leak, however each Unit Test project runs in its own process
        // therefore the actual amount should be low and the OS should clean it up when it ends.
        auto* pbuffer = new CANFrameBuffer;
        pbuffer->RegisterClaim();
        return pbuffer;
    }

    void RXCANFramePool::DisplayMetrics( const char* title )
    {
        (void)title;
    }

    uint32_t RXCANFramePool::MaxClaimedCount()
    {
        return 0;
    }

    uint32_t RXCANFramePool::RejectedClaimCount()
    {
        return 0;
    }

    void TXCANFramePool::Cleanup()
    {
    }

    CANFrameBuffer* TXCANFramePool::Claim()
    {
        return new CANFrameBuffer;
    }

    CANFrameBuffer* TXCANFramePool::Claim( uint32_t ranking )
    {
        // Note that this will leak, however each Unit Test project runs in its own process
        // therefore the actual amount should be low and the OS should clean it up when it ends.
        auto* pbuffer = new CANFrameBuffer;
        pbuffer->RegisterClaim();
        return pbuffer;
    }

    void TXCANFramePool::AddScavengeQueue( HamJet::RTE::Collections::SortedBufferQueue<CANFrameBuffer>& scavengeQueue )
    {
        (void)scavengeQueue;
    }

    void TXCANFramePool::DisplayMetrics( const char* title )
    {
        (void)title;
    }

    uint32_t TXCANFramePool::MaxClaimedCount()
    {
        return 0;
    }

    uint32_t TXCANFramePool::RejectedClaimCount()
    {
        return 0;
    }
}
}
}