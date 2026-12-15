///
/// Test the Queue collection.
///
/// @file   TestQueue.cpp
/// @date   18/06/2008
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Collections/Queue.h"

#include <stdio.h>
using HamJet::RTE::Collections::Queue;
using HamJet::RTE::Collections::QueueN;

// Defines

// Types
typedef struct _OddSizeQ
{
    uint16_t test16;
    uint8_t test8;
} OddSizeQ;


// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestQueue : public testing::Test
{
};

TEST_F( TestQueue, TestBasic )
{
    Queue<int> queue( 5 );
    int test = 3;

    ASSERT_EQ( 5, queue.Capacity() );
    ASSERT_EQ( 0, queue.Count() );

    ASSERT_EQ( true, queue.Enqueue( test ) );
    ASSERT_EQ( 1, queue.Count() );

    test = 5;
    ASSERT_EQ( true, queue.Enqueue( test ) );
    ASSERT_EQ( 2, queue.Count() );

    ASSERT_EQ( true, queue.Dequeue( test ) );
    ASSERT_EQ( 3, test );
    ASSERT_EQ( 1, queue.Count() );

    ASSERT_EQ( true, queue.Dequeue( test ) );
    ASSERT_EQ( 5, test );
    ASSERT_EQ( 0, queue.Count() );

    ASSERT_EQ( false, queue.Dequeue( test ) );
}

TEST_F( TestQueue, TestEmpty )
{
    Queue<int> queue( 5 );
    int test = 3;

    ASSERT_EQ( false, queue.Dequeue( test ) );

    queue.Enqueue( test );
    test += 2;
    queue.Enqueue( test );

    ASSERT_EQ( true, queue.Dequeue( test ) );
    ASSERT_EQ( true, queue.Dequeue( test ) );
    ASSERT_EQ( false, queue.Dequeue( test ) );
}

TEST_F( TestQueue, TestClear )
{
    Queue<int> queue( 5 );
    int test = 3;

    ASSERT_EQ( false, queue.Dequeue( test ) );

    queue.Enqueue( test );
    test += 2;
    queue.Enqueue( test );

    queue.Clear();
    ASSERT_EQ( 0, queue.Count() );
}

TEST_F( TestQueue, TestUnqueue )
{
    Queue<int> queue( 5 );
    int test = 0;

    ASSERT_EQ( false, queue.Dequeue( test ) );
    ASSERT_EQ( test, queue.Count() );

    queue.Enqueue( test );
    test++;
    ASSERT_EQ( test, queue.Count() );

    queue.Enqueue( test );
    test++;
    ASSERT_EQ( test, queue.Count() );

    queue.Unqueue();
    test--;
    ASSERT_EQ( test, queue.Count() );
}

TEST_F( TestQueue, TestFull )
{
    Queue<int> queue( 5 );
    int test = 3;

    for ( int i = 0; i < 5; i++ )
    {
        queue.Enqueue( test );
        test += 2;
    }
    ASSERT_EQ( 5, queue.Count() );

    ASSERT_EQ( false, queue.Enqueue( test ) );

    ASSERT_EQ( true, queue.Dequeue( test ) );
    ASSERT_EQ( true, queue.Enqueue( test ) );
}

TEST_F( TestQueue, TestPeek )
{
    Queue<int> queue( 5 );
    int test = 3;

    ASSERT_EQ( false, queue.Peek( test ) );

    queue.Enqueue( test );

    test = 5;
    queue.Enqueue( test );

    ASSERT_EQ( true, queue.Peek( test ) );
    ASSERT_EQ( 3, test );

    test = 7;
    queue.Enqueue( test );

    ASSERT_EQ( true, queue.Peek( test ) );
    ASSERT_EQ( 3, test );
}

TEST_F( TestQueue, TestOddSizeType )
{
    Queue<struct _OddSizeQ> queue( 5 );
    struct _OddSizeQ test = { 0x1234, 0xAB };

    queue.Enqueue( test );

    test.test16 = 0x5678;
    test.test8 = 0xCD;
    queue.Enqueue( test );

    queue.Dequeue( test );
    ASSERT_EQ( 0x1234, test.test16 );
    ASSERT_EQ( 0xAB, test.test8 );

    queue.Dequeue( test );
    ASSERT_EQ( 0x5678, test.test16 );
    ASSERT_EQ( 0xCD, test.test8 );
}

//WLF:-FIX-: MAKE THIS WORK ONE DAY WHEN YOU GET TIME!!!
//    TEST_F(Contains()
//    {
//        Queue<int> queue(5);
//        int test = 0x12;
//
//        for (int i = 0; i < 5; i++)
//        {
//            queue.Enqueue(test);
//            test <<= 1;
//        }
//        ASSERT_EQ(true, queue.Contains(Match0x24));
//        ASSERT_EQ(false, queue.Contains(Match0x22));
//        ASSERT_EQ(true, queue.Contains(MatchArg, 0x48));
//        ASSERT_EQ(false, queue.Contains(MatchArg, 0x44));
//    }
//
//private:
//    static bool Match0x24(const int& item)
//    {
//        return item == 0x24;
//    }
//
//    static bool Match0x22(const int& item)
//    {
//        return item == 0x22;
//    }
//
//    static bool MatchArg(const int& item, const int& arg)
//    {
//        return item == arg;
//    }

TEST_F( TestQueue, TestBasicQueueN ) 
{
    QueueN<int, 5> queueN;
    int test = 3;

    ASSERT_EQ( 5, queueN.Capacity() );
    ASSERT_EQ( 0, queueN.Count() );

    ASSERT_EQ( true, queueN.Enqueue( test ) );
    ASSERT_EQ( 1, queueN.Count() );

    test = 5;
    ASSERT_EQ( true, queueN.Enqueue( test ) );
    ASSERT_EQ( 2, queueN.Count() );

    ASSERT_EQ( true, queueN.Dequeue( test ) );
    ASSERT_EQ( 3, test );
    ASSERT_EQ( 1, queueN.Count() );

    ASSERT_EQ( true, queueN.Dequeue( test ) );
    ASSERT_EQ( 5, test );
    ASSERT_EQ( 0, queueN.Count() );

    ASSERT_EQ( false, queueN.Dequeue( test ) );
}
