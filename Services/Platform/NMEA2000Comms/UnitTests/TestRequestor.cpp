///
/// Test the NMEA2000::Requestor class.
///

// Includes
#include <gtest/gtest.h>
#include "NMEA2000Comms/Requestor.h"
#include "HamRTime/Timing/TimerManager.h"
#include "NMEA2000Comms/GroupFunctionManager.h"
#include "Dummies/MockParameterPairs.h"
#include "ISO11783Comms/Dummies/MockPDUBufferPort.h"

using namespace HamJet::Comms;
using namespace HamJet::Protocols::NMEA2000Protocol;
using namespace HamJet::Types::NMEA2000Types;

namespace
{

void TickMilliseconds( uint16_t milliseconds )
{
    for ( uint16_t i = 0; i < milliseconds; i++ )
    {
        HamJet::RTE::Timing::TimerManager::TickAll();
    }
}

class PDUBufferPort : public ISO11783::MockPDUBufferPort
{
    /// For whatever reason, the ISO11783 MockPDUBufferPort doesn't set the Source Address given, and just ignores it.
    /// We can override that behaviour with the correct behaviour we need, without needing to re-implement the whole mock.
    /// PENDING: If the ISO11783 MockPDUBufferPort is changed to work like this, we can do away with this mock entirely.
    ///
    bool SendFrom( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer,
                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress ) override
    {
        pduBuffer.PDUContent.SetSourceAddress(sourceAddress);
        return Send( pduBuffer );
    }
};

}

// Types

class TestRequestor : public testing::Test
{
protected:
    HamJet::RTE::Collections::LinkedList<HamJet::Comms::NMEA2000::GroupFunction> getRunning()
    {
        return NMEA2000::GroupFunctionManager::_running;
    }

    HamJet::RTE::Collections::LinkedList<HamJet::Comms::NMEA2000::GroupFunction> getPending()
    {
        return NMEA2000::GroupFunctionManager::_pending;
    }
};

TEST_F(TestRequestor, TestRequestorSendsOneParamRequest)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;

    uint8_t expectedData[] = {
        0x00, // Request Function Code
        0x10, 0xF0, 0x01, // PGNSystemTime
        0xFF, 0xFF, 0xFF, 0xFF, // Transmission Interval (No change)
        0xFF, 0xFF, // Transmission Interval Offset (No change)
        0x01, // One Parameter pair
        0x02, // Field 2
        0xF4, // Rubidium clock (padded with 0xf to byte boundary)
    };

    PDUBufferPort port = PDUBufferPort();
    PDUBufferPort::CountSent = 0;

    NMEA2000::Requestor cmd = NMEA2000::Requestor();
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Idle );

    cmd.Start( testPGN, port, 0, addr, &testFields );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Running );
    ASSERT_EQ( PDUBufferPort::CountSent, 1 );
    for ( uint8_t i = 0; i < PDUBufferPort::LastSentPDU->PDUContent.EncodedParameterGroupLength(); i++ )
    {
        ASSERT_EQ( PDUBufferPort::LastSentPDU->PDUContent.EncodedParameterGroup()[i], expectedData[i] );
    }
    cmd.Cancel();
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Idle );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    // This will also release the Datablock held inside the PDU
    PDUBufferPort::LastSentPDU->ReleaseClaim();
}

TEST_F(TestRequestor, TestTimesOut)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    PDUBufferPort port = PDUBufferPort();
    PDUBufferPort::CountSent = 0;

    NMEA2000::Requestor cmd = NMEA2000::Requestor();
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Idle );

    // Cannot set timeout, default is 10 ticks, and there are 3 tries before giving up
    cmd.Start( testPGN, port, 0, addr, &testFields );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Running );
    ASSERT_EQ( PDUBufferPort::CountSent, 1 );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    PDUBufferPort::LastSentPDU->ReleaseClaim();

    for ( uint16_t i = 0; i < 1000; i++ )
    {
        ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Running );
        HamJet::RTE::Timing::TimerManager::TickAll();
    }
    ASSERT_EQ( PDUBufferPort::CountSent, 2 );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    PDUBufferPort::LastSentPDU->ReleaseClaim();
    for ( uint16_t i = 0; i < 1000; i++ )
    {
        ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Running );
        HamJet::RTE::Timing::TimerManager::TickAll();
    }
    ASSERT_EQ( PDUBufferPort::CountSent, 3 );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    PDUBufferPort::LastSentPDU->ReleaseClaim();
    for ( uint16_t i = 0; i < 1000; i++ )
    {
        ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Running );
        HamJet::RTE::Timing::TimerManager::TickAll();
    }
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::TimedOut );
    ASSERT_EQ( cmd.LastError(), ErrorTimeout );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    // This will also release the Datablock held inside the PDU
    PDUBufferPort::LastSentPDU->ReleaseClaim();
}

TEST_F(TestRequestor, TestSentCTSActivityRefreshesTimeout)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    uint32_t networkPortReference = 0;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    PDUBufferPort port = PDUBufferPort();
    PDUBufferPort::CountSent = 0;

    NMEA2000::Requestor cmd = NMEA2000::Requestor();
    cmd.Start( testPGN, port, networkPortReference, addr, &testFields );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Running );
    ASSERT_EQ( PDUBufferPort::CountSent, 1 );
    PDUBufferPort::LastSentPDU->ReleaseClaim();

    // Advance to just before the original timeout, then refresh using matching sent CTS activity.
    TickMilliseconds( 999 );
    NMEA2000::GroupFunctionManager::HandleConnectedModeActivity( testPGN, addr, networkPortReference );

    // The original timer would have expired here if the CTS activity had not refreshed it.
    TickMilliseconds( 999 );
    ASSERT_EQ( PDUBufferPort::CountSent, 1 );

    // Once the refreshed timeout expires, the normal retry path still retransmits the request.
    TickMilliseconds( 1 );
    ASSERT_EQ( PDUBufferPort::CountSent, 2 );
    PDUBufferPort::LastSentPDU->ReleaseClaim();
    cmd.Cancel();
}

TEST_F(TestRequestor, TestSentCTSActivityRequiresMatchingRequest)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    uint32_t networkPortReference = 0;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    PDUBufferPort port = PDUBufferPort();
    PDUBufferPort::CountSent = 0;

    NMEA2000::Requestor cmd = NMEA2000::Requestor();
    cmd.Start( testPGN, port, networkPortReference, addr, &testFields );
    ASSERT_EQ( PDUBufferPort::CountSent, 1 );
    PDUBufferPort::LastSentPDU->ReleaseClaim();

    // None of these CTS-derived activities match all of PGN, source address, and network reference.
    TickMilliseconds( 999 );
    NMEA2000::GroupFunctionManager::HandleConnectedModeActivity( testPGN + 1, addr, networkPortReference );
    NMEA2000::GroupFunctionManager::HandleConnectedModeActivity( testPGN, ( HamJet::Protocols::ISO11783Protocol::Address )21, networkPortReference );
    NMEA2000::GroupFunctionManager::HandleConnectedModeActivity( testPGN, addr, networkPortReference + 1 );

    // Because the activity did not match, the original timeout is allowed to retry.
    TickMilliseconds( 1 );

    ASSERT_EQ( PDUBufferPort::CountSent, 2 );
    PDUBufferPort::LastSentPDU->ReleaseClaim();
    cmd.Cancel();
}

TEST_F(TestRequestor, TestSentCTSActivityDoesNotResetRetries)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    uint32_t networkPortReference = 0;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    PDUBufferPort port = PDUBufferPort();
    PDUBufferPort::CountSent = 0;

    NMEA2000::Requestor cmd = NMEA2000::Requestor();
    cmd.Start( testPGN, port, networkPortReference, addr, &testFields );
    ASSERT_EQ( PDUBufferPort::CountSent, 1 );
    PDUBufferPort::LastSentPDU->ReleaseClaim();

    // Let the first timeout expire to consume one retry.
    TickMilliseconds( 1000 );
    ASSERT_EQ( PDUBufferPort::CountSent, 2 );
    PDUBufferPort::LastSentPDU->ReleaseClaim();

    // Refreshing the second timeout delays the next retry, but must not reset the retry count.
    TickMilliseconds( 999 );
    NMEA2000::GroupFunctionManager::HandleConnectedModeActivity( testPGN, addr, networkPortReference );
    TickMilliseconds( 1000 );
    ASSERT_EQ( PDUBufferPort::CountSent, 3 );
    PDUBufferPort::LastSentPDU->ReleaseClaim();

    // The final timeout should still fail the request because the refresh did not add extra retries.
    TickMilliseconds( 1000 );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::TimedOut );
    ASSERT_EQ( cmd.LastError(), ErrorTimeout );
}

TEST_F(TestRequestor, TestHandleAcknowledgeSuccess)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    PDUBufferPort port = PDUBufferPort();
    PDUBufferPort::CountSent = 0;

    NMEA2000::Requestor cmd = NMEA2000::Requestor();
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Idle );

    cmd.Start( testPGN, port, 0, addr, &testFields );

    uint8_t responseData[] = { 0x0 };
    HamJet::RTE::Collections::Blob responseBlob;
    responseBlob.Set( responseData, 1 );
    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction response( PGNumber::PGNSystemTime, ErrorCodesAcknowledgement::NoErrorAckOK,
                                                                            ErrorCodesTransmitIntervalAcknowledgement::NoErrorAckOK, 1, &responseBlob );

    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Succeeded );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    // This will also release the Datablock held inside the PDU
    PDUBufferPort::LastSentPDU->ReleaseClaim();
}

TEST_F(TestRequestor, TestHandleAcknowledgeErrors)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    PDUBufferPort port = PDUBufferPort();
    PDUBufferPort::CountSent = 0;

    NMEA2000::Requestor cmd = NMEA2000::Requestor();
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Idle );

    cmd.Start( testPGN, port, 0, addr, &testFields );

    uint8_t responseData[] = { 0x0 };
    HamJet::RTE::Collections::Blob responseBlob;
    responseBlob.Set( responseData, 1 );
    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction response( PGNumber::PGNSystemTime, ErrorCodesAcknowledgement::AccessDenied,
                                                                            ErrorCodesTransmitIntervalAcknowledgement::NoErrorAckOK, 1, &responseBlob );

    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Error );
    ASSERT_EQ( cmd.LastError(), ErrorAccess );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    PDUBufferPort::LastSentPDU->ReleaseClaim();

    cmd.Start( testPGN, port, 0, addr, &testFields );
    response.PGNErrorCode = ErrorCodesAcknowledgement::CurrentlyUnavailable;
    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Error );
    ASSERT_EQ( cmd.LastError(), ErrorAgain );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    PDUBufferPort::LastSentPDU->ReleaseClaim();

    cmd.Start( testPGN, port, 0, addr, &testFields );
    response.PGNErrorCode = ErrorCodesAcknowledgement::NotSupported;
    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Error );
    ASSERT_EQ( cmd.LastError(), ErrorNotSupported );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    PDUBufferPort::LastSentPDU->ReleaseClaim();

    cmd.Start( testPGN, port, 0, addr, &testFields );
    response.PGNErrorCode = ErrorCodesAcknowledgement::RequestOrCommandNotSupported;
    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Error );
    ASSERT_EQ( cmd.LastError(), ErrorNotSupported );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    PDUBufferPort::LastSentPDU->ReleaseClaim();

    cmd.Start( testPGN, port, 0, addr, &testFields );
    response.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorUnknown;
    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Error );
    ASSERT_EQ( cmd.LastError(), ErrorNotSupported );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    // This will also release the Datablock held inside the PDU
    PDUBufferPort::LastSentPDU->ReleaseClaim();
}

TEST_F(TestRequestor, TestDone)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    PDUBufferPort port = PDUBufferPort();
    PDUBufferPort::CountSent = 0;

    NMEA2000::Requestor cmd = NMEA2000::Requestor();
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Idle );

    cmd.Start( testPGN, port, 0, addr, &testFields );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Running );
    cmd.Done();
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Succeeded );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    // This will also release the Datablock held inside the PDU
    PDUBufferPort::LastSentPDU->ReleaseClaim();
}

TEST_F(TestRequestor, TestPendingQueue)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    PDUBufferPort port = PDUBufferPort();
    PDUBufferPort::CountSent = 0;

    NMEA2000::Requestor cmd1 = NMEA2000::Requestor();
    ASSERT_EQ( cmd1.State(), NMEA2000::Requestor::StateType::Idle );
    NMEA2000::Requestor cmd2 = NMEA2000::Requestor();
    ASSERT_EQ( cmd2.State(), NMEA2000::Requestor::StateType::Idle );

    cmd1.Start( testPGN, port, 0, addr, &testFields );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    // This will also release the Datablock held inside the PDU
    PDUBufferPort::LastSentPDU->ReleaseClaim();
    cmd2.Start( testPGN, port, 0, addr, &testFields );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    // This will also release the Datablock held inside the PDU
    PDUBufferPort::LastSentPDU->ReleaseClaim();
    ASSERT_EQ( cmd1.State(), NMEA2000::Requestor::StateType::Running );
    ASSERT_EQ( cmd2.State(), NMEA2000::Requestor::StateType::Running );
    cmd1.Done();
    ASSERT_EQ( cmd1.State(), NMEA2000::Requestor::StateType::Succeeded );
    ASSERT_EQ( cmd2.State(), NMEA2000::Requestor::StateType::Running );
    cmd2.Done();
    ASSERT_EQ( cmd2.State(), NMEA2000::Requestor::StateType::Succeeded );

}

TEST_F(TestRequestor, TestNoReAddIntoQueues)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    PDUBufferPort port = PDUBufferPort();
    PDUBufferPort::CountSent = 0;

    NMEA2000::Requestor cmd1 = NMEA2000::Requestor();
    ASSERT_EQ( cmd1.State(), NMEA2000::Requestor::StateType::Idle );
    NMEA2000::Requestor cmd2 = NMEA2000::Requestor();
    ASSERT_EQ( cmd2.State(), NMEA2000::Requestor::StateType::Idle );

    ASSERT_EQ( getRunning().Count(), 0 );
    ASSERT_EQ( getPending().Count(), 0 );

    cmd1.Start( testPGN, port, 0, addr, &testFields );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    // This will also release the Datablock held inside the PDU
    PDUBufferPort::LastSentPDU->ReleaseClaim();
    cmd1.Start( testPGN, port, 0, addr, &testFields );

    // make sure the second one doesn't get added to either running or pending queues
    ASSERT_EQ( getRunning().Count(), 1 );
    ASSERT_EQ( getPending().Count(), 0 );

    cmd2.Start( testPGN, port, 0, addr, &testFields );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    // This will also release the Datablock held inside the PDU
    PDUBufferPort::LastSentPDU->ReleaseClaim();

    ASSERT_EQ( getRunning().Count(), 1 );
    ASSERT_EQ( getPending().Count(), 1 );

    cmd2.Start( testPGN, port, 0, addr, &testFields );

    // make sure the second one doesn't get added to either running or pending queues
    ASSERT_EQ( getRunning().Count(), 1 );
    ASSERT_EQ( getPending().Count(), 1 );

    ASSERT_EQ( cmd1.State(), NMEA2000::Requestor::StateType::Running );
    ASSERT_EQ( cmd2.State(), NMEA2000::Requestor::StateType::Running );
    cmd1.Done();
    ASSERT_EQ( cmd1.State(), NMEA2000::Requestor::StateType::Succeeded );
    ASSERT_EQ( cmd2.State(), NMEA2000::Requestor::StateType::Running );
    cmd2.Done();
    ASSERT_EQ( cmd2.State(), NMEA2000::Requestor::StateType::Succeeded );

}

TEST_F(TestRequestor, TestRequestorSendsSimpleRequest)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;

    uint8_t expectedData[] = {
        0x10, 0xF0, 0x01 // PGNSystemTime
    };

    PDUBufferPort port = PDUBufferPort();
    PDUBufferPort::CountSent = 0;

    NMEA2000::Requestor cmd = NMEA2000::Requestor();
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Idle );

    cmd.Start( testPGN, port, 0, addr, nullptr );
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Running );
    ASSERT_EQ( PDUBufferPort::CountSent, 1 );
    ASSERT_EQ( PDUBufferPort::LastSentPDU->PDUContent.PGN(), HamJet::Protocols::ISO11783Protocol::PGNumber::PGNRequest );
    for ( uint8_t i = 0; i < PDUBufferPort::LastSentPDU->PDUContent.EncodedParameterGroupLength(); i++ )
    {
        ASSERT_EQ( PDUBufferPort::LastSentPDU->PDUContent.EncodedParameterGroup()[i], expectedData[i] );
    }
    cmd.Cancel();
    ASSERT_EQ( cmd.State(), NMEA2000::Requestor::StateType::Idle );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    // This will also release the Datablock held inside the PDU
    PDUBufferPort::LastSentPDU->ReleaseClaim();
}
