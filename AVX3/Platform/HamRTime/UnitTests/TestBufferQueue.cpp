/// Test the Buffer Queue collection.
///
/// @file   TestBufferQueue.cpp
/// @date   11/09/2015
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Collections/BufferQueue.h"
#include "HamRTime/Collections/Buffer.h"

#include <stdio.h>

#include "HamRTime/Blocking/Event.h"

using namespace HamJet::RTE::Collections;

class TestBufferQueue : public testing::Test
{
public:

    void SetUp() override
    {
        for ( uint8_t i = 0; i < 10; i++ )
        {
            _bufferItems[i].Value = i + 1;
        }
    }
protected:

    struct TestItem : public Buffer
    {
        uint8_t Value;

    };

    HamJet::RTE::Collections::BufferListNode* FirstUsedNode( BufferQueue<TestItem>& queue )
    {
        return queue._usedNodes.First();
    }


    HamJet::RTE::Collections::BufferListNode* LastUsedNode( BufferQueue<TestItem>& queue )
    {
        return queue._usedNodes.Last();
    }

    TestItem _bufferItems[10];
};

TEST_F( TestBufferQueue, TestEnqueueOne )
{
    BufferQueue<TestItem> testQueue( 2 );

    ASSERT_EQ( testQueue.Enqueue( _bufferItems[0] ), true );

    ASSERT_EQ( testQueue.Count(), 1 );
    ASSERT_EQ( ( ( TestItem * )( testQueue.Peek() ) )->Value, 1 );
    ASSERT_EQ( ( ( TestItem * )( testQueue.PeekTail() ) )->Value, 1 );
    ASSERT_EQ( ( FirstUsedNode( testQueue ) )->pPrevious, nullptr );
    ASSERT_EQ( ( FirstUsedNode( testQueue ) )->pNext, nullptr );
}

TEST_F( TestBufferQueue, TestEnqueueOneWithEvent )
{
    HamJet::RTE::Blocking::EventGroup* pEventGroup = HamJet::RTE::Blocking::EventGroup::Create();
    HamJet::RTE::Blocking::Event rxEvent = pEventGroup->MakeEvent();
    BufferQueue<TestItem> testQueue( 2, &rxEvent );

    ASSERT_FALSE( rxEvent.IsSet() );
    ASSERT_TRUE( testQueue.Enqueue( _bufferItems[0] ) );
    // It should already be set so a zero timeout is appropriate
    pEventGroup->Wait( rxEvent.Id(), 0 );
    ASSERT_TRUE( rxEvent.IsSet() );
}

TEST_F( TestBufferQueue, TestEnqueueTwo )
{
    BufferQueue<TestItem> testQueue( 2 );

    ASSERT_EQ( testQueue.Enqueue( _bufferItems[0] ), true );
    ASSERT_EQ( testQueue.Enqueue( _bufferItems[3] ), true );

    ASSERT_EQ( testQueue.Count(), 2 );
    ASSERT_EQ( ( ( TestItem * )( testQueue.Peek() ) )->Value, 1 );
    ASSERT_EQ( ( ( TestItem * )( testQueue.PeekTail() ) )->Value, 4 );
    ASSERT_EQ( ( FirstUsedNode( testQueue ) )->pPrevious, nullptr );
    ASSERT_EQ( ( FirstUsedNode( testQueue ) )->pNext, LastUsedNode( testQueue ) );
    ASSERT_EQ( ( LastUsedNode( testQueue ) )->pNext, nullptr );
    ASSERT_EQ( ( LastUsedNode( testQueue ) )->pPrevious, FirstUsedNode( testQueue ) );
}

TEST_F( TestBufferQueue, TestEnqueueTooMany )
{
    BufferQueue<TestItem> testQueue( 2 );

    ASSERT_EQ( testQueue.Enqueue( _bufferItems[0] ), true );
    ASSERT_EQ( testQueue.Enqueue( _bufferItems[3] ), true );
    ASSERT_EQ( testQueue.Enqueue( _bufferItems[2] ), false );

    ASSERT_EQ( testQueue.Count(), 2 );
    ASSERT_EQ( ( ( TestItem * )( testQueue.Peek() ) )->Value, 1 );
    ASSERT_EQ( ( ( TestItem * )( testQueue.PeekTail() ) )->Value, 4 );
    ASSERT_EQ( ( FirstUsedNode( testQueue ) )->pPrevious, nullptr );
    ASSERT_EQ( ( FirstUsedNode( testQueue ) )->pNext, LastUsedNode( testQueue ) );
    ASSERT_EQ( ( LastUsedNode( testQueue ) )->pNext, nullptr );
    ASSERT_EQ( ( LastUsedNode( testQueue ) )->pPrevious, FirstUsedNode( testQueue ) );
}

TEST_F( TestBufferQueue, TestDequeueEmpty )
{
    BufferQueue<TestItem> testQueue( 2 );

    TestItem* ptestItem = testQueue.Dequeue();

    ASSERT_EQ( ptestItem, nullptr );
}

TEST_F( TestBufferQueue, TestDequeueWithOne )
{
    BufferQueue<TestItem> testQueue( 5 );

    ASSERT_EQ( testQueue.Enqueue( _bufferItems[2] ), true );

    TestItem* ptestItem = testQueue.Dequeue();

    ASSERT_EQ( ptestItem->Value, 3 );
    ASSERT_EQ( testQueue.Count(), 0 );
    ASSERT_EQ( FirstUsedNode( testQueue ), nullptr );
    ASSERT_EQ( LastUsedNode( testQueue ), nullptr );
}

TEST_F( TestBufferQueue, TestDequeueWithTwo )
{
    BufferQueue<TestItem> testQueue( 4 );

    ASSERT_EQ( testQueue.Enqueue( _bufferItems[5] ), true );
    ASSERT_EQ( testQueue.Enqueue( _bufferItems[7] ), true );

    TestItem* ptestItem = testQueue.Dequeue();

    ASSERT_EQ( ptestItem->Value, 6 );
    ASSERT_EQ( testQueue.Count(), 1 );
    ASSERT_EQ( ( ( TestItem * )( testQueue.Peek() ) )->Value, 8 );
    ASSERT_EQ( ( ( TestItem * )( testQueue.PeekTail() ) )->Value, 8 );
    ASSERT_EQ( ( FirstUsedNode( testQueue ) )->pPrevious, nullptr );
    ASSERT_EQ( FirstUsedNode( testQueue ), LastUsedNode( testQueue ) );
}
