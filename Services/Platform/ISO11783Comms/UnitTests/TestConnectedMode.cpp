///
/// Test the ConnectedModeOriginatorSTM ConnectedModeReceiverSTM classes
/// The tests for the two classes are in the same file and class as they share
/// a lot of testing infrastructure, and some of the tests involve testing the Originator
/// and the Receiver at the same time.
///

// Includes
#include <gtest/gtest.h>

#include "BaseProtocol/IParameterGroup.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Timing/TimerManager.h"
#include "HJDataLinkComms/DatablockPool.h"
#include "HJDataLinkComms/CANFrameBuffer.h"

#include "ISO11783Comms/PDUPool.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/ConnectedModeOriginatorSTM.h"
#include "ISO11783Comms/ConnectedModeReceiverSTM.h"

using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Comms::DataLink;

using HamJet::Protocols::BaseProtocol::IParameterGroup;


// Defines

// Types

class TestConnectedModeOriginatorSTM : public testing::Test
{
public:

    static const uint32_t PGNLargeTest = 130993;

    class LargeTestPG : public IParameterGroup
    {
    public:
        LargeTestPG() {}
        ~LargeTestPG() {}

        // Get the PGN for this parameter group
        uint32_t PGN() const override
        {
            return PGNLargeTest;
        }

        uint8_t Priority() const override
        {
            return 5;
        }

        uint32_t EncodedSize() const override
        {
            return 224;
        }

        bool IsFastPacket() const override
        {
            return true;
        }

        int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override
        {
            uint32_t i = 0;
            for ( ; i < Min( bufferCapacity, EncodedSize() ); i++ )
            {
                pbuffer[i] = i;
            }
            return i++;
        }

        bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override
        {
            (void)pbuffer;
            (void)bufferLength;
            return true;
        }
    };

    TestConnectedModeOriginatorSTM() :
        PGSendFunctor( this, &TestConnectedModeOriginatorSTM::Send ),
        ConnectedModeActivityFunctor( this, &TestConnectedModeOriginatorSTM::HandleConnectedModeActivity )
    {}

    void SetUp() override
    {
        LastSentPGN = 0;
        LastDestinationAddress = Address::AddressInvalid;
        SentPGCount = 0;
        LastConnectedModeActivityPGN = 0;
        LastConnectedModeActivityPeerAddress = Address::AddressInvalid;
        ConnectedModeActivityCount = 0;
        SimulateSendFailure = false;
    }

    bool Send( BaseProtocol::IParameterGroup& parameterGroup, Address destination, Address source )
    {
        if ( SimulateSendFailure )
        {
            return false;
        }

        LastSentPGN = parameterGroup.PGN();
        LastDestinationAddress = destination;
        SentPGCount++;

        if ( LastSentPGN == PGNConnectionModeRequestToSend )
        {
            auto& rts = (ConnectionModeRequestToSend&)parameterGroup;
            switch ( rts.ControlByte )
            {
            case HamJet::Types::ISO11783Types::GroupFunction::ConnectionModeClearToSend:
                LastSentCTS = (ConnectionModeClearToSend&)parameterGroup;
                break;
            case HamJet::Types::ISO11783Types::GroupFunction::ConnectionModeRequestToSend:
                LastSentRTS = (ConnectionModeRequestToSend&)parameterGroup;
                break;
            case HamJet::Types::ISO11783Types::GroupFunction::EndOfMessageAcknowledgement:
                LastSentEOM = (EndOfMessageAcknowledgement&)parameterGroup;
                break;
            default:
                // Not a Control Byte we need to handle
                break;
            }
        }
        else if ( LastSentPGN == PGNTransportProtocolDataTransfer )
        {
            LastSentDT = (TransportProtocolDataTransfer&)parameterGroup;
        }
        else
        {
            // No change...
        }
        return true;
    }

    void HandleConnectedModeActivity( uint32_t packetedPgn, Address peerAddress )
    {
        LastConnectedModeActivityPGN = packetedPgn;
        LastConnectedModeActivityPeerAddress = peerAddress;
        ConnectedModeActivityCount++;
    }

    void InitialiseCANFrameBuffer( CANFrameBuffer &canFrameBuffer, IParameterGroup* pparameterGroup,
                               const Address &sourceAddress, const Address &destinationAddress )
    {
        if ( pparameterGroup == nullptr )
        {
            return;
        }
        canFrameBuffer.CANContent.SetPriority( (Priority)pparameterGroup->Priority() );
        canFrameBuffer.CANContent.SetPGN( pparameterGroup->PGN() );
        canFrameBuffer.CANContent.SetSource( sourceAddress );
        canFrameBuffer.CANContent.SetDestination( destinationAddress );
        uint8_t buffer[8];
        pparameterGroup->PackIntoBytes( buffer, 8 );
        canFrameBuffer.CANContent.SetData( buffer, pparameterGroup->EncodedSize() );
    }

    void TickTimers( uint32_t ticks )
    {
        for ( uint32_t i = 0; i < ticks; i++ )
        {
            TimerManager::TickAll();
        }
    }

    uint32_t LastSentPGN;
    Address LastDestinationAddress;
    uint32_t SentPGCount;
    uint32_t LastConnectedModeActivityPGN;
    Address LastConnectedModeActivityPeerAddress;
    uint32_t ConnectedModeActivityCount;
    bool SimulateSendFailure;
    ConnectionModeRequestToSend LastSentRTS;
    ConnectionModeClearToSend LastSentCTS;
    TransportProtocolDataTransfer LastSentDT;
    EndOfMessageAcknowledgement LastSentEOM;

    Functor< TestConnectedModeOriginatorSTM, bool, IParameterGroup&, Address, Address > PGSendFunctor;
    Functor< TestConnectedModeOriginatorSTM, void, uint32_t, Address > ConnectedModeActivityFunctor;

};

TEST_F( TestConnectedModeOriginatorSTM, TestSendBasic )
{
    // Test sending a connected-mode packet in the absence of any failures

    const Address originatorAddress = (Address) 100;
    const Address receiverAddress = (Address) 100;
    LargeTestPG largeTestPG;
    uint8_t largeTestPGPacketCount = ( largeTestPG.EncodedSize() + 6 ) / 7;

    // Create PDU to be sent
    PDUBuffer pduBuffer;
    pduBuffer.PDUContent.Initialise( largeTestPG, receiverAddress );
    pduBuffer.PDUContent.SetSourceAddress( originatorAddress );
    ASSERT_TRUE( pduBuffer.PDUContent.EncodeParameterGroup( largeTestPG ) );

    // Create Originator and send PDU
    ConnectedModeOriginatorSTM originator( PGSendFunctor );
    originator.Send( pduBuffer );

    EXPECT_EQ( LastDestinationAddress, receiverAddress );
    EXPECT_EQ( SentPGCount, 1 );
    EXPECT_EQ( LastSentPGN, PGNConnectionModeRequestToSend );
    EXPECT_EQ( LastSentRTS.PacketedPGN, PGNLargeTest );
    EXPECT_EQ( LastSentRTS.TotalNumberOfPackets, largeTestPGPacketCount );
    EXPECT_EQ( LastSentRTS.TotalMessageSize, largeTestPG.EncodedSize() );

    uint8_t packetsRemaining = largeTestPGPacketCount;
    uint8_t nextSequence = 1;
    uint8_t lastSentSequence = 0;

    // Create CTS messages from the receiver and pass them to the Originator
    // This should cause it to send data packets
    while ( packetsRemaining > 0 )
    {
        uint8_t packetsToSend = Min( packetsRemaining, ConnectedModeDefinitions::PacketsPerCTS );
        ConnectionModeClearToSend ctsMessage( packetsToSend, nextSequence, PGNLargeTest );
        CANFrameBuffer canFrameBuffer;
        InitialiseCANFrameBuffer( canFrameBuffer, &ctsMessage, receiverAddress, originatorAddress );

        originator.HandleConnectionManagementMessage( canFrameBuffer );

        lastSentSequence += packetsToSend;

        EXPECT_EQ( LastDestinationAddress, receiverAddress );
        EXPECT_EQ( SentPGCount, lastSentSequence+1 );
        EXPECT_EQ( LastSentPGN, PGNTransportProtocolDataTransfer );
        EXPECT_EQ( LastSentDT.SequenceNumber, lastSentSequence );
        for ( uint8_t i = 0; i < 7; i++ )
        {
            EXPECT_EQ( LastSentDT.PacketisedData[i], (7 * (lastSentSequence-1)) + i );
        }

        nextSequence = Min( (uint8_t)( nextSequence + ConnectedModeDefinitions::PacketsPerCTS ), largeTestPGPacketCount );
        packetsRemaining -= Min( ConnectedModeDefinitions::PacketsPerCTS, packetsRemaining );

    }

    // Create an EndOfMessageAck and pass it to the Originator
    // This should cause it to complete the connection and return to Idle
    EndOfMessageAcknowledgement ack( largeTestPG.EncodedSize(), largeTestPGPacketCount, PGNLargeTest );
    CANFrameBuffer canFrameBuffer;
    InitialiseCANFrameBuffer( canFrameBuffer, &ack, receiverAddress, originatorAddress );
    originator.HandleConnectionManagementMessage( canFrameBuffer );

    EXPECT_EQ( originator.GetState(), ConnectedModeOriginatorSTM::State::Idle );

    pduBuffer.ReleaseClaim();

}


TEST_F( TestConnectedModeOriginatorSTM, TestSendAbortBeforeConnected )
{
    // Test sending a connected-mode packet where the receiver aborts
    // during connection initialisation

    const Address originatorAddress = (Address) 100;
    const Address receiverAddress = (Address) 100;
    LargeTestPG largeTestPG;
    uint8_t largeTestPGPacketCount = ( largeTestPG.EncodedSize() + 6 ) / 7;

    // Create PDU to be sent
    PDUBuffer pduBuffer;
    pduBuffer.PDUContent.Initialise( largeTestPG, receiverAddress );
    pduBuffer.PDUContent.SetSourceAddress( originatorAddress );
    ASSERT_TRUE( pduBuffer.PDUContent.EncodeParameterGroup( largeTestPG ) );

    // Create Originator and send PDU
    ConnectedModeOriginatorSTM originator( PGSendFunctor );
    originator.Send( pduBuffer );

    EXPECT_EQ( LastDestinationAddress, receiverAddress );
    EXPECT_EQ( SentPGCount, 1 );
    EXPECT_EQ( LastSentPGN, PGNConnectionModeRequestToSend );
    EXPECT_EQ( LastSentRTS.PacketedPGN, PGNLargeTest );
    EXPECT_EQ( LastSentRTS.TotalNumberOfPackets, largeTestPGPacketCount );
    EXPECT_EQ( LastSentRTS.TotalMessageSize, largeTestPG.EncodedSize() );
    EXPECT_EQ( originator.GetState(), ConnectedModeOriginatorSTM::State::Initiating );

    // Pass the originator an Abort from the receiver
    ConnectionAbort abortMessage( PGNLargeTest );
    CANFrameBuffer canFrameBuffer;
    InitialiseCANFrameBuffer( canFrameBuffer, &abortMessage, receiverAddress, originatorAddress );
    originator.HandleConnectionManagementMessage( canFrameBuffer );

    // Originator should return to Idle
    EXPECT_EQ( originator.GetState(), ConnectedModeOriginatorSTM::State::Idle );

    pduBuffer.ReleaseClaim();

}

TEST_F( TestConnectedModeOriginatorSTM, TestSendAbortWhileConnected )
{
    // Test sending a connected-mode packet where the receiver aborts
    // during connection initialisation

    const Address originatorAddress = (Address) 100;
    const Address receiverAddress = (Address) 100;
    LargeTestPG largeTestPG;
    uint8_t largeTestPGPacketCount = ( largeTestPG.EncodedSize() + 6 ) / 7;

    // Create PDU to be sent
    PDUBuffer pduBuffer;
    pduBuffer.PDUContent.Initialise( largeTestPG, receiverAddress );
    pduBuffer.PDUContent.SetSourceAddress( originatorAddress );
    ASSERT_TRUE( pduBuffer.PDUContent.EncodeParameterGroup( largeTestPG ) );

    // Create Originator and send PDU
    ConnectedModeOriginatorSTM originator( PGSendFunctor );
    originator.Send( pduBuffer );

    EXPECT_EQ( LastDestinationAddress, receiverAddress );
    EXPECT_EQ( SentPGCount, 1 );
    EXPECT_EQ( LastSentPGN, PGNConnectionModeRequestToSend );
    EXPECT_EQ( LastSentRTS.PacketedPGN, PGNLargeTest );
    EXPECT_EQ( LastSentRTS.TotalNumberOfPackets, largeTestPGPacketCount );
    EXPECT_EQ( LastSentRTS.TotalMessageSize, largeTestPG.EncodedSize() );
    EXPECT_EQ( originator.GetState(), ConnectedModeOriginatorSTM::State::Initiating );

    uint8_t packetsRemaining = largeTestPGPacketCount;
    uint8_t nextSequence = 1;
    uint8_t lastSentSequence = 0;

    // Send the initial CTS
    uint8_t packetsToSend = Min( packetsRemaining, ConnectedModeDefinitions::PacketsPerCTS );
    ConnectionModeClearToSend ctsMessage( packetsToSend, nextSequence, PGNLargeTest );
    CANFrameBuffer canFrameBuffer;
    InitialiseCANFrameBuffer( canFrameBuffer, &ctsMessage, receiverAddress, originatorAddress );

    originator.HandleConnectionManagementMessage( canFrameBuffer );

    lastSentSequence += packetsToSend;

    EXPECT_EQ( originator.GetState(), ConnectedModeOriginatorSTM::State::Connected );
    EXPECT_EQ( LastDestinationAddress, receiverAddress );
    EXPECT_EQ( SentPGCount, lastSentSequence+1 );
    EXPECT_EQ( LastSentPGN, PGNTransportProtocolDataTransfer );
    EXPECT_EQ( LastSentDT.SequenceNumber, lastSentSequence );
    for( uint8_t i = 0; i < 7; i++ )
    {
        EXPECT_EQ( LastSentDT.PacketisedData[i], (7 * (lastSentSequence-1)) + i );
    }

    nextSequence = Min( (uint8_t)( nextSequence + ConnectedModeDefinitions::PacketsPerCTS), largeTestPGPacketCount );
    packetsRemaining -= Min( ConnectedModeDefinitions::PacketsPerCTS, packetsRemaining );

    // Now pass the originator an Abort from the receiver
    ConnectionAbort abortMessage( PGNLargeTest );
    InitialiseCANFrameBuffer( canFrameBuffer, &abortMessage, receiverAddress, originatorAddress );
    originator.HandleConnectionManagementMessage( canFrameBuffer );

    // Originator should return to Idle
    EXPECT_EQ( originator.GetState(), ConnectedModeOriginatorSTM::State::Idle );

    pduBuffer.ReleaseClaim();
}

TEST_F( TestConnectedModeOriginatorSTM, TestReceiveBasic )
{
    const Address originatorAddress = (Address) 100;
    const Address receiverAddress = (Address) 100;
    LargeTestPG largeTestPG;
    uint8_t largeTestPGPacketCount = ( largeTestPG.EncodedSize() + 6 ) / 7;

    // Create PDU to be received
    PDUBuffer pduBuffer;
    pduBuffer.PDUContent.Initialise( largeTestPG, receiverAddress );
    pduBuffer.PDUContent.SetSourceAddress( originatorAddress );
    ASSERT_TRUE( pduBuffer.PDUContent.EncodeParameterGroup( largeTestPG ) );

    // Create Receiver
    ConnectedModeReceiverSTM receiver( PGSendFunctor, &ConnectedModeActivityFunctor );

    // Create RTS and post to receiver
    // This should cause it to enter "Connected" and send a CTS
    ConnectionModeRequestToSend rts( largeTestPG.EncodedSize(), largeTestPGPacketCount, PGNLargeTest );
    CANFrameBuffer canFrameBuffer;
    InitialiseCANFrameBuffer( canFrameBuffer, &rts, originatorAddress, receiverAddress );
    receiver.HandleConnectionManagementMessage( canFrameBuffer );

    uint8_t sentPGCount = 0;

    EXPECT_EQ( LastDestinationAddress, originatorAddress );
    EXPECT_EQ( SentPGCount, ++sentPGCount );
    EXPECT_EQ( LastSentPGN, PGNConnectionModeClearToSend );
    EXPECT_EQ( LastSentCTS.PacketedPGN, PGNLargeTest );
    EXPECT_EQ( LastSentCTS.NextPacket, 1 );
    EXPECT_EQ( ConnectedModeActivityCount, 1u );
    EXPECT_EQ( LastConnectedModeActivityPGN, PGNLargeTest );
    EXPECT_EQ( LastConnectedModeActivityPeerAddress, originatorAddress );
    // This one is an assert otherwise the rest of the test can go into an infinite loop
    ASSERT_EQ( LastSentCTS.NumberOfPackets, ConnectedModeDefinitions::PacketsPerCTS );

    int32_t packetsRemaining = largeTestPGPacketCount;
    uint8_t nextSequence = 1;
    uint32_t offset = 0;

    // Create 3 DT messages from the Originator and pass them to the Receiver
    // This should cause it to send a further CTS
    while ( packetsRemaining > 0 )
    {
        uint8_t clearedPackets = LastSentCTS.NumberOfPackets;

        for ( uint8_t i = 0; i < clearedPackets; i++ )
        {
            TransportProtocolDataTransfer dt( nextSequence, pduBuffer.PDUContent.EncodedParameterGroup() + offset, 7u );
            InitialiseCANFrameBuffer( canFrameBuffer, &dt, originatorAddress, receiverAddress );
            offset += 7u;
            if ( packetsRemaining > 1 )
            {
                EXPECT_FALSE( receiver.HandleDataTransferMessage( canFrameBuffer ) );
            }
            else
            {
                EXPECT_TRUE( receiver.HandleDataTransferMessage( canFrameBuffer ) );
            }
            packetsRemaining--;
            nextSequence++;
        }
        // Run down the clock
        TickTimers( 51 );

        if ( packetsRemaining > 0 )
        {
            EXPECT_EQ( LastDestinationAddress, originatorAddress );
            EXPECT_EQ( SentPGCount, ++sentPGCount );
            EXPECT_EQ( LastSentPGN, PGNConnectionModeClearToSend );
            EXPECT_EQ( LastSentCTS.PacketedPGN, PGNLargeTest );
            EXPECT_EQ( LastSentCTS.NextPacket, nextSequence );
            EXPECT_EQ( ConnectedModeActivityCount, sentPGCount );
            EXPECT_EQ( LastConnectedModeActivityPGN, PGNLargeTest );
            EXPECT_EQ( LastConnectedModeActivityPeerAddress, originatorAddress );
            // This one is an assert otherwise the rest of the test can go into an infinite loop
            ASSERT_EQ( LastSentCTS.NumberOfPackets, Min(ConnectedModeDefinitions::PacketsPerCTS, (uint8_t) packetsRemaining) );
        }
        else
        {
            EXPECT_EQ( LastDestinationAddress, originatorAddress );
            EXPECT_EQ( SentPGCount, ++sentPGCount );
            EXPECT_EQ( LastSentPGN, PGNEndOfMessageAcknowledgement );
            EXPECT_EQ( LastSentEOM.PacketedPGN, PGNLargeTest );
            EXPECT_EQ( LastSentEOM.TotalMessageSize, largeTestPG.EncodedSize() );
            EXPECT_EQ( ConnectedModeActivityCount, sentPGCount - 1 );
            // This one is an assert otherwise the rest of the test can go into an infinite loop
            ASSERT_EQ( LastSentEOM.TotalNumberOfPackets, largeTestPGPacketCount );
        }
    }

    // Should now be in "MessageComplete" state
    EXPECT_EQ( receiver.GetState(), ConnectedModeReceiverSTM::State::MessageComplete );

    PDUBuffer* preceivedPDU = receiver.GetPDU();

    EXPECT_EQ( receiver.GetState(), ConnectedModeReceiverSTM::State::Idle );

    ASSERT_NE( preceivedPDU, nullptr );
    EXPECT_EQ( preceivedPDU->PDUContent.PGN(), PGNLargeTest );
    EXPECT_EQ( preceivedPDU->PDUContent.SourceAddress(), originatorAddress );
    EXPECT_EQ( preceivedPDU->PDUContent.DestinationAddress(), receiverAddress );
    for ( uint32_t i = 0; i < largeTestPG.EncodedSize(); i++ )
    {
        EXPECT_EQ( preceivedPDU->PDUContent.EncodedParameterGroup()[i], i );
    }
    pduBuffer.ReleaseClaim();
    preceivedPDU->ReleaseClaim();
}

TEST_F( TestConnectedModeOriginatorSTM, TestReceiveDoesNotReportActivityWhenCTSSendFails )
{
    const Address originatorAddress = (Address) 100;
    const Address receiverAddress = (Address) 100;
    LargeTestPG largeTestPG;
    uint8_t largeTestPGPacketCount = ( largeTestPG.EncodedSize() + 6 ) / 7;

    ConnectedModeReceiverSTM receiver( PGSendFunctor, &ConnectedModeActivityFunctor );

    SimulateSendFailure = true;

    ConnectionModeRequestToSend rts( largeTestPG.EncodedSize(), largeTestPGPacketCount, PGNLargeTest );
    CANFrameBuffer canFrameBuffer;
    InitialiseCANFrameBuffer( canFrameBuffer, &rts, originatorAddress, receiverAddress );
    receiver.HandleConnectionManagementMessage( canFrameBuffer );

    EXPECT_EQ( SentPGCount, 0u );
    EXPECT_EQ( ConnectedModeActivityCount, 0u );
    EXPECT_EQ( LastConnectedModeActivityPGN, 0u );
    EXPECT_EQ( LastConnectedModeActivityPeerAddress, Address::AddressInvalid );
}

TEST_F( TestConnectedModeOriginatorSTM, TestReceiveAbort )
{
    // Test the originator sending an abort mid way through connection

    const Address originatorAddress = (Address) 100;
    const Address receiverAddress = (Address) 100;
    LargeTestPG largeTestPG;
    uint8_t largeTestPGPacketCount = ( largeTestPG.EncodedSize() + 6 ) / 7;

    // Create PDU to be received
    PDUBuffer pduBuffer;
    pduBuffer.PDUContent.Initialise( largeTestPG, receiverAddress );
    pduBuffer.PDUContent.SetSourceAddress( originatorAddress );
    ASSERT_TRUE( pduBuffer.PDUContent.EncodeParameterGroup( largeTestPG ) );

    // Create Receiver
    ConnectedModeReceiverSTM receiver( PGSendFunctor, &ConnectedModeActivityFunctor );

    // Create RTS and post to receiver
    // This should cause it to enter "Connected" and send a CTS
    ConnectionModeRequestToSend rts( largeTestPG.EncodedSize(), largeTestPGPacketCount, PGNLargeTest );
    CANFrameBuffer canFrameBuffer;
    InitialiseCANFrameBuffer( canFrameBuffer, &rts, originatorAddress, receiverAddress );
    receiver.HandleConnectionManagementMessage( canFrameBuffer );

    uint32_t sentPGCount = 0;

    EXPECT_EQ( LastDestinationAddress, originatorAddress );
    EXPECT_EQ( SentPGCount, ++sentPGCount );
    EXPECT_EQ( LastSentPGN, PGNConnectionModeClearToSend );
    EXPECT_EQ( LastSentCTS.PacketedPGN, PGNLargeTest );
    EXPECT_EQ( LastSentCTS.NextPacket, 1 );
    EXPECT_EQ( ConnectedModeActivityCount, 1u );
    // This one is an assert otherwise the rest of the test can go into an infinite loop
    ASSERT_EQ( LastSentCTS.NumberOfPackets, ConnectedModeDefinitions::PacketsPerCTS );

    int32_t packetsRemaining = largeTestPGPacketCount;
    uint8_t nextSequence = 1;
    uint32_t offset = 0;

    uint8_t clearedPackets = LastSentCTS.NumberOfPackets;

    // Send the first batch of data
    for ( uint8_t i = 0; i < clearedPackets; i++ )
    {
        TransportProtocolDataTransfer dt( nextSequence, pduBuffer.PDUContent.EncodedParameterGroup() + offset, 7u );
        InitialiseCANFrameBuffer( canFrameBuffer, &dt, originatorAddress, receiverAddress );
        offset += 7u;
        EXPECT_FALSE( receiver.HandleDataTransferMessage( canFrameBuffer ) );
        packetsRemaining--;
        nextSequence++;
    }
    // Run down the clock
    TickTimers( 51 );

    EXPECT_EQ( LastDestinationAddress, originatorAddress );
    EXPECT_EQ( SentPGCount, ++sentPGCount );
    EXPECT_EQ( LastSentPGN, PGNConnectionModeClearToSend );
    EXPECT_EQ( LastSentCTS.PacketedPGN, PGNLargeTest );
    EXPECT_EQ( LastSentCTS.NextPacket, nextSequence );
    EXPECT_EQ( LastSentCTS.NumberOfPackets, Min(ConnectedModeDefinitions::PacketsPerCTS, (uint8_t) packetsRemaining) );
    EXPECT_EQ( ConnectedModeActivityCount, 2u );

    // Pass the receiver an Abort from the originator
    ConnectionAbort abortMessage( PGNLargeTest );
    InitialiseCANFrameBuffer( canFrameBuffer, &abortMessage, originatorAddress, receiverAddress );
    receiver.HandleConnectionManagementMessage( canFrameBuffer );

    // Should return to Idle
    EXPECT_EQ( receiver.GetState(), ConnectedModeReceiverSTM::State::Idle );
    EXPECT_EQ( ConnectedModeActivityCount, 2u );

    pduBuffer.ReleaseClaim();
}
