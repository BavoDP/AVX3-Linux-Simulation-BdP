///
/// The ScavengingBufferPool provides a templated base class to manage
/// BufferPools that can 'scavenge' Buffers.
/// 'Scavenging' refers to re-using an already claimed Buffer for content of
/// more importance or higher 'ranking' (which is actually lower number).
/// Ranking is normally by CAN Identifier. The lower the CAN Identifier, the
/// higher the priority of the message, so the higher the 'ranking'.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Collections/SortedBufferQueue.h"

#include "BufferPool.h"


// Defines

// Types


namespace HamJet::RTE::Collections
{

/// The ScavengingBufferPool provides a templated base class to manage
/// BufferPools that can 'scavenge' Buffers.
/// 'Scavenging' refers to re-using an already claimed Buffer for content of
/// more importance or higher 'ranking' (which is actually lower number).
/// Ranking is normally by CAN Identifier. The lower the CAN Identifier, the
/// higher the priority of the message, so the higher the 'ranking'.
///
template<class BufferT, uint32_t BufferPoolCapacity, uint32_t ScavengeQueueCapacity>
class ScavengingBufferPool : public BufferPoolN<BufferT, BufferPoolCapacity>
{
public:
    using BaseT = BufferPoolN<BufferT, BufferPoolCapacity>;

    //WLF:-CSR-: REVIEW???
    static const uint32_t MaximumBufferAgeInMilliSeconds = 200;
    //WLF:-CSR-: TEMPORARY???
    static const uint32_t DefaultCapacity = 10;

    /// Create a new Scavenging Buffer Pool
    ///
    ScavengingBufferPool() :
        _scavengedCount(0)
    {
    }

    /// Add a Sorted Buffer Queue that can be used to scavenge a Buffer from if
    /// a claim is made for a Buffer with a known ranking and the pool is empty.
    /// The scavenge queues will be searched to find a Buffer that has a lower
    /// ranking and is older than the Buffer for which a claim being attempted.
    /// Scavenged Buffers that have a reference count of more than one are not
    /// currently scavenged.
    /// Ranking is normally by CAN identifier.
    ///
    void AddScavengeQueue(SortedBufferQueue<BufferT>& scavengeQueue);

    void Reset()
    {
        _scavengeQueues.Clear();
        _scavengedCount = 0;
        BufferPoolN<BufferT, BufferPoolCapacity>::Reset();
    }

    /// Attempt to claim an empty Buffer even when the pool is all in use.
    /// Requires a 'ranking' to allow the function to scavenge from queues.
    /// NOTE: this doesn't change the content of the Buffer from what you'd get
    /// normally.
    /// Ranking is normally by CAN identifier.
    ///
    /// @param ranking  Used to decide whether to scavenge from a queue. If the
    ///                 tail of any of the scavenge queues is lower or equally
    ///                 ranked to the incoming data(higher ore equal number),
    ///                 then this function will scavenge it.
    ///
    /// @return A claimed empty Buffer if there is one available in the pool or
    ///         able to be scavenged, otherwise nullptr.
    ///
    BufferT* Claim(uint32_t ranking);

    /// Attempt to claim an empty Buffer.
    ///
    /// NOTE - The introduction of 'BufferT* Claim(uint32_t)' above effectively
    /// 'hides' the base BufferPool<T>::Claim() - IT DOES NOT OVERLOAD IT as
    /// you might expect (due to template stuff).
    /// So here we specifically re-introduce it to make it obvious.
    ///
    /// @return A claimed empty Buffer if there is one available in the pool,
    ///         otherwise nullptr.
    ///
    BufferT* Claim() { return BaseT::Claim(); }

    /// Recover buffers that have been sitting in the Scavenge Queues too long.
    /// Should be called periodically.
    ///
    void RecoverStaleBuffers();

    // Metrics
    /// Number of items that were forcibly recovered from the Scavenge Queues to make room for
    /// something more important
    uint16_t ScavengedCount() const { return _scavengedCount; }

    /// Display the metrics via Trace output for the Pool.
    ///
    void DisplayMetrics( const char* title = nullptr ) const override
    {
        using namespace HamJet::RTE::Diagnostics;
        if ( title != nullptr )
        {
            Trace::WriteLine( "%s", title );
        }
        Trace::WriteLine( "Storage Size=%u", this->Capacity() * sizeof( BufferT ) );
        Trace::WriteLine( "Free=%u", this->Count() );
        Trace::WriteLine( "Claimed=%u", this->ClaimedCount() );
        Trace::WriteLine( "Max Claimed=%u", this->MaxClaimedCount() );
        Trace::WriteLine( "Rejected=%d", this->RejectedClaimCount() );
        Trace::WriteLine( "Scavenged=%d", this->ScavengedCount() );
        Trace::WriteLine( "" );
    }

private:
    /// Attempt to scavenge a Buffer off one of the scavenge queues.
    /// Scavenging will be successful if the identifier is a higher priority than
    /// the tail (lowest priority frame) of any of the scavenge queues, and where
    /// the tail can be scavenged easily (only 1 reference).
    ///
    /// A potential improvement would be to further search on
    /// all the scavenge queues to see if all references to that Buffer can be found.
    /// If they can then the Buffer can be removed from all the queues and used for
    /// the latest claim, otherwise another scavenge candidate will be sought.
    ///
    /// Note that this has the potential to cause a multi-frame PDU to unexpectedly fail
    /// if a higher priority frame from another queue comes along and scavenges one of its frame buffers.
    /// Therefore there's no guarantee that a multi-frame PDU will be sent correctly even if you are
    /// careful to manage the queue when sending it, if it's a scavenge-able queue another sender
    /// on another port can still interfere.
    ///
    /// @param  ranking Used to decide whether to scavenge from a queue. If the tail of any
    ///                 of the scavenge queues is higher or equally ranked to the incoming data
    ///                 this function will scavenge it. Normally the CAN identifier.
    /// @return True if a CANFrameBuffer was scavenged off a scavenge queue, false if not.
    ///
    bool Scavenge(uint32_t ranking);

protected:
    HamJet::RTE::Collections::ReferenceVector<SortedBufferQueue<BufferT>, ScavengeQueueCapacity> _scavengeQueues;

    // Metrics
    /// Number of items that were forcibly recovered from the Scavenge Queues to make room for
    /// something more important
    uint16_t _scavengedCount;

    // Give Unit Test classes free access
    friend class ::TestScavengingBufferPool;
};


/// Implementations:
/// (Not in a .cpp because template)

template<class BufferT, uint32_t BufferPoolCapacity, uint32_t ScavengeQueueCapacity>
void ScavengingBufferPool<BufferT, BufferPoolCapacity, ScavengeQueueCapacity>::AddScavengeQueue(SortedBufferQueue<BufferT>& scavengeQueue)
{
    // Will trace assert if the scavenge queue capacity isn't sufficient
    _scavengeQueues.Add( scavengeQueue );
}

template<class BufferT, uint32_t BufferPoolCapacity, uint32_t ScavengeQueueCapacity>
BufferT* ScavengingBufferPool<BufferT, BufferPoolCapacity, ScavengeQueueCapacity>::Claim(uint32_t ranking)
{
    BufferT* pbuffer = BaseT::Claim();

    // If it failed try to scavenge...
    if ( pbuffer == nullptr )
    {
        // Lock execution to this thread so that our Scavenged Buffer can't be
        // stolen out from under us.
        // NOTE that this relies on a Lock in BufferPool::Claim() as well.
        // If it seems that the cost of locking (which disables interrupts in embedded
        // code) is too high, then we should decide if locking is really necessary for
        // this function...
        HamJet::RTE::Threading::AutoLock lock;

        if ( Scavenge( ranking ) )
        {
            pbuffer = BaseT::Claim();

            // Correct the count from the original failed Claim()
            // If this one failed too (which it SHOULDN'T - due to the AutoLock) we only
            // want to count it as ONE failed Claim()
            this->_rejectedClaimCount -= 1;
        }
    }
    return pbuffer;
}

template<class BufferT, uint32_t BufferPoolCapacity, uint32_t ScavengeQueueCapacity>
bool ScavengingBufferPool<BufferT, BufferPoolCapacity, ScavengeQueueCapacity>::Scavenge(uint32_t ranking)
{
    SortedBufferQueue<BufferT>* pbestQueue = nullptr;
    // Lowest priority is the highest number so start from 0
    uint32_t lowestPriority = 0;

    // Have a rummage around the scavenge queues and find the lowest priority Tail...
    for ( auto& iterator : _scavengeQueues )
    {
        SortedBufferQueue<BufferT>& currentQueue = iterator.Item();
        BufferT* pscavengeBuffer = currentQueue.PeekTail();

        // The tail of this queue is a valid candidate only when there are
        // not more than one references to it otherwise we'll be messing up multiple queues.
        if ( (pscavengeBuffer != nullptr) &&
             (pscavengeBuffer->ReferenceCount() <= 1) &&
             (pscavengeBuffer->SortValue() > lowestPriority) )
        {
            // This Queue is now the best one to scavenge from (has the lowest priority Tail)
            lowestPriority = pscavengeBuffer->SortValue();
            pbestQueue = &currentQueue;
        }
    }

    // We should scavenge when the lowest priority is lower than the new one,
    // or in the case where it is equal as the new one is newer
    if ( (pbestQueue != nullptr) && (lowestPriority >= ranking) )
    {
        // Tell the queue to Un-queue its Tail - this will also release the claim on it...
        (void)pbestQueue->Unqueue();
        // Update metrics
        this->_scavengedCount++;
        // Success!
        return true;
    }
    // Failed to scavenge...
    return false;
}

/// Recover claimed Buffers that are no longer used.
template<class BufferT, uint32_t BufferPoolCapacity, uint32_t ScavengeQueueCapacity>
void ScavengingBufferPool<BufferT, BufferPoolCapacity, ScavengeQueueCapacity>::RecoverStaleBuffers()
{
    // Go through the scavenge queues to find Buffers that are too old and
    // release them back to the Pool
    for ( auto& iterator : _scavengeQueues )
    {
        // This auto-magically releases the claims on the buffers and so
        // sends them back to the Pool...
        iterator.Item().RemoveOldBuffers( MaximumBufferAgeInMilliSeconds );
    }
}

}
// namespace HamJet::RTE::Collections
