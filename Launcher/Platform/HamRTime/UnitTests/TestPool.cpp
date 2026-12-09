/// Test the Pool
///

#include <memory>
#include <stdint.h>
#include <vector>
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Memory/Pool.h"

using namespace HamJet::RTE::Memory;

class TestPool : public testing::Test
{
public:
    static constexpr uint32_t PoolCapacity = 10;

    // Pool has been designed to be usable with std::unique_ptr,
    // but does not require it nor include the <memory> header itself.
    // Usage that wishes to leverage RAII can decide whether to use std::unique_ptr or implement something else.
    template<typename T>
    using UniquePoolPtr = std::unique_ptr<T, typename Pool<T>::Deleter>;

    Pool<uint32_t>& GetPool() { return { poolImpl }; }

    // Helper: Deallocate all pointers in a vector
    void DeallocateAll( const std::vector<uint32_t*>& ptrs )
    {
        for ( auto* ptr : ptrs )
        {
            GetPool().Deallocate( ptr );
        }
    }

private:
    FixedSizePool<uint32_t, PoolCapacity> poolImpl;
};

TEST_F( TestPool, TestConstruction )
{
    auto& pool = GetPool();
    EXPECT_EQ( PoolCapacity, pool.Capacity() );
    EXPECT_EQ( 0, pool.MaximumCount() );
    EXPECT_EQ( 0, pool.AllocatedCount() );
    EXPECT_FALSE( pool.FailedToAllocate() );
}

TEST_F( TestPool, TestAllocationToExhaustion )
{
    auto& pool = GetPool();
    std::vector<uint32_t*> ptrs;
    ptrs.reserve( PoolCapacity );

    // Allocate all slots
    for ( uint32_t i = 0; i < PoolCapacity; i++ )
    {
        ptrs.push_back( pool.Allocate( i * 100 ) );
        ASSERT_NE( nullptr, ptrs.back() );
        EXPECT_EQ( i * 100, *ptrs.back() );
        EXPECT_EQ( i + 1, pool.MaximumCount() );
        EXPECT_EQ( i + 1, pool.AllocatedCount() );
    }

    EXPECT_EQ( PoolCapacity, pool.MaximumCount() );
    EXPECT_EQ( PoolCapacity, pool.AllocatedCount() );
    EXPECT_FALSE( pool.FailedToAllocate() );

    // Try to allocate one more - should fail
    EXPECT_EQ( nullptr, pool.Allocate( 999 ) );
    EXPECT_TRUE( pool.FailedToAllocate() );
    EXPECT_EQ( PoolCapacity, pool.MaximumCount() );
    EXPECT_EQ( PoolCapacity, pool.AllocatedCount() );

    DeallocateAll( ptrs );
}

TEST_F( TestPool, TestAllocationThenDeallocation )
{
    auto& pool = GetPool();
    std::vector<uint32_t*> ptrs;
    ptrs.reserve( 5 );

    // Allocate 5 items
    for ( uint32_t i = 0; i < 5; i++ )
    {
        ptrs.push_back( pool.Allocate( ( i + 1 ) * 100 ) );
        ASSERT_NE( nullptr, ptrs.back() );
    }

    EXPECT_EQ( 5, pool.MaximumCount() );
    EXPECT_EQ( 5, pool.AllocatedCount() );

    // Deallocate 3 items
    pool.Deallocate( ptrs[1] );
    pool.Deallocate( ptrs[3] );
    pool.Deallocate( ptrs[4] );

    // MaximumCount doesn't decrease
    EXPECT_EQ( 5, pool.MaximumCount() );
    EXPECT_EQ( 2, pool.AllocatedCount() );

    // Deallocate remaining
    pool.Deallocate( ptrs[0] );
    pool.Deallocate( ptrs[2] );

    EXPECT_EQ( 0, pool.AllocatedCount() );
    EXPECT_EQ( 5, pool.MaximumCount() );
}

TEST_F( TestPool, TestReallocationOfSingleItem )
{
    auto& pool = GetPool();

    // Allocate from bump allocator
    uint32_t* ptr1 = pool.Allocate( 42 );
    ASSERT_NE( nullptr, ptr1 );
    EXPECT_EQ( 42, *ptr1 );
    EXPECT_EQ( 1, pool.MaximumCount() );
    EXPECT_EQ( 1, pool.AllocatedCount() );

    // Deallocate - should go to free list
    pool.Deallocate( ptr1 );
    EXPECT_EQ( 0, pool.AllocatedCount() );
    EXPECT_EQ( 1, pool.MaximumCount() );

    // Reallocate - should come from free list, not bump allocator
    uint32_t* ptr2 = pool.Allocate( 99 );
    ASSERT_NE( nullptr, ptr2 );
    EXPECT_EQ( 99, *ptr2 );
    // Should reuse the same slot
    EXPECT_EQ( ptr1, ptr2 );
    // Doesn't increase
    EXPECT_EQ( 1, pool.MaximumCount() );
    EXPECT_EQ( 1, pool.AllocatedCount() );

    pool.Deallocate( ptr2 );
}

TEST_F( TestPool, TestReallocationAtExhaustion )
{
    auto& pool = GetPool();
    std::vector<uint32_t*> ptrs;
    ptrs.reserve( PoolCapacity );

    // Fill the pool completely
    for ( uint32_t i = 0; i < PoolCapacity; i++ )
    {
        ptrs.push_back( pool.Allocate( i ) );
        ASSERT_NE( nullptr, ptrs.back() );
    }

    EXPECT_EQ( PoolCapacity, pool.MaximumCount() );
    EXPECT_EQ( PoolCapacity, pool.AllocatedCount() );

    // Pool is full - this should fail
    EXPECT_EQ( nullptr, pool.Allocate( 999 ) );
    EXPECT_TRUE( pool.FailedToAllocate() );

    // Deallocate 3 items
    pool.Deallocate( ptrs[2] );
    pool.Deallocate( ptrs[5] );
    pool.Deallocate( ptrs[7] );

    EXPECT_EQ( 7, pool.AllocatedCount() );
    EXPECT_EQ( PoolCapacity, pool.MaximumCount() );

    // Now we can allocate 3 more from the free list
    ptrs[2] = pool.Allocate( 1001 );
    ptrs[5] = pool.Allocate( 1002 );
    ptrs[7] = pool.Allocate( 1003 );

    ASSERT_NE( nullptr, ptrs[2] );
    ASSERT_NE( nullptr, ptrs[5] );
    ASSERT_NE( nullptr, ptrs[7] );
    EXPECT_EQ( 1001, *ptrs[2] );
    EXPECT_EQ( 1002, *ptrs[5] );
    EXPECT_EQ( 1003, *ptrs[7] );

    EXPECT_EQ( PoolCapacity, pool.AllocatedCount() );
    EXPECT_EQ( PoolCapacity, pool.MaximumCount() );

    // Pool is full again - should fail
    EXPECT_EQ( nullptr, pool.Allocate( 888 ) );

    DeallocateAll( ptrs );
}

TEST_F( TestPool, TestUniquePtrWithDeleter )
{
    auto& pool = GetPool();
    EXPECT_EQ( 0, pool.AllocatedCount() );

    {
        UniquePoolPtr<uint32_t> ptr1 = { pool.Allocate( 123 ), pool.GetDeleter() };
        ASSERT_NE( nullptr, ptr1 );
        EXPECT_EQ( 123, *ptr1 );
        EXPECT_EQ( 1, pool.AllocatedCount() );

        {
            UniquePoolPtr<uint32_t> ptr2 = { pool.Allocate( 456 ), pool.GetDeleter() };
            ASSERT_NE( nullptr, ptr2 );
            EXPECT_EQ( 456, *ptr2 );
            EXPECT_EQ( 2, pool.AllocatedCount() );
        }  // ptr2 auto-deallocates

        EXPECT_EQ( 1, pool.AllocatedCount() );
    }  // ptr1 auto-deallocates

    EXPECT_EQ( 0, pool.AllocatedCount() );
    EXPECT_EQ( 2, pool.MaximumCount() );
}

TEST_F( TestPool, TestTryClearWhenEmpty )
{
    auto& pool = GetPool();

    // Initially empty - should succeed
    EXPECT_TRUE( pool.TryClear() );
    EXPECT_EQ( 0, pool.MaximumCount() );
    EXPECT_EQ( 0, pool.AllocatedCount() );

    // Allocate some items and deallocate them
    std::vector<uint32_t*> ptrs;
    ptrs.reserve( 3 );
    for ( uint32_t i = 0; i < 3; i++ )
    {
        ptrs.push_back( pool.Allocate( i ) );
    }
    EXPECT_EQ( 3, pool.MaximumCount() );

    DeallocateAll( ptrs );
    EXPECT_EQ( 0, pool.AllocatedCount() );

    // Now empty again - should succeed
    EXPECT_TRUE( pool.TryClear() );
    EXPECT_EQ( 0, pool.MaximumCount() );
    EXPECT_EQ( 0, pool.AllocatedCount() );
}

TEST_F( TestPool, TestTryClearWhenNotEmpty )
{
    auto& pool = GetPool();

    // Allocate some items
    uint32_t* ptr1 = pool.Allocate( 100 );
    uint32_t* ptr2 = pool.Allocate( 200 );
    uint32_t* ptr3 = pool.Allocate( 300 );

    EXPECT_EQ( 3, pool.AllocatedCount() );
    EXPECT_EQ( 3, pool.MaximumCount() );

    // TryClear should fail - items still allocated
    EXPECT_FALSE( pool.TryClear() );
    EXPECT_EQ( 3, pool.AllocatedCount() );
    EXPECT_EQ( 3, pool.MaximumCount() );

    // Deallocate 2 items
    pool.Deallocate( ptr1 );
    pool.Deallocate( ptr2 );

    // Still one item allocated - should still fail
    EXPECT_FALSE( pool.TryClear() );
    EXPECT_EQ( 1, pool.AllocatedCount() );

    // Deallocate last item
    pool.Deallocate( ptr3 );

    // Now it should succeed
    EXPECT_TRUE( pool.TryClear() );
    EXPECT_EQ( 0, pool.AllocatedCount() );
    EXPECT_EQ( 0, pool.MaximumCount() );
}

TEST_F( TestPool, TestTryClearResetsFailedToAllocate )
{
    auto& pool = GetPool();
    std::vector<uint32_t*> ptrs;
    ptrs.reserve( PoolCapacity );

    // Fill the pool
    for ( uint32_t i = 0; i < PoolCapacity; i++ )
    {
        ptrs.push_back( pool.Allocate( i ) );
    }

    // Overflow allocation - should set FailedToAllocate
    EXPECT_EQ( nullptr, pool.Allocate( 999 ) );
    EXPECT_TRUE( pool.FailedToAllocate() );

    // Deallocate everything
    DeallocateAll( ptrs );

    // FailedToAllocate flag should still be set
    EXPECT_TRUE( pool.FailedToAllocate() );

    // TryClear should reset it
    EXPECT_TRUE( pool.TryClear() );
    EXPECT_FALSE( pool.FailedToAllocate() );
}

TEST_F( TestPool, TestTryClearRestoresSequentialAllocation )
{
    auto& pool = GetPool();

    // Allocate and deallocate to populate free list
    uint32_t* ptr1 = pool.Allocate( 1 );
    uint32_t* ptr2 = pool.Allocate( 2 );
    uint32_t* ptr3 = pool.Allocate( 3 );

    // Free list: ptr2
    pool.Deallocate( ptr2 );
    // Free list: ptr1 -> ptr2
    pool.Deallocate( ptr1 );
    // Free list: ptr3 -> ptr1 -> ptr2
    pool.Deallocate( ptr3 );

    EXPECT_EQ( 3, pool.MaximumCount() );

    // Clear to reset to sequential allocation
    EXPECT_TRUE( pool.TryClear() );
    EXPECT_EQ( 0, pool.MaximumCount() );

    // Next allocations should come from bump allocator (sequential)
    uint32_t* newPtr1 = pool.Allocate( 10 );
    uint32_t* newPtr2 = pool.Allocate( 20 );
    uint32_t* newPtr3 = pool.Allocate( 30 );

    EXPECT_EQ( 3, pool.MaximumCount() );

    // Sequential allocation means addresses are sequential
    EXPECT_EQ( newPtr1 + 1, newPtr2 );
    EXPECT_EQ( newPtr2 + 1, newPtr3 );

    pool.Deallocate( newPtr1 );
    pool.Deallocate( newPtr2 );
    pool.Deallocate( newPtr3 );
}

TEST_F( TestPool, TestDeallocateNullptr )
{
    auto& pool = GetPool();

    // Deallocating nullptr should be safe (no-op)
    pool.Deallocate( nullptr );
    EXPECT_EQ( 0, pool.AllocatedCount() );

    // Allocate something
    uint32_t* ptr = pool.Allocate( 42 );
    EXPECT_EQ( 1, pool.AllocatedCount() );

    // Deallocate nullptr again - should still be safe
    pool.Deallocate( nullptr );
    EXPECT_EQ( 1, pool.AllocatedCount() );

    pool.Deallocate( ptr );
    EXPECT_EQ( 0, pool.AllocatedCount() );
}

TEST_F( TestPool, TestTryDeallocateAllocatedPointer )
{
    auto& pool = GetPool();
    uint32_t* ptr = pool.Allocate( 42 );
    ASSERT_NE( nullptr, ptr );

    EXPECT_TRUE( pool.TryDeallocate( ptr ) );
    EXPECT_EQ( 0, pool.AllocatedCount() );
    EXPECT_EQ( 1, pool.MaximumCount() );
}

TEST_F( TestPool, TestTryDeallocateNullptr )
{
    auto& pool = GetPool();
    uint32_t* ptr = pool.Allocate( 42 );
    ASSERT_NE( nullptr, ptr );

    // Nullptr deallocation safely does nothing, but is treated as a success.
    EXPECT_TRUE( pool.TryDeallocate( nullptr ) );
    EXPECT_EQ( 1, pool.AllocatedCount() );
    EXPECT_EQ( 42, *ptr );

    pool.Deallocate( ptr );
}

TEST_F( TestPool, TestTryDeallocatePointerFromStack )
{
    auto& pool = GetPool();
    uint32_t* ptr = pool.Allocate( 42 );
    ASSERT_NE( nullptr, ptr );
    uint32_t foreignValue = 99;

    EXPECT_FALSE( pool.TryDeallocate( &foreignValue ) );
    EXPECT_EQ( 1, pool.AllocatedCount() );
    EXPECT_EQ( 42, *ptr );

    pool.Deallocate( ptr );
}

TEST_F( TestPool, TestTryDeallocatePointerFromSystemHeap )
{
    auto& pool = GetPool();
    uint32_t* ptr = pool.Allocate( 42 );
    ASSERT_NE( nullptr, ptr );
    uint32_t* foreignValue = new uint32_t( 99 );

    EXPECT_FALSE( pool.TryDeallocate( foreignValue ) );
    EXPECT_EQ( 1, pool.AllocatedCount() );
    EXPECT_EQ( 42, *ptr );

    pool.Deallocate( ptr );
    delete foreignValue;
}

TEST_F( TestPool, TestTryDeallocatePointerFromAnotherPool )
{
    auto& pool = GetPool();
    FixedSizePool<uint32_t, 1> otherPool;
    uint32_t* ptr = pool.Allocate( 42 );
    uint32_t* otherPtr = otherPool.Allocate( 99 );
    ASSERT_NE( nullptr, ptr );
    ASSERT_NE( nullptr, otherPtr );

    EXPECT_FALSE( pool.TryDeallocate( otherPtr ) );
    EXPECT_EQ( 1, pool.AllocatedCount() );
    EXPECT_EQ( 1, otherPool.AllocatedCount() );
    EXPECT_EQ( 42, *ptr );
    EXPECT_EQ( 99, *otherPtr );

    pool.Deallocate( ptr );
    otherPool.Deallocate( otherPtr );
}

TEST_F( TestPool, TestTryDeallocateAlreadyDeallocatedPointer )
{
    auto& pool = GetPool();
    uint32_t* ptr = pool.Allocate( 42 );
    ASSERT_NE( nullptr, ptr );
    ASSERT_TRUE( pool.TryDeallocate( ptr ) );

    EXPECT_FALSE( pool.TryDeallocate( ptr ) );
    EXPECT_EQ( 0, pool.AllocatedCount() );
    EXPECT_EQ( 1, pool.MaximumCount() );
}

TEST_F( TestPool, TestMultipleChurnCycles )
{
    auto& pool = GetPool();

    // Perform multiple allocate-all/deallocate-all cycles
    for ( uint32_t cycle = 0; cycle < 5; cycle++ )
    {
        std::vector<uint32_t*> ptrs;
        ptrs.reserve( PoolCapacity );

        // Allocate all slots
        for ( uint32_t i = 0; i < PoolCapacity; i++ )
        {
            ptrs.push_back( pool.Allocate( cycle * 100 + i ) );
            ASSERT_NE( nullptr, ptrs.back() );
            EXPECT_EQ( cycle * 100 + i, *ptrs.back() );
        }

        EXPECT_EQ( PoolCapacity, pool.AllocatedCount() );
        EXPECT_EQ( PoolCapacity, pool.MaximumCount() );

        // Deallocate all
        DeallocateAll( ptrs );
        EXPECT_EQ( 0, pool.AllocatedCount() );
        // Maximum Count should remain the same
        EXPECT_EQ( PoolCapacity, pool.MaximumCount() );
    }
}

TEST_F( TestPool, TestLIFODeallocationPattern )
{
    auto& pool = GetPool();
    std::vector<uint32_t*> ptrs;
    ptrs.reserve( 5 );

    // Allocate 5 items
    for ( uint32_t i = 0; i < 5; i++ )
    {
        ptrs.push_back( pool.Allocate( i ) );
        ASSERT_NE( nullptr, ptrs.back() );
    }

    EXPECT_EQ( 5, pool.AllocatedCount() );

    // Deallocate in reverse order (LIFO/stack pattern)
    for ( int i = 4; i >= 0; i-- )
    {
        pool.Deallocate( ptrs[i] );
        EXPECT_EQ( i, pool.AllocatedCount() );
    }

    EXPECT_EQ( 0, pool.AllocatedCount() );
}

TEST_F( TestPool, TestFIFODeallocationPattern )
{
    auto& pool = GetPool();
    std::vector<uint32_t*> ptrs;
    ptrs.reserve( 5 );

    // Allocate 5 items
    for ( uint32_t i = 0; i < 5; i++ )
    {
        ptrs.push_back( pool.Allocate( i ) );
        ASSERT_NE( nullptr, ptrs.back() );
    }

    EXPECT_EQ( 5, pool.AllocatedCount() );

    // Deallocate in same order (FIFO/queue pattern)
    for ( uint32_t i = 0; i < 5; i++ )
    {
        pool.Deallocate( ptrs[i] );
        EXPECT_EQ( 4 - i, pool.AllocatedCount() );
    }

    EXPECT_EQ( 0, pool.AllocatedCount() );
}

TEST_F( TestPool, TestAllocateWithConstructorArguments )
{
    struct TestStruct
    {
        uint32_t a;
        uint32_t b;
        uint32_t c;

        TestStruct( uint32_t x, uint32_t y, uint32_t z ) : a( x ), b( y ), c( z ) {}
    };

    FixedSizePool<TestStruct, 5> pool;

    // Allocate with multiple constructor arguments
    TestStruct* ptr1 = pool.Allocate( 1, 2, 3 );
    TestStruct* ptr2 = pool.Allocate( 10, 20, 30 );
    TestStruct* ptr3 = pool.Allocate( 100, 200, 300 );

    ASSERT_NE( nullptr, ptr1 );
    ASSERT_NE( nullptr, ptr2 );
    ASSERT_NE( nullptr, ptr3 );

    EXPECT_EQ( 1, ptr1->a );
    EXPECT_EQ( 2, ptr1->b );
    EXPECT_EQ( 3, ptr1->c );

    EXPECT_EQ( 10, ptr2->a );
    EXPECT_EQ( 20, ptr2->b );
    EXPECT_EQ( 30, ptr2->c );

    EXPECT_EQ( 100, ptr3->a );
    EXPECT_EQ( 200, ptr3->b );
    EXPECT_EQ( 300, ptr3->c );

    EXPECT_EQ( 3, pool.AllocatedCount() );

    pool.Deallocate( ptr1 );
    pool.Deallocate( ptr2 );
    pool.Deallocate( ptr3 );
}

TEST_F( TestPool, TestDestructorIsCalled )
{
    static uint32_t destructorCallCount = 0;

    struct TestStruct
    {
        uint32_t value;

        TestStruct( uint32_t v ) : value( v ) {}
        ~TestStruct() { destructorCallCount++; }
    };

    FixedSizePool<TestStruct, 5> pool;
    destructorCallCount = 0;

    // Allocate some objects
    TestStruct* ptr1 = pool.Allocate( 1 );
    TestStruct* ptr2 = pool.Allocate( 2 );
    TestStruct* ptr3 = pool.Allocate( 3 );

    ASSERT_NE( nullptr, ptr1 );
    ASSERT_NE( nullptr, ptr2 );
    ASSERT_NE( nullptr, ptr3 );
    EXPECT_EQ( 0, destructorCallCount );

    // Deallocate - destructors should be called
    pool.Deallocate( ptr1 );
    EXPECT_EQ( 1, destructorCallCount );

    pool.Deallocate( ptr2 );
    EXPECT_EQ( 2, destructorCallCount );

    pool.Deallocate( ptr3 );
    EXPECT_EQ( 3, destructorCallCount );
}

HJ_CONTAINS_DEATH( TestPool );

HJ_DEATH_TEST_F( TestPool, TestDoubleFreeDebugAssert )
{
    auto& pool = GetPool();

    // Allocate and deallocate normally
    uint32_t* ptr = pool.Allocate( 42 );
    ASSERT_NE( nullptr, ptr );
    pool.Deallocate( ptr );
    EXPECT_EQ( 0, pool.AllocatedCount() );

    // Double-free should be prevented by the user, just like any other allocation method.
    // In DEBUG: IsInFreeList() catches it and _DEBUG_ASSERT_ fires
    // In RELEASE: Causes corruption (same slot added to free list twice)
    ASSERT_HJ_DEBUG_ASSERTS( pool.Deallocate( ptr ) );

    // However even in release, we prevent the allocated count from underflowing, so it should still be 0:
    EXPECT_EQ( 0, pool.AllocatedCount() );
}

HJ_DEATH_TEST_F( TestPool, TestAssertsOnLeakyDestruction )
{
    auto leak = []()
    {
        FixedSizePool<uint32_t, 5> pool;
        uint32_t* ptr1 = pool.Allocate( 1 );
        uint32_t* ptr2 = pool.Allocate( 2 );
        // Intentionally not deallocating ptr1 and ptr2
    };
    ASSERT_DEATH( leak(), "" );
}
