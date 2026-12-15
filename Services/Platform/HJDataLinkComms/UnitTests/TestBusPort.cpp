///
/// Test the Bus Port
///
/// @file   TestBusPort.cpp
/// @date   09/10/2015
///

// Includes
#include <gtest/gtest.h>
#include <cmath>
#include "HJDataLinkComms/BusPort.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "HJDataLinkComms/CANFrameBuffer.h"
#include "HJHAL/Dummies/MockCANDriver.h"
#include "HamRTime/Collections/List.h"

using namespace HamJet::Comms::DataLink;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Drivers;

class TestBusPort : public testing::Test
{

};


TEST_F( TestBusPort, TestHasCommsConnected )
{
    MockCANDriver CANDriver = MockCANDriver();
    BusPort busPort = BusPort(CANDriver);
    ASSERT_EQ(busPort.HasCommsConnected(), false);
}

TEST_F( TestBusPort, TestSendWithEmptyQueue )
{
    MockCANDriver CANDriver = MockCANDriver();
    BusPort busPort = BusPort(CANDriver);

    // Claim and send a CAN frame buffer
    CANFrameBuffer *pCANFrameBuffer;
    pCANFrameBuffer = TXCANFramePool::Claim();

    ASSERT_TRUE(pCANFrameBuffer != nullptr);

    CANDriver.SendWillReturn( true );
    ASSERT_TRUE(busPort.Send(*pCANFrameBuffer));
    ASSERT_EQ(CANDriver.Transmitted, 1);

    pCANFrameBuffer->ReleaseClaim();
}

TEST_F( TestBusPort, TestSendNotSent )
{
    MockCANDriver CANDriver = MockCANDriver();
    BusPort busPort = BusPort(CANDriver);

    // Create CANFrameBuffer
    CANFrameBuffer *pCANFrameBuffer;
    pCANFrameBuffer = TXCANFramePool::Claim();
    ASSERT_TRUE(pCANFrameBuffer != nullptr);

    // Simulate CANDriver full
    CANDriver.SendWillReturn( false );

    // Try to send messages when the CANDriver is full
    ASSERT_EQ( busPort.SendQueueCount(), 0 );
    ASSERT_EQ( busPort.Send( *pCANFrameBuffer ), true );
    ASSERT_EQ( busPort.SendQueueCount(), 1 );

    ASSERT_EQ( busPort.Send( *pCANFrameBuffer ), true );
    ASSERT_EQ( busPort.SendQueueCount(), 2 );

    ASSERT_EQ( busPort.Send( *pCANFrameBuffer ), true );
    ASSERT_EQ( busPort.SendQueueCount(), 3 );

    // CANDriver no longer full
    CANDriver.SendWillReturn( true );
    ASSERT_EQ( busPort.Send( *pCANFrameBuffer ), true );
    ASSERT_EQ( busPort.SendQueueCount(), 3 );
    busPort.Flush();
    ASSERT_EQ( busPort.SendQueueCount(), 0 );

    pCANFrameBuffer->ReleaseClaim();
}

TEST_F( TestBusPort, TestFlush )
{
    MockCANDriver CANDriver = MockCANDriver();
    BusPort busPort = BusPort( CANDriver );

    CANFrameBuffer* testFrame = TXCANFramePool::Claim();
    // Should be empty to start with
    ASSERT_EQ( busPort.SendQueueCount(), 0 );
    // fill up the port's send queue
    CANDriver.SendWillReturn( false );
    for ( uint32_t i = 0; i < busPort.SendQueueCapacity(); i++ )
    {
        busPort.Send( *testFrame );
        ASSERT_EQ( busPort.SendQueueCount(), i + 1 );
    }
    // empty out the queue.
    CANDriver.SendWillReturn( true );
    busPort.Flush();
    ASSERT_EQ( busPort.SendQueueCount(), 0 );

    testFrame->ReleaseClaim();
}

TEST_F( TestBusPort, TestHasBuffersToSend )
{
    // Will have buffers to send when the send queue is not empty
    // The same as the test for Flush but using the function instead of private member
    // access

    MockCANDriver CANDriver = MockCANDriver();
    BusPort busPort = BusPort( CANDriver );

    CANFrameBuffer* testFrame = TXCANFramePool::Claim();
    // Should be empty to start with
    ASSERT_EQ( busPort.HasFrameBuffersToSend(), false );
    // fill up the port's send queue
    CANDriver.SendWillReturn( false );
    for ( uint32_t i = 0; i < busPort.SendQueueCapacity(); i++ )
    {
        busPort.Send( *testFrame );
        ASSERT_EQ( busPort.HasFrameBuffersToSend(), true );
    }
    // empty out the queue.
    CANDriver.SendWillReturn( true );
    busPort.Flush();
    ASSERT_EQ( busPort.HasFrameBuffersToSend(), false );

    testFrame->ReleaseClaim();
}

TEST_F( TestBusPort, TestFlushNotSent )
    {
        MockCANDriver CANDriver = MockCANDriver();
        BusPort busPort = BusPort( CANDriver );

        CANFrameBuffer* testFrame = TXCANFramePool::Claim();
        // Should be empty to start with
        ASSERT_EQ( busPort.SendQueueCount(), 0 );
        // fill up the port's send queue
        CANDriver.SendWillReturn( false );
        for ( uint32_t i = 0; i < busPort.SendQueueCapacity(); i++ )
        {
            busPort.Send( *testFrame );
            ASSERT_EQ( busPort.SendQueueCount(), i + 1 );
        }
        // empty out the queue.
        CANDriver.SendWillReturn( false );
        busPort.Flush();
        ASSERT_EQ( busPort.SendQueueCount(), busPort.SendQueueCapacity() );
        CANDriver.SendWillReturn( true );
        busPort.Flush();
        ASSERT_EQ( busPort.SendQueueCount(), 0 );
        ASSERT_EQ( busPort.FramesSent(), busPort.SendQueueCapacity() );

        testFrame->ReleaseClaim();
    }

TEST_F( TestBusPort, TestHasFrameBuffersToFetch )
{
    MockCANDriver CANDriver = MockCANDriver();
    BusPort busPort = BusPort(CANDriver);

    CANDriver.HasFramesToFetchWillReturn(false);
    ASSERT_EQ(busPort.HasFrameBuffersToFetch(), false);
    CANDriver.HasFramesToFetchWillReturn(true);
    ASSERT_EQ(busPort.HasFrameBuffersToFetch(), true);
}

TEST_F( TestBusPort, TestFetch )
{
    MockCANDriver CANDriver = MockCANDriver();
    BusPort busPort = BusPort(CANDriver);

    CANFrameBuffer *pCANFrameBuffer;
    CANDriver.HasFramesToFetchWillReturn(true);

    pCANFrameBuffer = busPort.Fetch();
    ASSERT_TRUE(pCANFrameBuffer != nullptr);
    ASSERT_EQ( busPort.FramesFetched(), 1 );
    ASSERT_EQ(pCANFrameBuffer->CANContent.Data()[0], 10);
    ASSERT_EQ(pCANFrameBuffer->CANContent.Data()[1], 20);
    ASSERT_EQ(pCANFrameBuffer->CANContent.Data()[2], 30);
    ASSERT_EQ(pCANFrameBuffer->CANContent.Data()[3], 40);
    ASSERT_EQ(pCANFrameBuffer->CANContent.Data()[4], 50);
    ASSERT_EQ(pCANFrameBuffer->CANContent.Data()[5], 60);
    ASSERT_EQ(pCANFrameBuffer->CANContent.Data()[6], 70);
    ASSERT_EQ(pCANFrameBuffer->CANContent.Data()[7], 80);

    pCANFrameBuffer->ReleaseClaim();

    CANDriver.HasFramesToFetchWillReturn(false);
    pCANFrameBuffer = busPort.Fetch();
    ASSERT_EQ(pCANFrameBuffer, nullptr);
    ASSERT_EQ( busPort.FramesFetched(), 1 );
}

TEST_F( TestBusPort, TestFetchFailureAfterBeingToldFramesToFetch )
{
    MockCANDriver CANDriver = MockCANDriver();
    BusPort busPort = BusPort( CANDriver );
    CANFrameBuffer *pCANFrameBuffer;
    // lie to the bus port
    CANDriver.HasFramesToFetchWillReturn( true );
    CANDriver.FetchWillReturn( false );
    // bus port should give us a nullptr
    pCANFrameBuffer = busPort.Fetch();
    ASSERT_TRUE( pCANFrameBuffer == nullptr );
}

TEST_F( TestBusPort, TestDumpCounters )
{
    // no mock implementation of Trace::WriteLine
    // so just excersise the code for the sake of coverage
    // and to expose any runtime errors
    using namespace HamJet::Comms::DataLink;
    using namespace HamJet::RTE::Collections;
    using namespace HamJet::Drivers;

    MockCANDriver CANDriver = MockCANDriver();
    BusPort busPort = BusPort( CANDriver );

    busPort.DumpCounters();
}