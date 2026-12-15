/// Test the heap collection.
///
/// @file   TestHeap.cpp
/// @date   30/07/07
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Memory/Heap.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions
using namespace HamJet::RTE::Memory;

class TestHeap : public testing::Test
{
public:
    void SetUp() override
    {
        HeapTracker::CreatedCount = 0;
        HeapTracker::DestroyedCount = 0;
    }

protected:
    class HeapTracker
    {
    public:
        static uint32_t CreatedCount;
        static uint32_t DestroyedCount;

        HeapTracker()
        {
            CreatedCount++;
        }

        ~HeapTracker()
        {
            DestroyedCount++;
        }
    private:
        // We need to ensure that this class is at least 4 bytes.
        // So put something here
        uint32_t something;
    };
    static_assert( sizeof( HeapTracker ) == 4, "Heap Tracker can't be used with the heap." );
};

uint32_t TestHeap::HeapTracker::CreatedCount;
uint32_t TestHeap::HeapTracker::DestroyedCount;

HJ_CONTAINS_DEATH( TestHeap );
/* PENDING: Problematic test: dies with [  DEATH   ] rather than assertion.
DEATH_TEST_F( TestHeap, TestDeleteDoesNothingAndAssertFails )
{
    uint8_t buffer[sizeof( HeapTracker ) * 2];
    Heap heap( buffer, ( uint32_t ) sizeof( buffer ) );

    HeapTracker* ph1 = new ( heap )HeapTracker();
    ASSERT_EQ( HeapTracker::CreatedCount, 1 );
    ASSERT_HJ_TRACE_ASSERTS( operator delete( ph1, heap ) );
    ASSERT_EQ( HeapTracker::DestroyedCount, 0 );
}
*/
HJ_DEATH_TEST_F( TestHeap, TestBasic )
{
    uint8_t buffer[100];
    Heap heap( buffer, ( uint32_t ) sizeof( buffer ) );

    ASSERT_EQ( heap.Capacity(), 100 );
    ASSERT_EQ( heap.Used(), 0 );

    void *p1 = heap.Acquire( 10 );
    ASSERT_TRUE( p1 != NULL );

    void *p2 = heap.Acquire( 10 );
    ASSERT_TRUE( p2 != NULL );
    ASSERT_TRUE( p2 != p1 );

    ASSERT_LT( 19u, heap.Used() );

    // Even "zero length objects" should have different addresses.
    ASSERT_HJ_DEBUG_ASSERTS( p1 = heap.Acquire( 0 ) );
    ASSERT_HJ_DEBUG_ASSERTS( p2 = heap.Acquire( 0 ) );
    ASSERT_TRUE( p2 != p1 );

    ASSERT_EQ( heap.Capacity(), 100 );
    ASSERT_FALSE( heap.FailedToAcquire() );
}

TEST_F( TestHeap, TestOOM )
{
    uint8_t buffer[100];
    Heap heap( buffer, ( uint32_t ) sizeof( buffer ) );

    void *p1 = heap.Acquire( 60 );
    ASSERT_TRUE( p1 != NULL );
    ASSERT_FALSE( heap.FailedToAcquire() );

    void *p2 = heap.Acquire( 20 );
    ASSERT_TRUE( p2 != NULL );
    ASSERT_TRUE( p2 != p1 );
    ASSERT_FALSE( heap.FailedToAcquire() );

    // Can allocate all of the memory
    void *p3 = heap.Acquire( 20 );
    ASSERT_TRUE( p3 != NULL );
    ASSERT_FALSE( heap.FailedToAcquire() );

    void *p4 = heap.Acquire( 1 );
    ASSERT_TRUE( p4 == NULL );
    ASSERT_TRUE( heap.FailedToAcquire() );
}

TEST_F( TestHeap, TestClear )
{
    uint8_t buffer[100];
    Heap heap( buffer, ( uint32_t ) sizeof( buffer ) );

    void *p1 = heap.Acquire( 60 );
    ASSERT_TRUE( p1 != NULL );
    ASSERT_FALSE( heap.FailedToAcquire() );

    void *p2 = heap.Acquire( 30 );
    ASSERT_TRUE( p2 != NULL );
    ASSERT_FALSE( heap.FailedToAcquire() );

    ASSERT_TRUE( heap.Acquire( 20 ) == NULL );
    ASSERT_TRUE( heap.FailedToAcquire() );

    heap.Clear();
    ASSERT_FALSE( heap.FailedToAcquire() );
    ASSERT_TRUE( heap.Acquire( 20 ) != NULL );
    ASSERT_FALSE( heap.FailedToAcquire() );

    heap.Clear();
    ASSERT_TRUE( heap.Acquire( 100 ) != NULL );
    ASSERT_FALSE( heap.FailedToAcquire() );
}

TEST_F( TestHeap, TestNew )
{
    uint8_t buffer[sizeof( HeapTracker ) * 3];
    Heap heap( buffer, ( uint32_t ) sizeof( buffer ) );

    HeapTracker *ph1 = new ( heap ) HeapTracker();
    (void)ph1;
    ASSERT_EQ( HeapTracker::CreatedCount, 1 );

    HeapTracker *ph2 = new ( heap ) HeapTracker();
    (void)ph2;
    ASSERT_EQ( HeapTracker::CreatedCount, 2 );

    HeapTracker *ph3 = new ( heap ) HeapTracker();
    (void)ph3;
    ASSERT_EQ( HeapTracker::CreatedCount, 3 );
}

TEST_F( TestHeap, TestOwnsItem )
{
    uint8_t buffer1[100];
    uint8_t buffer2[100];
    Heap heap1( buffer1, ( uint32_t ) sizeof( buffer1 ) );
    Heap heap2( buffer2, ( uint32_t ) sizeof( buffer2 ) );

    void* p1a = heap1.Acquire( 10 );
    void* p1b = heap1.Acquire( 1 );

    void* p2a = heap2.Acquire( 5 );
    void* p2b = heap2.Acquire( 7 );

    int t;  // this should never be owned by any heap
    void* tp = &t;

    ASSERT_TRUE( heap1.OwnsItem( p1a ) );
    ASSERT_TRUE( heap1.OwnsItem( p1b ) );
    ASSERT_FALSE( heap1.OwnsItem( p2a ) );
    ASSERT_FALSE( heap1.OwnsItem( p2b ) );
    ASSERT_FALSE( heap1.OwnsItem( tp ) );
    ASSERT_FALSE( heap1.OwnsItem( NULL ) );

    ASSERT_FALSE( heap2.OwnsItem( p1a ) );
    ASSERT_FALSE( heap2.OwnsItem( p1b ) );
    ASSERT_TRUE( heap2.OwnsItem( p2a ) );
    ASSERT_TRUE( heap2.OwnsItem( p2b ) );
    ASSERT_FALSE( heap2.OwnsItem( tp ) );
    ASSERT_FALSE( heap2.OwnsItem( NULL ) );
}
