/// A queue of pointers to Buffers utilising a MinQueue for the smallest possible memory footprint.
/// The Buffer Queue has an option to allow setting of an Event when
/// something is attempted to be added to the Queue.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/ISettable.h"
#include "HamRTime/Collections/MinQueue.h"
#include "HamRTime/Collections/Buffer.h"


// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Collections
{

    /// An abstract queue of pointers to objects of type BufferT (derived from Buffer)
    ///
    template<class BufferT>
    class MinBufferQueue
    {
    public:
        /// Just initialise the metrics to zero
        ///
        MinBufferQueue() :
            _maxQueuedCount( 0 ),
            _rejectedEnqueueCount( 0 )
        {}

        /// Enqueue a single buffer of type BufferT onto the queue.
        /// The BufferT object will have it's reference count incremented.
        ///
        /// @param buffer  The buffer to add to this queue.
        ///
        virtual bool Enqueue( BufferT& buffer ) = 0;

        /// Dequeue a single buffer of type BufferT from this queue.
        /// If desired, the BufferT object will have it's reference count decremented.
        /// However the normal expected operation is for the caller to decrement the
        /// reference count once it has finished with the object.
        ///
        /// @param releaseClaim Whether or not to decrement the object's reference
        ///                     count auto-magically (defaults to 'false').
        ///
        /// @return A pointer to the dequeued buffer. If a buffer cannot be
        ///         dequeued 'nullptr' will be returned.
        ///
        virtual BufferT* Dequeue( bool releaseClaim = false ) = 0;

        /// Get the number of buffers currently in the buffer queue.
        ///
        virtual uint32_t Count() const = 0;

        /// Get the maximum capacity of the buffer queue.
        ///
        virtual uint32_t Capacity() const = 0;

        // Metrics
        /// All-time High-tide mark of items in the queue
        uint32_t MaxQueuedCount() const { return _maxQueuedCount; }
        /// Number of times an Enqueue() was rejected 'cos the queue was full
        uint16_t RejectedQueueCount() const { return _rejectedEnqueueCount; }

    protected:
        // Metrics
        /// All-time High-tide mark of items in the queue
        uint32_t _maxQueuedCount;
        /// Number of times an Enqueue() was rejected 'cos the queue was full
        uint16_t _rejectedEnqueueCount;
    };

    /// A queue of pointers to objects of type BufferT (derived from Buffer) with a consteval capacity.
    ///
    template<class BufferT, uint32_t N>
    class MinBufferQueueN : public MinBufferQueue<BufferT>
    {
    public:
        explicit MinBufferQueueN( HamJet::RTE::Blocking::ISettable* penqueueEvent ) :
            _penqueueEvent( penqueueEvent )
        {
        }

        /// @see MinBufferQueue::Enqueue
        /// Sets the notifying Event if one has been assigned.
        ///
        bool Enqueue( BufferT& buffer ) override
        {
            bool success = false;

            if ( !_queue.IsFull() )
            {
                // -:BQUSERCLAIM:- Search on this text to find all matching un-claims...
                buffer.RegisterClaim();
                *( _queue.Head() ) = &buffer;
                _queue.Enqueue();
                // Update High-tide mark
                if ( _queue.Count() > MinBufferQueue<BufferT>::_maxQueuedCount )
                {
                    MinBufferQueue<BufferT>::_maxQueuedCount = _queue.Count();
                }
                success = true;
            }
            else
            {
                MinBufferQueue<BufferT>::_rejectedEnqueueCount++;
            }

            HamJet::RTE::Blocking::ISettable::SafeSet( _penqueueEvent );
            return success;
        }

        /// @see MinBufferQueue::Dequeue
        ///
        BufferT* Dequeue( bool releaseClaim = false )
        {
            BufferT* pbuffer = nullptr;

            if ( !_queue.IsEmpty() )
            {
                pbuffer = static_cast<BufferT*>( *( _queue.Tail() ) );
                _queue.Dequeue();
                if ( releaseClaim )
                {
                    // -:BQUSERCLAIM:- Release the claim made at Enqueue()...
                    // -:SBQUSERCLAIM:- Release the claim made at Enqueue()/Requeue()...
                    pbuffer->ReleaseClaim();
                }
            }
            return pbuffer;
        }

        /// @see MinBufferQueue::Count
        ///
        uint32_t Count() const override { return _queue.Count(); }

        /// @see MinBufferQueue::Capacity
        ///
        uint32_t Capacity() const override { return _queue.Capacity(); }

    protected:
        // MinQueue needs one extra to deliver the promised Capacity
        MinQueue<Buffer*, N + 1> _queue;
        HamJet::RTE::Blocking::ISettable* _penqueueEvent;
    };
}
}
}
