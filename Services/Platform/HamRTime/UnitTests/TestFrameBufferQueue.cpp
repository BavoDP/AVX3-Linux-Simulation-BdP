/// Test the Buffer Queue collection.
///
/// @file   TestFrameBufferQueue.cpp
/// @date   11/09/2015
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Collections/FrameBuffer.h"
#include "HamRTime/Comms/CANFrame.h"

using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Comms;

class TestFrameBufferQueue : public testing::Test
{
};

TEST_F( TestFrameBufferQueue, TestEnqueue )
{
    HamJet::RTE::Collections::FrameBufferQueue testQueue;
    CANFrame testframe;
    FrameBuffer *buf = new FrameBuffer;
    buf->frame = &testframe;
    testframe.SetPriority( 6 );

    // queue is now 6
    ASSERT_EQ( testframe.Priority(), 6 );
    testQueue.EnqueueBuffer( buf );
    ASSERT_EQ( testQueue.Length(), 1 );

    FrameBuffer *buf2 = new FrameBuffer;
    CANFrame * test2 = new CANFrame;
    buf2->frame = test2;
    test2->SetPriority( 6 );

    // queue is 6 6 
    testQueue.EnqueueBuffer( buf2 );
    ASSERT_EQ( testQueue.Length(), 2 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 6 );

    FrameBuffer *buf3 = new FrameBuffer;
    CANFrame * test3 = new CANFrame;
    buf3->frame = test3;
    test3->SetPriority( 2 );

    // 2 6 6 
    testQueue.EnqueueBuffer( buf3 );
    ASSERT_EQ( testQueue.Length(), 3 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 2 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 6 );

    FrameBuffer *buf4 = new FrameBuffer;
    CANFrame * test4 = new CANFrame;
    buf4->frame = test4;
    test4->SetPriority( 7 );

    // 2 6 6 7 
    testQueue.EnqueueBuffer( buf4 );
    ASSERT_EQ( testQueue.Length(), 4 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 2 );

    FrameBuffer *buf9 = new FrameBuffer;
    CANFrame * test9 = new CANFrame;
    buf9->frame = test9;
    test9->SetPriority( 7 );

    // 2 6 6 7 7
    testQueue.EnqueueBuffer( buf9 );
    ASSERT_EQ( testQueue.Length(), 5 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 2 );

    FrameBuffer *buf5 = new FrameBuffer;
    CANFrame * test5 = new CANFrame;
    buf5->frame = test5;
    test5->SetPriority( 0 );

    // 0 2 6 6 7 7
    testQueue.EnqueueBuffer( buf5 );
    ASSERT_EQ( testQueue.Length(), 6 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 0 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    FrameBuffer *buf8 = new FrameBuffer;
    CANFrame * test8 = new CANFrame;
    buf8->frame = test8;
    test8->SetPriority( 3 );

    // 0 2 3 6 6 7 7
    testQueue.EnqueueBuffer( buf8 );
    ASSERT_EQ( testQueue.Length(), 7 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 0 );

    FrameBuffer *buf6 = new FrameBuffer;
    CANFrame * test6 = new CANFrame;
    buf6->frame = test6;
    test6->SetPriority( 5 );

    // 0 2 3 5 6 7 7
    testQueue.EnqueueBuffer( buf6 );
    ASSERT_EQ( testQueue.Length(), 8 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 0 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    FrameBuffer *buf7 = new FrameBuffer;
    CANFrame * test7 = new CANFrame;
    buf7->frame = test7;
    test7->SetPriority( 4 );

    // 0 2 3 4 5 6 6 7 7
    testQueue.EnqueueBuffer( buf7 );
    ASSERT_EQ( testQueue.Length(), 9 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 0 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    // 2 3 4 5 6 6 7 7
    buf6 = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 8 );
    ASSERT_EQ( buf6->frame->Priority(), 0 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 2 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    // 3 4 5 6 6 7 7
    buf6 = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 7 );
    ASSERT_EQ( buf6->frame->Priority(), 2 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 3 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    // 4 5 6 6 7 7
    buf6 = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 6 );
    ASSERT_EQ( buf6->frame->Priority(), 3 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 4 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    // 5 6 6 7 7
    buf6 = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 5 );
    ASSERT_EQ( buf6->frame->Priority(), 4 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 5 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    // 6 6 7 7
    buf6 = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 4 );
    ASSERT_EQ( buf6->frame->Priority(), 5 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 6 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    // 6 7 7
    buf6 = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 3 );
    ASSERT_EQ( buf6->frame->Priority(), 6 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 6 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    // 7 7
    buf6 = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 2 );
    ASSERT_EQ( buf6->frame->Priority(), 6 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 7 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    // 7 
    buf6 = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 1 );
    ASSERT_EQ( buf6->frame->Priority(), 7 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 7 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    // null 
    buf6 = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 0 );
    ASSERT_EQ( buf6->frame->Priority(), 7 );
    ASSERT_EQ( testQueue.Head(), nullptr );
    ASSERT_EQ( testQueue.Tail(), nullptr );
}

TEST_F( TestFrameBufferQueue, TestQueueStuffInMiddle )
{
    CANFrame * testframe = new CANFrame;
    CANFrame * testframe2 = new CANFrame;
    CANFrame * testframe3 = new CANFrame;
    CANFrame * testframe4 = new CANFrame;
    CANFrame * testframe5 = new CANFrame;

    FrameBuffer * output = new FrameBuffer;
    FrameBuffer * buf = new FrameBuffer;
    FrameBuffer *buf2 = new FrameBuffer;
    FrameBuffer * buf3 = new FrameBuffer;
    FrameBuffer * buf4 = new FrameBuffer;
    FrameBuffer * buf5 = new FrameBuffer;

    HamJet::RTE::Collections::FrameBufferQueue testQueue;

    buf->frame = testframe;
    testframe->SetPriority( 3 );
    testQueue.EnqueueBuffer( buf );

    // queue should be 3
    ASSERT_EQ( testQueue.Length(), 1 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 3 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 3 );

    buf2->frame = testframe2;
    testframe2->SetPriority( 6 );
    testQueue.EnqueueBuffer( buf2 );

    // queue shoudl now be  3  6
    ASSERT_EQ( testQueue.Length(), 2 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 3 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 6 );

    buf3->frame = testframe3;
    testframe3->SetPriority( 4 );
    ASSERT_EQ( buf3->frame->Priority(), 4 );
    testQueue.EnqueueBuffer( buf3 );

    // queue should now be  3 4 6
    output = (FrameBuffer*)testQueue.Head()->pNext;
    ASSERT_EQ( output->frame->Priority(), 4 );
    ASSERT_EQ( testQueue.Length(), 3 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 3 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 6 );

    // queue should now be  4  6
    output = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 4 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 6 );

    buf4->frame = testframe4;
    buf4->frame->SetPriority( 5 );
    testQueue.EnqueueBuffer( buf4 );

    // queue should now be  4 5 6
    ASSERT_EQ( testQueue.Length(), 3 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 4 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 6 );

    output = testQueue.DequeueBuffer();

    // queue should now be  5 6
    ASSERT_EQ( testQueue.Length(), 2 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 5 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 6 );

    buf5->frame = testframe5;
    buf5->frame->SetPriority( 7 );
    testQueue.EnqueueBuffer( buf5 );

    // queue should now be  5 6 7
    ASSERT_EQ( testQueue.Length(), 3 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 5 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    CANFrame * testframe6 = new CANFrame;
    FrameBuffer * buf6 = new FrameBuffer;
    buf6->frame = testframe6;
    buf6->frame->SetPriority( 1 );
    testQueue.EnqueueBuffer( buf6 );

    // queue should now be  1 5 6 7
    ASSERT_EQ( testQueue.Length(), 4 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 1 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    output->frame->SetPriority( 2 );
    testQueue.EnqueueBuffer( output );

    // queue should now be   1 2 5 6 7 
    ASSERT_EQ( testQueue.Length(), 5 );
    FrameBuffer *buftest = (FrameBuffer*)testQueue.Head()->pNext;
    FrameBuffer *buftest2 = (FrameBuffer*)testQueue.Tail()->pPrev;
    ASSERT_EQ( buftest->frame->Priority(), 2 );
    ASSERT_EQ( buftest2->frame->Priority(), 6 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 1 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    buf = testQueue.DequeueBuffer();
    buf = testQueue.DequeueBuffer();
    buf = testQueue.DequeueBuffer();

    // queue should be  6 7 
    ASSERT_EQ( testQueue.Length(), 2 );
    ASSERT_EQ( buf->frame->Priority(), 5 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 6 );
    testQueue.EnqueueBuffer( buf );

    // queue should be  5 6 7
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 5 );
    buf6->frame->SetPriority( 3 );
    testQueue.EnqueueBuffer( buf6 );

    // queue should be 3 5 6 7
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 3 );
    buf6 = testQueue.DequeueBuffer();
    buf6 = testQueue.DequeueBuffer();
    buf6 = testQueue.DequeueBuffer();

    // queue should be 2 7 
    buf6->frame->SetPriority( 2 );
    testQueue.EnqueueBuffer( buf6 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 2 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    // ok now it is empty
    buf6 = testQueue.DequeueBuffer();
    buf6 = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 0 );

    // set queue to 4 5
    buf6->frame->SetPriority( 4 );
    buf->frame->SetPriority( 5 );
    testQueue.EnqueueBuffer( buf6 );
    testQueue.EnqueueBuffer( buf );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 4 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 5 );

    // now it should be  2 4 5 
    buf2->frame->SetPriority( 2 );
    testQueue.EnqueueBuffer( buf2 );
    ASSERT_EQ( testQueue.Length(), 3 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 2 );

    // set it to 2 4 4 5 6 
    buf3->frame->SetPriority( 4 );
    testQueue.EnqueueBuffer( buf3 );
    ASSERT_EQ( testQueue.Length(), 4 );

    CANFrame * testframe8 = new CANFrame;
    FrameBuffer * buf8 = new FrameBuffer;
    buf8->frame = testframe8;
    buf8->frame->SetPriority( 6 );
    testQueue.EnqueueBuffer( buf8 );
    ASSERT_EQ( testQueue.Length(), 5 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 6 );

    output = (FrameBuffer*)testQueue.Head()->pNext;
    ASSERT_EQ( output->frame->Priority(), 4 );

    output = (FrameBuffer*)output->pNext;
    ASSERT_EQ( output->frame->Priority(), 4 );

    output = (FrameBuffer*)output->pNext;
    ASSERT_EQ( output->frame->Priority(), 5 );
}

TEST_F( TestFrameBufferQueue, TestDequeue )
{
    HamJet::RTE::Collections::FrameBufferQueue testQueue;

    CANFrame * testframe = new CANFrame;
    CANFrame * testframe3 = new CANFrame;

    FrameBuffer * output = new FrameBuffer;

    FrameBuffer * buf = new FrameBuffer;
    FrameBuffer * buf3 = new FrameBuffer;

    // add one with priority 1 
    buf->frame = testframe;
    testframe->SetPriority( 1 );
    testQueue.EnqueueBuffer( buf );
    ASSERT_EQ( testQueue.Length(), 1 );
    // remove it  again 
    output = testQueue.DequeueBuffer();
    ASSERT_EQ( output->frame->Priority(), 1 );

    // add one with priority 7 
    buf->frame = testframe;
    buf->frame->SetPriority( 7 );
    testQueue.EnqueueBuffer( buf );

    // add one with priority 4
    buf3->frame = testframe3;
    buf3->frame->SetPriority( 4 );
    testQueue.EnqueueBuffer( buf3 );

    // length should be 2 
    ASSERT_EQ( testQueue.Length(), 2 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 4 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 7 );

    // output should be priority of 4 
    output = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 1 );
    ASSERT_EQ( output->frame->Priority(), 4 );

    // output should be priority of 7 
    output = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 0 )
        ASSERT_EQ( output->frame->Priority(), 7 );

    //try to dequeue one off an empty buffer just to see what happens 
    output = testQueue.DequeueBuffer();

    ASSERT_EQ( testQueue.Length(), 0 )
        ASSERT_EQ( output, nullptr );

    FrameBuffer *buf2 = new FrameBuffer;
    CANFrame * test2 = new CANFrame;
    buf2->frame = test2;
    test2->SetPriority( 6 );

    // queue is [ 6 ] 
    testQueue.EnqueueBuffer( buf2 );
    ASSERT_EQ( testQueue.Length(), 1 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 6 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 6 );

    // queue is empty again
    buf3 = testQueue.DequeueBuffer();
    ASSERT_EQ( testQueue.Length(), 0 );
    ASSERT_EQ( testQueue.Head(), nullptr );
    ASSERT_EQ( testQueue.Tail(), nullptr );
    ASSERT_EQ( buf3->frame->Priority(), 6 );

    // prod it with a stick anyway
    buf3 = testQueue.DequeueBuffer();
    ASSERT_EQ( buf3, nullptr );
    buf3 = testQueue.DequeueBuffer();
    ASSERT_EQ( buf3, nullptr );

    // queue is now [ 3 , 5 ]
    buf2->frame->SetPriority( 5 );
    testQueue.EnqueueBuffer( buf2 );
    buf->frame->SetPriority( 3 );
    testQueue.EnqueueBuffer( buf );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 3 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 5 );

    // empty queue 
    testQueue.DequeueBuffer();
    testQueue.DequeueBuffer();

    // add those buffers back in the opposite order. make sure
    // queue is still [ 3 , 5 ] regardless 
    testQueue.EnqueueBuffer( buf );
    testQueue.EnqueueBuffer( buf2 );
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 3 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 5 );

    FrameBuffer *buf4 = new FrameBuffer;
    CANFrame * test4 = new CANFrame;
    buf4->frame = test4;
    buf4->frame->SetPriority( 4 );
    testQueue.EnqueueBuffer( buf4 );

    // queue is now [ 3 , 4 , 5 ]
    ASSERT_EQ( testQueue.Head()->frame->Priority(), 3 );
    ASSERT_EQ( testQueue.Tail()->frame->Priority(), 5 );
    output = (FrameBuffer*)testQueue.Head()->pNext;
    ASSERT_EQ( output->frame->Priority(), 4 );
}
