///
/// Test the SortedQueue collection.
///
/// @file   TestSortedQueue.cpp
/// @date   18/06/2008
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "HamRTime/Collections/SortedBufferQueue.h"

using namespace HamJet::RTE::Timing;

class TestSortedBufferQueue : public testing::Test
{
protected:
    static const uint32_t QueueCapacity = 100;
    /// A sortable, perishable TestingBuffer containing an id and some data.
    /// Sorted by the data as the id should be unique.
    class TestingBuffer : public HamJet::RTE::Collections::Buffer
    {
    public:
        TestingBuffer() {}
        TestingBuffer( uint32_t data, uint32_t tracker )
        {
            DataContent = data;
            id = tracker;
        }

        uint32_t SortValue()
        {
            return DataContent;
        }
        void SetLastUpdate( uint32_t time )
        {
            _lastUpdate = time;
        }

        uint32_t LastUpdate()
        {
            return _lastUpdate;
        }
        uint8_t DataContent;
        uint8_t id;

    private:
        uint32_t _lastUpdate;
    };

    class TestingQueue : public HamJet::RTE::Collections::SortedBufferQueue<TestingBuffer>
    {
    public:
        TestingQueue()
            : HamJet::RTE::Collections::SortedBufferQueue<TestingBuffer>( QueueCapacity )
        {}
    };

    HamJet::RTE::Collections::BufferListNode* FirstUsedBuffer( const TestingQueue& testQueue )
    {
        return testQueue._usedNodes.First();
    }

    HamJet::RTE::Collections::BufferListNode* LastUsedBuffer( const TestingQueue& testQueue )
    {
        return testQueue._usedNodes.Last();
    }
};
// Force the generation of the class templates so that coverage will work
template class HamJet::RTE::Collections::SortedBufferQueue<TestSortedBufferQueue::TestingBuffer>;

TEST_F( TestSortedBufferQueue, TestEnqueue )
{
    TestingQueue testQueue;

    TestingBuffer* buf = new TestingBuffer();
    buf->DataContent = 6;

    testQueue.Enqueue( *buf );

    // Queue is 6
    ASSERT_EQ( testQueue.Count(), 1 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 6 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 6 );

    TestingBuffer* buf2 = new TestingBuffer();
    buf2->DataContent = 6;

    testQueue.Enqueue( *buf2 );

    // Queue is 6 6
    ASSERT_EQ( testQueue.Count(), 2 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 6 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 6 );

    TestingBuffer* buf3 = new TestingBuffer();
    buf3->DataContent = 2;

    testQueue.Enqueue( *buf3 );

    // Queue is 2 6 6
    ASSERT_EQ( testQueue.Count(), 3 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 2 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 6 );


    TestingBuffer* buf4 = new TestingBuffer();
    buf4->DataContent = 7;

    testQueue.Enqueue( *buf4 );

    // Queue is 2 6 6 7
    ASSERT_EQ( testQueue.Count(), 4 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 2 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    TestingBuffer* buf5 = new TestingBuffer();
    buf5->DataContent = 7;

    testQueue.Enqueue( *buf5 );

    // Queue is 2 6 6 7 7
    ASSERT_EQ( testQueue.Count(), 5 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 2 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    TestingBuffer* buf6 = new TestingBuffer();
    buf6->DataContent = 0;

    testQueue.Enqueue( *buf6 );

    // Queue is 0 2 6 6 7 7
    ASSERT_EQ( testQueue.Count(), 6 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 0 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    TestingBuffer* buf7 = new TestingBuffer();
    buf7->DataContent = 3;

    testQueue.Enqueue( *buf7 );

    // Queue is 0 2 3 6 6 7 7
    ASSERT_EQ( testQueue.Count(), 7 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 0 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    TestingBuffer* buf8 = new TestingBuffer();
    buf8->DataContent = 5;

    testQueue.Enqueue( *buf8 );

    // Queue is 0 2 3 5 6 6 7 7
    ASSERT_EQ( testQueue.Count(), 8 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 0 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    TestingBuffer* buf9 = new TestingBuffer();
    buf9->DataContent = 4;

    testQueue.Enqueue( *buf9 );

    // Queue is 0 2 3 4 5 6 6 7 7
    ASSERT_EQ( testQueue.Count(), 9 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 0 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );


    TestingBuffer* buf10 = testQueue.Dequeue();
    // Queue is 2 3 4 5 6 6 7 7
    ASSERT_EQ( testQueue.Count(), 8 );
    ASSERT_EQ( buf10->DataContent, 0 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 2 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    buf10 = testQueue.Dequeue();
    // Queue is 3 4 5 6 6 7 7
    ASSERT_EQ( testQueue.Count(), 7 );
    ASSERT_EQ( buf10->DataContent, 2 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 3 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    buf10 = testQueue.Dequeue();
    // Queue is 4 5 6 6 7 7
    ASSERT_EQ( testQueue.Count(), 6 );
    ASSERT_EQ( buf10->DataContent, 3 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 4 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    buf10 = testQueue.Dequeue();
    // Queue is 5 6 6 7 7
    ASSERT_EQ( testQueue.Count(), 5 );
    ASSERT_EQ( buf10->DataContent, 4 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 5 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    buf10 = testQueue.Dequeue();
    // Queue is 6 6 7 7
    ASSERT_EQ( testQueue.Count(), 4 );
    ASSERT_EQ( buf10->DataContent, 5 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 6 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    buf10 = testQueue.Dequeue();
    // Queue is 6 7 7
    ASSERT_EQ( testQueue.Count(), 3 );
    ASSERT_EQ( buf10->DataContent, 6 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 6 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    buf10 = testQueue.Dequeue();
    // Queue is 7 7
    ASSERT_EQ( testQueue.Count(), 2 );
    ASSERT_EQ( buf10->DataContent, 6 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 7 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    buf10 = testQueue.Dequeue();
    // Queue is 7
    ASSERT_EQ( testQueue.Count(), 1 );
    ASSERT_EQ( buf10->DataContent, 7 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 7 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    buf10 = testQueue.Dequeue();
    // Queue is empty
    ASSERT_EQ( testQueue.Count(), 0 );
    ASSERT_EQ( buf10->DataContent, 7 );
    ASSERT_EQ( testQueue.Peek(), nullptr );
    ASSERT_EQ( testQueue.PeekTail(), nullptr );
}

TEST_F( TestSortedBufferQueue, TestEnqueueStuffInMiddle )
{
    TestingBuffer* output = new TestingBuffer();

    TestingBuffer* buf = new TestingBuffer();
    TestingBuffer* buf2 = new TestingBuffer();
    TestingBuffer* buf3 = new TestingBuffer();
    TestingBuffer* buf4 = new TestingBuffer();
    TestingBuffer* buf5 = new TestingBuffer();
    TestingBuffer* buf6 = new TestingBuffer();
    TestingBuffer* buf7 = new TestingBuffer();
    TestingBuffer* buf8 = new TestingBuffer();

    TestingQueue testQueue;

    buf->DataContent = 3;
    testQueue.Enqueue( *buf );

    // Queue is 3
    ASSERT_EQ( testQueue.Count(), 1 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 3 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 3 );

    buf2->DataContent = 6;
    testQueue.Enqueue( *buf2 );

    // Queue is 3 6
    ASSERT_EQ( testQueue.Count(), 2 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 3 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 6 );

    buf3->DataContent = 4;
    testQueue.Enqueue( *buf3 );

    // Queue is 3 4 6
    ASSERT_EQ( testQueue.Count(), 3 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 3 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 6 );

    output = testQueue.Dequeue();

    // Queue is 4 6
    ASSERT_EQ( testQueue.Count(), 2 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 4 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 6 );

    buf4->DataContent = 5;
    testQueue.Enqueue( *buf4 );

    // Queue is 4 5 6
    ASSERT_EQ( testQueue.Count(), 3 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 4 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 6 );

    output = testQueue.Dequeue();

    // Queue is 5 6
    ASSERT_EQ( testQueue.Count(), 2 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 5 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 6 );

    buf5->DataContent = 7;
    testQueue.Enqueue( *buf5 );

    // Queue is 5 6 7
    ASSERT_EQ( testQueue.Count(), 3 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 5 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    buf6->DataContent = 1;
    testQueue.Enqueue( *buf6 );

    // Queue is 1 5 6 7
    ASSERT_EQ( testQueue.Count(), 4 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 1 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    buf7->DataContent = 2;
    testQueue.Enqueue( *buf7 );

    // Queue is 1 2 5 6 7
    ASSERT_EQ( testQueue.Count(), 5 );

    HamJet::RTE::Collections::BufferListNode* phead = FirstUsedBuffer(testQueue);
    HamJet::RTE::Collections::BufferListNode* ptail = LastUsedBuffer( testQueue );

    TestingBuffer* testBuf = ( TestingBuffer* )( ( ( HamJet::RTE::Collections::BufferListNode* )( phead )->pNext )->pItem );
    TestingBuffer* testBuf2 = ( TestingBuffer* )( ( ( HamJet::RTE::Collections::BufferListNode* )( ptail )->pPrevious )->pItem );

    ASSERT_EQ( testBuf->DataContent, 2 );
    ASSERT_EQ( testBuf2->DataContent, 6 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 1 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    output = testQueue.Dequeue();

    ASSERT_EQ( output->DataContent, 1 );

    output = testQueue.Dequeue();

    ASSERT_EQ( output->DataContent, 2 );

    output = testQueue.Dequeue();

    ASSERT_EQ( output->DataContent, 5 );

    // Queue is 6 7
    ASSERT_EQ( testQueue.Count(), 2 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 6 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    testQueue.Enqueue( *output );

    // Queue is 5 6 7
    ASSERT_EQ( testQueue.Count(), 3 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 5 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    buf8->DataContent = 3;
    testQueue.Enqueue( *buf8 );

    // Queue is 3 5 6 7
    ASSERT_EQ( testQueue.Count(), 4 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 3 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    output = testQueue.Dequeue();

    ASSERT_EQ( output->DataContent, 3 );

    output = testQueue.Dequeue();

    ASSERT_EQ( output->DataContent, 5 );

    output = testQueue.Dequeue();

    ASSERT_EQ( output->DataContent, 6 );

    // buf7 has an identifier of 2
    testQueue.Enqueue( *buf7 );

    // Queue is 2 7
    ASSERT_EQ( testQueue.Count(), 2 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 2 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    output = testQueue.Dequeue();

    ASSERT_EQ( output->DataContent, 2 );

    output = testQueue.Dequeue();

    ASSERT_EQ( output->DataContent, 7 );

    // Queue is empty
    ASSERT_EQ( testQueue.Count(), 0 );

    // buf3 has an identifier of 4
    testQueue.Enqueue( *buf3 );

    // buf4 has an identifier of 5
    testQueue.Enqueue( *buf4 );

    // Queue is 4 5
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 4 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 5 );

    // buf7 has an identifier of 2
    testQueue.Enqueue( *buf7 );

    // Queue is 2 4 5
    ASSERT_EQ( testQueue.Count(), 3 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 2 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 5 );

    // buf2 has an identifier of 6
    testQueue.Enqueue( *buf2 );

    // Set buf to have an identifier of 4
    buf->DataContent = 4;
    testQueue.Enqueue( *buf );

    // Queue is 2 4 4 5 6
    ASSERT_EQ( testQueue.Count(), 5 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 2 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 6 );

    // Set buf5 to have an identifier of 6
    buf5->DataContent = 6;
    testQueue.Enqueue( *buf5 );

    // Queue is 2 4 4 5 6 6
    ASSERT_EQ( testQueue.Count(), 6 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 2 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 6 );

    HamJet::RTE::Collections::BufferListNode* pnode = FirstUsedBuffer( testQueue );
    testBuf = ( TestingBuffer* )( ( ( HamJet::RTE::Collections::BufferListNode* )( pnode->pNext ) )->pItem );

    ASSERT_EQ( testBuf->DataContent, 4 );

    pnode = ( HamJet::RTE::Collections::BufferListNode* ) pnode->pNext;
    testBuf = ( TestingBuffer* )( ( ( HamJet::RTE::Collections::BufferListNode* )( pnode->pNext ) )->pItem );

    ASSERT_EQ( testBuf->DataContent, 4 );

    pnode = ( HamJet::RTE::Collections::BufferListNode* ) pnode->pNext;
    testBuf = ( TestingBuffer* )( ( ( HamJet::RTE::Collections::BufferListNode* )( pnode->pNext ) )->pItem );

    ASSERT_EQ( testBuf->DataContent, 5 );
}

TEST_F( TestSortedBufferQueue, TestDequeue )
{
    TestingQueue testQueue;

    TestingBuffer* output;

    TestingBuffer* buf = new TestingBuffer();
    TestingBuffer* buf2 = new TestingBuffer();
    TestingBuffer* buf3 = new TestingBuffer();
    TestingBuffer* buf4 = new TestingBuffer();
    TestingBuffer *buf5 = new TestingBuffer();

    // Add one with identifier of 1
    buf->DataContent = 1;
    testQueue.Enqueue( *buf );
    ASSERT_EQ( testQueue.Count(), 1 );

    // Remove it  again
    output = testQueue.Dequeue();
    ASSERT_EQ( output->DataContent, 1 );

    // Add one with identifier of 7
    buf2->DataContent = 7;
    testQueue.Enqueue( *buf2 );

    // Add one with identifier of 4
    buf3->DataContent = 4;
    testQueue.Enqueue( *buf3 );

    // Queue is 4 7
    ASSERT_EQ( testQueue.Count(), 2 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 4 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 7 );

    // Output should have identifier of 4
    output = testQueue.Dequeue();
    ASSERT_EQ( testQueue.Count(), 1 );
    ASSERT_EQ( output->DataContent, 4 );

    // Output should have identifier of 7
    output = testQueue.Dequeue();
    ASSERT_EQ( testQueue.Count(), 0 );
    ASSERT_EQ( output->DataContent, 7 );

    // Try to dequeue one off an empty buffer just to see what happens
    output = testQueue.Dequeue();

    ASSERT_EQ( testQueue.Count(), 0 );
    ASSERT_EQ( output, nullptr );

    buf4->DataContent = 6;
    testQueue.Enqueue( *buf4 );

    // Queue is 6
    ASSERT_EQ( testQueue.Count(), 1 );
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 6 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 6 );

    output = testQueue.Dequeue();

    // Queue is empty again
    ASSERT_EQ( testQueue.Count(), 0 );
    ASSERT_EQ( testQueue.Peek(), nullptr );
    ASSERT_EQ( testQueue.PeekTail(), nullptr );
    ASSERT_EQ( output->DataContent, 6 );

    // Prod it with a stick anyway
    output = testQueue.Dequeue();
    ASSERT_EQ( output, nullptr );
    output = testQueue.Dequeue();
    ASSERT_EQ( output, nullptr );

    buf2->DataContent = 5;
    testQueue.Enqueue( *buf2 );
    buf->DataContent = 3;
    testQueue.Enqueue( *buf );

    // Queue is 3 5
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 3 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 5 );

    // Clear queue
    testQueue.Dequeue();
    testQueue.Dequeue();

    // Add those buffers back in the opposite order.
    testQueue.Enqueue( *buf );
    testQueue.Enqueue( *buf2 );

    // Queue is still 3 5 regardless
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 3 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 5 );

    buf5->DataContent = 4;
    testQueue.Enqueue( *buf5 );

    // Queue is 3 4 5
    ASSERT_EQ( ( testQueue.Peek() )->DataContent, 3 );
    ASSERT_EQ( ( testQueue.PeekTail() )->DataContent, 5 );
}

TEST_F( TestSortedBufferQueue, TestEnqueueChronologicalOrder )
{
    TestingQueue testQueue;

    TestingBuffer* buffer1 = new TestingBuffer( 1, 10 );
    TestingBuffer* buffer2 = new TestingBuffer( 3, 20 );
    TestingBuffer* buffer3 = new TestingBuffer( 5, 30 );
    TestingBuffer* buffer4 = new TestingBuffer( 1, 40 );
    TestingBuffer* buffer5 = new TestingBuffer( 3, 50 );
    TestingBuffer* buffer6 = new TestingBuffer( 5, 60 );
    TestingBuffer* buffer7 = new TestingBuffer( 1, 70 );
    TestingBuffer* buffer8 = new TestingBuffer( 3, 80 );
    TestingBuffer* buffer9 = new TestingBuffer( 5, 90 );

    ASSERT_EQ( testQueue.Enqueue( *buffer1 ), true );
    ASSERT_EQ( testQueue.Enqueue( *buffer2 ), true );
    ASSERT_EQ( testQueue.Enqueue( *buffer3 ), true );
    ASSERT_EQ( testQueue.Enqueue( *buffer4 ), true );
    ASSERT_EQ( testQueue.Enqueue( *buffer5 ), true );
    ASSERT_EQ( testQueue.Enqueue( *buffer6 ), true );
    ASSERT_EQ( testQueue.Enqueue( *buffer7 ), true );
    ASSERT_EQ( testQueue.Enqueue( *buffer8 ), true );
    ASSERT_EQ( testQueue.Enqueue( *buffer9 ), true );

    TestingBuffer* output;

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 10 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 40 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 70 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 20 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 50 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 80 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 30 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 60 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 90 );
}

TEST_F( TestSortedBufferQueue, TestRequeueInEmpty )
{
    TestingQueue testQueue;

    TestingBuffer* buffer1 = new TestingBuffer( 1, 10 );

    ASSERT_EQ( testQueue.Requeue( *buffer1 ), true );

    ASSERT_EQ( testQueue.Count(), 1 );

    TestingBuffer* output;

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 10 );
}

TEST_F( TestSortedBufferQueue, TestRequeueWithTopPriority )
{
    TestingQueue testQueue;

    TestingBuffer* buffer1 = new TestingBuffer( 1, 10 );
    TestingBuffer* buffer2 = new TestingBuffer( 2, 20 );
    TestingBuffer* buffer3 = new TestingBuffer( 3, 30 );
    TestingBuffer* buffer4 = new TestingBuffer( 5, 40 );
    TestingBuffer* buffer5 = new TestingBuffer( 5, 50 );

    ASSERT_EQ( testQueue.Requeue( *buffer3 ), true );
    ASSERT_EQ( testQueue.Requeue( *buffer2 ), true );
    ASSERT_EQ( testQueue.Requeue( *buffer5 ), true );
    ASSERT_EQ( testQueue.Requeue( *buffer4 ), true );

    ASSERT_EQ( testQueue.Requeue( *buffer1 ), true );

    TestingBuffer* output;

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 10 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 20 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 30 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 40 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 50 );
}

TEST_F( TestSortedBufferQueue, TestRequeueWithLowestPriority )
{
    TestingQueue testQueue;

    TestingBuffer* buffer1 = new TestingBuffer( 1, 10 );
    TestingBuffer* buffer2 = new TestingBuffer( 2, 20 );
    TestingBuffer* buffer3 = new TestingBuffer( 3, 30 );
    TestingBuffer* buffer4 = new TestingBuffer( 5, 40 );
    TestingBuffer* buffer5 = new TestingBuffer( 5, 50 );

    ASSERT_EQ( testQueue.Requeue( *buffer1 ), true );
    ASSERT_EQ( testQueue.Requeue( *buffer2 ), true );
    ASSERT_EQ( testQueue.Requeue( *buffer3 ), true );
    ASSERT_EQ( testQueue.Requeue( *buffer4 ), true );

    ASSERT_EQ( testQueue.Requeue( *buffer5 ), true );

    TestingBuffer* output;

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 10 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 20 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 30 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 50 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 40 );
}

TEST_F( TestSortedBufferQueue, TestRequeueInMiddle )
{
    TestingQueue testQueue;

    TestingBuffer* buffer1 = new TestingBuffer( 1, 10 );
    TestingBuffer* buffer2 = new TestingBuffer( 2, 20 );
    TestingBuffer* buffer3 = new TestingBuffer( 3, 30 );
    TestingBuffer* buffer4 = new TestingBuffer( 5, 51 );
    TestingBuffer* buffer5 = new TestingBuffer( 5, 52 );
    TestingBuffer* buffer6 = new TestingBuffer( 5, 53 );
    TestingBuffer* buffer7 = new TestingBuffer( 6, 60 );

    ASSERT_EQ( testQueue.Requeue( *buffer1 ), true );
    ASSERT_EQ( testQueue.Requeue( *buffer2 ), true );
    ASSERT_EQ( testQueue.Requeue( *buffer3 ), true );
    ASSERT_EQ( testQueue.Requeue( *buffer5 ), true );
    ASSERT_EQ( testQueue.Requeue( *buffer6 ), true );
    ASSERT_EQ( testQueue.Requeue( *buffer7 ), true );

    ASSERT_EQ( testQueue.Requeue( *buffer4 ), true );

    TestingBuffer* output;

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 10 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 20 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 30 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 51 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 53 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 52 );

    output = testQueue.Dequeue();

    ASSERT_NE( output, nullptr );
    ASSERT_EQ( output->id, 60 );

}

TEST_F( TestSortedBufferQueue, TestEnqueueLowPriorityFailsWhenFull )
{
    TestingQueue testQueue = TestingQueue();
    for ( uint8_t i = 0; i < QueueCapacity; i++ )
    {
        TestingBuffer* newBuffer = new TestingBuffer( 10, i );
        testQueue.Enqueue( *newBuffer );
    }
    ASSERT_EQ( testQueue.Count(), QueueCapacity );
    TestingBuffer* guineaPig = new TestingBuffer( 11, 101 );
    ASSERT_EQ( testQueue.Enqueue( *guineaPig ), false );
    ASSERT_EQ( testQueue.Count(), QueueCapacity );
}

TEST_F( TestSortedBufferQueue, TestEnqueueHighPriorityReplacementWhenFull )
{
    TestingQueue testQueue = TestingQueue();
    for ( uint8_t i = 0; i < QueueCapacity; i++ )
    {
        TestingBuffer* newBuffer = new TestingBuffer( 10, i );
        testQueue.Enqueue( *newBuffer );
    }
    ASSERT_EQ( testQueue.Count(), QueueCapacity );
    TestingBuffer* guineaPig = new TestingBuffer( 9, 101 );
    ASSERT_EQ( testQueue.Enqueue( *guineaPig ), true );
    ASSERT_EQ( testQueue.Count(), QueueCapacity );
}

TEST_F( TestSortedBufferQueue, TestRemoveOldBuffers )
{
    TestingQueue testQueue = TestingQueue();
    for ( uint8_t i = 0; i < QueueCapacity; i++ )
    {
        TestingBuffer* newBuffer = new TestingBuffer( 10, i );
        // Last update will be @ticks 0..99 if SystemTick starts at 0 (which it should)
        newBuffer->SetLastUpdate( HamJet::RTE::Timing::SystemTick::GetTickCount() );
        MockSystemTick::Tick();
        testQueue.Enqueue( *newBuffer );
    }
    ASSERT_EQ( testQueue.Count(), QueueCapacity );
    // Remove buffers 'older' than 50 ticks
    testQueue.RemoveOldBuffers( 50 );
    ASSERT_EQ( testQueue.Count(), QueueCapacity - 50 );
    // Remove buffers 'older' than 1 ticks
    testQueue.RemoveOldBuffers( 1 );
    ASSERT_EQ( testQueue.Count(), 1 );
    MockSystemTick::Tick();
    testQueue.RemoveOldBuffers( 1 );
    ASSERT_EQ( testQueue.Count(), 0 );
}

TEST_F( TestSortedBufferQueue, TestTailManipulation )
{
    TestingQueue testQueue = TestingQueue();
    TestingBuffer* newBuffer = new TestingBuffer( 10, 1 );
    testQueue.Enqueue( *newBuffer );
    ASSERT_EQ( testQueue.PeekTail()->SortValue(), 10 );

    newBuffer = new TestingBuffer( 20, 2 );
    testQueue.Enqueue( *newBuffer );
    ASSERT_EQ( testQueue.PeekTail()->SortValue(), 20 );

    newBuffer = new TestingBuffer( 30, 3 );
    testQueue.Enqueue( *newBuffer );
    ASSERT_EQ( testQueue.PeekTail()->SortValue(), 30 );

    newBuffer = new TestingBuffer( 40, 4 );
    testQueue.Enqueue( *newBuffer );
    ASSERT_EQ( testQueue.PeekTail()->SortValue(), 40 );

    newBuffer = new TestingBuffer( 30, 5 );
    testQueue.Enqueue( *newBuffer );
    ASSERT_EQ( testQueue.PeekTail()->SortValue(), 40 );

    newBuffer = new TestingBuffer( 42, 6 );
    testQueue.Enqueue( *newBuffer );
    ASSERT_EQ( testQueue.PeekTail()->SortValue(), 42 );

    TestingBuffer* pulledBuffer = testQueue.Unqueue();
    ASSERT_EQ( testQueue.PeekTail()->SortValue(), 40 );
    // 'pulledBuffer' has already had it's Reference Count decremented! Artificially add one back...
    pulledBuffer->RegisterClaim();
    testQueue.Enqueue( *pulledBuffer );
    ASSERT_EQ( testQueue.PeekTail()->SortValue(), 42 );
    ASSERT_EQ( testQueue.PeekTail()->ReferenceCount(), 2 );
    // Now release the artificial Reference Count 'cos it's safely back in a queue...
    pulledBuffer->ReleaseClaim();
    ASSERT_EQ( testQueue.PeekTail()->ReferenceCount(), 1 );

    // now pull the tail off repeatedly until the queue is empty
    pulledBuffer = testQueue.Unqueue();
    ASSERT_EQ( pulledBuffer->id, 6 );
    pulledBuffer = testQueue.Unqueue();
    ASSERT_EQ( pulledBuffer->id, 4 );
    pulledBuffer = testQueue.Unqueue();
    ASSERT_EQ( pulledBuffer->id, 5 );
    pulledBuffer = testQueue.Unqueue();
    ASSERT_EQ( pulledBuffer->id, 3 );
    pulledBuffer = testQueue.Unqueue();
    ASSERT_EQ( pulledBuffer->id, 2 );
    pulledBuffer = testQueue.Unqueue();
    ASSERT_EQ( pulledBuffer->id, 1 );
    ASSERT_EQ( testQueue.Count(), 0 );
    pulledBuffer = testQueue.Unqueue();
    ASSERT_EQ( pulledBuffer, nullptr );
    ASSERT_EQ( testQueue.Count(), 0 );
}
