/// Tests the NIL protocol implementation.
///
/// @file   TestNILPeer.cpp
/// @date   21/12/2015
///

// Includes
#include "gtest/gtest.h"
#include "Dummies/MockUSARTDriver.h"

#include "HJHAL/NILPeer.h"
#include "HJHAL/CANFrame.h"


using namespace HamJet::Drivers;
using test::NotTested;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestNILPeer : public CxxTest::TestSuite, private NIL
{
public:
    void setUp()
    {
        test::setUp();
    }

    void tearDown()
    {
    }

    void TestExample();
    void TestSync();
    void TestKnown();
    void TestWrite();
    void TestRecovery();

};

inline void TestNILPeer::TestExample()
{
    // Create NILPeer instance using a mock USART driver
    MockUSARTDriver uart;
    NILPeer nil(&uart);
    CANFrame frame;

    uart.Add(NIL::SyncByte);
    nil.Read(frame);

    TS_EXPECT_EQUALS(nil._state, NILPeer::Ident);
}

inline void TestNILPeer::TestSync()
{
    MockUSARTDriver uart;
    NILPeer nil(&uart);
    CANFrame frame;

    uart.Add(NIL::SyncByte);
    nil.Read(frame);

    TS_EXPECT_EQUALS(nil._state, NILPeer::Ident);
}

inline void TestNILPeer::TestKnown()
{
    MockUSARTDriver uart;
    NILPeer nil(&uart);
    CANFrame frame;

    //                SYNCH            IDENT   ARB[0]  ARB[1]  ARB[3]  ARB[4]  Data[0] Data[1] Data[2] Data{3] CSum
    uint8_t msg[] = { NIL::SyncByte,   0xD8,   0x69,   0x2E,   0xFE,   0x0D,   0x78,   0x56,   0x34,   0x12,   0x6E };

    uart.Add(msg, sizeof(msg));
    bool got = nil.Read(frame);

    TS_EXPECT(got);
    TS_EXPECT_EQUALS(frame.Identifier, 0x0DFE2E69);
    TS_EXPECT_EQUALS(frame.DLC, 4);
}

inline void TestNILPeer::TestWrite()
{
    MockUSARTDriver uart;
    NILPeer nil(&uart);
    CANFrame frame;

    frame.Data[0] = 0x00;
    frame.Data[1] = 0x01;
    frame.Data[2] = 0x02;
    frame.Data[3] = 0x03;
    frame.DLC = 4;
    frame.Identifier = 0x0DFE2E69;

    bool ret = nil.Write(frame);

    TS_EXPECT(ret);
    // Sync + Ident + Arbitrator + Data + Checksum
    // 1 + 1 + 4 + 4 + 1
    TS_EXPECT_EQUALS(uart._txData.Count(), 11);
}

inline void TestNILPeer::TestRecovery()
{
    MockUSARTDriver uart;
    NILPeer nil(&uart);
    CANFrame frame;
    bool got;

    //              SYNCH            IDENT   ARB[0]  ARB[1]  ARB[3]  ARB[4]  Data[0] Data[1] Data[2] Data{3] CSum
    uint8 msg[] = { NIL::SyncByte,   0xD8,   0x69,   0x2E,   0xFE,   0x0D,   0x78,   0x56,   0x34,   0x12,   0x6E };

    uint8 junkmsg[] = { 0x00, NIL::SyncByte, 0xD8, NIL::SyncByte, NIL::SyncByte, 0xD8, 0x00, 0xFF };

    for (int n = 0; n < 512; n++)
    {
        uart.Add(msg, sizeof(msg));
        uart.Add(junkmsg, sizeof(junkmsg));
        got = nil.Read(frame);
        TS_EXPECT(got);
        TS_EXPECT_EQUALS(frame.Identifier, 0x0DFE2E69);
        TS_EXPECT_EQUALS(frame.DLC, 4);
    }

    got = nil.Read(frame);
    TS_EXPECT_EQUALS(got, false);
}