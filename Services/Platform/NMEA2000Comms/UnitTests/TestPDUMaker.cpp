///
/// Test the NMEA2000::PDUMaker class.
///

// Includes
#include <gtest/gtest.h>
#include "HJDataLinkComms/CANFramePool.h"
#include "HJDataLinkComms/DatablockPool.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/PDUPool.h"
#include "BaseProtocol/IParameterGroup.h"
#include "NMEA2000Comms/PDUMaker.h"

using namespace HamJet::Comms;

using namespace HamJet::Protocols::BaseProtocol;

// Defines
#define HWV_PGN_COMMAND 65532   // 0x0FFFC
#define HWV_PGN_DATA    65533   // 0x0FFFD

// Types

class TestPDUMaker : public testing::Test
{
};

TEST_F(TestPDUMaker, TestFastPDUMakeWithSingleFrame)
{
    using namespace HamJet::Protocols::ISO11783Protocol;

    HamJet::Protocols::ISO11783Protocol::CANFrame dummy(Priority::Priority4, HWV_PGN_COMMAND, Address::AddressGlobal, Address::AddressFirst );

    DataLink::CANFrameBuffer* pframeBuffer = DataLink::RXCANFramePool::Claim();
    ASSERT_NE( pframeBuffer, nullptr );

    (pframeBuffer->CANContent).SetIdentifier(dummy.Identifier());

    uint8_t dataBuffer[8];

    dataBuffer[0] = 0x06;
    dataBuffer[1] = 3;
    dataBuffer[2] = 0x01;
    dataBuffer[3] = 0x02;
    dataBuffer[4] = 0x03;
    dataBuffer[5] = (uint8_t)0xFF;
    dataBuffer[6] = (uint8_t)0xFF;
    dataBuffer[7] = (uint8_t)0xFF;

    pframeBuffer->CANContent.SetData( dataBuffer, 8 );

    NMEA2000::PDUMaker PDUMaker( NMEA2000::FastPacketFormat::HJ );

    PDUMaker.ProcessFrameBuffer( *pframeBuffer );

    ISO11783::PDUBuffer* ppduBuffer = PDUMaker.GetPDU();

    ASSERT_NE( ppduBuffer, nullptr );
    ASSERT_EQ( ppduBuffer->PDUContent.EncodedParameterGroupLength(), 3 );
    ASSERT_EQ( ( ppduBuffer->PDUContent.EncodedParameterGroup() )[0], 1 );
    ASSERT_EQ( ( ppduBuffer->PDUContent.EncodedParameterGroup() )[1], 2 );
    ASSERT_EQ( ( ppduBuffer->PDUContent.EncodedParameterGroup() )[2], 3 );

    // Cleanup:
    // -:NMEAPDUMKRPDUOWNERCLAIM:- Release the claim made by ProcessFrameBuffer()...
    ppduBuffer->ReleaseClaim();
    pframeBuffer->ReleaseClaim();
}

TEST_F(TestPDUMaker, TestFastPDUMakeWithMultipleFrames)
{
    using namespace HamJet::Protocols::ISO11783Protocol;

    HamJet::Protocols::ISO11783Protocol::CANFrame dummy(Priority::Priority4, HWV_PGN_COMMAND, Address::AddressGlobal, Address::AddressFirst );

    uint8_t dataBuffer[8];

    // Frame 1
    DataLink::CANFrameBuffer* pframeBuffer1 = DataLink::RXCANFramePool::Claim();

    ASSERT_NE( pframeBuffer1, nullptr );

    ( pframeBuffer1->CANContent ).SetIdentifier(dummy.Identifier());

    dataBuffer[0] = 0x06;
    dataBuffer[1] = 17;
    dataBuffer[2] = 0x01;
    dataBuffer[3] = 0x02;
    dataBuffer[4] = 0x03;
    dataBuffer[5] = 0x04;
    dataBuffer[6] = 0x05;
    dataBuffer[7] = 0x06;

    pframeBuffer1->CANContent.SetData( dataBuffer, 8 );

    // Frame 2
    DataLink::CANFrameBuffer* pframeBuffer2 = DataLink::RXCANFramePool::Claim();

    ASSERT_NE( pframeBuffer2, nullptr );

    ( pframeBuffer2->CANContent ).SetIdentifier(dummy.Identifier());

    dataBuffer[0] = 0x0E;
    dataBuffer[1] = 0x07;
    dataBuffer[2] = 0x08;
    dataBuffer[3] = 0x09;
    dataBuffer[4] = 0x0A;
    dataBuffer[5] = 0x0B;
    dataBuffer[6] = 0x0C;
    dataBuffer[7] = 0x0D;

    pframeBuffer2->CANContent.SetData( dataBuffer, 8 );

    // Frame 3
    DataLink::CANFrameBuffer* pframeBuffer3 = DataLink::RXCANFramePool::Claim();

    ASSERT_NE( pframeBuffer3, nullptr );

    ( pframeBuffer3->CANContent ).SetIdentifier(dummy.Identifier());

    dataBuffer[0] = 0x16;
    dataBuffer[1] = 0x0E;
    dataBuffer[2] = 0x0F;
    dataBuffer[3] = 0x10;
    dataBuffer[4] = 0x11;
    dataBuffer[5] = (uint8_t)0xFF;
    dataBuffer[6] = (uint8_t)0xFF;
    dataBuffer[7] = (uint8_t)0xFF;

     pframeBuffer3->CANContent.SetData( dataBuffer, 8 );

    NMEA2000::PDUMaker PDUMaker( NMEA2000::FastPacketFormat::HJ );

    PDUMaker.ProcessFrameBuffer( *pframeBuffer1 );

    ISO11783::PDUBuffer * ppduBuffer = PDUMaker.GetPDU();

    ASSERT_EQ( ppduBuffer, nullptr );

    PDUMaker.ProcessFrameBuffer( *pframeBuffer2 );

    ppduBuffer = PDUMaker.GetPDU();

    ASSERT_EQ( ppduBuffer, nullptr );

    PDUMaker.ProcessFrameBuffer( *pframeBuffer3 );

    ppduBuffer = PDUMaker.GetPDU();

    ASSERT_NE( ppduBuffer, nullptr );

    ASSERT_EQ( ppduBuffer->PDUContent.EncodedParameterGroupLength(), 17 );

    for ( uint_fast8_t i = 0; i < 17; i++ )
    {
        ASSERT_EQ( ( ppduBuffer->PDUContent.EncodedParameterGroup() )[i], i + 1 );
    }

    // Cleanup:
    // -:NMEAPDUMKRPDUOWNERCLAIM:- Release the claim made by ProcessFrameBuffer()...
    ppduBuffer->ReleaseClaim();
    pframeBuffer1->ReleaseClaim();
    pframeBuffer2->ReleaseClaim();
    pframeBuffer3->ReleaseClaim();
}


TEST_F( TestPDUMaker, TestFastPDUMakeWithMultipleFramesAndMultipleSources )
{
    using namespace HamJet::Protocols::ISO11783Protocol;

    HamJet::Protocols::ISO11783Protocol::CANFrame dummy1( Priority::Priority4, HWV_PGN_COMMAND, Address::AddressGlobal, static_cast<Address>(69) );
    HamJet::Protocols::ISO11783Protocol::CANFrame dummy2( Priority::Priority4, HWV_PGN_COMMAND, Address::AddressGlobal, static_cast<Address>(42) );
    uint8_t dataBuffer[8];

    // Frame 1
    DataLink::CANFrameBuffer* pframeBuffer1 = DataLink::RXCANFramePool::Claim();
    (pframeBuffer1->CANContent).SetIdentifier( dummy1.Identifier() );
    dataBuffer[0] = (0 << 3) + 6;
    dataBuffer[1] = 17;
    dataBuffer[2] = 0x01;
    dataBuffer[3] = 0x02;
    dataBuffer[4] = 0x03;
    dataBuffer[5] = 0x04;
    dataBuffer[6] = 0x05;
    dataBuffer[7] = 0x06;
    pframeBuffer1->CANContent.SetData( dataBuffer, 8 );

    // Frame 1 FROM ANOTHER ADDRESS
    DataLink::CANFrameBuffer* pframeBuffer1a = DataLink::RXCANFramePool::Claim();
    (pframeBuffer1a->CANContent).SetIdentifier( dummy2.Identifier() );
    dataBuffer[0] = (0 << 3) + 6;
    dataBuffer[1] = 17;
    dataBuffer[2] = 0x11;
    dataBuffer[3] = 0x12;
    dataBuffer[4] = 0x13;
    dataBuffer[5] = 0x14;
    dataBuffer[6] = 0x15;
    dataBuffer[7] = 0x16;
    pframeBuffer1a->CANContent.SetData( dataBuffer, 8 );

    // Frame 2 FROM ANOTHER ADDRESS
    DataLink::CANFrameBuffer* pframeBuffer1b = DataLink::RXCANFramePool::Claim();
    (pframeBuffer1b->CANContent).SetIdentifier( dummy2.Identifier() );
    dataBuffer[0] = (1 << 3) + 6;
    dataBuffer[1] = 0x17;
    dataBuffer[2] = 0x18;
    dataBuffer[3] = 0x19;
    dataBuffer[4] = 0x1A;
    dataBuffer[5] = 0x1B;
    dataBuffer[6] = 0x1C;
    dataBuffer[7] = 0x1D;
    pframeBuffer1b->CANContent.SetData( dataBuffer, 8 );

    // Frame 2
    DataLink::CANFrameBuffer* pframeBuffer2 = DataLink::RXCANFramePool::Claim();
    (pframeBuffer2->CANContent).SetIdentifier( dummy1.Identifier() );
    dataBuffer[0] = (1 << 3) + 6;
    dataBuffer[1] = 0x07;
    dataBuffer[2] = 0x08;
    dataBuffer[3] = 0x09;
    dataBuffer[4] = 0x0A;
    dataBuffer[5] = 0x0B;
    dataBuffer[6] = 0x0C;
    dataBuffer[7] = 0x0D;
    pframeBuffer2->CANContent.SetData( dataBuffer, 8 );

    // Frame 3
    DataLink::CANFrameBuffer* pframeBuffer3 = DataLink::RXCANFramePool::Claim();
    (pframeBuffer3->CANContent).SetIdentifier( dummy1.Identifier() );
    dataBuffer[0] = (2 << 3) + 6;
    dataBuffer[1] = 0x0E;
    dataBuffer[2] = 0x0F;
    dataBuffer[3] = 0x10;
    dataBuffer[4] = 0x11;
    dataBuffer[5] = (uint8_t)0xFF;
    dataBuffer[6] = (uint8_t)0xFF;
    dataBuffer[7] = (uint8_t)0xFF;
    pframeBuffer3->CANContent.SetData( dataBuffer, 8 );


    NMEA2000::PDUMaker PDUMaker( NMEA2000::FastPacketFormat::HJ );
    ISO11783::PDUBuffer* ppduBuffer;

    PDUMaker.ProcessFrameBuffer( *pframeBuffer1 );
    ppduBuffer = PDUMaker.GetPDU();
    EXPECT_EQ( ppduBuffer, nullptr );

    PDUMaker.ProcessFrameBuffer( *pframeBuffer1a );
    ppduBuffer = PDUMaker.GetPDU();
    EXPECT_EQ( ppduBuffer, nullptr );

    PDUMaker.ProcessFrameBuffer( *pframeBuffer1b );
    ppduBuffer = PDUMaker.GetPDU();
    EXPECT_EQ( ppduBuffer, nullptr );

    PDUMaker.ProcessFrameBuffer( *pframeBuffer2 );
    ppduBuffer = PDUMaker.GetPDU();
    EXPECT_EQ( ppduBuffer, nullptr );

    PDUMaker.ProcessFrameBuffer( *pframeBuffer3 );
    ppduBuffer = PDUMaker.GetPDU();
    EXPECT_NE( ppduBuffer, nullptr );
    EXPECT_EQ( ppduBuffer->PDUContent.EncodedParameterGroupLength(), 17 );
    for ( uint_fast8_t i = 0; i < 17; i++ )
    {
        EXPECT_EQ( (ppduBuffer->PDUContent.EncodedParameterGroup())[i], i + 1 );
    }

    // Cleanup:
    // -:NMEAPDUMKRPDUOWNERCLAIM:- Release the claim made by ProcessFrameBuffer()...
    ppduBuffer->ReleaseClaim();
    pframeBuffer1->ReleaseClaim();
    pframeBuffer1a->ReleaseClaim();
    pframeBuffer1b->ReleaseClaim();
    pframeBuffer2->ReleaseClaim();
    pframeBuffer3->ReleaseClaim();
}
