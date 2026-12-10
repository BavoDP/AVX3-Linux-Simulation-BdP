/// A re-usable Mock of the PDU pool.
/// Any Unit Test project that fails to link due to missing this should build this file in their Dummies.
///

#include "ISO11783Comms/PDUPool.h"

namespace HamJet {
namespace Comms {
namespace ISO11783
{
    /// PDUPool
    PDUBuffer* PDUPool::Claim( uint8_t priority /* = 0xFF */ )
    {
        // Note that this will leak, however each Unit Test project runs in its own process
        // therefore the actual amount should be low and the OS should clean it up when it ends.
        auto* pbuffer = new PDUBuffer;
        pbuffer->RegisterClaim();
        return pbuffer;
    }

    void PDUPool::DisplayMetrics( const char* title )
    {
        (void)title;
    }

    uint32_t PDUPool::FreeCount()
    {
        return 0;
    }

    uint32_t PDUPool::MaxClaimedCount()
    {
        return 0;
    }

    uint32_t PDUPool::RejectedClaimCount()
    {
        return 0;
    }
}
}
}