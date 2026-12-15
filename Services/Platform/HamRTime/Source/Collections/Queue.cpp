/// A type-safe thread-safe queue.
///
/// NOTE that the current implementation is optimised for POD (Plain Old Data -
/// Google it) types that can be easily copied with the '=' assignment operator.
/// This may cause code bloat if used a lot with many different types of class
/// and struct types. They may be more suited to the RootQueue implementation
/// that uses memcpy() to enqueue and dequeue items. If so, create another
/// variant of BaseQueueT<T> that uses RootQueue Enqueue/Dequeue/Peek.
///

// Includes
#include <stdint.h>
#include <cstring>

#include "HamRTime/Collections/Queue.h"
#include "HamRTime/Threading/AutoLock.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Threading;


// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Collections
{
    // External data

    // Local data

    // Constant data

    // Global data

    // Macros

    // External Functions

    // Local Functions

    RootQueue::RootQueue(uint32_t capacity, uint32_t itemSize)
        : _head(0), _tail(0), _count(0),
        _Capacity(capacity), _ItemSize(itemSize)
    {
        _DEBUG_ASSERT_(itemSize != 0);
        _pitems = new uint8_t[capacity * _ItemSize];
        _TRACE_ASSERT_(_pitems != nullptr);
    }

    RootQueue::RootQueue(uint8_t* pitems, uint32_t capacity, uint32_t itemSize)
        : _head(0), _tail(0), _count(0),
        _Capacity(capacity), _ItemSize(itemSize), _pitems(pitems)
    {
        _DEBUG_ASSERT_(itemSize != 0);
        _TRACE_ASSERT_(_pitems != nullptr);
    }


    bool RootQueue::Unqueue()
    {
        AutoLock lock;

        if (!IsEmpty())
        {
            _tail = Next(_tail);
            _count--;

            return true;
        }
        return false;
    }

    void RootQueue::Clear()
    {
        AutoLock lock;

        _tail = _head;
        _count = 0;
    }


    //PENDING:(WLF:) These are not currently usd by the BaseQueueT<T> implementation.
    // I could leave them here as they do no harm, but I am commenting them out
    // to indicate that they are not used - but may be required in the future...
    //
    //bool RootQueue::Enqueue(const void* pitem)
    //{
    //    AutoLock lock;

    //    if (!IsFull())
    //    {
    //        memcpy(_pitems + (_itemSize * _tail), pitem, _itemSize);
    //        _tail = Next(_tail);
    //        _count++;

    //        return true;
    //    }
    //    return false;
    //}

    //bool RootQueue::Dequeue(void* pitem)
    //{
    //    AutoLock lock;

    //    if (!IsEmpty())
    //    {
    //        memcpy(pitem, _pitems + (_itemSize * _head), _itemSize);
    //        _head = Next(_head);
    //        _count--;

    //        return true;
    //    }
    //    return false;
    //}

    //bool RootQueue::Peek(void* pitem)
    //{
    //    AutoLock lock;

    //    if (!IsEmpty())
    //    {
    //        memcpy(pitem, _pitems + (_itemSize * _head), _itemSize);

    //        return true;
    //    }

    //    return false;
    //}

}
}
}
