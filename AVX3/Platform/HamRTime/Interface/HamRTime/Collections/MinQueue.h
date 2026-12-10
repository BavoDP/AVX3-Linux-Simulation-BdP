/// A minimal, single-writer/single-reader circular queue.
/// Thread-safe in it's intended use of single-writer/single-reader.
///
/// Designed to interface between an ISR and a bottom half handler.
/// NOTE that this is NOT for use with multiple readers or writers! In that
/// use-case this class is NOT thread-safe. If you need that functionality you
/// should be using some other Queue implementation - NOT THIS ONE!!!
///
#pragma once

// Includes
#include <stdint.h>
#include <cstddef>
#include <cstring>

#include "HamRTime/Monitor/ConcurrentTrap.h"
#include "HamRTime/Diagnostics/Debug.h"


// Defines

// Types

// Forward-declare the Unit Test classes so we can be friends :-)
// Need to forward-declare as they are not in this namespace.
class TestMinQueue;

namespace HamJet::RTE::Collections
{
    template<typename T> class MinQueueIterator;

    /// Base version of MinQueue.
    /// Does not own its storage, must be given a pointer and length to work with by a derived class.
    /// Write to the Head, Read from the Tail.
    /// See 'MinQueue' for usage instructions.
    ///
    template<typename T>
    class BaseMinQueue
    {
    public:
        using iterator = MinQueueIterator<T>;
        using difference_type = ptrdiff_t;
        using size_type = size_t;
        using value_type = T;
        using pointer = T*;
        using reference = T&;

        // Not copyable, we can't have two MinQueues working on the same storage, so we can't copy without using heap memory.
        BaseMinQueue( const BaseMinQueue& other ) = delete;
        BaseMinQueue& operator =( const BaseMinQueue& other ) = delete;

        // PENDING: we could move. Note that moving from a MinQueue would render the original MinQueue unusable.
        // The original MinQueue will still need to exist to ensure the lifetime of the storage, but it would no longer be able to
        // access its own storage. This would have the effect of making it possible to enforce the single-user constraint.
        BaseMinQueue( BaseMinQueue&& other ) = delete;
        BaseMinQueue& operator=( BaseMinQueue&& other ) = delete;

        /// Points to the next item that can be added.
        T* Head() { return _pitems + _head; }
        const T* Head() const { return _pitems + _head; }

        /// Points to the next item to be removed.
        T* Tail() { return _pitems + Next( _tail ); }
        const T* Tail() const { return _pitems + Next( _tail ); }

        /// Return true if the queue is full
        ///
        bool IsFull() const { return _head == _tail; }

        /// Return true if the queue is empty
        ///
        bool IsEmpty() const { return Next( _tail ) == _head; }

        /// Enqueue the just written Head() item and makes it available to the
        /// reader
        ///
        void Enqueue() { Monitor::ConcurrentTrap trap( _writeTrap ); _head = Next( _head ); }

        /// Dequeue the just used Tail() item
        ///
        void Dequeue() { Monitor::ConcurrentTrap trap( _readTrap ); _tail = Next( _tail ); }

        /// Get the number of items currently in the queue
        ///
        uint32_t Count() const
        {
            uint32_t headcopy = _head;
            return ( ( headcopy <= _tail ) ? ( _Limit - _tail + headcopy ) : ( headcopy - _tail - 1 ) );
        }

        /// Get the maximum number of items the queue can hold
        ///
        uint32_t Capacity() const { return _Limit; }

        /// Get the amount of space available
        ///
        uint32_t Available() const { return this->Capacity() - this->Count(); }

        /// Reset this MinQueue back to the original state.
        /// NOT THREAD SAFE!!!  Used for the Unit Tests.
        ///
        void Reset() { _head = 0; _tail = _Limit; }

        /// Artificially set the head to the specified index. Useful for
        /// queues that are filled in by other means (such as DMA).
        ///
        void AdvanceTo( uint32_t head )
        {
            _DEBUG_ASSERT_( head <= _Limit );
            if ( head <= _Limit )
            {
                _head = head;
            }
        }

        /// Iterator implementation
        /// Iterates from the tail (oldest item) to the head (newest item)
        iterator begin() { return iterator( *this, this->Next( this->_tail ) ); }
        iterator end() { return iterator( *this, this->_head ); }

        /// Bulk-Add of up to 'count' items from pdata to the queue.
        /// Passing 'nullptr' for 'pdata' will result in the queue Head being
        /// artificially advanced without the queue contents being changed. This is
        /// useful when the queue is filled by something else - such as DMA.
        ///
        /// Return number of items added.
        uint32_t Add( const T* pdata, uint32_t count )
        {
            return Add( ( uint8_t* )( _pitems ), pdata, count, sizeof( T ) );
        }

        /// Bulk Read-Out of up to 'count' items from the queue to pdata.
        /// Passing 'nullptr' for 'pdata' will result in the queue Tail being
        /// artificially advanced without the queue contents being read out. This
        /// is useful when the queue is emptied by something else - such as DMA.
        ///
        /// Return number of items read out.
        uint32_t Remove( T* pdata, uint32_t count )
        {
            return Remove( ( uint8_t* )( _pitems ), pdata, count, sizeof( T ) );
        }

        friend class MinQueueIterator<T>;

    protected:
        BaseMinQueue( T* pitems, uint32_t n ) :
            _head( 0 ),
            _tail( n - 1 ),
            _Limit( n - 1 ),
            _writeTrap( 0 ),
            _readTrap( 0 ),
            _pitems( pitems )
        {}

    private:
        /// Get the index of the next item after 'index'.
        /// Used to do auto-magic index wrapping.
        uint32_t Next( uint32_t index ) const { return ( index == _Limit ) ? 0 : ( index + 1 ); }

        /// Bulk-Add of up to 'count' items (each being 'size' big) from pdata to
        /// the queue.
        /// Passing 'nullptr' for 'pdata' will result in the queue Head being
        /// artificially advanced without the queue contents being changed. This is
        /// useful when the queue is filled by something else - such as DMA.
        ///
        /// Return number of items added.
        uint32_t Add( uint8_t* pitems, const void* pdata, uint32_t count, uint32_t size )
        {
            HamJet::RTE::Monitor::ConcurrentTrap trap( _writeTrap );

            const uint8_t* p = ( const uint8_t* )pdata;
            uint32_t head = _head;
            uint32_t tail = _tail;
            uint32_t attempted = count;

            if ( count != 0 && head > tail )
            {
                // Write from the head towards the end of the buffer
                uint32_t available = _Limit + 1 - head;

                if ( available > count )
                {
                    available = count;
                }

                if ( p != nullptr )
                {
                    memcpy( pitems + size * head, ( void* )p, available * size );
                    p += available * size;
                }
                head += available;
                if ( head > _Limit )
                {
                    head = 0;
                }
                count -= available;
            }

            if ( count != 0 && head < tail )
            {
                // Write from the head towards the tail
                uint32_t available = tail - head;

                if ( available > count )
                {
                    available = count;
                }

                if ( p != nullptr )
                {
                    memcpy( pitems + size * head, ( void* )p, available * size );
                }
                head += available;
                count -= available;
            }
            // Commit at the end to stay thread safe
            _head = head;

            // Return the amount we actually added ('count' contains the number remaining)
            return attempted - count;
        }

        /// Bulk Read-Out of up to 'count' items (each being 'size' big) from the
        /// queue to pdata.
        /// Passing 'nullptr' for 'pdata' will result in the queue Tail being
        /// artificially advanced without the queue contents being read out. This
        /// is useful when the queue is emptied by something else - such as DMA.
        ///
        /// Return number of items read out.
        uint32_t Remove( uint8_t* pitems, void* pdata, uint32_t count, uint32_t size )
        {
            HamJet::RTE::Monitor::ConcurrentTrap trap( _readTrap );

            uint8_t* p = ( uint8_t* )pdata;
            uint32_t head = _head;
            uint32_t tail = _tail;
            uint32_t requested = count;

            if ( count != 0 && Next( tail ) > head )
            {
                // Read from the tail towards the end of the buffer
                uint32_t available = _Limit - tail;

                if ( available > count )
                {
                    available = count;
                }

                if ( p != nullptr )
                {
                    memcpy( p, pitems + size * Next( tail ), available * size );
                    p += available * size;
                }
                tail += available;
                if ( tail > _Limit )
                {
                    tail = 0;
                }
                count -= available;
            }

            if ( count != 0 && Next( tail ) < head )
            {
                // Read from the tail towards the head
                uint32_t available = head - Next( tail );

                if ( available > count )
                {
                    available = count;
                }

                if ( p != nullptr )
                {
                    memcpy( p, pitems + size * Next( tail ), available * size );
                }
                tail = Next( tail ) + available - 1;
                count -= available;
            }

            // Commit at the end to stay thread safe
            _tail = tail;

            // Return the amount we actually removed ('count' contains the number remaining)
            return requested - count;
        }

        uint32_t _head;
        uint32_t _tail;
        const uint32_t _Limit;

        // Use Concurrency Traps to ensure single-writer/single-reader
        uint8_t _writeTrap;
        uint8_t _readTrap;

        T* _pitems;
    };


    /// A minimal, single-writer/single-reader circular queue, specialised for a particular type and queue depth.
    /// Thread-safe in it's intended use of single-writer/single-reader.
    ///
    /// Fixing the queue size has an advantage over variable-sized in that the item storage is static and therefore visible at compile-time
    ///  - so a failure to get storage space will cause failure to build. The disadvantage is that the depth cannot be customized for the
    /// particular instance - ALL users get the same size and therefore memory usage.
    ///
    /// A reference may be passed to the (ONLY ONE) user of a BaseMinQueue so that the user does not need to know the fixed size.
    /// PENDING: Using move semantics would allow enforcement of this within the language.
    ///
    /// NOTE that this is only thread safe if there is only 1 execution context (thread or ISR) reading, and another 1 (and 1 only) writing.
    /// E.g. ISR does the writing, single thread does the reading.
    /// As a side effect of being thread safe, the queue actually requires N+1 items worth of storage.
    ///
    /// To add an item to the queue,
    /// <ul>
    ///  <li>  Check that the queue has space using IsFull().
    ///  <li>  Get a pointer to the next free space using Head().
    ///  <li>  Write to the pointer.
    ///  <li>  Finish the write and advance the queue by calling Enqueue().
    /// </ul>
    /// To remove an item from the queue,
    /// <ul>
    ///  <li> Check that there is data in the queue using !IsEmpty().
    ///  <li> Get a pointer to the next item in the queue using Tail().
    ///  <li> Read from the pointer.
    ///  <li> Move on to the next item by calling Dequeue().
    /// </ul>
    ///
    /// PENDING - Pop and Push convenience functions would be a useful addition
    ///
    template<typename T, int N>
    class MinQueue : public BaseMinQueue<T>
    {
    public:
        // A MinQueue of 0 will still require some size, but will act as if it's zero-capacity
        MinQueue() : BaseMinQueue<T>( ( N > 0 ) ? _items : nullptr, N+1 ) {}

    private:
        T _items[N+1];
    };

    /// A version of MinQueue for byte-sized data.
    ///
    template<int N>
    using ByteMinQueue = MinQueue<uint8_t, N>;

    /// Iterator for BaseMinQueue<T>
    /// This is needed rather than just using a pointer to handle
    /// wrapping back to the start correctly
    ///
    template<typename T>
    class MinQueueIterator
    {
    public:
        MinQueueIterator( BaseMinQueue<T>& queue, uint32_t index )
            : _queue( queue ), _index( index )
        {}

        bool operator==( const MinQueueIterator<T>& other )
        {
            return ( &_queue == ( &other._queue ) ) && ( _index == other._index );
        }

        bool operator!=( const MinQueueIterator<T>& other )
        {
            return !( *this == other );
        }

        // Prefix
        MinQueueIterator& operator++()
        {
            _index = ( &_queue )->Next( _index );
            return *this;
        }

        // Postfix
        MinQueueIterator operator++( int32_t dummy )
        {
            ( void )dummy;
            MinQueueIterator<T> clone( *this );
            _index == _queue.Next( _index );
            return clone;
        }

        T& operator*() { return _queue._pitems[_index]; }

    private:
        BaseMinQueue<T>& _queue;
        uint32_t _index;
    };
}
