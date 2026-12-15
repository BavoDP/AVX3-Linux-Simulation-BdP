/// A pool allocator for objects of type T.
/// Contains a base and a fixed-size derived class that provides embedded storage for N objects of type T.
/// Similar to Heap, except that it also supports deallocation.
///

#pragma once

#include <span>
#include <stdint.h>
#include <type_traits>
#include <utility>
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Arithmetic.h"

namespace HamJet::RTE::Memory
{
    /// A pool allocator for objects of type T that uses externally-provided storage.
    /// Note that this is not internally thread-safe!
    /// If thread-safety is required, access must be controlled via a mutex or other external synchronisation mechanism,
    /// or the implementation should be extended to provide (possibly opt-in only) thread-safety.
    ///
    template<typename T>
    class Pool
    {
    public:
        static_assert( std::is_destructible_v<T>,
                       "Indestructible types should choose another approach" );

        using Type = T;

        /// A deleter class, provided for convenience with RAII classes that wish to
        /// automatically return objects to the pool when they go out of scope.
        ///
        class Deleter
        {
        public:
            Deleter() :
                _ppool( nullptr )
            {}

            explicit Deleter( Pool* ppool ) :
                _ppool( ppool )
            {}

            /// When the Deleter is called, it deallocates the given pointer back to the pool.
            ///
            void operator()( T* ptr ) const
            {
                if ( _ppool != nullptr )
                {
                    // The deleter holds a pointer to the pool that created it,
                    // so unless the smart pointer using this has a bug, Deallocate here is always safe.
                    _ppool->Deallocate( ptr );
                }
            }

        private:
            Pool* _ppool;
        };

        // Not copyable or assignable: the storage needs to stay where it is!
        Pool( const Pool& other ) = delete;
        Pool& operator=( const Pool& other ) = delete;

        /// Allocate an item of type T from the pool, constructing it in-place with the given arguments.
        /// Returns nullptr on failure (out of memory).
        ///
        template<typename... Args>
        [[nodiscard]] T* Allocate( Args&&... args )
        {
            Slot* pavailable = nullptr;

            if ( _pfirstFree != nullptr )
            {
                // Reuse a previously deleted slot
                pavailable = _pfirstFree;
                _pfirstFree = _pfirstFree->pNextFree;
            }
            else if ( _maximumCount < _storage.size() )
            {
                // No free slots available, create a new one by bumping the monotonic allocator forward
                pavailable = &_storage[_maximumCount++];
            }
            else
            {
                // Out of memory
                _failedToAllocate = true;
                return nullptr;
            }

            _allocatedCount++;
            return new ( reinterpret_cast<T*>( pavailable->Storage ) ) T( std::forward<Args>( args )... );
        }

        /// Deallocate an item of type T, returning it to the pool.
        /// This pointer must have been allocated from this pool, and must not have already been deallocated.
        /// This calls the destructor of T, so any resources owned by T will be cleaned up.
        ///
        void Deallocate( T* ptr )
        {
            if ( ptr == nullptr )
            {
                return;
            }

            // Catch stray pointers and double-free in debug builds only:
            // Note that _DEBUG_ASSERT_ still evaluates the expression, even in Release builds,
            // so we need an extra #ifdef here to eliminate unnecessary overhead in Release.
#ifdef DEBUG
            _DEBUG_ASSERT_( IsAllocatedSlot( ptr ) );
#endif

            DoDeallocate( ptr );
        }

        /// Deallocate an item of type T, returning it to the pool, but only if the pointer is from a currently
        /// allocated slot in this pool. This cannot guarantee that the caller won't experience issues from
        /// dangling pointers or use-after-free, only that these issues will not corrupt the pool. For example,
        /// deallocating a dangling pointer to a slot that has since been reused will succeed, with the pool
        /// destroying the live object based on being given the dangling pointer.
        ///
        /// Returns true if the deallocation was successful, or the pointer is null.
        /// Returns false if the pointer is not from this pool, or has already been deallocated.
        /// A return value of false should be considered a bug in the caller.
        ///
        /// The standard Deallocate() function should be preferred in nearly all scenarios, with the caller ensuring correctness.
        /// The checks here are not free: these involve two separate linear searches of the Pool.
        /// Note that in Debug builds, Deallocate() does still assert based on the same checks.
        ///
        /// Standard patterns like nulling out pointers, using RAII with a Deleter, etc should be the first resort,
        /// as these have nearly zero overhead and can prevent issues for both the pool and the caller.
        /// Only where such patterns are not practical (e.g. handling off to an opaque C-style API) should this be used,
        /// and only after minimising the risk of misuse as much as possible first.
        ///
        bool TryDeallocate( T* ptr )
        {
            if ( ptr == nullptr )
            {
                // A caller using a standard defensive pattern is not treated as a bug here.
                return true;
            }

            const bool isSafe = IsAllocatedSlot( ptr );
            if ( isSafe )
            {
                DoDeallocate( ptr );
            }

            return isSafe;
        }

        /// Convenience function to get a Deleter for this pool
        ///
        Deleter GetDeleter() { return Deleter( this ); }

        /// Reset the pool to its initial state, but only if all allocated objects have been returned to the pool first.
        /// This has no functional impact except to clear the "failed to allocate" flag.
        /// If there are any allocated objects still in use, this will safely do nothing and return false.
        ///
        /// This can be used to potentially improve performance on pools with known usage patterns.
        /// For example, a pool that sees a lot of up-front allocations, then only sporadic activity after that.
        /// If the Pool can be cleared first, then the set of up-front allocations will be guaranteed to come from the monotonic allocator.
        ///
        bool TryClear()
        {
            if ( _allocatedCount == 0 )
            {
                _pfirstFree = nullptr;
                _maximumCount = 0;
                _failedToAllocate = false;
                return true;
            }
            return false;
        }

        /// Maximum capacity of the pool, in terms of the number of objects (not bytes) that can be allocated from it.
        ///
        uint32_t Capacity() const { return _storage.size(); }

        /// High-water mark: the total number of objects (not bytes) that have been allocated at the same time.
        ///
        uint32_t MaximumCount() const { return _maximumCount; }

        /// Number of currently allocated (active) objects (not bytes).
        ///
        uint32_t AllocatedCount() const { return _allocatedCount; }

        /// Get whether this Pool has failed to allocate at least once since last successful TryClear.
        /// Note that this is not the same as MaximumCount() == Capacity(),
        /// as we may hit our capacity exactly and not fail to allocate.
        ///
        bool FailedToAllocate() const { return _failedToAllocate; }

    protected:
        // A slot holds either the active object T or a pointer to the next free slot.
        // We know which because any Slot that is accessible via walking the free list is a free slot,
        // and any Slot that is not in the free list is an active object.
        //
        // We don't use unions often because they can be tricky and unsafe, but in this case all other
        // alternatives involve significant extra overhead, both in memory and in performance.
        // This is the same approach used by std::optional, std::variant, and the standard allocators.
        union Slot
        {
            alignas( T ) uint8_t Storage[sizeof( T )];
            Slot* pNextFree;
        };

        /// Constructor is lazy: the free-list is not initialised until the first de-allocation,
        /// and it won't be fully populated until the monotonic allocator is exhausted.
        ///
        Pool( std::span<Slot> storage ) :
            _storage( storage )
        {
        }

        /// Destructor asserts on memory leakage: all allocated objects must be deallocated before the pool is destroyed.
        /// It's not possible to destroy a Pool using a reference to this base class, so this is protected.
        ///
        ~Pool()
        {
            _TRACE_ASSERT_( _allocatedCount == 0 );
        }

        /// Check if a pointer corresponds to a slot that is currently allocated from this pool,
        /// i.e. belongs to this pool and has not already been deallocated.
        /// Called in the checked TryDeallocate() function, or via via _DEBUG_ASSERT_ in Deallocate in DEBUG builds only.
        ///
        bool IsAllocatedSlot( const T* ptr ) const
        {
            // A simple check for the pointer being in the range of the storage here is not reliable, due to quirks of the C++ standard.
            // See https://cmu-sei.github.io/secure-coding-standards/sei-cert-cpp-coding-standard/rules/containers-ctr/ctr54-cpp/ for details.
            // We need to compare instead for equality against each possible slot address. We only search up to the end of the monotonic allocator:
            // a dangling pointer that wasn't allocated during our lifetime is not an allocated slot, even if it happens to match an address in storage.
            for ( Slot& slot : _storage.first( _maximumCount ) )
            {
                // The address of any non-static data member of a union (T*) is equivalent to the address of the union that contains it (Slot*),
                // regardless of which member is active. Compare as const void* to avoid assuming which member is active.
                if ( static_cast<const void*>( ptr ) == static_cast<const void*>( &slot ) )
                {
                    // The pointer does belong to us, now we need to make sure it hasn't already been deallocated.
                    return !IsInFreeList( &slot );
                }
            }

            // The pointer does not belong to this pool, at all.
            return false;
        }

        /// Check if a slot is in the free list, for detecting double-free errors.
        /// Only called via IsAllocatedSlot, as part of a more comprehensive check.
        ///
        bool IsInFreeList( Slot* slot ) const
        {
            Slot* pfree = _pfirstFree;
            while ( pfree != nullptr )
            {
                if ( pfree == slot )
                {
                    return true;
                }
                pfree = pfree->pNextFree;
            }
            return false;
        }


        /// Perform the deallocation operation, with no additional checks.
        ///
        void DoDeallocate( T* ptr )
        {
            Slot* slot = reinterpret_cast<Slot*>( ptr );
            // Destroy the object then push the newly emptied slot to the free list
            ptr->~T();
            slot->pNextFree = _pfirstFree;
            _pfirstFree = slot;
            // On double-free in release, this would underflow.
            // We don't catch double-free in release, but we still ensure that the
            // allocated count doesn't underflow, to prevent escalation to a _TRACE_ASSERT_ on destruction.
            _allocatedCount = Math::SubtractOnlyToZero( _allocatedCount, 1u );
        }

        // The actual storage is provided by the inheriting class, we just hold a span to access it here.
        std::span<Slot> _storage;
        // This points to the most recently de-allocated slot. Before the first de-allocation, this is nullptr.
        // Slots from the free list (if any) are always used before allocating new slots from the monotonic allocator.
        Slot* _pfirstFree{ nullptr };
        // Track how many slots have been allocated from the monotonic allocator.
        // A slot is either in-use (allocated), on the free list (deallocated),
        // or still awaiting allocation from the monotonic allocator.
        uint32_t _maximumCount{ 0 };
        // Track The number of currently allocated (active) objects, which is used to track whether the pool can safely
        // be cleared or destroyed without leaving dangling pointers.
        uint32_t _allocatedCount{ 0 };
        bool _failedToAllocate{ false };
    };

    /// A pool allocator with fixed embedded storage for N objects of type T.
    /// Inherits from Pool<T> and provides the storage buffer internally.
    /// Should be used directly or passed by reference to other classes that need it.
    /// Cannot be copied or moved: the storage needs to stay where it is!
    ///
    template<typename T, uint32_t N>
    class FixedSizePool : public Pool<T>
    {
    public:
        static constexpr uint32_t Capacity = N;

        FixedSizePool() :
            Pool<T>( _storage )
        {
        }

    private:
        typename Pool<T>::Slot _storage[N];
    };
}
