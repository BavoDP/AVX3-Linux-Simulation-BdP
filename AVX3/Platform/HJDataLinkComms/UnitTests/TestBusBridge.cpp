///
/// Test the Bus Bridge
///

// Includes
#include <gtest/gtest.h>
#include "HJDataLinkComms/BusBridge.h"
#include "HJDataLinkComms/BusPort.h"
#include "HJDataLinkComms/Dummies/MockCANFrameBufferPort.h"
#include "HamRTime/Collections/List.h"


using namespace HamJet::Comms::DataLink;
using namespace HamJet::RTE::Collections;

class TestBusBridge : public testing::Test
{
public:

protected:
    HamJet::RTE::Collections::List<ICANFrameBufferPort*>& FrameBufferPorts( BusBridge& busBridge )
    {
        return busBridge._frameBufferPorts;
    }

    uint32_t IncrementRotatingIndex(uint32_t index, uint32_t count, BusBridge busBridge )
    {
        return busBridge.IncrementRotatingIndex(index, count);
    }

    uint32_t NextInitialFetchPortIndex( BusBridge busBridge )
    {
        return busBridge._nextInitialFetchPortIndex;
    }

    uint32_t Bridged( BusBridge busBridge )
    {
        return busBridge._bridged;
    }

    uint16_t BridgingErrors( BusBridge busBridge )
    {
        return busBridge._bridgingErrors;
    }
};

TEST_F( TestBusBridge, TestAddBusPorts)
{
    BusBridge busBridge = BusBridge(2);

    MockCANFrameBufferPort port1 = MockCANFrameBufferPort();
    MockCANFrameBufferPort port2 = MockCANFrameBufferPort();
    MockCANFrameBufferPort port3 = MockCANFrameBufferPort();

    busBridge.AddCANFrameBufferPort( port1 );
    ASSERT_EQ(FrameBufferPorts(busBridge).Count(), 1);
    busBridge.AddCANFrameBufferPort( port2 );
    ASSERT_EQ(FrameBufferPorts(busBridge).Count(), 2);
    ASSERT_EQ(busBridge.AddCANFrameBufferPort( port3 ), false);
    ASSERT_EQ(FrameBufferPorts(busBridge).Count(), 2);
}

TEST_F( TestBusBridge, TestHasCommsConnected )
{
    BusBridge busBridge = BusBridge(2);

    MockCANFrameBufferPort port1 = MockCANFrameBufferPort();
    busBridge.AddCANFrameBufferPort(port1);

    ASSERT_EQ(busBridge.HasCommsConnected(), true);
}

TEST_F( TestBusBridge, TestIncrementRotatingIndex )
{
    uint32_t index = 0;
    BusBridge busBridge = BusBridge(1);

    index = IncrementRotatingIndex(0, 3, busBridge);
    ASSERT_EQ(index, 1);
    index = IncrementRotatingIndex(1, 3, busBridge);
    ASSERT_EQ(index, 2);
    index = IncrementRotatingIndex(2, 3, busBridge);
    ASSERT_EQ(index, 0);
}

TEST_F( TestBusBridge, TestSinglePortHasFrameBuffersToFetch )
{
    BusBridge busBridge = BusBridge(2);

    MockCANFrameBufferPort port1 = MockCANFrameBufferPort();
    busBridge.AddCANFrameBufferPort( port1 );

    MockCANFrameBufferPort::HasFrameBuffersToFetchWillReturn(true);
    ASSERT_EQ( busBridge.HasFrameBuffersToFetch(), true );

    MockCANFrameBufferPort::HasFrameBuffersToFetchWillReturn( false );
    ASSERT_EQ( busBridge.HasFrameBuffersToFetch(), false );
}

TEST_F( TestBusBridge, TestMultiplePortsHasFrameBuffersToFetch )
{
    BusBridge busBridge = BusBridge(4);

    MockCANFrameBufferPort port1 = MockCANFrameBufferPort();
    MockCANFrameBufferPort port2 = MockCANFrameBufferPort();
    MockCANFrameBufferPort port3 = MockCANFrameBufferPort();
    MockCANFrameBufferPort port4 = MockCANFrameBufferPort();
    busBridge.AddCANFrameBufferPort( port1 );
    busBridge.AddCANFrameBufferPort( port2 );
    busBridge.AddCANFrameBufferPort( port3 );
    busBridge.AddCANFrameBufferPort( port4 );

    MockCANFrameBufferPort::HasFrameBuffersToFetchWillReturn( true );
    ASSERT_EQ( busBridge.HasFrameBuffersToFetch(), true );

    MockCANFrameBufferPort::HasFrameBuffersToFetchWillReturn( false );
    ASSERT_EQ( busBridge.HasFrameBuffersToFetch(), false );
}

TEST_F( TestBusBridge, TestZeroPortsHasFrameBuffersToFetch )
{
    BusBridge busBridge = BusBridge(2);

    ASSERT_EQ(busBridge.HasFrameBuffersToFetch(), false);
}

TEST_F( TestBusBridge, TestSend )
{
    BusBridge busBridge = BusBridge(4);

    MockCANFrameBufferPort busPort1 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort2 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort3 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort4 = MockCANFrameBufferPort();
    busBridge.AddCANFrameBufferPort(busPort1);
    busBridge.AddCANFrameBufferPort(busPort2);
    busBridge.AddCANFrameBufferPort(busPort3);
    busBridge.AddCANFrameBufferPort(busPort4);

    // Create frame
    uint8_t data[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    // Claim a CAN frame buffer
    CANFrameBuffer *pCANFrameBuffer;
    pCANFrameBuffer = TXCANFramePool::Claim();
    ASSERT_NE(pCANFrameBuffer, nullptr);
    pCANFrameBuffer->CANContent.SetData(data, 8);

    MockCANFrameBufferPort::SendWillReturn( true );
    ASSERT_EQ( busBridge.Send( *pCANFrameBuffer ), true );
    ASSERT_EQ( MockCANFrameBufferPort::SendCalls(), 4 );

    MockCANFrameBufferPort::SendWillReturn( false );
    ASSERT_EQ( busBridge.Send(*pCANFrameBuffer), false );
    ASSERT_EQ(MockCANFrameBufferPort::SendCalls(), 8);
}

TEST_F( TestBusBridge, TestFetch)
{
    BusBridge busBridge = BusBridge(4);

    CANFrameBuffer *pCANFrameBuffer;

    MockCANFrameBufferPort busPort1 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort2 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort3 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort4 = MockCANFrameBufferPort();

    busBridge.AddCANFrameBufferPort(busPort1);
    busBridge.AddCANFrameBufferPort(busPort2);
    busBridge.AddCANFrameBufferPort(busPort3);
    busBridge.AddCANFrameBufferPort(busPort4);
    // so that we will bridge successfully:
    MockCANFrameBufferPort::SendWillReturn( true );
    // make the mocked port fetch a frame buffer we control here:
    MockCANFrameBufferPort::HasFrameBuffersToFetchWillReturn( true );
    CANFrameBuffer* dummyBuffer = TXCANFramePool::Claim();
    ASSERT_NE( dummyBuffer, nullptr );
    dummyBuffer->CANContent.SetIdentifier( 42 );
    MockCANFrameBufferPort::FetchWillReturn( dummyBuffer );

    ASSERT_EQ( NextInitialFetchPortIndex(busBridge), 0 );
    // each time we fetch and bridge we add 2 claims to the dummyBuffer (one for each port it's bridged to)
    // plus one for the pCANFrameBuffer (pointer to the same buffer) we get out of it
    pCANFrameBuffer = busBridge.Fetch();
    ASSERT_NE( pCANFrameBuffer, nullptr );
    ASSERT_EQ( pCANFrameBuffer->CANContent.Identifier(), 42 );
    ASSERT_EQ( Bridged(busBridge), 3 );
    ASSERT_EQ( BridgingErrors(busBridge), 0 );
    ASSERT_EQ( busBridge.FramesFetched(), 1 );
    pCANFrameBuffer->ReleaseClaim();
    dummyBuffer->ReleaseClaim();
    dummyBuffer->ReleaseClaim();

    // Test rotational increment to see if each port getting fetched from
    ASSERT_EQ(NextInitialFetchPortIndex(busBridge), 1);
    pCANFrameBuffer = busBridge.Fetch();
    ASSERT_NE( pCANFrameBuffer, nullptr );
    ASSERT_EQ( NextInitialFetchPortIndex(busBridge), 2 );
    ASSERT_EQ( busBridge.FramesFetched(), 2 );
    pCANFrameBuffer->ReleaseClaim();
    dummyBuffer->ReleaseClaim();
    dummyBuffer->ReleaseClaim();

    pCANFrameBuffer = busBridge.Fetch();
    ASSERT_NE( pCANFrameBuffer, nullptr );
    ASSERT_EQ( NextInitialFetchPortIndex(busBridge), 3 );
    ASSERT_EQ( busBridge.FramesFetched(), 3 );
    pCANFrameBuffer->ReleaseClaim();
    dummyBuffer->ReleaseClaim();
    dummyBuffer->ReleaseClaim();

    pCANFrameBuffer = busBridge.Fetch();
    ASSERT_NE( pCANFrameBuffer, nullptr );
    ASSERT_EQ( NextInitialFetchPortIndex(busBridge), 0 );
    ASSERT_EQ( busBridge.FramesFetched(), 4 );
    pCANFrameBuffer->ReleaseClaim();
    dummyBuffer->ReleaseClaim();
    dummyBuffer->ReleaseClaim();
}

TEST_F( TestBusBridge, TestFetchNoFramesToFetch )
{
    BusBridge busBridge = BusBridge(4);

    CANFrameBuffer *pCANFrameBuffer;

    MockCANFrameBufferPort port1 = MockCANFrameBufferPort();
    MockCANFrameBufferPort port2 = MockCANFrameBufferPort();
    MockCANFrameBufferPort port3 = MockCANFrameBufferPort();
    MockCANFrameBufferPort port4 = MockCANFrameBufferPort();

    busBridge.AddCANFrameBufferPort(port1);
    busBridge.AddCANFrameBufferPort(port2);
    busBridge.AddCANFrameBufferPort(port3);
    busBridge.AddCANFrameBufferPort(port4);

    MockCANFrameBufferPort::HasFrameBuffersToFetchWillReturn(false);
    pCANFrameBuffer = busBridge.Fetch();
    ASSERT_EQ( pCANFrameBuffer, nullptr );
}

TEST_F( TestBusBridge, TestFetchBridgingErrors )
{
    BusBridge busBridge = BusBridge(4);

    MockCANFrameBufferPort busPort1 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort2 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort3 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort4 = MockCANFrameBufferPort();

    busBridge.AddCANFrameBufferPort(busPort1);
    busBridge.AddCANFrameBufferPort(busPort2);
    busBridge.AddCANFrameBufferPort(busPort3);
    busBridge.AddCANFrameBufferPort(busPort4);

    MockCANFrameBufferPort::HasFrameBuffersToFetchWillReturn( true );
    CANFrameBuffer* dummyBuffer = RXCANFramePool::Claim();
    MockCANFrameBufferPort::FetchWillReturn( dummyBuffer );
    MockCANFrameBufferPort::SendWillReturn( true );

    CANFrameBuffer* fetchedFrame = busBridge.Fetch();
    ASSERT_NE( fetchedFrame, nullptr );
    ASSERT_EQ( busBridge.FramesFetched(), 1 );
    ASSERT_EQ( Bridged(busBridge), 3 );
    ASSERT_EQ( BridgingErrors(busBridge), 0 );
}

TEST_F( TestBusBridge, TestHasFramesToSend )
{
    BusBridge busBridge = BusBridge( 2 );

    MockCANFrameBufferPort port1 = MockCANFrameBufferPort();
    MockCANFrameBufferPort port2 = MockCANFrameBufferPort();

    busBridge.AddCANFrameBufferPort( port1 );
    busBridge.AddCANFrameBufferPort( port2 );

    MockCANFrameBufferPort::HasFrameBuffersToSendWillReturn( true );
    ASSERT_EQ( busBridge.HasFrameBuffersToSend(), true );
    MockCANFrameBufferPort::HasFrameBuffersToSendWillReturn( false );
    ASSERT_EQ( busBridge.HasFrameBuffersToSend(), false );
}

TEST_F( TestBusBridge, TestFlushFlushesAllBusPorts )
{
    // make sure the mock is initialised properly
    ASSERT_EQ(MockCANFrameBufferPort::FlushCalls(), 0 );
    BusBridge busBridge = BusBridge( 4 );

    MockCANFrameBufferPort busPort1 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort2 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort3 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort4 = MockCANFrameBufferPort();

    busBridge.AddCANFrameBufferPort( busPort1 );
    busBridge.AddCANFrameBufferPort( busPort2 );
    busBridge.AddCANFrameBufferPort( busPort3 );
    busBridge.AddCANFrameBufferPort( busPort4 );

    busBridge.Flush();
    ASSERT_EQ(MockCANFrameBufferPort::FlushCalls(), 4);
}

TEST_F( TestBusBridge, TestFailToBridgeOnFetch )
{
    // Will fail to bridge when a port cannot enqueue after fetching

    BusBridge busBridge = BusBridge( 2 );

    MockCANFrameBufferPort busPort1 = MockCANFrameBufferPort();
    MockCANFrameBufferPort busPort2 = MockCANFrameBufferPort();

    busBridge.AddCANFrameBufferPort( busPort1 );
    busBridge.AddCANFrameBufferPort( busPort2 );

    // set it up so it will attempt to fetch a frame from one port and send it out the other.
    CANFrameBuffer* dummyFrame = RXCANFramePool::Claim();
    MockCANFrameBufferPort::HasFrameBuffersToFetchWillReturn( true );
    MockCANFrameBufferPort::FetchWillReturn( dummyFrame );
    // but it will fail to send!
    MockCANFrameBufferPort::SendWillReturn( false );

    CANFrameBuffer* fetchedFrame = busBridge.Fetch();
    ASSERT_NE( fetchedFrame, nullptr );
    fetchedFrame->ReleaseClaim();
    ASSERT_EQ( BridgingErrors(busBridge), 1 );
}

TEST_F( TestBusBridge, TestDumpCounters )
{
    // No mock of Trace::WriteLine so we can just fire the function
    // for the sake of coverage

    BusBridge busBridge = BusBridge( 1 );

    MockCANFrameBufferPort busPort1 = MockCANFrameBufferPort();
    busBridge.AddCANFrameBufferPort( busPort1 );
    busBridge.DumpCounters();
}