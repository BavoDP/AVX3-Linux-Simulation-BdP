/// Unit tests for CANOverNILDriver
///
/// @file   TestCANOverNILDriver.cpp
/// @date   22/01/2016
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "HJHAL/CANOverNILDriver.h"
#include "HJHAL/NILOverUSARTDriver.h"
#include "HJHAL/Dummies/MockUSARTDriver.h"
#include "BaseProtocol/NILChecksum.h"

using namespace HamJet::Drivers;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::RTE::Collections;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestCANOverNILDriver : public testing::Test
{
public:
    void SetUp() override
    {
        _pnil = new NILOverUSARTDriver( &_uart );
        _pcan = new CANOverNILDriver( _pnil );
    }
protected:
    void LoopBack()
    {
        // Loop the UART data back
        uint32_t length = _uart.TxData.Count();
        ByteMinQueue<256>& txData = _uart.TxData;

        // Convert txData to uint8_t*
        uint8_t buf[256] = { 0 };

        txData.Remove( buf, length );

        _uart.RxData.Add( buf, length );
    }

    CANOverNILDriver* _pcan;
    NILOverUSARTDriver* _pnil;
    MockUSARTDriver _uart;

    // Don't have access to NIL::SyncByte, so make this the same
    static const uint8_t SyncByte = 0xAA;

};

TEST_F( TestCANOverNILDriver, TestFetch )
{
    // Test fetch and decode of message
    //                SYNCH     IDENT   Seq[0]  Seq[1]  TIME[0] TIME[1] TIME[2] TIME[3] ARB[0]  ARB[1]  ARB[3]  ARB[4]  Data[0] Data[1] Data[2] Data[3] CSum
    uint8_t msg[] = { SyncByte, 0xD8,   0x01,   0x00,   0x0A,   0x0B,   0x0C,   0x0D,   0x69,   0x2E,   0xFE,   0x0D,   0x78,   0x56,   0x34,   0x12,   0x00 };
    // Install the checksum
    NILChecksum csum( msg, sizeof( msg ) - 1, 1 );
    msg[sizeof( msg ) - 1] = csum.Hash();

    CANFrame rxFrame;
    _uart.RxData.Add( msg, sizeof( msg ) );

    EXPECT_TRUE( _pcan->Fetch( rxFrame ) );
    EXPECT_EQ ( rxFrame.Identifier(), 0x0DFE2E69 );
    EXPECT_EQ ( rxFrame.DLC(), 4 );
    EXPECT_EQ ( rxFrame.ReceivedPortIndex(), 0 );
    EXPECT_EQ ( *( (uint32_t*)rxFrame.Data() ), 0x12345678 );

    // Test that our fetch fails when there is nothing to fetch
    EXPECT_FALSE( _pcan->Fetch( rxFrame ) );
}


TEST_F( TestCANOverNILDriver, TestSend )
{
    CANFrame txFrame;
    CANFrame rxFrame;

    // Set up a CANFrame to send
    txFrame.Data()[0] = 0x00;
    txFrame.Data()[1] = 0x01;
    txFrame.Data()[2] = 0x02;
    txFrame.Data()[3] = 0x03;
    txFrame.SetDLC( 4 );
    txFrame.SetIdentifier( 0x0DFE2E69 );

    _uart.RxData.Reset();
    EXPECT_EQ ( _pcan->Send( txFrame ), true );
    LoopBack();
    ASSERT_TRUE( _pcan->Fetch( rxFrame ) );

    EXPECT_EQ ( rxFrame.Identifier(), txFrame.Identifier() );
    ASSERT_EQ ( rxFrame.DLC(), txFrame.DLC() );
    // Only test this if the sizes match (to avoid an Assertion)
    HJ_ASSERT_DATA_EQ( rxFrame.Data(), txFrame.Data(), rxFrame.DLC() );

    // Test that our send fails if the transmit queue is full
    uint8_t buf[256] = { 0 };
    _uart.TxData.Reset();
    _uart.TxData.Add( buf, 256 );
    EXPECT_TRUE( _uart.TxData.IsFull() );
    EXPECT_EQ ( _pcan->Send( txFrame ), false );
}

TEST_F( TestCANOverNILDriver, TestHasFramesToFetch )
{
    CANFrame txFrame;
    CANFrame rxFrame;

    // Set up a CANFrame to send
    txFrame.Data()[0] = 0x00;
    txFrame.Data()[1] = 0x01;
    txFrame.Data()[2] = 0x02;
    txFrame.Data()[3] = 0x03;
    txFrame.SetDLC( 4 );
    txFrame.SetIdentifier( 0x0DFE2E69 );

    _uart.RxData.Reset();
    _uart.TxData.Reset();
    EXPECT_FALSE( _pcan->HasFramesToFetch() );
    EXPECT_EQ( _pcan->Send( txFrame ), true );
    LoopBack();
    EXPECT_TRUE( _pcan->HasFramesToFetch() );
    EXPECT_TRUE( _pcan->Fetch( rxFrame ) );
    EXPECT_FALSE( _pcan->HasFramesToFetch() );
}


TEST_F( TestCANOverNILDriver, TestIdentifierFiltering )
{
    // Test fetch and decode of message
    //                SYNCH     IDENT   Seq[0]  Seq[1]  TIME[0] TIME[1] TIME[2] TIME[3] ARB[0]  ARB[1]  ARB[3]  ARB[4]  Data[0] Data[1] Data[2] Data[3] CSum
    uint8_t msg[] = { SyncByte, 0xD8,   0x01,   0x00,   0x0A,   0x0B,   0x0C,   0x0D,   0x00,   0x20,   0xFF,   0x00,   0x78,   0x56,   0x34,   0x12,   0x00 };

    // Install the checksum
    NILChecksum csum( msg, sizeof( msg ) - 1, 1 );
    msg[sizeof( msg ) - 1] = csum.Hash();

    CANFrame rxFrame;

    _uart.RxData.Add( msg, sizeof( msg ) );

    // Test that the fetch passes
    EXPECT_TRUE( _pcan->Fetch( rxFrame ) );

    // Apply a filter that the identifier doesn't match
    // First increment sequence number and update checksum
    msg[2]++;
    msg[sizeof( msg ) - 1] = 0x00;
    csum.Clear();
    csum.ComputeHash( msg, sizeof( msg ) - 1, 1 );
    msg[sizeof( msg ) - 1] = csum.Hash();

    _uart.RxData.Add( msg, sizeof( msg ) );
    _pcan->ApplyFilter( { 0x00AA00AA, 0x00FF00FF } );
    EXPECT_FALSE( _pcan->Fetch( rxFrame ) );

    // Apply a second filter that the identifier matches
    // First increment sequence number and update checksum
    msg[2]++;
    msg[sizeof( msg ) - 1] = 0x00;
    csum.Clear();
    csum.ComputeHash( msg, sizeof( msg ) - 1, 1 );
    msg[sizeof( msg ) - 1] = csum.Hash();
    _uart.RxData.Add( msg, sizeof( msg ) );
    _pcan->ApplyFilter( { 0x00FF0000, 0x01FF0000 } );
    EXPECT_TRUE( _pcan->Fetch( rxFrame ) );
}

TEST_F( TestCANOverNILDriver, TestDumpCounters )
{
    // Exercise the dump counters code path
    _pcan->DumpCounters();
    EXPECT_TRUE( true );
}
