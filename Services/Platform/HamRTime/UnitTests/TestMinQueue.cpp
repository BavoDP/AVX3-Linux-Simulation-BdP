/// Test the minqueue collection.
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/MinQueue.h"

using namespace HamJet::RTE::Collections;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestMinQueue : public testing::Test
{
public:
    using TestQueue = MinQueue<int, 4>;
    using TestByteQueue = ByteMinQueue<4>;
};

HJ_CONTAINS_DEATH( TestMinQueue );

TEST_F( TestMinQueue, TestZeroCapacity )
{
    MinQueue<int, 0> queue;

    EXPECT_EQ( nullptr, queue.Head() );
    EXPECT_EQ( nullptr, queue.Tail() );
    EXPECT_TRUE( queue.IsFull() );
    EXPECT_TRUE( queue.IsEmpty() );
    // Shouldn't crash:
    queue.Enqueue();
    queue.Dequeue();
    // AdvanceTo is tested in TestZeroCapacityAdvance as it will DEBUG_ASSERT here
    EXPECT_EQ( 0, queue.Count() );
    EXPECT_EQ( 0, queue.Capacity() );
    EXPECT_EQ( 0, queue.Available() );
    int dummy[] = { 10, 11, 12, 13 };
    EXPECT_EQ( 0, queue.Add( dummy, 4 ) );
    EXPECT_EQ( 0, queue.Remove( dummy, 4 ) );

    for ( auto& item : queue )
    {
        // Shouldn't get here!
        EXPECT_TRUE( false );
    }
}

HJ_DEATH_TEST_F( TestMinQueue, TestZeroCapacityAdvance )
{
    MinQueue<int, 0> queue;
    EXPECT_HJ_DEBUG_ASSERTS( queue.AdvanceTo( 1 ) );
    // In Release, test that it had no effect
    EXPECT_EQ( nullptr, queue.Head() );
}

TEST_F( TestMinQueue, TestCapacity )
{

    TestQueue queue;

    ASSERT_EQ( 4, queue.Capacity() );
}

TEST_F( TestMinQueue, TestAdd )
{
    TestQueue queue;

    int item = 2;

    int count = queue.Add( &item, 1 );

    ASSERT_EQ( 1, count );
}

TEST_F( TestMinQueue, TestIsEmpty )
{
    TestQueue queue;

    ASSERT_TRUE( queue.IsEmpty() );

    for ( int i = 0; i < 20; i++ )
    {
        *queue.Head() = i;
        queue.Enqueue();

        ASSERT_FALSE( queue.IsEmpty() );

        ASSERT_EQ( *queue.Tail(), i );
        queue.Dequeue();
        ASSERT_TRUE( queue.IsEmpty() );
    }
}

TEST_F( TestMinQueue, TestIsFull )
{
    TestQueue queue;

    ASSERT_FALSE( queue.IsFull() );

    queue.Enqueue();
    ASSERT_FALSE( queue.IsFull() );

    queue.Enqueue();
    queue.Enqueue();
    ASSERT_FALSE( queue.IsFull() );

    queue.Enqueue();
    ASSERT_TRUE( queue.IsFull() );

    queue.Dequeue();
    ASSERT_FALSE( queue.IsFull() );
}

TEST_F( TestMinQueue, TestRemoveWhenEmpty )
{
    TestQueue queue;
    int data[5] = { 0 };

    EXPECT_TRUE( queue.IsEmpty() );
    queue.Remove( data, 2 );
    EXPECT_EQ( data[0], 0 );
    EXPECT_EQ( data[1], 0 );
    EXPECT_TRUE( queue.IsEmpty() );

}

TEST_F( TestMinQueue, TestRemoveWhenFull )
{
    TestQueue queue;
    int data[4] = { 1, 2, 3, 4 };
    int dataOut[4] = { 0 };

    queue.Add( data, 4 );
    EXPECT_TRUE( queue.IsFull() );

    queue.Remove( dataOut, 2 );
    queue.Remove( &dataOut[2], 2 );
    EXPECT_TRUE( queue.IsEmpty() );
    EXPECT_EQ( dataOut[0], data[0] );
    EXPECT_EQ( dataOut[1], data[1] );
    EXPECT_EQ( dataOut[2], data[2] );
    EXPECT_EQ( dataOut[3], data[3] );
}

TEST_F( TestMinQueue, TestRemoveFromStart )
{
    // Test removing from the very start of the queue.
    TestQueue queue;

    int item1 = 100;
    int item2 = 200;

    queue.Add( &item1, 1 );
    queue.Add( &item2, 1 );

    int data[5] = { 0 };
    queue.Remove( data, 2 );

    EXPECT_EQ( data[0], 100 );
    EXPECT_EQ( data[1], 200 );
    queue.Remove( data, 2 );
    EXPECT_TRUE( queue.IsEmpty() );

}

TEST_F( TestMinQueue, TestRemoveFromMiddle )
{
    MinQueue<int, 9> queue;

    int data[5] = { 1, 2, 3, 4, 5 };
    int item1 = 100;
    int dataOut[5] = { 0 };

    // Move head and tail to sit somewhere in the middle of the queue
    queue.Add( &item1, 1 );
    queue.Add( &item1, 1 );
    queue.Remove( dataOut, 2 );
    EXPECT_TRUE( queue.IsEmpty() );

    queue.Add( data, 5 );
    EXPECT_TRUE( !queue.IsEmpty() );
    queue.Remove( dataOut, 5 );
    EXPECT_EQ( dataOut[0], 1 );
    EXPECT_EQ( dataOut[1], 2 );
    EXPECT_EQ( dataOut[2], 3 );
    EXPECT_EQ( dataOut[3], 4 );
    EXPECT_EQ( dataOut[4], 5 );
    EXPECT_TRUE( queue.IsEmpty() );
}

TEST_F( TestMinQueue, TestRemoveFromEnd )
{
    TestQueue queue;

    int data[2] = { 1, 2 };
    int item1 = 100;
    int dataOut[2] = { 0 };

    // Advance queue so our next add and remove will be from the end portion of the queue.
    queue.Add( &item1, 1 );
    queue.Add( &item1, 1 );
    queue.Remove( dataOut, 2 );
    EXPECT_TRUE( queue.IsEmpty() );

    // Remove data from the end of the queue
    queue.Add( data, 2 );
    queue.Remove( dataOut, 2 );

    EXPECT_EQ( dataOut[0], 1 );
    EXPECT_EQ( dataOut[1], 2 );
    EXPECT_TRUE( queue.IsEmpty() );
}

TEST_F( TestMinQueue, TestRemoveWithWrap )
{
    TestQueue queue;

    int data[3] = { 1, 2, 3 };
    int item1 = 100;
    int dataOut[3] = { 0 };

    // Advance head and tail so we will cause a wrap on the next add/remove
    queue.Add( &item1, 1 );
    queue.Add( &item1, 1 );
    queue.Add( &item1, 1 );
    queue.Remove( dataOut, 3 );
    EXPECT_TRUE( queue.IsEmpty() );

    // data[0] will be at end of queue and data[1] and data[2] will be at start of queue
    queue.Add( data, 3 );
    queue.Remove( dataOut, 3 );
    EXPECT_EQ( dataOut[0], 1 );
    EXPECT_EQ( dataOut[1], 2 );
    EXPECT_EQ( dataOut[2], 3 );
    EXPECT_TRUE( queue.IsEmpty() );
}

TEST_F( TestMinQueue, TestDoubleRemove )
{
    TestQueue queue;

    int data[] = { 1, 2, 3, 4 };
    queue.Add( data, 4 );

    int dest[4];
    // Deliberately try to read more than the available bytes from the MinQueue. We should only get the available count.
    auto removeCount = queue.Remove( dest, 5 );
    EXPECT_EQ( removeCount, 4 );

    // And we should now be empty.
    removeCount = queue.Remove( dest, 1 );
    EXPECT_EQ( removeCount, 0 );
}

TEST_F( TestMinQueue, TestWrapping )
{
    uint8_t item = 1;
    uint8_t into = 0;
    TestByteQueue queue;

    EXPECT_TRUE( queue.IsEmpty() );

    for ( uint8_t i = 0; i < 20; i++ )
    {
        queue.Add( &item, 1 );
        ASSERT_EQ( queue.Count(), 1 );
        queue.Remove( &into, 1 );
        EXPECT_TRUE( queue.IsEmpty() );
    }
}

HJ_DEATH_TEST_F( TestMinQueue, TestAdvanceTo )
{
    MinQueue<uint8_t, 10> queue;

    EXPECT_TRUE( queue.IsEmpty() );

    uint8_t* const pstart = queue.Head();

    // Test advancing the queue head
    queue.AdvanceTo( 6 );
    EXPECT_EQ( queue.Head() - pstart, 6 );

    // Test advancing queue head past the limit
    ASSERT_HJ_DEBUG_ASSERTS( queue.AdvanceTo( 100 ) );
    EXPECT_EQ( queue.Head() - pstart, 6 );
}

TEST_F( TestMinQueue, TestIteratorEmpty )
{
    TestByteQueue queue;
    for ( auto& item : queue )
    {
        // Shouldn't get here!
        EXPECT_TRUE( false );
    }
}

TEST_F( TestMinQueue, TestIterator )
{
    TestByteQueue queue;
    ( *queue.Head() ) = 1;
    queue.Enqueue();
    ( *queue.Head() ) = 2;
    queue.Enqueue();
    ( *queue.Head() ) = 3;
    queue.Enqueue();
    ( *queue.Head() ) = 4;
    queue.Enqueue();
    uint32_t i = 1;
    for ( auto& item : queue )
    {
        EXPECT_EQ( item, i );
        i++;
    }
    EXPECT_EQ( i, 5 );
}
