///
/// Test the NMEA2000::FrameMaker class.
///

// Includes
#include <gtest/gtest.h>
#include "HamRTime/Collections/BufferQueue.h"
#include "BaseProtocol/IParameterGroup.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/PDUPool.h"
#include "HJDataLinkComms/DatablockPool.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "NMEA2000Comms/FrameMaker.h"

using namespace HamJet::RTE::Collections;
using namespace HamJet;
using namespace HamJet;
using HamJet::Protocols::BaseProtocol::IParameterGroup;

// Defines

// Types

class TestFrameMaker : public testing::Test
{
public:

    static const int PGNFastPacketTest = 126720;   // 0x1EF00

    class LargeTestPG : public IParameterGroup
    {
    public:
        LargeTestPG() {}
        ~LargeTestPG() {}

        // Get the PGN for this parameter group
        uint32_t PGN() const override
        {
            return(PGNFastPacketTest);
        }

        uint8_t Priority() const override
        {
            return(5);
        }

        uint32_t EncodedSize() const override
        {
            return(23);
        }

        bool IsFastPacket() const override
        {
            return true;
        }

        int32_t PackIntoBytes(uint8_t* pbuffer, uint32_t bufferCapacity) const override
        {
            (void)pbuffer;
            (void)bufferCapacity;
            pbuffer[0] = 101;
            pbuffer[1] = 102;
            pbuffer[2] = 103;
            pbuffer[3] = 104;
            pbuffer[4] = 105;
            pbuffer[5] = 106;

            pbuffer[6] = 107;
            pbuffer[7] = 108;
            pbuffer[8] = 109;
            pbuffer[9] = 110;
            pbuffer[10] = 111;
            pbuffer[11] = 112;
            pbuffer[12] = 113;

            pbuffer[13] = 114;
            pbuffer[14] = 115;
            pbuffer[15] = 116;
            pbuffer[16] = 117;
            pbuffer[17] = 118;
            pbuffer[18] = 119;
            pbuffer[19] = 120;

            pbuffer[20] = 121;
            pbuffer[21] = 122;
            pbuffer[22] = 123;
            return(23);
        }

        bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override
        {
            (void)pbuffer;
            (void)bufferLength;
            return true;
        }
    };
};

TEST_F(TestFrameMaker, TestProcessOnePDU)
{
    LargeTestPG fastPacketTest;

    Comms::ISO11783::PDUBuffer* ppduBuffer = Comms::ISO11783::PDUPool::Claim();
    ASSERT_NE( ppduBuffer, nullptr );
    ppduBuffer->PDUContent.Initialise( fastPacketTest, ( Protocols::ISO11783Protocol::Address )100 );
    ppduBuffer->PDUContent.SetSourceAddress( ( Protocols::ISO11783Protocol::Address )101 );
    ASSERT_TRUE( ppduBuffer->PDUContent.EncodeParameterGroup( fastPacketTest ) );

    BufferQueue<Comms::DataLink::CANFrameBuffer> frameBufferQueue( Comms::DataLink::TXCANFramePool::DefaultCapacity );

    Comms::NMEA2000::FrameMaker* pframeMaker = new Comms::NMEA2000::FrameMaker( frameBufferQueue, Comms::NMEA2000::FastPacketFormat::HJ );

    ASSERT_TRUE( pframeMaker->ProcessPDU( *ppduBuffer ) );
    pframeMaker->Tick();
    ASSERT_EQ( frameBufferQueue.Count(), 3 );
    pframeMaker->Tick();
    ASSERT_EQ( frameBufferQueue.Count(), 4 );

    uint8_t expectedValue = 101;
    uint8_t expectedFrameNumber = 0;
    uint8_t expectedSequenceNumber = 0;

    // Frame 1
    Comms::DataLink::CANFrameBuffer* pframeBuffer = frameBufferQueue.Peek();
    ASSERT_NE( pframeBuffer, nullptr );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Identifier(), 368010341 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).DLC(), 8 );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[0], ( ( expectedFrameNumber++ << 3 ) | expectedSequenceNumber ) );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[1], 23 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[2], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[3], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[4], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[5], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[6], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[7], expectedValue++ );

    pframeBuffer = frameBufferQueue.Dequeue(true);
    ASSERT_NE( pframeBuffer, nullptr );

    // Frames 2 - 3
    for ( uint8_t i = 1; i < 3; i++ )
    {
        pframeBuffer = frameBufferQueue.Peek();
        ASSERT_NE( pframeBuffer, nullptr );

        ASSERT_EQ( ( pframeBuffer->CANContent ).Identifier(), 368010341 );
        ASSERT_EQ( ( pframeBuffer->CANContent ).DLC(), 8 );

        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[0], ( ( expectedFrameNumber++ << 3 ) | expectedSequenceNumber ) );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[1], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[2], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[3], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[4], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[5], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[6], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[7], expectedValue++ );

        pframeBuffer = frameBufferQueue.Dequeue(true);
        ASSERT_NE( pframeBuffer, nullptr );
    }

    // Frame 4
    pframeBuffer = frameBufferQueue.Peek();
    ASSERT_NE( pframeBuffer, nullptr );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Identifier(), 368010341 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).DLC(), 4 );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[0], ( ( expectedFrameNumber++ << 3 ) | expectedSequenceNumber ) );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[1], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[2], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[3], expectedValue++ );

    pframeBuffer = frameBufferQueue.Dequeue(true);
    ASSERT_NE( pframeBuffer, nullptr );

    // Cleanup:
    ppduBuffer->ReleaseClaim();
}

TEST_F(TestFrameMaker, TestProcessTwoPDUs)
{
    LargeTestPG fastPacketTest;

    Comms::ISO11783::PDUBuffer* ppduBuffer = Comms::ISO11783::PDUPool::Claim();
    ASSERT_NE( ppduBuffer, nullptr );
    ppduBuffer->PDUContent.Initialise( fastPacketTest, ( Protocols::ISO11783Protocol::Address )100 );
    ppduBuffer->PDUContent.SetSourceAddress( ( Protocols::ISO11783Protocol::Address )101 );
    ASSERT_TRUE( ppduBuffer->PDUContent.EncodeParameterGroup( fastPacketTest) );

    BufferQueue<Comms::DataLink::CANFrameBuffer> frameBufferQueue(Comms::DataLink::RXCANFramePool::DefaultCapacity);

    Comms::NMEA2000::FrameMaker *pframeMaker = new Comms::NMEA2000::FrameMaker( frameBufferQueue, Comms::NMEA2000::FastPacketFormat::HJ );

    ASSERT_TRUE( pframeMaker->ProcessPDU( *ppduBuffer ) );
    pframeMaker->Tick();

    ASSERT_TRUE( pframeMaker->ProcessPDU( *ppduBuffer ) );
    pframeMaker->Tick();

    ASSERT_EQ( frameBufferQueue.Count(), 6 );

    pframeMaker->Tick();
    ASSERT_EQ( frameBufferQueue.Count(), 8 );

    // First PDU
    uint8_t expectedValue = 101;
    uint8_t expectedFrameNumber = 0;
    uint8_t expectedSequenceNumber = 0;

    // Frame 1
    Comms::DataLink::CANFrameBuffer* pframeBuffer = frameBufferQueue.Peek();
    ASSERT_NE( pframeBuffer, nullptr );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Identifier(), 368010341 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).DLC(), 8 );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[0], ( ( expectedFrameNumber++ << 3 ) | expectedSequenceNumber ) );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[1], 23 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[2], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[3], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[4], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[5], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[6], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[7], expectedValue++ );

    pframeBuffer = frameBufferQueue.Dequeue(true);
    ASSERT_NE( pframeBuffer, nullptr );

    // Frames 2 - 3
    for ( uint8_t i = 1; i < 3; i++ )
    {
        pframeBuffer = frameBufferQueue.Peek();
        ASSERT_NE( pframeBuffer, nullptr );

        ASSERT_EQ( ( pframeBuffer->CANContent ).Identifier(), 368010341 );
        ASSERT_EQ( ( pframeBuffer->CANContent ).DLC(), 8 );

        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[0], ( ( expectedFrameNumber++ << 3 ) | expectedSequenceNumber ) );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[1], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[2], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[3], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[4], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[5], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[6], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[7], expectedValue++ );

        pframeBuffer = frameBufferQueue.Dequeue(true);
        ASSERT_NE( pframeBuffer, nullptr );
    }

    // Frame 4
    pframeBuffer = frameBufferQueue.Peek();
    ASSERT_NE( pframeBuffer, nullptr );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Identifier(), 368010341 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).DLC(), 4 );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[0], ( ( expectedFrameNumber++ << 3 ) | expectedSequenceNumber ) );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[1], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[2], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[3], expectedValue++ );

    pframeBuffer = frameBufferQueue.Dequeue(true);
    ASSERT_NE( pframeBuffer, nullptr );


    // Second PDU
    expectedValue = 101;
    expectedFrameNumber = 0;
    expectedSequenceNumber = 1;

    // Frame 1
    pframeBuffer = frameBufferQueue.Peek();
    ASSERT_NE( pframeBuffer, nullptr );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Identifier(), 368010341 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).DLC(), 8 );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[0], ( ( expectedFrameNumber++ << 3 ) | expectedSequenceNumber ) );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[1], 23 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[2], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[3], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[4], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[5], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[6], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[7], expectedValue++ );

    pframeBuffer = frameBufferQueue.Dequeue(true);
    ASSERT_NE( pframeBuffer, nullptr );

    // Frames 2 - 3
    for ( uint8_t i = 1; i < 3; i++ )
    {
        pframeBuffer = frameBufferQueue.Peek();
        ASSERT_NE( pframeBuffer, nullptr );

        ASSERT_EQ( ( pframeBuffer->CANContent ).Identifier(), 368010341 );
        ASSERT_EQ( ( pframeBuffer->CANContent ).DLC(), 8 );

        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[0], ( ( expectedFrameNumber++ << 3 ) | expectedSequenceNumber ) );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[1], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[2], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[3], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[4], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[5], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[6], expectedValue++ );
        ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[7], expectedValue++ );

        pframeBuffer = frameBufferQueue.Dequeue(true);
        ASSERT_NE( pframeBuffer, nullptr );
    }

    // Frame 4
    pframeBuffer = frameBufferQueue.Peek();
    ASSERT_NE( pframeBuffer, nullptr );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Identifier(), 368010341 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).DLC(), 4 );

    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[0], ( ( expectedFrameNumber++ << 3 ) | expectedSequenceNumber ) );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[1], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[2], expectedValue++ );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[3], expectedValue++ );

    pframeBuffer = frameBufferQueue.Dequeue(true);
    ASSERT_NE( pframeBuffer, nullptr );

    // Cleanup:
    ppduBuffer->ReleaseClaim();
}

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

