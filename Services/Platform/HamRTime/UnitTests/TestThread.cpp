/// Win32 Thread tests.
///
/// @file   TestThread.cpp
/// @date   14/05/2015
///
#include "gtest/gtest.h"
#include "HamRTime/Threading/Thread.h"

#include "HamRTime/Threading/ThreadContext.h"
#include "HamRTime/Threading/ThreadBase.h"


using HamJet::RTE::Threading::Thread;
using HamJet::RTE::Threading::ThreadBase;
using HamJet::RTE::Threading::ThreadContext;

namespace
{
    bool started;

    struct ExampleThread : ThreadBase
    {
        static const size_t StackSize = 1024;

        ExampleThread() {}

        bool initialise()
        {
            return true;
        }

        void Run() override
        {
            started = true;
        }
    };
}

class TestThread : public testing::Test
{
public:

    void setUp()
    {
        test::setUp();

        started = false;
    }

    void tearDown() {}

    TEST_F(ThreadGetsRun()
    {
        ThreadContext<0> context( "Command" );

        ExampleThread example;

        example.initialise();

        Thread t2{ example, context };

        t2.join();

        ASSERT_TRUE( started );
    }
};
