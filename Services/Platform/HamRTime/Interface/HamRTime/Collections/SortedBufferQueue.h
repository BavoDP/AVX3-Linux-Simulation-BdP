/// A queue of sortable and perishable Buffers sorted by ranking (lowest rank
/// first).
///
/// Ranking (Sort Value) is based on CAN Identifier. A higher CAN Identifier
/// has a lower priority on the bus, and is therefore queued towards the TAIL
/// of the queue.
/// Lower rank = Lower CAN Identifier = Higher CAN Priority = HEAD of queue
/// Higher rank = Higher CAN Identifier = Lower CAN Priority = TAIL of queue
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Collections/BufferQueue.h"
#include "HamRTime/Threading/AutoLock.h"
#include "HamRTime/Timing/SystemTick.h"


// Types
namespace HamJet {
namespace RTE {
namespace Collections
{
/// A queue of sortable and perishable Buffers sorted by ranking (lowest rank
/// first).
///
/// To be Sortable, SortableBufferT must implement:
/// /// The value which to sort the Buffers by. The higher the value the higher it is sorted in the Queue.
/// uint32_t SortValue();
/// /// Function returing the last update time.
/// uint32_t LastUpdate();
///
/// Ranking (Sort Value) is based on CAN Identifier. A higher CAN Identifier
/// has a lower priority on the bus, and is therefore queued towards the TAIL
/// of the queue.
/// Lower rank = Lower CAN Identifier = Higher CAN Priority = HEAD of queue
/// Higher rank = Higher CAN Identifier = Lower CAN Priority = TAIL of queue
///
template<class SortableBufferT>
class SortedBufferQueue : public HamJet::RTE::Collections::BufferQueue<SortableBufferT>
{
public:
    /// Create a new 'Sorted' Buffer Queue for BufferT* objects with the
    /// default capacity and no 'Enqueue' event.
    ///
    SortedBufferQueue()
        : BufferQueue<SortableBufferT>(),
        _discardedCount(0)
    { }

    /// Create a new 'Sorted' Buffer Queue for BufferT* objects with the
    /// specified capacity that sets the notifying Event on any call to
    /// 'Enqueue()'.
    ///
    SortedBufferQueue(uint32_t capacity, HamJet::RTE::Blocking::ISettable* pnotifyEvent =nullptr)
        : BufferQueue<SortableBufferT>(capacity, pnotifyEvent),
        _discardedCount(0)
    { }

    /// @see BufferQueue::Enqueue
    ///
    /// Will be enqueued in order of ranking, with the LOWEST ranking Buffer at
    /// the head.
    /// The SortableBufferT object will have it's reference count incremented.
    /// If a Buffer has the same ranking as another Buffer, it will be added
    /// AFTER it so that the queue is like a FIFO with stratified layers of
    /// priority
    ///
    /// @param  buffer   The buffer to enqueue
    ///
    /// @return True if there was room in the queue for the buffer, False otherwise.
    ///
    bool Enqueue(SortableBufferT& buffer) override;

    /// Will be enqueued in order of ranking, with the LOWEST ranking buffer at
    /// the head.
    /// The SortableBufferT object will have it's reference count incremented.
    /// Requeue differs from Enqueue in that if a Buffer has the same ranking
    /// as another Buffer, it will be added BEFORE it. This means that the
    /// requeued Buffer will be the closest Buffer to the head of the queue out
    /// of all the Buffers with the same ranking, rather than the closest to
    /// the tail (i.e. the newest will be in front of older ones).
    ///
    /// @param  buffer  The buffer to requeue
    ///
    /// @return True if there was room in the queue for the buffer, False otherwise.
    ///
    bool Requeue(SortableBufferT& buffer);

    /// Cut the tail off the queue and return it. Used for scavenging.
    /// The SortableBufferT object will have it's reference count decremented.
    ///
    /// @return The removed tail of the queue
    ///
    SortableBufferT* Unqueue();

    /// Removes buffers from the queue if their age exceeds the maximum.
    /// The SortableBufferT objects will have their reference counts decremented.
    ///
    /// @param maximumAge   The maximum age in ticks
    ///
    void RemoveOldBuffers(uint32_t maximumAge);

    // Metrics
    /// Number of items that were pushed off the queue to make room for more important ones, or
    /// for just being too old
    uint16_t DiscardedCount() const { return _discardedCount; }

private:

    static bool IsOlderThan( SortableBufferT& buffer, uint32_t expiryAge, uint32_t now )
    {
        uint32_t tickDelta = 0;
        uint32_t lastUpdate = buffer.LastUpdate();

        if ( now < lastUpdate )
        {
            tickDelta = ( UINT32_MAX - lastUpdate ) + now;
        }
        else if ( lastUpdate < now )
        {
            tickDelta = now - lastUpdate;
        }
        else
        {
            // tickDelta is 0 by default
        }
        return ( tickDelta > expiryAge );
    }

    void RemoveNode(BufferListNode& nodeToRemove);

    // Metrics
    /// Number of items that were pushed off the queue to make room for more important ones, or
    /// for just being too old
    uint16_t _discardedCount;
};


// Implementation

template<class SortableBufferT>
bool SortedBufferQueue<SortableBufferT>::Enqueue(SortableBufferT& buffer)
{
    //WLF:-CSR-:Review...
    HamJet::RTE::Threading::AutoLock lock;

    if (this->_unusedNodes.Count() > 0)
    {
        // There is room in the queue for a new Buffer
    }
    else
    {
        // The queue is full so need to see if there is a Buffer that can be
        // removed to make room for the new one.
        // Check to see if the ranking of the tail of the queue is higher than
        // the ranking of the new Buffer.
        if ((this->PeekTail())->SortValue() >= buffer.SortValue())
        {
            // Tail of queue has the same or higher ranking than the new Buffer
            // so it can be removed. If it is the same ranking then it is older
            // than the new Buffer so should be replaced...
            BufferListNode* ptailNode = this->_usedNodes.Last();

            // RemoveNode() will release the claim for us
            RemoveNode(*ptailNode);
        }
    }
    bool success = false;
    BufferListNode* pnewNode = this->_unusedNodes.RemoveFirst();

    if (pnewNode != nullptr)
    {
        pnewNode->pItem = &buffer;
        // -:SBQUSERCLAIM:- Search on this text to find all matching un-claims...
        pnewNode->pItem->RegisterClaim();

        // Find position in queue where entry belongs based on ranking (Sort Value)
        //
        // Items with LOWER sort value are placed at the FRONT
        // Items with HIGHER sort value are placed at the REAR
        // An item with MATCHING sort value is placed AFTER the match closest to the REAR
        //
        BufferListNode* pafter = this->_usedNodes.Last();

        while ((pafter != nullptr) &&
            (((SortableBufferT*)(pafter->pItem))->SortValue() > buffer.SortValue()))
        {
            pafter = BufferLinkedList::Previous( *pafter );
        }
        this->_usedNodes.AddAfter(pafter, *pnewNode);
        // Update High-tide mark
        if (this->_usedNodes.Count() > this->_maxQueuedCount)
        {
            this->_maxQueuedCount = this->_usedNodes.Count();
        }
        success = true;
    }
    else
    {
        this->_rejectedEnqueueCount++;
    }

    HamJet::RTE::Blocking::ISettable::SafeSet(this->_penqueueEvent);
    return success;
}

template<class SortableBufferT>
bool SortedBufferQueue<SortableBufferT>::Requeue(SortableBufferT& buffer)
{
    //WLF:-CSR-:Review...
    HamJet::RTE::Threading::AutoLock lock;

    bool success = false;

    if (this->_unusedNodes.Count() > 0)
    {
        // There is room in the queue for a new Buffer
        BufferListNode* pnewNode = this->_unusedNodes.RemoveFirst();

        if (pnewNode != nullptr)
        {
            pnewNode->pItem = &buffer;
            // -:SBQUSERCLAIM:- Search on this text to find all matching un-claims...
            pnewNode->pItem->RegisterClaim();

            // Find position in queue where entry belongs based on ranking (SortValue)
            //
            // Items with LOWER sort value are placed at the FRONT
            // Items with HIGHER sort value are placed at the REAR
            // An item with MATCHING sort value is placed BEFORE the match closest to the FRONT
            //
            BufferListNode* pafter = this->_usedNodes.Last();

            while ((pafter != nullptr) &&
                (((SortableBufferT*)(pafter->pItem))->SortValue() >= buffer.SortValue()))
            {
                pafter = BufferLinkedList::Previous( *pafter );
            }
            this->_usedNodes.AddAfter(pafter, *pnewNode);
            // Update High-tide mark
            if (this->_usedNodes.Count() > this->_maxQueuedCount)
            {
                this->_maxQueuedCount = this->_usedNodes.Count();
            }
            success = true;
        }
    }
    else
    {
        this->_rejectedEnqueueCount++;
    }

    HamJet::RTE::Blocking::ISettable::SafeSet(this->_penqueueEvent);
    return success;
}

template<class SortableBufferT>
SortableBufferT* SortedBufferQueue<SortableBufferT>::Unqueue()
{
    BufferListNode* ptailNode = this->_usedNodes.Last();
    if (ptailNode == nullptr)
    {
        // No tail to remove!
        //PENDING:(WLF:) We would like to Assert here - but we're in a Header file...
        return nullptr;
    }
    else
    {
        // RemoveNode() will release the claim for us
        RemoveNode(*ptailNode);
        return static_cast<SortableBufferT*>(ptailNode->pItem);
    }
}

template<class SortableBufferT>
void SortedBufferQueue<SortableBufferT>::RemoveOldBuffers(uint32_t maximumAge)
{
    BufferListNode* pnextNode = this->_usedNodes.Last();

    // Exit loop after processing the head, for which the pPrev == nullptr
    // This is also the safest loop criteria if there's something wrong with the queue.
    // Need two pointers so that if we have to remove pnode we still know where to go next!
    //
    while (pnextNode != nullptr)
    {
        BufferListNode* pnode = pnextNode;
        pnextNode = BufferLinkedList::Previous(*pnode);
        SortableBufferT* pbuffer = (SortableBufferT*)(pnode->pItem);
        if (pbuffer != nullptr)
        {
            if ( IsOlderThan( *pbuffer, maximumAge, HamJet::RTE::Timing::SystemTick::GetTickCount() ) )
            {
                // RemoveNode() will release the claim for us
                RemoveNode(*pnode);
            }
        }
    }
}

template<class SortableBufferT>
void SortedBufferQueue<SortableBufferT>::RemoveNode(BufferListNode& nodeToRemove)
{
    this->_usedNodes.Remove(nodeToRemove);
    // -:SBQUSERCLAIM:- Release the claim made at Enqueue()/Requeue() to send the Node's
    // Buffer back to it's Pool...
    nodeToRemove.pItem->ReleaseClaim();
    // Return nodeToRemove to unused entries
    this->_unusedNodes.AddLast(nodeToRemove);
    // Update metrics - this is a count of all items either: discarded to make room for something
    // more important (by Enqueue()); Unqueued; or Removed for being too old
    this->_discardedCount++;
}

}
}
}
