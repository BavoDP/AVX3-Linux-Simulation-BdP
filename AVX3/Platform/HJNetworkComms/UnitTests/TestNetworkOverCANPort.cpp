/// Unit tests for Network Port

#include "gtest/gtest.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "HamRTime/Blocking/Event.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "BaseProtocol/IParameterGroup.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/PDUForge.h"
#include "ISO11783Comms/PDUPool.h"
#include "ISO11783Comms/AddressClaimSTM.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "ISO11783Protocol/Protocol.h"
#include "HJNetworkComms/NetworkOverCANPort.h"
#include "HJProtocol/Protocol.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::Comms;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Protocols;

static const uint32_t PortTestPGN = 60928;


class PortTestPG : public IParameterGroup
{
public:
    PortTestPG() {}
    ~PortTestPG() {}

    // Get the PGN for this parameter group
    uint32_t PGN() const override
    {
        return ( PortTestPGN );
    }

    uint8_t Priority() const override
    {
        return ( 6 );
    }

    uint32_t EncodedSize() const override
    {
        return ( 3 );
    }

    bool IsFastPacket() const override
    {
        return false;
    }

    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t capacity ) const override
    {
        (void)pbuffer;
        (void)capacity;
        *pbuffer = 2;
        pbuffer++;
        *pbuffer = 4;
        pbuffer++;
        *pbuffer = 6;
        int32_t myval = 3;
        return ( myval );
    }

    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override
    {
        (void)pbuffer;
        (void)bufferLength;
        return true;
    }
};

class MockCANFrameBufferPort : public DataLink::ICANFrameBufferPort
{
public:
    MockCANFrameBufferPort() :
        DataLink::ICANFrameBufferPort(),
        Behaviour( MockBehaviour::GLOBAL_ADDR ),
        ClaimedAddress( HamJet::Protocols::ISO11783Protocol::AddressNull ),
        _sent( 0 ),
        _fetched( 0 )
    {}

    bool Send( DataLink::CANFrameBuffer& frameBuffer ) override
    {
        if ( SimulateSendFailure )
        {
            return false;
        }
        _psentFrameBuffer = &frameBuffer;
        // Disobey the ICANFrameBufferPort::Send comment and auto-magically release the claim.
        // Just to keep the Unit Tests a bit cleaner...
        // PENDING:(WLF:) Not sure this is a good idea... Is it better if this behaves like a NORMAL ICANFrameBufferPort???
        frameBuffer.ReleaseClaim();
        _sent++;
        return true;
    }

    DataLink::CANFrameBuffer* Fetch() override
    {
        if ( Behaviour == MockBehaviour::NO_PDU )
        {
            return nullptr;
        }
        else
        {
            uint8_t DLC = 8;
            HamJet::Protocols::ISO11783Protocol::Address destinationAddress = HamJet::Protocols::ISO11783Protocol::Address::AddressNull;

            switch ( Behaviour )
            {
            case MockBehaviour::GLOBAL_ADDR:
                destinationAddress = HamJet::Protocols::ISO11783Protocol::Address::AddressGlobal;
                break;
            case MockBehaviour::NO_ADDR:
                destinationAddress = HamJet::Protocols::ISO11783Protocol::Address::AddressNull;
                break;
            case MockBehaviour::INVALID_PDU:
                destinationAddress = HamJet::Protocols::ISO11783Protocol::Address::AddressGlobal;
                DLC = 42;
                break;
            case MockBehaviour::MY_ADDR:
                destinationAddress = ClaimedAddress;
                break;
            default:
                break;
            }
            // make sure the CANFrameBufferPool is as full as possible
            DataLink::CANFrameBuffer* pframeBuffer = DataLink::RXCANFramePool::Claim();
            if ( pframeBuffer != nullptr )
            {
                HamJet::Protocols::ISO11783Protocol::CANFrame dummy( HamJet::Protocols::ISO11783Protocol::Priority::Priority4,
                                                                     PortTestPGN,
                                                                     destinationAddress,
                                                                     static_cast<HamJet::Protocols::ISO11783Protocol::Address>( 4 ) );

                pframeBuffer->CANContent.SetIdentifier( dummy.Identifier() );

                for ( int i = 0; i < 8; i++ )
                {
                    ( pframeBuffer->CANContent ).Data()[i] = '4';
                }

                pframeBuffer->CANContent.SetDLC( DLC );

                _fetched++;
            }
            return pframeBuffer;
        }
    }

    void Flush() override
    {}

    bool HasFrameBuffersToSend() const override
    {
        return false;
    }

    bool HasFrameBuffersToFetch() const override
    {
        return true;
    }

    bool HasCommsConnected() const override
    {
        return true;
    }

    uint32_t FramesFetched() const override
    {
        return _fetched;
    }

    uint32_t FramesSent() const override
    {
        return _sent;
    }

    uint16_t FramesUnsent() const override
    {
        return 0u;
    }

    uint16_t FramesUnfetched() const override
    {
        return 0u;
    }

    void DumpCounters() const override
    {
        // do nothing
    }

    DataLink::CANFrameBuffer* SentFrame() { return _psentFrameBuffer; }

    /// Mocking interface:

    enum class MockBehaviour
    {
        GLOBAL_ADDR = 0,
        NO_ADDR = 1,
        NO_PDU = 2,
        INVALID_PDU = 3,
        MY_ADDR = 4
    };
    MockBehaviour Behaviour;
    bool SimulateSendFailure = false;

    const HamJet::Protocols::ISO11783Protocol::Address ClaimedAddress;

private:
    DataLink::CANFrameBuffer* _psentFrameBuffer;
    uint32_t _sent;
    uint32_t _fetched;
};

class TestNetworkOverCANPort : public testing::Test
{
public:
    TestNetworkOverCANPort() :
        _NameData( HamJet::Types::HJTypes::GUID28( 10 ), 0, 1, HamJet::Comms::ISO11783::AddressClaimSTM::Mode::SelfConfigurable ),
        _addressClaimSTM( _NameData, HamJet::Protocols::ISO11783Protocol::AddressGlobal )
    {}

protected:
    bool SpinUntilAddressClaimed( HamJet::Comms::Network::NetworkOverCANPort* pport, uint32_t timeout )
    {
        uint32_t i;
        for ( i = 0; i < timeout && ( pport->LocalAddress() == HamJet::Protocols::ISO11783Protocol::AddressNull ); i++ )
        {
            pport->Tick();
            HamJet::RTE::Timing::MockSystemTick::Tick();
        }
        return ( pport->LocalAddress() != HamJet::Protocols::ISO11783Protocol::AddressNull );
    }

    ISO11783::AddressClaimSTM::State GetAddressClaimSTMState( HamJet::Comms::Network::NetworkOverCANPort& port )
    {
        return port._paddressClaim->GetState();
    }

    uint32_t FrameBufferQueueCount( HamJet::Comms::Network::NetworkOverCANPort& port )
    {
        return port._pduForge.FrameBufferQueue().Count();
    }

    void ProcessPDU( HamJet::Comms::Network::NetworkOverCANPort& port, ISO11783::PDUBuffer* ppdu )
    {
        ( port._pduForge ).ProcessPDU( *ppdu );
    }

    static constexpr uint32_t _TXCapacity = 10;

    MockCANFrameBufferPort _canPort;
    const ISO11783::AddressClaimNameData _NameData;
    ISO11783::AddressClaimSTM _addressClaimSTM;
};

TEST_F( TestNetworkOverCANPort, TestNetworkOverCANPortConstructor )
{
    EventGroup* testEvents = EventGroup::Create();
    Event txFramesWaitingEvent = testEvents->MakeEvent();

    Network::NetworkOverCANPort testPort( &_addressClaimSTM, _canPort, txFramesWaitingEvent, _TXCapacity );
    ASSERT_EQ( testPort.LocalAddress(), HamJet::Protocols::ISO11783Protocol::Address::AddressNull );
}

TEST_F( TestNetworkOverCANPort, TestLocalAddress )
{
    EventGroup* testEvents = EventGroup::Create();
    Event txFramesWaitingEvent = testEvents->MakeEvent();

    Network::NetworkOverCANPort testPort( &_addressClaimSTM, _canPort, txFramesWaitingEvent, _TXCapacity );
    ASSERT_EQ( testPort.LocalAddress(), HamJet::Protocols::ISO11783Protocol::Address::AddressNull );
}

TEST_F( TestNetworkOverCANPort, TestFlush )
{
    PortTestPG testPG;
    ISO11783::PDUBuffer* ptestPDUBuffer = ISO11783::PDUPool::Claim();
    ASSERT_NE( ptestPDUBuffer, nullptr );
    ptestPDUBuffer->PDUContent.Initialise( testPG, HamJet::Protocols::ISO11783Protocol::AddressGlobal );
    ptestPDUBuffer->PDUContent.EncodeParameterGroup( testPG );

    EventGroup* testEvents = EventGroup::Create();
    Event txFramesWaitingEvent = testEvents->MakeEvent();
    Network::NetworkOverCANPort testPort( &_addressClaimSTM, _canPort, txFramesWaitingEvent, _TXCapacity );
    testPort.SetNetworkReference( 1 );

    testPort.StartAddressClaim();

    if ( testPort.LocalAddress() == HamJet::Protocols::ISO11783Protocol::AddressNull )
    {
        ASSERT_EQ( GetAddressClaimSTMState( testPort ), ISO11783::AddressClaimSTM::State::InitialWait );
        ASSERT_TRUE( SpinUntilAddressClaimed( &testPort, 2000 ) );
        ASSERT_EQ( GetAddressClaimSTMState( testPort ), ISO11783::AddressClaimSTM::State::Active );
    }

    //stick some stuff in the queue
    ProcessPDU( testPort, ptestPDUBuffer );
    ASSERT_EQ( FrameBufferQueueCount( testPort ), 1 );

    //put another frame in the queue
    ProcessPDU( testPort, ptestPDUBuffer );
    ASSERT_EQ( FrameBufferQueueCount( testPort ), 2 );

    // Finished with the PDUBuffer - release it back to the Pool...
    ptestPDUBuffer->ReleaseClaim();

    // take stuff out of the queue
    bool flushed = testPort.Flush();
    // Always returns false, no matter what
    ASSERT_FALSE( flushed );
    ASSERT_EQ( FrameBufferQueueCount( testPort ), 0 );
}

TEST_F( TestNetworkOverCANPort, TestFlushWithSendFailure )
{
    PortTestPG testPG;
    ISO11783::PDUBuffer* ptestPDUBuffer = ISO11783::PDUPool::Claim();
    ASSERT_NE( ptestPDUBuffer, nullptr );
    ptestPDUBuffer->PDUContent.Initialise( testPG, HamJet::Protocols::ISO11783Protocol::AddressGlobal );
    ptestPDUBuffer->PDUContent.EncodeParameterGroup( testPG );

    EventGroup* testEvents = EventGroup::Create();
    Event txFramesWaitingEvent = testEvents->MakeEvent();
    Network::NetworkOverCANPort testPort( &_addressClaimSTM, _canPort, txFramesWaitingEvent, _TXCapacity );
    testPort.SetNetworkReference( 1 );

    testPort.StartAddressClaim();

    if ( testPort.LocalAddress() == HamJet::Protocols::ISO11783Protocol::AddressNull )
    {
        ASSERT_EQ( GetAddressClaimSTMState( testPort ), ISO11783::AddressClaimSTM::State::InitialWait );
        ASSERT_TRUE( SpinUntilAddressClaimed( &testPort, 2000 ) );
        ASSERT_EQ( GetAddressClaimSTMState( testPort ), ISO11783::AddressClaimSTM::State::Active );
    }

    //stick some stuff in the queue
    ProcessPDU( testPort, ptestPDUBuffer );
    ASSERT_EQ( FrameBufferQueueCount( testPort ), 1 );

    //put another frame in the queue
    ProcessPDU( testPort, ptestPDUBuffer );
    ASSERT_EQ( FrameBufferQueueCount( testPort ), 2 );

    // Finished with the PDUBuffer - release it back to the Pool...
    ptestPDUBuffer->ReleaseClaim();

    _canPort.SimulateSendFailure = true;
    // failed to send anything, try again next time
    bool flushed = testPort.Flush();
    // Always returns false, no matter what
    ASSERT_FALSE( flushed );
    ASSERT_EQ( FrameBufferQueueCount( testPort ), 2 );
}

TEST_F( TestNetworkOverCANPort, TestFetch )
{
    PortTestPG testPG;
    ISO11783::PDUBuffer* ptestPDUBuffer = ISO11783::PDUPool::Claim();
    ASSERT_NE( ptestPDUBuffer, nullptr );
    ptestPDUBuffer->PDUContent.Initialise( testPG, HamJet::Protocols::ISO11783Protocol::AddressGlobal );
    ptestPDUBuffer->PDUContent.EncodeParameterGroup( testPG );

    EventGroup* testEvents = EventGroup::Create();
    Event txFramesWaitingEvent = testEvents->MakeEvent();

    Network::NetworkOverCANPort testPort( &_addressClaimSTM, _canPort, txFramesWaitingEvent, _TXCapacity );
    testPort.SetNetworkReference( 1 );
    testPort.StartAddressClaim();

    if ( testPort.LocalAddress() == HamJet::Protocols::ISO11783Protocol::AddressNull )
    {
        ASSERT_TRUE( SpinUntilAddressClaimed( &testPort, 2000 ) );
        ASSERT_EQ( GetAddressClaimSTMState( testPort ), ISO11783::AddressClaimSTM::State::Active );
    }

    ProcessPDU( testPort, ptestPDUBuffer );
    ASSERT_EQ( FrameBufferQueueCount( testPort ), 1 );
    ProcessPDU( testPort, ptestPDUBuffer );
    ASSERT_EQ( FrameBufferQueueCount( testPort ), 2 );

    // Finished with the PDUBuffer - release it back to the Pool...
    ptestPDUBuffer->ReleaseClaim();

    HamJet::RTE::Timing::SystemTick::Tick();

    //re set PDU PGN
    HamJet::RTE::Timing::SystemTick::Tick();
    _canPort.Behaviour = MockCANFrameBufferPort::MockBehaviour::GLOBAL_ADDR;

    //get the original one back again
    ptestPDUBuffer = testPort.Fetch();
    ASSERT_NE( ptestPDUBuffer, nullptr );
    ASSERT_EQ( ptestPDUBuffer->PDUContent.PGN(), PortTestPGN );
    // Release the claim made in 'Fetch()'...
    ptestPDUBuffer->ReleaseClaim();

    ISO11783::PDUBuffer* newPDUBuffer = testPort.Fetch();
    ASSERT_NE( newPDUBuffer, nullptr );
    ASSERT_EQ( ptestPDUBuffer->PDUContent.PGN(), newPDUBuffer->PDUContent.PGN() );
    // Release the claim made in 'Fetch()'...
    newPDUBuffer->ReleaseClaim();
    _canPort.Behaviour = MockCANFrameBufferPort::MockBehaviour::NO_PDU;

    ptestPDUBuffer = testPort.Fetch();
    ASSERT_EQ( ptestPDUBuffer, nullptr );
}

TEST_F( TestNetworkOverCANPort, TestPortSend )
{
    EventGroup* testEvents = EventGroup::Create();
    Event txFramesWaitingEvent = testEvents->MakeEvent();

    Network::NetworkOverCANPort testPort( &_addressClaimSTM, _canPort, txFramesWaitingEvent, _TXCapacity );
    testPort.SetNetworkReference( 1 );
    testPort.StartAddressClaim();

    SpinUntilAddressClaimed( &testPort, 2000 );
    ASSERT_EQ( GetAddressClaimSTMState( testPort ), ISO11783::AddressClaimSTM::State::Active );

    _canPort.Behaviour = MockCANFrameBufferPort::MockBehaviour::GLOBAL_ADDR;
    PortTestPG testPG;

    ISO11783::PDUBuffer* myPDUBuffer = ISO11783::PDUPool::Claim();
    ASSERT_NE( myPDUBuffer, nullptr );
    myPDUBuffer->PDUContent.Initialise( testPG, HamJet::Protocols::ISO11783Protocol::AddressGlobal );
    myPDUBuffer->PDUContent.EncodeParameterGroup( testPG );

    ASSERT_TRUE( testPort.Send( *myPDUBuffer ) );
    // Finished with the PDUBuffer - release it back to the Pool...
    myPDUBuffer->ReleaseClaim();

    ASSERT_EQ( FrameBufferQueueCount( testPort ), 1 );

    testPort.Flush();

    DataLink::CANFrameBuffer* pframeBuffer = _canPort.SentFrame();
    ASSERT_NE( pframeBuffer, nullptr );
    ASSERT_EQ( pframeBuffer->CANContent.DLC(), 3 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[0], 2 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[1], 4 );
    ASSERT_EQ( ( pframeBuffer->CANContent ).Data()[2], 6 );
    pframeBuffer->ReleaseClaim();
}


TEST_F( TestNetworkOverCANPort, TestPDUEndPadding )
{
    HJProtocol::CANTermination testPG( 12345, false, HamJet::Types::HJTypes::Discrete::On );

    ISO11783::PDUBuffer* ptestPDUBuffer = ISO11783::PDUPool::Claim();
    ptestPDUBuffer->PDUContent.Initialise( testPG, HamJet::Protocols::ISO11783Protocol::AddressGlobal );
    ptestPDUBuffer->PDUContent.EncodeParameterGroup( testPG );

    ASSERT_EQ( ptestPDUBuffer->PDUContent.EncodedParameterGroupLength(), 3 );
    const auto* ptestData = ptestPDUBuffer->PDUContent.EncodedParameterGroup();
    // 12345 = 0x3039
    // On = 0x01
    // => 0011 1001 | .0011 0000 | FFFF F.01.0
    ASSERT_EQ( ptestData[0], 0x39 );
    ASSERT_EQ( ptestData[1], 0x30 );
    // Check that the final 5 bits are padded with '1'
    ASSERT_EQ( ptestData[2], 0xFA );
}
