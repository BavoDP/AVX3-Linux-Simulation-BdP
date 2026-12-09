///
/// This provides a base for buffer pool objects.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Collections/Queue.h"
#include "HamRTime/Collections/BufferQueue.h"


// Defines & Macros

// Types

// Forward-declare the Unit Test classes so we can be friends :-)
// Need to forward-declare as they are not in this namespace.
class TestBufferPool;
class TestScavengingBufferPool;
class TestBusBridge;
class TestBusPort;
class TestGuardedBusPort;


namespace HamJet::RTE::Collections
{
/// Base for Pools of Buffer objects of type 'BufferT'.
/// Don't use this directly - use BufferPool<T> and BufferPoolN<T,N> instead.
///
template<class BufferT>
class BaseBufferPoolT
{
public:
    /// Attempt to claim a single buffer from the buffer pool. This function
    /// automatically makes the initial claim on the buffer.
    ///
    /// @return  A pointer to a claimed buffer from the pool if there is one
    ///         available, otherwise nullptr.
    ///
    BufferT* Claim()
    {
        // Lock execution to this thread
        // NOTE that this is actually so that ScavengingBufferPool::Claim(uint32_t) can work
        // properly. If it seems that the cost of locking (which disables interrupts in embedded
        // code) is too high, then we should revisit that function and decide if locking is
        // really necessary...
        HamJet::RTE::Threading::AutoLock lock;

        BufferT* pclaimed = nullptr;
        if (_pfreeBuffers != nullptr && _pfreeBuffers->Dequeue(pclaimed))
        {
            pclaimed->InitialClaim(&_reclaimer);
            UpdateMaximum();
        }
        else
        {
            _rejectedClaimCount += 1;
        }
        return pclaimed;
    }

    /// The number of items currently in the Pool - i.e. the number of buffers
    /// that are free and available.
    uint32_t Count() const { return _pfreeBuffers == nullptr ? 0 : _pfreeBuffers->Count(); }

    /// The total number of items the Pool contains - i.e. the MAXIMUM number
    /// of buffers that can be claimed.
    uint32_t Capacity() const { return _Capacity; }

    // Metrics
    /// The number of items currently allocated from the Pool.
    uint32_t ClaimedCount() const { return Capacity() - Count(); }
    /// The worst-case seen-so-far number of items allocated from the Pool.
    uint32_t MaxClaimedCount() const { return _maxClaimedCount; }
    /// Reset the worst-case seen-so-far maximum to allow one-offs to be detected.
    void ResetMaxClaimedCount() { _maxClaimedCount = 0; }
    /// The number of attempts to allocate an item that were refused.
    uint16_t RejectedClaimCount() const { return _rejectedClaimCount; }

    /// Display the metrics via Trace output for the Pool.
    ///
    virtual void DisplayMetrics(const char* title = nullptr) const
    {
        using namespace HamJet::RTE::Diagnostics;
        if (title != nullptr)
        {
            Trace::WriteLine("%s", title);
        }
        Trace::WriteLine("Storage Size=%u", Capacity() * sizeof(BufferT));
        Trace::WriteLine("Free=%u", Count());
        Trace::WriteLine("Claimed=%u", ClaimedCount());
        Trace::WriteLine("Max Claimed=%u", MaxClaimedCount());
        Trace::WriteLine("Rejected=%d", RejectedClaimCount());
        Trace::WriteLine("");
    }

protected:
    /// The 'return home' Functor provided to buffers upon their release out
    /// into the big wide world.
    HamJet::RTE::Patterns::Functor<BaseBufferPoolT, void, Buffer&> _reclaimer;

    /// Return a buffer to the pool. Called by the buffer itself once all
    /// claims have been released.
    void Reclaim(Buffer& buffer)
    {
        // For this to be called, a claim must have succeeded - so
        // _pfreeBuffers CANNOT be nullptr...
        if (!_pfreeBuffers->Enqueue(static_cast<BufferT*>(&buffer)))
        {
            // Free buffer queue is full! This should never happen as the free
            // buffer queue matches the pool capacity, and the 'return home'
            // design guarantees a buffer cannot be reclaimed twice.
            // An assert would be useful, but we're in a Header file!!!
            // Does that rule still apply???
        }
    }

    /// Check the current level of the Pool and record if it is the lowest it's
    /// ever been (highest claimed = lowest 'free' level)
    void UpdateMaximum()
    {
        uint32_t claimed = ClaimedCount();
        if (claimed > _maxClaimedCount)
        {
            _maxClaimedCount = claimed;
        }
    }


    // Constructors - protected as they should only be called by Derived
    // classes

    /// Explicitly delete the default constructor - thou shall not pass
    BaseBufferPoolT() = delete;
    /// And the copy constructor for good measure
    BaseBufferPoolT( const BaseBufferPoolT& other ) = delete;

    /// Create a new Pool of Buffers and allocate the storage at run-time
    ///
    explicit BaseBufferPoolT(uint32_t capacity) :
        _reclaimer(this, &BaseBufferPoolT<BufferT>::Reclaim),
        _maxClaimedCount(0),
        _rejectedClaimCount(0),
        _Capacity(capacity)
    {
        // These are some of the unavoidable uses of 'new' that we can't
        // eliminate. It is the price of having variable-sized BufferPools.
        _pitems = new BufferT[capacity];
        _pfreeBuffers = new Queue<BufferT*>(capacity);
        // PENDING:(WLF:-CSR-:) We should _DEBUG_ASSERT_ on these calls to 'new'
        // returning 'nullptr' - BUT we're in a Header file ('cos Template) so
        // can't #include "Debug.h"!!!
        InitialiseFreeBuffers();
    }

    /// Create a new Pool of Buffers with storage allocated elsewhere (possibly
    /// 'static')
    ///
    BaseBufferPoolT(BufferT* pitems, BaseQueueT<BufferT*>* pfreeBuffers, uint32_t capacity) :
        _reclaimer(this, &BaseBufferPoolT<BufferT>::Reclaim),
        _maxClaimedCount(0),
        _rejectedClaimCount(0),
        _Capacity(capacity),
        _pitems(pitems),
        _pfreeBuffers( pfreeBuffers )
    {
        // Let the inheritor (who allocated the storage) call InitialiseFreeBuffers
        // This lets the memory pointed to by pfreeBuffers get initialised first!
    }


    // Metrics
    /// All-time High-tide mark of items claimed from the Pool (essentially the low-tide mark of
    /// the Pool)
    uint32_t _maxClaimedCount;
    /// Number of times a Claim() was rejected 'cos the Pool was empty
    uint16_t _rejectedClaimCount;


protected:
    void InitialiseFreeBuffers()
    {
        if ( _pfreeBuffers != nullptr )
        {
            _pfreeBuffers->Clear();
            // If we haven't got the storage - leave '_pfreeBuffers' EMPTY!
            if ( _pitems != nullptr )
            {
                for ( uint32_t i = 0; i < _Capacity; i++ )
                {
                    _pfreeBuffers->Enqueue( &_pitems[i] );
                }
            }
        }
    }

private:
    // Pool data
    const uint32_t _Capacity;
    BufferT* _pitems;
    BaseQueueT<BufferT*>* _pfreeBuffers;

    // Give Unit Test classes free access...
    friend class ::TestBufferPool;
    friend class ::TestScavengingBufferPool;
    friend class ::TestBusBridge;
    friend class ::TestBusPort;
    friend class ::TestGuardedBusPort;
};


/// A Pool of Buffers where instances can have varying capacities.
///
/// BufferT is the type of the Buffers in the Pool. The capacity is set at
/// creation time.
///
template<class BufferT>
class BufferPool : public BaseBufferPoolT<BufferT>
{
public:
    /// Create a new Buffer Pool that can hold 'capacity' items, with item
    /// storage allocated by the base class from the Heap.
    explicit BufferPool(uint32_t capacity) :
        BaseBufferPoolT<BufferT>(capacity)
    {}
};

/// A Pool of Buffers where all instances have the same capacity.
///
/// BufferT is the type of the Buffers in the Pool. The capacity is set at
/// compilation time.
/// NOTE that the allocating Queue is still created from the Heap.
///
template<class BufferT, uint32_t CapacityN>
class BufferPoolN : public BaseBufferPoolT<BufferT>
{
public:
    /// Create a new BufferPool that can hold 'CapacityN' items, with item
    /// storage allocated by THIS class.
    BufferPoolN()
        : BaseBufferPoolT<BufferT>(_items, &_freeBuffers, CapacityN)
    {
        Reset();
    }

    void Reset()
    {
        // Call this ourselves now that _freeBuffers has been constructed
        BaseBufferPoolT<BufferT>::InitialiseFreeBuffers();
    }

private:
    BufferT _items[CapacityN];
    QueueN<BufferT*, CapacityN> _freeBuffers;
};

// A partial specialisation for the empty case.
// Allows the use of "zero sized" Buffer Pools with otherwise generic code,
// as a memory optimisation where that code is not going to actually be used.
template<class BufferT>
class BufferPoolN<BufferT, 0> : public BaseBufferPoolT<BufferT>
{
public:
    /// Create a new BufferPool that can hold 'CapacityN' items, with item
    /// storage allocated by THIS class.
    BufferPoolN()
        : BaseBufferPoolT<BufferT>( nullptr, nullptr, 0 )
    {}
};


// Global data

// Macros

// Functions

}
// namespace HamJet::RTE::Collections
