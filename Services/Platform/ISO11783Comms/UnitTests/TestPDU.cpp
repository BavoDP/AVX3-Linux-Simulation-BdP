///
/// Test the PDU class.
///
/// @file   TestPDU.cpp
/// @date   19/08/15
///

// Includes
#include <gtest/gtest.h>
#include "BaseProtocol/IParameterGroup.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/PDUPool.h"

using namespace HamJet::Comms;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Protocols::BaseProtocol;

namespace PDUTester
{
    static const int PGNDummy = 60928;

    class DummyPG : public IParameterGroup
    {
    public:
        DummyPG() {}
        ~DummyPG() {}

        // Get the PGN for this parameter group
        uint32_t PGN() const override
        {
            return( PGNDummy );
        }

        uint8_t Priority() const override
        {
            return( 4 );
        }

        uint32_t EncodedSize() const override
        {
            return 7;
        }

        bool IsFastPacket() const override
        {
            return false;
        }

        int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override
        {
            (void)pbuffer;
            (void)bufferCapacity;
            return 7;
        }

        bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override
        {
            (void)pbuffer;
            (void)bufferLength;
            return true;
        }
    };
}

class TestPDU : public testing::Test
{
};

TEST_F( TestPDU, TestEncode )
{
    using namespace HamJet::Protocols::ISO11783Protocol;
    Address destinationAddress = (Address)1;

    PDUTester::DummyPG dummyPG;

    PDUBuffer* ppduBuffer = PDUPool::Claim();
    ASSERT_NE( ppduBuffer, nullptr );
    ppduBuffer->PDUContent.Initialise( dummyPG, destinationAddress );

    ASSERT_EQ( ppduBuffer->PDUContent.PGN(), PDUTester::PGNDummy );
    ASSERT_EQ( ppduBuffer->PDUContent.Priority(), dummyPG.Priority() );
    ASSERT_EQ( ppduBuffer->PDUContent.DestinationAddress(), destinationAddress );

    bool status = ppduBuffer->PDUContent.EncodeParameterGroup( dummyPG );

    ASSERT_EQ( status, true );
    ASSERT_EQ( ppduBuffer->PDUContent.EncodedParameterGroupLength(), dummyPG.EncodedSize() );

    // Cleanup:
    ppduBuffer->ReleaseClaim();
}
