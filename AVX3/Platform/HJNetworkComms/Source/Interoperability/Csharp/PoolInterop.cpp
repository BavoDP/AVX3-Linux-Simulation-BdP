///
/// An interface to the pool managers required for HJNetworkComms
/// internal classes.
///
/// It is not practical to swig the pool managers directly as they use
/// multiple templated inheritance. However, since they are all highlanders,
/// we can safely create and initialise them in an interop class
///

// Includes
#include "HJNetworkComms\Interoperability\Csharp\PoolInterop.h"

#include "HJNetworkComms\NetworkService.h"


namespace HamJet::Comms::Network
{
    // Local Data

    constexpr uint32_t ScavengingBusPortCapacity = PoolInterop::MaximumBusPortCount;
    DataLink::RXCANFramePool::Implementation<PoolInterop::RXCANFramePoolCapacity> RXCANFramePool;
    DataLink::TXCANFramePool::Implementation<PoolInterop::TXCANFramePoolCapacity, ScavengingBusPortCapacity> TXCANFramePool;
    ISO11783::PDUPool::Implementation<PoolInterop::PDUPoolCapacity> PDUPool;
    DataLink::FastPacketDatablockPool::Implementation<PoolInterop::FastPacketDatablockPoolCapacity> FastPacketDatablockPool;
    DataLink::ConnectedModeDatablockPool::Implementation<PoolInterop::ConnectedModeDatablockPoolCapacity> ConnectedModeDatablockPool;


    // Class Implementation

    /// Claim a PDUBuffer
    /// Just a thin interface to PDUPool - don't check that we actually got a buffer
    HamJet::Comms::ISO11783::PDUBuffer* PoolInterop::ClaimPDUBuffer()
    {
        return ISO11783::PDUPool::Claim();
    }

    void PoolInterop::Reset()
    {
        NetworkService::Init();
        HamJet::Comms::Network::RXCANFramePool.Reset();
        HamJet::Comms::Network::TXCANFramePool.Reset();
    }

}
// namespace HamJet::Comms::Network


namespace HamJet::Comms::DataLink
{
    // RXCANFramePool

    CANFrameBuffer* RXCANFramePool::Claim()
    {
        return HamJet::Comms::Network::RXCANFramePool.Claim();
    }

    void RXCANFramePool::DisplayMetrics( const char* title )
    {
        HamJet::Comms::Network::RXCANFramePool.DisplayMetrics( title );
    }

    uint32_t RXCANFramePool::MaxClaimedCount()
    {
        return HamJet::Comms::Network::RXCANFramePool.MaxClaimedCount();
    }

    uint32_t RXCANFramePool::RejectedClaimCount()
    {
        return HamJet::Comms::Network::RXCANFramePool.RejectedClaimCount();
    }


    // TXCANFramePool

    void TXCANFramePool::Cleanup()
    {
        HamJet::Comms::Network::TXCANFramePool.RecoverStaleBuffers();
    }

    CANFrameBuffer* TXCANFramePool::Claim()
    {
        return HamJet::Comms::Network::TXCANFramePool.Claim();
    }

    CANFrameBuffer* TXCANFramePool::Claim( uint32_t ranking )
    {
        return HamJet::Comms::Network::TXCANFramePool.Claim( ranking );
    }

    void TXCANFramePool::AddScavengeQueue( HamJet::RTE::Collections::SortedBufferQueue<CANFrameBuffer>& scavengeQueue )
    {
        HamJet::Comms::Network::TXCANFramePool.AddScavengeQueue( scavengeQueue );
    }

    void TXCANFramePool::DisplayMetrics( const char* title )
    {
        HamJet::Comms::Network::TXCANFramePool.DisplayMetrics( title );
    }

    uint32_t TXCANFramePool::MaxClaimedCount()
    {
        return HamJet::Comms::Network::TXCANFramePool.MaxClaimedCount();
    }

    uint32_t TXCANFramePool::RejectedClaimCount()
    {
        return HamJet::Comms::Network::TXCANFramePool.RejectedClaimCount();
    }


    // DatablockPool

    FastPacketDatablockBuffer* FastPacketDatablockPool::Claim()
    {
        return HamJet::Comms::Network::FastPacketDatablockPool.Claim();
    }

    void FastPacketDatablockPool::DisplayMetrics( const char* title )
    {
        HamJet::Comms::Network::FastPacketDatablockPool.DisplayMetrics( title );
    }

    uint32_t FastPacketDatablockPool::MaxClaimedCount()
    {
        return HamJet::Comms::Network::FastPacketDatablockPool.MaxClaimedCount();
    }

    uint32_t FastPacketDatablockPool::RejectedClaimCount()
    {
        return HamJet::Comms::Network::FastPacketDatablockPool.RejectedClaimCount();
    }

    ConnectedModeDatablockBuffer* ConnectedModeDatablockPool::Claim()
    {
        return HamJet::Comms::Network::ConnectedModeDatablockPool.Claim();
    }

    void ConnectedModeDatablockPool::DisplayMetrics( const char* title )
    {
        HamJet::Comms::Network::ConnectedModeDatablockPool.DisplayMetrics( title );
    }

    uint32_t ConnectedModeDatablockPool::MaxClaimedCount()
    {
        return HamJet::Comms::Network::ConnectedModeDatablockPool.MaxClaimedCount();
    }

    uint32_t ConnectedModeDatablockPool::RejectedClaimCount()
    {
        return HamJet::Comms::Network::ConnectedModeDatablockPool.RejectedClaimCount();
    }

}
// namespace HamJet::Comms::DataLink


namespace HamJet::Comms::ISO11783
{
    // PDUPool

    PDUBuffer* PDUPool::Claim( uint8_t txpriority /* = 0xFF */ )
    {
        return HamJet::Comms::Network::PDUPool.Claim();
    }

    void PDUPool::DisplayMetrics( const char* title )
    {
        HamJet::Comms::Network::PDUPool.DisplayMetrics( title );
    }

    uint32_t PDUPool::FreeCount()
    {
        return HamJet::Comms::Network::PDUPool.Count();
    }

    uint32_t PDUPool::MaxClaimedCount()
    {
        return HamJet::Comms::Network::PDUPool.MaxClaimedCount();
    }

    uint32_t PDUPool::RejectedClaimCount()
    {
        return HamJet::Comms::Network::PDUPool.RejectedClaimCount();
    }

}
// namespace HamJet::Comms::ISO11783
