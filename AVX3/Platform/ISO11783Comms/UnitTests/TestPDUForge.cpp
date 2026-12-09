///
/// Test the PDUForge class.
///
/// @file   TestPDUForge.cpp
/// @date   19/08/15
///

// Includes
#include <gtest/gtest.h>

#include "BaseProtocol/IParameterGroup.h"
#include "ISO11783Protocol/CANFrame.h"
#include "HJDataLinkComms/CANFrameBuffer.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "ISO11783Comms/PDUForge.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/PDUPool.h"

using namespace HamJet::Comms;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Protocols::ISO11783Protocol;

// Defines

// Types
#ifdef TESTDEBUG
#include <stdio.h>
#endif

class TestPDUForge : public testing::Test
{
public:
    TestPDUForge() :
        _pgSendFunctor( this, &TestPDUForge::DummySendPG )
    {}

protected:

        static const int PGNDummy = 60928;

        class DummyPG : public IParameterGroup
        {
        public:
            DummyPG() {}
            ~DummyPG() {}

            // Get the PGN for this parameter group
            uint32_t PGN() const override
            {
                return(PGNDummy);
            }

            uint8_t Priority() const override
            {
                return(4);
            }

            uint32_t EncodedSize() const override
            {
                return(3);
            }

            bool IsFastPacket() const override
            {
                return false;
            }

            int32_t PackIntoBytes(uint8_t* pbuffer, uint32_t bufferCapacity) const override
            {
                (void)pbuffer;
                (void)bufferCapacity;
                *pbuffer = 2;
                pbuffer++;
                *pbuffer = 4;
                pbuffer++;
                *pbuffer = 6;
                int32_t myval = 3;
                return(myval);
            }

            bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override
            {
                (void)pbuffer;
                (void)bufferLength;
                return true;
            }
        };

        HamJet::RTE::Patterns::Functor<TestPDUForge, bool, IParameterGroup&, Address, Address> _pgSendFunctor;

private:
        bool DummySendPG( IParameterGroup& parameterGroup, Address destination, Address source )
        {
            (void)parameterGroup;
            (void)destination;
            (void)source;
            return true;
        }


};

TEST_F( TestPDUForge, TestProcessPDU )
{
    Address destinationAddress = (Address)1;

    DummyPG dummyPG;

    ISO11783::PDUBuffer* ppduBuffer = ISO11783::PDUPool::Claim();
    ASSERT_NE( ppduBuffer, nullptr );
    ppduBuffer->PDUContent.Initialise( dummyPG, destinationAddress );
    ppduBuffer->PDUContent.EncodeParameterGroup( dummyPG );

    ppduBuffer->PDUContent.SetSourceAddress( (Address)56 );

    ASSERT_EQ( ppduBuffer->PDUContent.PGN(), PGNDummy );

    ISO11783::PDUForge forge( _pgSendFunctor );

    ASSERT_EQ( ppduBuffer->PDUContent.Priority(), dummyPG.Priority() );

    // Try and get a frame out of the queue before putting one in
    DataLink::CANFrameBuffer* pframeBuffer = forge.FrameBufferQueue().Dequeue();

    ASSERT_EQ( pframeBuffer, nullptr );

#ifdef TESTDEBUG
    printf("\nDefinitely not valid:\t");
    for(int i = 0; i < 8; i++)
    {
        printf("0x%x ", testFrame.Data[i]);
    }
#endif
    forge.ProcessPDU( *ppduBuffer );

    // Can we get a frame back out of the queue  now that we've put one in ?
    pframeBuffer = forge.FrameBufferQueue().Dequeue();

#ifdef TESTDEBUG
    printf("\nOught to be valid:\t");
    for (int i = 0; i < 8; i++)
    {
        printf("0x%x ", testFrame.Data[i]);
    }
#endif
    ASSERT_NE( pframeBuffer, nullptr );

    // Is it the same data that we put in ?
    ASSERT_EQ( pframeBuffer->CANContent.Identifier(), 284033336 );
    ASSERT_EQ( pframeBuffer->CANContent.DLC(), 3 );
    ASSERT_EQ( pframeBuffer->CANContent.Data()[0], 2 );
    ASSERT_EQ( pframeBuffer->CANContent.Data()[1], 4 );
    ASSERT_EQ( pframeBuffer->CANContent.Data()[2], 6 );

    // Cleanup:
    pframeBuffer->ReleaseClaim();
    ppduBuffer->ReleaseClaim();
}

TEST_F(TestPDUForge, TestProcessFrame)
{
    ISO11783Protocol::CANFrame dummy( Priority::Priority4, PGNDummy, static_cast<Address>( 100 ), static_cast<Address>( 44 ) );

    ASSERT_EQ( dummy.Identifier(), 284058668 );

    DataLink::CANFrameBuffer* pframeBuffer = DataLink::RXCANFramePool::Claim();

    ASSERT_NE( pframeBuffer, nullptr );

    uint8_t data[8];

    data[0] = 1;
    data[1] = 2;
    data[2] = 3;
    data[3] = 4;
    data[4] = 5;
    data[5] = 6;
    data[6] = 7;
    data[7] = 0xFF;

    pframeBuffer->CANContent.SetIdentifier( dummy.Identifier() );
    pframeBuffer->CANContent.SetData( &data[0], 7 );

    ISO11783::PDUForge forge( _pgSendFunctor );

    ISO11783::PDUBuffer* ppduBuffer = forge.ProcessFrameBuffer( *pframeBuffer );

    ASSERT_EQ( ppduBuffer->ReferenceCount(), 1 );
    ASSERT_EQ( ppduBuffer->PDUContent.Priority(), 6 );
    ASSERT_EQ( ppduBuffer->PDUContent.PGN(), PGNDummy );
    ASSERT_EQ( ppduBuffer->PDUContent.IsFastPacket(), false );
    ASSERT_EQ( ppduBuffer->PDUContent.DestinationAddress(), 100 );
    ASSERT_EQ( ppduBuffer->PDUContent.SourceAddress(), 44 );
    ASSERT_EQ( ppduBuffer->PDUContent.EncodedParameterGroupLength(), 7 );

    // Cleanup:
    ppduBuffer->ReleaseClaim();
}