/// Test the Guarded Bus Port
///
/// @file   TestGuardedBusPort.cpp
/// @date   06/04/2016
///

// Includes
#include <gtest/gtest.h>
#include "HJDataLinkComms/GuardedBusPort.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "HJDataLinkComms/CANFrameBuffer.h"
#include "HJHAL/Dummies/MockCANDriver.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

using namespace HamJet::Comms::DataLink;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Drivers;
using namespace HamJet::Protocols;

class TestGuardedBusPort : public testing::Test
{
protected:
    HamJet::RTE::Collections::List<HamJet::Protocols::ISO11783Protocol::CANFrame>& GetFrames(GuardedBusPort& busPort)
    {
        return busPort._frames;
    }

    uint32_t GetAllowedDuplicates(GuardedBusPort busPort)
    {
        return busPort._AllowedDuplicates;
    }
};

TEST_F( TestGuardedBusPort, TestFetch )
{
    MockCANDriver CANDriver = MockCANDriver();
    GuardedBusPort busPort = GuardedBusPort(CANDriver, 50);

    CANFrameBuffer *pCANFrameBuffer;
    CANDriver.HasFramesToFetchWillReturn(true);

    pCANFrameBuffer = busPort.Fetch();
    ASSERT_TRUE(pCANFrameBuffer != nullptr);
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
}

TEST_F( TestGuardedBusPort, TestOldFramesRemovedFromList )
{
    MockCANDriver CANDriver = MockCANDriver();
    GuardedBusPort busPort = GuardedBusPort(CANDriver, 50);

    // Set up frame
    ISO11783Protocol::CANFrame frame;
    frame.SetPriority(ISO11783Protocol::PriorityHighest);
    frame.SetDestination(ISO11783Protocol::AddressGlobal);
    uint8_t data[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    frame.SetData(data, 8);

    // Add 100 frames with different Source Addresses, PGNs and TimeStamps to make sure we remove the ones
    // older than the specified rate
    uint32_t initialTick = HamJet::RTE::Timing::SystemTick::GetTickCount();
    for (int i = 0; i < 100; i++)
    {
        frame.SetSource((ISO11783Protocol::Address)i);
        frame.SetPGN(0xFF00 + i);
        frame.SetTimeStamp( HamJet::RTE::Timing::SystemTick::GetTickCount());
        GetFrames(busPort).Add(frame);
        HamJet::RTE::Timing::MockSystemTick::Tick();
    }

    CANFrameBuffer *pCANFrameBuffer;
    CANDriver.HasFramesToFetchWillReturn(true);

    pCANFrameBuffer = busPort.Fetch();
    ASSERT_TRUE(pCANFrameBuffer != nullptr);
    // The list should now only contain frames with timestamps 51-100 + initialTick
    EXPECT_TRUE(GetFrames(busPort).Count() == 50);
    EXPECT_EQ( ( *( GetFrames(busPort).Item( 0 ) ) ).TimeStamp(), 51 + initialTick );
    EXPECT_EQ( ( *( GetFrames(busPort).Item( 19 ) ) ).TimeStamp(), 70 + initialTick );
    EXPECT_EQ( ( *( GetFrames(busPort).Item( 49 ) ) ).TimeStamp(), 100 + initialTick );

    pCANFrameBuffer->ReleaseClaim();

    // Change what the mocked frame is another wise we will discard it...
    CANDriver.SetMockedFrame(1, 8, data);
    for ( uint8_t i = 0; i < 40; i++ )
    {
        HamJet::RTE::Timing::MockSystemTick::Tick();
    }

    pCANFrameBuffer = busPort.Fetch();
    // The list should now only contain frames with timestamps between initialTick + 91 and initialTick + 140:
    // 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 140
    EXPECT_TRUE(GetFrames(busPort).Count() == 11);
    EXPECT_EQ( ( *( GetFrames(busPort).Item( 0 ) ) ).TimeStamp(), 91 + initialTick );
    EXPECT_EQ( ( *( GetFrames(busPort).Item( 9 ) ) ).TimeStamp(), 100 + initialTick );
    EXPECT_EQ( ( *( GetFrames(busPort).Item( 10 ) ) ).TimeStamp(), 140 + initialTick );

    pCANFrameBuffer->ReleaseClaim();
}

TEST_F( TestGuardedBusPort, TestRateLimiting )
{
    MockCANDriver CANDriver = MockCANDriver();
    GuardedBusPort busPort = GuardedBusPort(CANDriver, 50);

    // Set up frame
    ISO11783Protocol::CANFrame frame;
    frame.SetPriority(ISO11783Protocol::PriorityHighest);
    frame.SetDestination(ISO11783Protocol::AddressGlobal);
    uint8_t data[] = { 10, 20, 30, 40, 50, 60, 70, 80 };
    frame.SetData(data, 8);

    // Add 30 frames with different Source Addresses and PGNs within a 30 ms period
    for (int i = 0; i < 30; i++)
    {
        frame.SetSource((ISO11783Protocol::Address)i);
        frame.SetPGN(0xFF00 + i);
        frame.SetTimeStamp(HamJet::RTE::Timing::SystemTick::GetTickCount());
        HamJet::RTE::Timing::SystemTick::Tick();
        GetFrames(busPort).Add(frame);
    }

    // Add the allowable number of duplicate frames
    for (uint32_t i = 0; i < GetAllowedDuplicates(busPort); i++)
    {
        GetFrames(busPort).Add(frame);
    }

    // Fetch should still be ok as we are at the max number of allowable duplicates
    CANFrameBuffer *pCANFrameBuffer;
    CANDriver.HasFramesToFetchWillReturn(true);
    pCANFrameBuffer = busPort.Fetch();
    EXPECT_TRUE(pCANFrameBuffer != nullptr);
    pCANFrameBuffer->ReleaseClaim();

    // Set up the mocked frame to be the same as our duplicate frame at index 29
    uint32_t identifier = (*(GetFrames(busPort).Item(29))).Identifier();
    CANDriver.SetMockedFrame(identifier, 8, data);

    // Fetch should now fail as we are over the number of duplicates allowed
    CANDriver.HasFramesToFetchWillReturn(true);
    pCANFrameBuffer = busPort.Fetch();
    EXPECT_EQ(pCANFrameBuffer, nullptr);

    // Simulate time passing by 'resending' the mocked frame's later and checking we receive the frame
    for ( uint32_t i = 0; i < 51; i++ )
    {
        HamJet::RTE::Timing::SystemTick::Tick();
    }

    pCANFrameBuffer = busPort.Fetch();
    EXPECT_TRUE(pCANFrameBuffer != nullptr);
    EXPECT_EQ(pCANFrameBuffer->CANContent.Data()[0], 10);
    EXPECT_EQ(pCANFrameBuffer->CANContent.Data()[1], 20);
    EXPECT_EQ(pCANFrameBuffer->CANContent.Data()[2], 30);
    EXPECT_EQ(pCANFrameBuffer->CANContent.Data()[3], 40);
    EXPECT_EQ(pCANFrameBuffer->CANContent.Data()[4], 50);
    EXPECT_EQ(pCANFrameBuffer->CANContent.Data()[5], 60);
    EXPECT_EQ(pCANFrameBuffer->CANContent.Data()[6], 70);
    EXPECT_EQ(pCANFrameBuffer->CANContent.Data()[7], 80);

    pCANFrameBuffer->ReleaseClaim();
}

TEST_F( TestGuardedBusPort, TestFetchFailureAfterBeingToldFramesToFetch )
{
    MockCANDriver CANDriver = MockCANDriver();
    GuardedBusPort busPort = GuardedBusPort( CANDriver, 50 );

    CANFrameBuffer* pCANFrameBuffer = nullptr;
    // lie to the bus port
    CANDriver.HasFramesToFetchWillReturn( true );
    CANDriver.FetchWillReturn( false );
    // bus port should give us a nullptr
    pCANFrameBuffer = busPort.Fetch();
    ASSERT_TRUE( pCANFrameBuffer == nullptr );
}
