///
/// Test the NMEA2000::Commander class.
///

// Includes
#include <gtest/gtest.h>
#include "HamRTime/Timing/TimerManager.h"
#include "ISO11783Comms/Dummies/MockPDUBufferPort.h"

#include "NMEA2000Comms/GroupFunctionManager.h"
#include "NMEA2000Comms/Commander.h"

#include "NMEA2000Protocol/Protocol.h"
#include "Dummies/MockParameterPairs.h"

using namespace HamJet::Comms;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Protocols::NMEA2000Protocol;
using namespace HamJet::Types::NMEA2000Types;

// Types

class TestCommander : public testing::Test
{
};

void HamJet::Comms::NMEA2000::GroupFunction::DispatchError(GroupFunction * pfunction)
{
    if (pfunction->State() == NMEA2000::GroupFunction::StateType::Running)
    {
        pfunction->SetState(NMEA2000::GroupFunction::StateType::Error);
    }
}

void HamJet::Comms::NMEA2000::GroupFunction::DispatchSuccess(GroupFunction * pfunction)
{
    if (pfunction->State() == NMEA2000::GroupFunction::StateType::Running)
    {
        pfunction->SetState(NMEA2000::GroupFunction::StateType::Succeeded);
    }
}

TEST_F(TestCommander, TestCommanderSendsOneParamCommand)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = (HamJet::Protocols::ISO11783Protocol::Address)20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;

    uint8_t expectedData[] =    {
                                    0x01, // Command Function Code
                                    0x10, 0xF0, 0x01, // PGNSystemTime
                                    0xf8, // 4 bit fill, 4 bit Priority Set (No change)
                                    0x01, // One Parameter pair
                                    0x02, // Field 2
                                    0xf4, // Rubidium clock (padded with 0xf to byte boundary)
                                };

    MockPDUBufferPort port;
    MockPDUBufferPort::CountSent = 0;

    NMEA2000::Commander cmd;
    ASSERT_EQ(cmd.State(), NMEA2000::Commander::StateType::Idle);

    cmd.Start(testPGN, port, 0, addr, &testFields);
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Running);
    ASSERT_EQ( MockPDUBufferPort::CountSent, 1);
    for ( uint8_t i = 0; i < MockPDUBufferPort::LastSentPDU->PDUContent.EncodedParameterGroupLength(); i++ )
    {
        ASSERT_EQ( MockPDUBufferPort::LastSentPDU->PDUContent.EncodedParameterGroup()[i], expectedData[i] );
    }
    cmd.Cancel();
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Idle );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    MockPDUBufferPort::LastSentPDU->ReleaseClaim();
}

TEST_F(TestCommander, TestTimesOut)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    MockPDUBufferPort port = MockPDUBufferPort();
    MockPDUBufferPort::CountSent = 0;

    NMEA2000::Commander cmd;
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Idle );

    // set timeout to 10 ticks, and there are 3 tries before giving up
    cmd.Start( testPGN, port, 0, addr, &testFields, 10);
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Running );
    ASSERT_EQ( MockPDUBufferPort::CountSent, 1 );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    MockPDUBufferPort::LastSentPDU->ReleaseClaim();

    for ( uint16_t i = 0; i < 10; i++ )
    {
        ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Running );
        HamJet::RTE::Timing::TimerManager::TickAll();
    }
    ASSERT_EQ( MockPDUBufferPort::CountSent, 2 );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    MockPDUBufferPort::LastSentPDU->ReleaseClaim();
    for ( uint16_t i = 0; i < 10; i++ )
    {
        ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Running );
        HamJet::RTE::Timing::TimerManager::TickAll();
    }
    ASSERT_EQ( MockPDUBufferPort::CountSent, 3 );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    MockPDUBufferPort::LastSentPDU->ReleaseClaim();
    for ( uint16_t i = 0; i < 10; i++ )
    {
        ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Running );
        HamJet::RTE::Timing::TimerManager::TickAll();
    }
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::TimedOut );
    ASSERT_EQ( cmd.LastError(), ErrorTimeout );
}

TEST_F(TestCommander, TestHandleAcknowledgeSuccess)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    MockPDUBufferPort port = MockPDUBufferPort();
    MockPDUBufferPort::CountSent = 0;

    NMEA2000::Commander cmd = NMEA2000::Commander();
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Idle );

    cmd.Start( testPGN, port, 0, addr, &testFields);

    uint8_t responseData[] = { 0x0 };
    HamJet::RTE::Collections::Blob responseBlob;
    responseBlob.Set( responseData, 1 );
    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction response( PGNumber::PGNSystemTime, ErrorCodesAcknowledgement::NoErrorAckOK,
                                                                            ErrorCodesTransmitIntervalAcknowledgement::NoErrorAckOK, 1, &responseBlob );

    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Succeeded );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    MockPDUBufferPort::LastSentPDU->ReleaseClaim();
}

TEST_F(TestCommander, TestHandleAcknowledgeErrors)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    MockPDUBufferPort port = MockPDUBufferPort();
    MockPDUBufferPort::CountSent = 0;

    NMEA2000::Commander cmd = NMEA2000::Commander();
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Idle );

    cmd.Start( testPGN, port, 0, addr, &testFields );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    MockPDUBufferPort::LastSentPDU->ReleaseClaim();

    uint8_t responseData[] = { 0x0 };
    HamJet::RTE::Collections::Blob responseBlob;
    responseBlob.Set( responseData, 1 );
    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction response( PGNumber::PGNSystemTime, ErrorCodesAcknowledgement::AccessDenied,
                                                                            ErrorCodesTransmitIntervalAcknowledgement::NoErrorAckOK, 1, &responseBlob );

    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Error );
    ASSERT_EQ( cmd.LastError(), ErrorAccess );

    cmd.Start( testPGN, port, 0, addr, &testFields );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    MockPDUBufferPort::LastSentPDU->ReleaseClaim();
    response.PGNErrorCode = ErrorCodesAcknowledgement::CurrentlyUnavailable;
    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Error );
    ASSERT_EQ( cmd.LastError(), ErrorAgain );

    cmd.Start( testPGN, port, 0, addr, &testFields );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    MockPDUBufferPort::LastSentPDU->ReleaseClaim();
    response.PGNErrorCode = ErrorCodesAcknowledgement::NotSupported;
    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Error );
    ASSERT_EQ( cmd.LastError(), ErrorNotSupported );

    cmd.Start( testPGN, port, 0, addr, &testFields );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    MockPDUBufferPort::LastSentPDU->ReleaseClaim();
    response.PGNErrorCode = ErrorCodesAcknowledgement::RequestOrCommandNotSupported;
    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Error );
    ASSERT_EQ( cmd.LastError(), ErrorNotSupported );

    cmd.Start( testPGN, port, 0, addr, &testFields );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    MockPDUBufferPort::LastSentPDU->ReleaseClaim();
    response.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorUnknown;
    NMEA2000::GroupFunctionManager::HandleAcknowledge( response, addr );
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Error );
    ASSERT_EQ( cmd.LastError(), ErrorNotSupported );
}

TEST_F(TestCommander, TestDone)
{
    uint32_t testPGN = PGNumber::PGNSystemTime;
    HamJet::Protocols::ISO11783Protocol::Address addr = ( HamJet::Protocols::ISO11783Protocol::Address )20;
    SystemTimeParameterPairs testFields;
    testFields.timeSource = TimeSource::LocalRubidiumClock;
    MockPDUBufferPort port = MockPDUBufferPort();
    MockPDUBufferPort::CountSent = 0;

    NMEA2000::Commander cmd = NMEA2000::Commander();
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Idle );

    cmd.Start( testPGN, port, 0, addr, &testFields );
    // -:MOCKPDUBUFFERUSERCLAIM:- Cleanup...
    MockPDUBufferPort::LastSentPDU->ReleaseClaim();
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Running );
    cmd.Done();
    ASSERT_EQ( cmd.State(), NMEA2000::Commander::StateType::Succeeded );
}
