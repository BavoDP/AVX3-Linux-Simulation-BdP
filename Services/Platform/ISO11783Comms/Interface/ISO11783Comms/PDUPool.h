///
/// The PDU Pool provides a way of managing a Pool of PDU Buffers needed
/// for the Comms Stack.
///
/// @file   PDUPool.h
/// @date   15/09/2015
///

#ifndef __PDUPOOL_H__
#define __PDUPOOL_H__

// Includes
#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Collections/BufferPool.h"
#include "PDUBuffer.h"


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace ISO11783
{
    // Types

    /// The PDU Pool provides a way of managing a Pool of PDU Buffers needed
    /// for the Comms Stack.
    ///
    class PDUPool
    {
    public:
        static const uint32_t DefaultCapacity = 20;   //WLF:-CSR-: TEMPORARY???

        template<uint32_t Capacity = DefaultCapacity>
        using Implementation = HamJet::RTE::Collections::BufferPoolN<PDUBuffer, Capacity>;

        // Implemented in each Node-App specific NetworkPools file:

        // High priority tx claims may use a separate pool, so specifying a txpriority
        // parameter enables that functionality.
        // Rx claims should use the default parameter.
        static PDUBuffer* Claim( uint8_t txpriority = 0xFF );

        static void DisplayMetrics( const char* title = nullptr );

        static uint32_t FreeCount();

        static uint32_t MaxClaimedCount();

        static uint32_t RejectedClaimCount();

        static uint32_t PriorityTxPoolsMaxClaimedCount();

        static uint32_t PriorityTxRejectedClaimCount();
    };




    // Global data

    // Functions

}   // namespace ISO11783
}   // namespace Comms
}   // namespace HamJet

#endif // __PDUPOOL_H__
