#include <gtest/gtest.h>

#include "HJDataLinkComms/NodeMonitor.h"

using namespace HamJet::Comms::DataLink;
using namespace HamJet::Drivers;
using namespace HamJet::Protocols;


namespace NodeMonitorTest
{
static HWMap::CANPort portToTest = (HWMap::CANPort)3;
}

class TestNodeMonitor: public testing::Test
{
public:
    void SetUp() override
    {
        NodeMonitor::AddRecorder( new AddressRecorder( NodeMonitorTest::portToTest ) );
    }

protected:
    uint8_t GetRecorderExpiryThreshold( HWMap::CANPort recorderIndex )
    {
        return NodeMonitor::_precorders[(uint32_t)recorderIndex]->_ExpiryThreshold;
    }

    uint8_t GetAgeOfRecordedAddress( HWMap::CANPort recorderIndex, ISO11783Protocol::Address address, uint8_t receivedPortIndex = 0 )
    {
        return ( receivedPortIndex == 0
                 ? NodeMonitor::_precorders[(uint32_t)recorderIndex]->_addressesAge0[(uint8_t)address]
                 : NodeMonitor::_precorders[(uint32_t) recorderIndex]->_addressesAge1[(uint8_t) address] );
    }

    bool Exists( const uint8_t a, const uint8_t* parray, const uint8_t inCount )
    {
        if ( parray != nullptr )
        {
            for ( uint_fast8_t i = 0; i < inCount; i++ )
            {
                if ( parray[i] == a )
                {
                    return true;
                }
            }
        }

        // not found
        return false;
    }
};

TEST_F( TestNodeMonitor, TestAddAddress )
{
    ISO11783Protocol::Address addressToTest = ( ISO11783Protocol::Address )1;

    NodeMonitor::Update( addressToTest, NodeMonitorTest::portToTest, 0 );
    NodeMonitor::Tick();
    ASSERT_EQ( GetAgeOfRecordedAddress( NodeMonitorTest::portToTest, addressToTest ), 1 );
}

TEST_F( TestNodeMonitor, TestClearRecords )
{
    ISO11783Protocol::Address addressToTest = ( ISO11783Protocol::Address )1;

    NodeMonitor::Update( addressToTest, NodeMonitorTest::portToTest, 0 );
    NodeMonitor::Tick();
    ASSERT_EQ( GetAgeOfRecordedAddress( NodeMonitorTest::portToTest, addressToTest ), 1 );
    NodeMonitor::Clear( NodeMonitorTest::portToTest );
    ASSERT_EQ( GetAgeOfRecordedAddress( NodeMonitorTest::portToTest, addressToTest ), UINT8_MAX );
}

TEST_F( TestNodeMonitor, TestTick )
{
    ISO11783Protocol::Address addressToTest = ( ISO11783Protocol::Address )1;

    NodeMonitor::Update( addressToTest, NodeMonitorTest::portToTest, 0 );
    ASSERT_EQ( GetAgeOfRecordedAddress( NodeMonitorTest::portToTest, addressToTest ), 0 );
    NodeMonitor::Tick();
    ASSERT_EQ( GetAgeOfRecordedAddress( NodeMonitorTest::portToTest, addressToTest ), 1 );
    NodeMonitor::Tick();
    ASSERT_EQ( GetAgeOfRecordedAddress( NodeMonitorTest::portToTest, addressToTest ), 2 );
    NodeMonitor::Update( ( ISO11783Protocol::Address )1, NodeMonitorTest::portToTest, 0 );
    ASSERT_EQ( GetAgeOfRecordedAddress( NodeMonitorTest::portToTest, addressToTest ), 0 );
}

TEST_F( TestNodeMonitor, TestExpiry )
{
    ISO11783Protocol::Address addressToTest = ( ISO11783Protocol::Address )1;

    NodeMonitor::Update( addressToTest, NodeMonitorTest::portToTest, 0 );

    for ( int32_t i = 0; i < ( GetRecorderExpiryThreshold( NodeMonitorTest::portToTest ) + 1 ); i++)
    {
        ASSERT_EQ( GetAgeOfRecordedAddress( NodeMonitorTest::portToTest, addressToTest ), i );
        NodeMonitor::Tick();
    }

    // should have expired by now
    ASSERT_EQ( GetAgeOfRecordedAddress( NodeMonitorTest::portToTest, addressToTest ), UINT8_MAX );
}

TEST_F( TestNodeMonitor, TestTooManyAddresses )
{
    for ( uint8_t i = 0; i < ISO11783Protocol::AddressLast + 1; i++ )
    {
        NodeMonitor::Update( ( ISO11783Protocol::Address )i, NodeMonitorTest::portToTest, 0 );
    }

    NodeMonitor::Tick();

    // Make sure the last recorded address is ticked
    ASSERT_EQ( GetAgeOfRecordedAddress( NodeMonitorTest::portToTest, ISO11783Protocol::AddressLast ), 1 );
}

TEST_F( TestNodeMonitor, TestGetActiveAddresses )
{
    const uint32_t numAddresses = 25;
    const uint32_t numReq= 20;
    ISO11783Protocol::Address reqAddresses[numAddresses];
    uint8_t addresses[numAddresses] = { 11, 44, 56, 245, 42, 85, 135, 93, 83, 99, 201, 35, 97, 45, 25, 34, 167, 54, 168, 127, 198, 164, 64, 36, 78 };

    for ( uint16_t i = 0; i < numAddresses; i++ )
    {
        NodeMonitor::Update( ( ISO11783Protocol::Address )addresses[i], NodeMonitorTest::portToTest, 0 );
    }

    EXPECT_EQ( NodeMonitor::GetActiveAddresses( reqAddresses, numReq, NodeMonitorTest::portToTest ), numAddresses );

    for ( uint16_t i = 0; i < numReq; i++ )
    {
        // The order is not guaranteed...
        EXPECT_TRUE( Exists( reqAddresses[i], addresses, numAddresses ) );
    }

}
