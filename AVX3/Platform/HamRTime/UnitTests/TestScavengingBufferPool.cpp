///
/// Test the Scavenging Buffer Pool implementation.
///
/// @file   TestScavengingBufferPool.cpp
/// @date   9/11/2015
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "HamRTime/Collections/ScavengingBufferPool.h"
#include "HamRTime/Collections/SortedBufferQueue.h"

using namespace HamJet::RTE::Timing;

class TestScavengingBufferPool : public testing::Test
{
protected:
    static const uint32_t QueueCapacity = 100;

    /// A sortable, perishable TestBuffer containing an id and some data.
    /// Sorted by the data as the id should be unique.
    class TestingBuffer : public HamJet::RTE::Collections::Buffer
    {
    public:
        TestingBuffer() {}
        TestingBuffer( uint32_t data, uint32_t tracker ) : _lastUpdate(0)
        {
            DataUnit = data;
            ID = tracker;
        }

        uint32_t SortValue()
        {
            return DataUnit;
        }
        void SetLastUpdate( uint32_t time )
        {
            _lastUpdate = time;
        }
        uint8_t DataUnit;
        uint8_t ID;

        uint32_t LastUpdate()
        {
            return _lastUpdate;
        }

    private:
        uint32_t _lastUpdate;
    };

    class TestingQueue : public HamJet::RTE::Collections::SortedBufferQueue<TestingBuffer>
    {
    public:
        TestingQueue()
            : SortedBufferQueue<TestingBuffer>( QueueCapacity )
        {}
    };

    template<uint32_t ScavengeQueueCapacity>
    using ScavengingPool = HamJet::RTE::Collections::ScavengingBufferPool<TestingBuffer, QueueCapacity, ScavengeQueueCapacity>;

    template<uint32_t ScavengeQueueCapacity>
    uint32_t ScavengeQueueCapacity( const ScavengingPool<ScavengeQueueCapacity>& pool )
    {
        return pool._scavengeQueues.Capacity();
    }

    template<uint32_t ScavengeQueueCapacity>
    uint32_t ScavengeQueueCount( const ScavengingPool<ScavengeQueueCapacity>& pool )
    {
        return pool._scavengeQueues.Count();
    }

    template<uint32_t ScavengeQueueCapacity>
    bool ScavengeQueueIsFull( const ScavengingPool<ScavengeQueueCapacity>& pool )
    {
        return ( pool._scavengeQueues.FreeSpace() == 0 );
    }

    template<uint32_t ScavengeQueueCapacity>
    bool ScavengeQueueIsEmpty( const ScavengingPool<ScavengeQueueCapacity>& pool )
    {
        return ( pool._scavengeQueues.Count() == 0 );
    }
};

TEST_F( TestScavengingBufferPool, TestInitWithOneCapacity )
{
    ScavengingPool<1> pool;
    ASSERT_EQ( ScavengeQueueCapacity( pool ), 1 );
}

TEST_F( TestScavengingBufferPool, TestInitWithMultipleCapacity )
{

    ScavengingPool<4> pool;
    ASSERT_EQ( ScavengeQueueCapacity( pool ), 4 );
}

TEST_F( TestScavengingBufferPool, TestAddOneScavengeQueueWithOneCapacity )
{

    ScavengingPool<1> pool;
    ASSERT_TRUE( ScavengeQueueIsEmpty( pool ) );
    TestingQueue* testQ = new TestingQueue();
    pool.AddScavengeQueue( *testQ );
    ASSERT_EQ( ScavengeQueueCount( pool ), 1 );
    ASSERT_TRUE( ScavengeQueueIsFull( pool ) );
}

TEST_F( TestScavengingBufferPool, TestAddTwoScavengeQueuesWithOneCapacity )
{

    ScavengingPool<1> pool;
    TestingQueue* testQ1 = new TestingQueue();
    TestingQueue* testQ2 = new TestingQueue();
    pool.AddScavengeQueue( *testQ1 );
    ASSERT_EQ( ScavengeQueueCount( pool ), 1 );
    ASSERT_TRUE( ScavengeQueueIsFull( pool ) );
    pool.AddScavengeQueue( *testQ2 );
    ASSERT_EQ( ScavengeQueueCount( pool ), 1 );
    ASSERT_TRUE( ScavengeQueueIsFull( pool ) );
    // Pending: test that it dropped the new one and kept the old one...
}

TEST_F( TestScavengingBufferPool, TestAddOneScavengeQueueAtATimeUntilFull )
{

    ScavengingPool<4> pool;
    TestingQueue* testQ1 = new TestingQueue();
    TestingQueue* testQ2 = new TestingQueue();
    TestingQueue* testQ3 = new TestingQueue();
    TestingQueue* testQ4 = new TestingQueue();
    pool.AddScavengeQueue( *testQ1 );
    ASSERT_EQ( ScavengeQueueCount( pool ), 1 );
    ASSERT_TRUE( ScavengeQueueIsFull( pool ) == 0 );
    pool.AddScavengeQueue( *testQ2 );
    ASSERT_EQ( ScavengeQueueCount( pool ), 2 );
    pool.AddScavengeQueue( *testQ3 );
    ASSERT_EQ( ScavengeQueueCount( pool ), 3 );
    pool.AddScavengeQueue( *testQ4 );
    ASSERT_EQ( ScavengeQueueCount( pool ), 4 );
    ASSERT_TRUE( ScavengeQueueIsFull( pool ) == 1 );
}

TEST_F( TestScavengingBufferPool, TestClaimNoArgs )
{

    ScavengingPool<1> pool;
    TestingBuffer* testBuffer = pool.Claim();
    ASSERT_EQ( testBuffer->ReferenceCount(), 1 );
    ASSERT_EQ( pool.Count(), QueueCapacity - 1 );
    testBuffer->ReleaseClaim();
}

TEST_F( TestScavengingBufferPool, TestScavengingClaim )
{
    uint32_t id = 42;

    ScavengingPool<1> pool;
    TestingBuffer* testBuffer = pool.Claim( id );
    ASSERT_EQ( pool.Count(), QueueCapacity - 1 );
    testBuffer->ReleaseClaim();
}

TEST_F( TestScavengingBufferPool, TestScavenge )
{

    ScavengingPool<1> pool;
    TestingQueue* bufferHogQ = new TestingQueue();

    pool.AddScavengeQueue( *bufferHogQ );

    // Claim all the CAN frame buffers of the pool and put them on the bufferHogQ
    for ( uint32_t i = 0; i < QueueCapacity; i++ )
    {
        TestingBuffer* pCANFrameBuffer = pool.Claim( 2 );
        ASSERT_TRUE( pCANFrameBuffer != nullptr );
        if ( pCANFrameBuffer != nullptr )
        {
            pCANFrameBuffer->DataUnit = ( 2 );
        }
        ASSERT_TRUE( bufferHogQ->Enqueue( *pCANFrameBuffer ) );
        ASSERT_EQ( bufferHogQ->Count(), i + 1 );
        // Release the initial claim now that the Buffer is in a Queue
        if ( pCANFrameBuffer != nullptr )
        {
            pCANFrameBuffer->ReleaseClaim();
        }
    }

    uint32_t removedFromHog = 0;
    // if we now ask on behalf of a super high priority frame we should get it from the bufferHogQ
    TestingBuffer* pCANFrameBuffer1 = pool.Claim( 0 );
    ASSERT_TRUE( pCANFrameBuffer1 != nullptr );
    if ( pCANFrameBuffer1 != nullptr )
    {
        pCANFrameBuffer1->DataUnit = ( 0 );
    }
    ASSERT_EQ( bufferHogQ->Count(), QueueCapacity - ++removedFromHog );
    //WLF:-CSR-: DON'T Release it back to the Pool yet...

    // a new frame of the same priority as the rest should ALSO get it from the bufferHogQ
    TestingBuffer* pCANFrameBuffer2 = pool.Claim( 2 );
    ASSERT_TRUE( pCANFrameBuffer2 != nullptr );
    if ( pCANFrameBuffer2 != nullptr )
    {
        pCANFrameBuffer2->DataUnit = ( 2 );
    }
    ASSERT_EQ( bufferHogQ->Count(), QueueCapacity - ++removedFromHog );
    //WLF:-CSR-: DON'T Release it back to the Pool yet...

    // but a frame with a lower priority than everything else doesn't stand a chance
    TestingBuffer* pCANFrameBuffer3 = pool.Claim( 3 );
    ASSERT_TRUE( pCANFrameBuffer3 == nullptr );
    // didn't take anything from the bufferHogQ this time
    ASSERT_EQ( bufferHogQ->Count(), QueueCapacity - removedFromHog );
    // neither does a frame that is attempted to be claimed by a non scavenging claim...
    pCANFrameBuffer3 = pool.Claim();
    ASSERT_TRUE( pCANFrameBuffer3 == nullptr );
    // didn't take anything from the bufferHogQ this time
    ASSERT_EQ( bufferHogQ->Count(), QueueCapacity - removedFromHog );

    //WLF:-CSR-: NOW release everything back to the Pool
    pCANFrameBuffer1->ReleaseClaim();
    pCANFrameBuffer2->ReleaseClaim();
    while ( bufferHogQ->Count() > 0 )
    {
        TestingBuffer* pCANFrameBuffer = bufferHogQ->Dequeue( true );
        ASSERT_TRUE( pCANFrameBuffer != nullptr );
        ASSERT_EQ( bufferHogQ->Count(), QueueCapacity - ++removedFromHog );
    }
    // just make sure we released everything we claimed in this test
    ASSERT_EQ( removedFromHog, QueueCapacity );
}

TEST_F( TestScavengingBufferPool, TestRecoverBuffers )
{

    ScavengingPool<1> pool;
    TestingQueue* bufferHogQ = new TestingQueue();

    pool.AddScavengeQueue( *bufferHogQ );

    // Claim all the CAN frame buffers of the pool and put them on the bufferHogQ
    TestingBuffer *pCANFrameBuffer;
    for ( uint32_t i = 0; i < QueueCapacity; i++ )
    {
        pCANFrameBuffer = pool.Claim( 2 );
        ASSERT_TRUE( pCANFrameBuffer != nullptr );
        if ( pCANFrameBuffer != nullptr )
        {
            pCANFrameBuffer->DataUnit = ( 2 );
        }
        ASSERT_TRUE( bufferHogQ->Enqueue( *pCANFrameBuffer ) );
        ASSERT_EQ( bufferHogQ->Count(), i + 1 );
        // Release the initial claim now that the Buffer is in a Queue
        if ( pCANFrameBuffer != nullptr )
        {
            pCANFrameBuffer->ReleaseClaim();
        }
    }
    for ( uint32_t i = 0; i < QueueCapacity; i++ )
    {
        pCANFrameBuffer = bufferHogQ->Dequeue( true );
        ASSERT_EQ( bufferHogQ->Count(), QueueCapacity - ( i + 1 ) );
    }
    ASSERT_EQ( pool.Count(), 100 );
}

TEST_F( TestScavengingBufferPool, TestRecoverBuffersIncludingScavengeQueues )
{

    ScavengingPool<1> pool;
    TestingQueue* bufferHogQ = new TestingQueue();

    pool.AddScavengeQueue( *bufferHogQ );

    // Claim all the CAN frame buffers of the pool and put them on the bufferHogQ
    TestingBuffer *pCANFrameBuffer;
    for ( uint32_t i = 0; i < QueueCapacity; i++ )
    {
        pCANFrameBuffer = pool.Claim( 2 );
        ASSERT_TRUE( pCANFrameBuffer != nullptr );
        if ( pCANFrameBuffer != nullptr )
        {
            pCANFrameBuffer->DataUnit = ( 2 );
        }
        ASSERT_TRUE( bufferHogQ->Enqueue( *pCANFrameBuffer ) );
        ASSERT_EQ( bufferHogQ->Count(), i + 1 );
        // Release the initial claim now that the Buffer is in a Queue
        if ( pCANFrameBuffer != nullptr )
        {
            pCANFrameBuffer->ReleaseClaim();
        }
    }
    // Release every 2nd buffer, and advance time
    for ( uint32_t i = 0; i < QueueCapacity; i++ )
    {
        if ( i % 2 == 0 )
        {
            pCANFrameBuffer = bufferHogQ->Dequeue();
            pCANFrameBuffer->ReleaseClaim();
        }
    }
    // Age everything 210 ticks
    MockSystemTick::Wait( pool.MaximumBufferAgeInMilliSeconds + 10 );
    ASSERT_EQ( pool.Count(), 50 );
    pool.RecoverStaleBuffers();
    ASSERT_EQ( pool.Count(), 100 );
}