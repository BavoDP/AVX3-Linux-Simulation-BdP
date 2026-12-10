
/// The Network Stack for a PCUPropulsionLine
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackGen.py
/// XML Model:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackModel.py
/// Generator Command Line:
///     -t ../../Platform/HJNetworkComms/Templates/NetworkPools-Win32.cpp.tmpl -o Source/Generated/NetworkPools-Win32.cpp Definitions/PCUPropulsionLineNetworkStack.xml
///
/// $generated
///

// Includes
#include "HJNetworkComms/NetworkStack.h"


// Defines & Macros
namespace HamJet::Comms::Network
{
// Local data
// Count of the number of ports we can use for the Scavenging behaviour of the TXCANFramePool.
// This will be equal to NetworkStack::BusPortCount, but we can't re-use it as it is not a constant expression.
constexpr uint32_t ScavengingBusPortCount = 6;

// We're in Simulation so multiply everything by a fixed amount to overcome the non-RTOS shortcomings of Win32.
const uint32_t Win32Fudge = 20;

// Determine from the capacity given:
const uint32_t RXCANFramePoolCapacity = ( 12 + 6 + 2 ) * Win32Fudge;
DataLink::RXCANFramePool::Implementation<RXCANFramePoolCapacity> RXCANFramePool;

// Determine from the capacity given:
const uint32_t NetworkStack::TXCANFramePoolCapacity = ( 6 + 3 + 1 ) * Win32Fudge;
DataLink::TXCANFramePool::Implementation<NetworkStack::TXCANFramePoolCapacity, ScavengingBusPortCount> TXCANFramePool;

// Determine from the capacity given:
const uint32_t PDUPoolCapacity = ( 490 + 6 + 3 + 1 ) * Win32Fudge;
ISO11783::PDUPool::Implementation<PDUPoolCapacity> PDUPool;

// Determine from the capacity given:
const uint32_t PDUPoolTx5Capacity = ( 10 ) * Win32Fudge;
ISO11783::PDUPool::Implementation<PDUPoolTx5Capacity> PDUPoolTx5;

// Using the default Capacity as no capacity was given:
const uint32_t FastPacketDatablockPoolCapacity = DataLink::FastPacketDatablockPool::DefaultCapacity;
DataLink::FastPacketDatablockPool::Implementation<FastPacketDatablockPoolCapacity> FastPacketDatablockPool;

// Using the default Capacity as no capacity was given:
const uint32_t ConnectedModeDatablockPoolCapacity = DataLink::ConnectedModeDatablockPool::DefaultCapacity;
DataLink::ConnectedModeDatablockPool::Implementation<ConnectedModeDatablockPoolCapacity> ConnectedModeDatablockPool;

}
// namespace HamJet::Comms::Network


namespace HamJet::Comms::DataLink
{
    /// CANFramePool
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

    /// DatablockPool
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
    /// PDUPool
    PDUBuffer* PDUPool::Claim( uint8_t txpriority /* = 0xFF */ )
    {
        PDUBuffer* ppduBuffer = nullptr;

        if ( ( ppduBuffer == nullptr ) && ( txpriority <= 5 ) )
        {
            ppduBuffer = HamJet::Comms::Network::PDUPoolTx5.Claim();
        }
        if ( ppduBuffer == nullptr )
        {
            ppduBuffer = HamJet::Comms::Network::PDUPool.Claim();
        }
        return ppduBuffer;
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

    uint32_t PDUPool::PriorityTxPoolsMaxClaimedCount()
    {
        return
               HamJet::Comms::Network::PDUPoolTx5.MaxClaimedCount() +
               0;
    }

    uint32_t PDUPool::PriorityTxRejectedClaimCount()
    {
        return
               HamJet::Comms::Network::PDUPoolTx5.RejectedClaimCount() +
               0;
    }
}
// namespace HamJet::Comms::ISO11783
