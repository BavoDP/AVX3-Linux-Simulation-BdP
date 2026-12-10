/// A re-usable Mock of the CAN Frame (TX and RX) pools.
/// Any Unit Test project that fails to link due to missing this should build this file in their Dummies.
///

#include "HJDataLinkComms/DatablockPool.h"

namespace HamJet {
namespace Comms {
namespace DataLink
{
    /// DatablockPool
    FastPacketDatablockBuffer* FastPacketDatablockPool::Claim()
    {
        // Note that this will leak, however each Unit Test project runs in its own process
        // therefore the actual amount should be low and the OS should clean it up when it ends.
        auto* pbuffer = new FastPacketDatablockBuffer;
        pbuffer->RegisterClaim();
        return pbuffer;
    }

    void FastPacketDatablockPool::DisplayMetrics( const char* title )
    {
        (void)title;
    }

    uint32_t FastPacketDatablockPool::MaxClaimedCount()
    {
        return 0;
    }

    uint32_t FastPacketDatablockPool::RejectedClaimCount()
    {
        return 0;
    }

    ConnectedModeDatablockBuffer* ConnectedModeDatablockPool::Claim()
    {
        return new ConnectedModeDatablockBuffer;
    }

    void ConnectedModeDatablockPool::DisplayMetrics( const char* title )
    {
        (void)title;
    }

    uint32_t ConnectedModeDatablockPool::MaxClaimedCount()
    {
        return 0;
    }

    uint32_t ConnectedModeDatablockPool::RejectedClaimCount()
    {
        return 0;
    }
}
}
}