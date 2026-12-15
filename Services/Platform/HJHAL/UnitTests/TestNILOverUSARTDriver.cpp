/// Unit tests for NILOverUSARTDriver
///
/// @file   TestNILOverUSARTDriver.cpp
/// @date   22/01/2016
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Dummies/MockUSARTDriver.h"

#include "BaseProtocol/NIL.h"
#include "HJHAL/NILOverUSARTDriver.h"
#include "BaseProtocol/NILChecksum.h"
#include "HamRTime/Collections/MinQueue.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/BitConverter.h"
#include "HamRTime/Macros.h"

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

class TestNILOverUSARTDriver : public testing::Test, protected NIL
{
public:
    void SetUp() override
    {
        _pnil = new NILOverUSARTDriver( &_uart );

        // Add the checksum to our messages
        NILChecksum csumA( _msgTunnelA, NUM_ELEMS( _msgTunnelA ) - 1, 1 );
        _msgTunnelA[NUM_ELEMS( _msgTunnelA ) - 1] = csumA.Hash();

        NILChecksum csumB( _msgTunnelB, NUM_ELEMS( _msgTunnelB ) - 1, 1 );
        _msgTunnelB[NUM_ELEMS( _msgTunnelB ) - 1] = csumB.Hash();

        NILChecksum csumAll( _msgTunnelAll, NUM_ELEMS( _msgTunnelAll ) - 1, 1 );
        _msgTunnelAll[NUM_ELEMS( _msgTunnelAll ) - 1] = csumAll.Hash();

        // Store TunnelAll message in a NILFrame
        _nilFrame.Sync = _msgTunnelAll[0];
        _nilFrame.Ident = _msgTunnelAll[1];
        _nilFrame.SequenceNumber = BitConverter::ToUInt16( &_msgTunnelAll[2] );
        _nilFrame.TimeStamp = BitConverter::ToUInt32( &_msgTunnelAll[4] );
        _nilFrame.Arbitrator = BitConverter::ToUInt32( &_msgTunnelAll[8] );
        memcpy( _nilFrame.Data, &_msgTunnelAll[6], 4 );
        _nilFrame.Checksum = _msgTunnelAll[NUM_ELEMS( _msgTunnelAll ) - 1];
    }

    void TearDown() override
    {
        delete _pnil;
    }

protected:
    void AddFrameToTunnelA( NILFrame& frame )
    {
        ASSERT_NE( _pnil, nullptr );
        _pnil->_tunnelAFrames.Add( &frame, 1 );
    }

    void AddFrameToTunnelB( NILFrame& frame )
    {
        ASSERT_NE( _pnil, nullptr );
        _pnil->_tunnelBFrames.Add( &frame, 1 );
    }

    bool TunnelAIsEmpty()
    {
        return _pnil->_tunnelAFrames.IsEmpty();
    }

    bool TunnelBIsEmpty()
    {
        return _pnil->_tunnelBFrames.IsEmpty();
    }

    uint32_t TunnelACount()
    {
        return _pnil->_tunnelAFrames.Count();
    }

    uint32_t TunnelBCount()
    {
        return _pnil->_tunnelBFrames.Count();
    }

    void ResetData()
    {
        _pnil->_tunnelAFrames.Reset();
        _pnil->_tunnelBFrames.Reset();
        _uart.TxData.Reset();
        _uart.RxData.Reset();
    }

    NILOverUSARTDriver* _pnil;
    MockUSARTDriver _uart;
    NILFrame _nilFrame;
    // Sync, Ident, SeqNum[0], SeqNum[1], Time[0], Time[1], Time[2], Time[3], Arb[0], Arb[1], Arb[2], Arb[3], Data[0], Data[1], Data[2], Data[3], Checksum
    uint8_t _msgTunnelA[17] = { SyncByte, 0xD8, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x69, 0x2E, 0xFE, 0x0D, 0x78, 0x56, 0x34, 0x12, 0x00 };
    uint8_t _msgTunnelB[17] = { SyncByte, 0xA8, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x69, 0x2E, 0xFE, 0x0D, 0x78, 0x56, 0x34, 0x12, 0x00 };
    uint8_t _msgTunnelAll[17] = { SyncByte, 0x78, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x69, 0x2E, 0xFE, 0x0D, 0x78, 0x56, 0x34, 0x12, 0x00 };

    uint8_t NILChecksumByTheBook( uint8_t* pdata, uint32_t ndata )
    {
        uint32_t result = 0;

        // LIN Checksum is: "inverted eight bit sum with carry".
        // "Eight bit sum with carry is equivalent to sum all values
        // and subtract 255 every time the sum is greater or equal
        // to 256 (which is not the same as modulo-255 or modulo-256)."
        for ( uint32_t i = 0; i < ndata; i++ )
        {
            result += pdata[i];
            if ( result >= 256 )
            {
                result -= 255;
            }
        }
        return (uint8_t)~result;
    }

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

    NILFrame MakeNILFrame( uint8_t length, NIL::TunnelType tunnel, uint16_t sequenceNumber )
    {
        NILFrame nilFrame;

        // Sync + Ident + SequenceNumber + TimeStamp + Arbitrator + Data + Checksum
        uint32_t total = 1 + 1 + 2 + 4 + 4 + length + 1;

        nilFrame.Sync = SyncByte;
        nilFrame.Ident = MakeIdent( length + NIL::ArbitratorLength, tunnel );
        nilFrame.SequenceNumber = sequenceNumber;
        nilFrame.TimeStamp = 1234;
        nilFrame.Arbitrator = 0x00FF2000;

        for ( int i = 0; i < length; i++ )
        {
            nilFrame.Data[i] = i;
        }

        // NILChecksum over Ident, SequenceNumber, TimeStamp, Arbitrator and Data
        NILChecksum checksum( (uint8_t*)&nilFrame + 1, total - 1 - 1 );

        nilFrame.Data[length] = checksum.Hash();

        nilFrame.Checksum = checksum.Hash();

        return nilFrame;
    }
};

TEST_F( TestNILOverUSARTDriver, TestNILChecksum )
{
    // Test against the example in the LIN Manual
    uint8_t specTest[] = { 0x4A, 0x55, 0x93, 0xE5 };

    NILChecksum csum( specTest, NUM_ELEMS( specTest ) );

    ASSERT_EQ( 0xE6, NILChecksumByTheBook( specTest, NUM_ELEMS( specTest ) ) );
    ASSERT_EQ( csum.Hash(), NILChecksumByTheBook( specTest, NUM_ELEMS( specTest ) ) );

    // Test the ComputeOne() method against the example in the LIN Manual
    csum.Clear();
    for ( uint32_t i = 0; i < NUM_ELEMS( specTest ); i++ )
    {
        csum.ComputeOne( specTest[i] );
    }
    ASSERT_EQ( csum.Hash(), NILChecksumByTheBook( specTest, NUM_ELEMS( specTest ) ) );

    // Test all possible addition values between 1 and 1050
    uint8_t csumTest[1050];

    memset( csumTest, 0x01, NUM_ELEMS( csumTest ) );

    for ( uint32_t i = 2; i < NUM_ELEMS( csumTest ); i++ )
    {
        csum.Clear();
        csum.ComputeHash( csumTest, i );
        ASSERT_EQ( csum.Hash(), NILChecksumByTheBook( csumTest, i ) );
    }

    // Test the Skip (along with a few more corner cases)
    uint8_t skipTest[] = { 1, 1, 1, 1, 1,
        128, 128, 255, 255, 129, 126,   // This adds up to 1021
        128, 128, 255, 255, 129, 129,   // This adds up to 1024 (1K)
        128, 128, 255, 255, 129, 129,
        128, 128, 255, 255, 129, 129,
        128, 128, 255, 255, 129, 129,
        128, 128, 255, 255, 129, 129 };

    NILChecksum skippy;

    skippy.ComputeHash( skipTest, NUM_ELEMS( skipTest ), 5 );
    ASSERT_EQ( skippy.Hash(), NILChecksumByTheBook( &skipTest[5], NUM_ELEMS( skipTest ) - 5 ) );

    for ( uint32_t i = 4; i > 0; i-- )
    {
        skippy.Clear();
        skippy.ComputeHash( skipTest, NUM_ELEMS( skipTest ), i );
        ASSERT_EQ( skippy.Hash(), NILChecksumByTheBook( &skipTest[i], NUM_ELEMS( skipTest ) - i ) );
    }
    for ( uint32_t i = 5; i > 0; i-- )
    {
        skippy.Clear();
        skippy.ComputeHash( skipTest, NUM_ELEMS( skipTest ) - 6, i );
        ASSERT_EQ( skippy.Hash(), NILChecksumByTheBook( &skipTest[i], NUM_ELEMS( skipTest ) - i - 6 ) );
    }
}

TEST_F( TestNILOverUSARTDriver, TestRead )
{
    NILFrame rxFrame;

    // Check that the read fails when there is no messages in the drivers
    EXPECT_FALSE( _pnil->Read( rxFrame, NIL::TunnelAll ) );

    // 'Send' the message to ourselves and check we decode it
    _uart.RxData.Reset();
    _uart.RxData.Add( _msgTunnelA, NUM_ELEMS( _msgTunnelA ) );

    _pnil->Read( rxFrame, NIL::TunnelAll );
    EXPECT_TRUE( true );
    EXPECT_EQ( rxFrame.Sync, SyncByte );
    EXPECT_EQ( rxFrame.Ident, 0xD8 );
    EXPECT_EQ( rxFrame.Arbitrator, 0x0DFE2E69 );
    HJ_ASSERT_DATA_EQ( rxFrame.Data, (_msgTunnelA + 12), 4 );
    EXPECT_EQ( rxFrame.Checksum, _msgTunnelA[NUM_ELEMS( _msgTunnelA ) - 1] );
}

TEST_F( TestNILOverUSARTDriver, TestReadTunnelAllFrameOnTunnelA )
{
    NILFrame rxFrame;

    // 'Send' the message to ourselves and check we decode it
    ResetData();
    _uart.RxData.Add( _msgTunnelAll, NUM_ELEMS( _msgTunnelAll ) );

    // TunnelA trying to read the USART, which is a message that goes to all tunnels
    // We need to store the message for TunnelB to read later
    EXPECT_TRUE( TunnelBIsEmpty() );
    EXPECT_TRUE( _pnil->Read( rxFrame, NIL::TunnelA ) );
    EXPECT_EQ( TunnelBCount(), 1 );
}

TEST_F( TestNILOverUSARTDriver, TestReadTunnelAllFrameOnTunnelB )
{
    NILFrame rxFrame;

    // 'Send' the message to ourselves and check we decode it
    _uart.RxData.Reset();
    _uart.RxData.Add( _msgTunnelAll, NUM_ELEMS( _msgTunnelAll ) );

    // TunnelA trying to read the USART, which is a message that goes to all tunnels
    // We need to store the message for TunnelB to read later
    EXPECT_TRUE( TunnelAIsEmpty() );
    EXPECT_TRUE( _pnil->Read( rxFrame, NIL::TunnelB ) );
    EXPECT_EQ( TunnelACount(), 1 );
}

TEST_F( TestNILOverUSARTDriver, TestReadTunnelAll )
{
    NILFrame rxFrame;

    // Send TunnelAll message and check that we read it and
    // don't store anything
    ResetData();
    _uart.RxData.Add( _msgTunnelAll, NUM_ELEMS( _msgTunnelAll ) );

    EXPECT_TRUE( _pnil->Read( rxFrame, NIL::TunnelAll ) );
    EXPECT_TRUE( TunnelAIsEmpty() );
    EXPECT_TRUE( TunnelBIsEmpty() );
}

TEST_F( TestNILOverUSARTDriver, TestReadTunnelMismatch )
{
    // Sync + Ident + SequenceNumber + TimeStamp + Arbitrator + Data + Checksum
    const uint32_t length = 1 + 1 + 2 + 4 + 4 + 8 + 1;
    uint32_t total;
    uint16_t sequenceNumber = 0;
    uint8_t bytes[length];

    NILFrame txFrame = MakeNILFrame( 8, NIL::TunnelB, sequenceNumber++ );
    NILEncoderDecoder::EncodeFrame( txFrame, bytes, total );

    NILFrame rxFrame;


    // Test that a message is stored for TunnelB
    ResetData();
    _uart.RxData.Add( bytes, NUM_ELEMS( bytes ) );

    EXPECT_TRUE( TunnelBIsEmpty() );
    EXPECT_FALSE( _pnil->Read( rxFrame, NIL::TunnelA ) );
    EXPECT_EQ( TunnelBCount(), 1 );

    // Test that a message is stored for TunnelA
    ResetData();
    txFrame = MakeNILFrame( 8, NIL::TunnelA, sequenceNumber++ );
    NILEncoderDecoder::EncodeFrame( txFrame, bytes, total );
    _uart.RxData.Add( bytes, NUM_ELEMS( bytes ) );

    EXPECT_TRUE( TunnelAIsEmpty() );
    EXPECT_FALSE( _pnil->Read( rxFrame, NIL::TunnelB ) );
    EXPECT_EQ( TunnelACount(), 1 );
}

TEST_F( TestNILOverUSARTDriver, TestReadStoredFrames )
{
    NILFrame rxFrame;

    ResetData();
    AddFrameToTunnelA( _nilFrame );
    EXPECT_FALSE( TunnelAIsEmpty() );
    EXPECT_TRUE( _pnil->Read( rxFrame, NIL::TunnelA ) );
    EXPECT_TRUE( TunnelAIsEmpty() );

    AddFrameToTunnelB( _nilFrame );
    EXPECT_FALSE( TunnelBIsEmpty() );
    EXPECT_TRUE( _pnil->Read( rxFrame, NIL::TunnelB ) );
    EXPECT_TRUE( TunnelBIsEmpty() );
}

TEST_F( TestNILOverUSARTDriver, TestKnownDecode )
{
    // 'Send' the message to ourselves and check we decode it
    NILFrame rxFrame;
    NILChecksum csum;
    _uart.RxData.Add( _msgTunnelA, NUM_ELEMS( _msgTunnelA ) );
    EXPECT_TRUE( _pnil->Read( rxFrame, NIL::TunnelAll ) );
    EXPECT_EQ( rxFrame.Ident, 0xD8 );
    EXPECT_EQ( rxFrame.Arbitrator, 0x0DFE2E69 );
    EXPECT_EQ( *( (uint32_t*)rxFrame.Data ), 0x12345678 );

    // 'Send' all but the checksum and check we don't decode it
    _uart.RxData.Add( _msgTunnelA, NUM_ELEMS( _msgTunnelA ) - 1 );
    EXPECT_FALSE( _pnil->Read( rxFrame ) );

    // Corrupt the checksum and check we don't decode it
    _msgTunnelA[NUM_ELEMS( _msgTunnelA ) - 1] = ~_msgTunnelA[NUM_ELEMS( _msgTunnelA ) - 1];
    _uart.RxData.Add( _msgTunnelA, NUM_ELEMS( _msgTunnelA ) );
    EXPECT_FALSE( _pnil->Read( rxFrame ) );

    // Corrupt the Ident and check we don't decode it
    _msgTunnelA[1] = _msgTunnelA[1] ^ 0x80;
    // Put a proper checksum on
    csum.Clear();
    csum.ComputeHash( _msgTunnelA, NUM_ELEMS( _msgTunnelA ) - 1, 1 );
    _msgTunnelA[NUM_ELEMS( _msgTunnelA ) - 1] = csum.Hash();

    _uart.RxData.Add( _msgTunnelA, NUM_ELEMS( _msgTunnelA ) );
    EXPECT_FALSE( _pnil->Read( rxFrame ) );

    // Restore proper checksum and ident for TunnelA
    _msgTunnelA[1] = 0xD8;
    csum.Clear();
    csum.ComputeHash( _msgTunnelA, NUM_ELEMS( _msgTunnelA ) - 1, 1 );
    _msgTunnelA[NUM_ELEMS( _msgTunnelA ) - 1] = csum.Hash();
}

TEST_F( TestNILOverUSARTDriver, TestDecodeRecovery )
{
    NILFrame rxFrame;

    // Put in an extra synch byte at the start and check the Decoder handles it
    _uart.RxData.Add( _msgTunnelA, 1 );
    _uart.RxData.Add( _msgTunnelA, NUM_ELEMS( _msgTunnelA ) );
    ASSERT_TRUE(  _pnil->Read( rxFrame ) );
    EXPECT_EQ( rxFrame.Ident, 0xD8 );
    EXPECT_EQ( rxFrame.Arbitrator, 0x0DFE2E69 );
    EXPECT_EQ( *( (uint32_t*)rxFrame.Data ), 0x12345678 );
}

TEST_F( TestNILOverUSARTDriver, TestSplit )
{
    // Send the whole message in 2 halves and check we still get it
    // We need two separate frames here as we need to check that the second call
    // to Read writes the whole frame to rxFrame.
    NILFrame frameThatWeThrowAway;
    NILFrame rxFrame;

    _uart.RxData.Add( _msgTunnelA, 6 );
    ASSERT_TRUE(  !_pnil->Read( frameThatWeThrowAway ) );
    // At this point there is no valid frame so we forget about it.
    _uart.RxData.Add( &_msgTunnelA[6], 11 );
    // Read again with a different receive frame and check we get full message
    ASSERT_TRUE(  _pnil->Read( rxFrame ) );
    EXPECT_EQ( rxFrame.Ident, 0xD8 );
    EXPECT_EQ( rxFrame.Arbitrator, 0x0DFE2E69 );
    EXPECT_EQ( *( (uint32_t*)rxFrame.Data ), 0x12345678 );
}

TEST_F( TestNILOverUSARTDriver, TestDecodeMany )
{
    // ARB : PGN = 0x1FE2E (Heartbeat); Source = 0x69
    // Data : 8 bytes
    // Overall length = 21
    //                SYNCH     IDENT  Seq[0] Seq[1] TIME[0] TIME[1] TIME[2] TIME[3] ARB[0]  ARB[1]  ARB[3]  ARB[4]  Data[0] Data[1] Data[2] Data{3] Data[4] Data[5] Data[6] Data{7] CSum
    uint8_t msg[] = { NIL::SyncByte, 0x9C,  0x01,  0x00,  0x00,   0x00,   0x00,   0x00,   0x69,   0x2E,   0xFE,   0x0D,   0x78,   0x56,   0x34,   0x12,   0xBE,   0xBA,   0xFE,   0xCA,   0x00 };
    NILChecksum csum;
    NILFrame rxFrame;

    for ( uint32_t i = 0; i < 10; i++ )
    {
        msg[12] = i;

        for ( uint32_t j = 0; j < 5; j++ )
        {
            // Increment sequence number
            msg[2]++;

            msg[13] = j;

            csum.Clear();
            csum.ComputeHash( msg, NUM_ELEMS( msg ) - 1, 1 );
            msg[NUM_ELEMS( msg ) - 1] = csum.Hash();

            _uart.RxData.Add( msg, NUM_ELEMS( msg ) );
        }

        for ( uint32_t k = 0; k < 5; k++ )
        {
            ASSERT_TRUE(  _pnil->Read( rxFrame ) );
            EXPECT_EQ( rxFrame.Ident, 0x9C );
            EXPECT_EQ( rxFrame.Arbitrator, 0x0DFE2E69 );
            ASSERT_EQ( rxFrame.Data[0], i );
            ASSERT_EQ( rxFrame.Data[1], k );
            ASSERT_EQ( ( (uint32_t*)rxFrame.Data )[1], 0xCAFEBABE );
        }
    }
}

TEST_F( TestNILOverUSARTDriver, TestDecodeManyRecovery )
{
    // ARB : PGN = 0x1FE2E (Heartbeat); Source = 0x69
    // Data : 8 bytes
    // Overall length = 21
    //                SYNCH     IDENT  Seq[0] Seq[1] TIME[0] TIME[1] TIME[2] TIME[3] ARB[0]  ARB[1]  ARB[3]  ARB[4]  Data[0] Data[1] Data[2] Data{3] Data[4] Data[5] Data[6] Data{7] CSum
    uint8_t msg[] = { SyncByte, 0x9C, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x69, 0x2E, 0xFE, 0x0D, 0x78, 0x56, 0x34, 0x12, 0xBE, 0xBA, 0xFE, 0xCA, 0x00 };
    NILChecksum csum;
    NILFrame rxFrame;

    for ( uint32_t i = 0; i < 5; i++ )
    {
        msg[12] = i;

        for ( uint32_t j = 0; j < 4; j++ )
        {
            // Increment sequence number
            msg[2]++;

            msg[13] = j;

            csum.Clear();
            csum.ComputeHash( msg, NUM_ELEMS( msg ) - 1, 1 );
            msg[NUM_ELEMS( msg ) - 1] = csum.Hash();

            // Send a partial message followed by a full message, and test that the decoder
            // recovers from the partial one to properly decode the full one.
            // That is why this is called TestDecodeManyRECOVERY()!!!
            _uart.RxData.Add( msg, 5 );
            _uart.RxData.Add( msg, NUM_ELEMS( msg ) );
        }

        for ( uint32_t k = 0; k < 4; k++ )
        {
            ASSERT_TRUE(  _pnil->Read( rxFrame ) );
            EXPECT_EQ( rxFrame.Ident, 0x9C );
            EXPECT_EQ( rxFrame.Arbitrator, 0x0DFE2E69 );
            ASSERT_EQ( rxFrame.Data[0], i );
            ASSERT_EQ( rxFrame.Data[1], k );
            ASSERT_EQ( ( (uint32_t*)rxFrame.Data )[1], 0xCAFEBABE );
        }
    }
}

TEST_F( TestNILOverUSARTDriver, TestWrite )
{
    // Store message in a NILFrame
    NILFrame nilFrame;
    nilFrame.Sync = _msgTunnelA[0];
    nilFrame.Ident = _msgTunnelA[1];
    nilFrame.SequenceNumber = BitConverter::ToUInt16( &_msgTunnelA[2] );
    nilFrame.TimeStamp = BitConverter::ToUInt32( &_msgTunnelA[4] );
    nilFrame.Arbitrator = BitConverter::ToUInt32( &_msgTunnelA[8] );
    memcpy( nilFrame.Data, &_msgTunnelA[12], 4 );
    nilFrame.Checksum = _msgTunnelA[NUM_ELEMS( _msgTunnelA ) - 1];

    // Test that we have written the correct data to the uart
    EXPECT_EQ( _uart.TxData.Count(), 0 );
    EXPECT_TRUE( _pnil->Write( nilFrame ) );
    EXPECT_EQ( _uart.TxData.Count(), NUM_ELEMS( _msgTunnelA ) );
    uint8_t written[NUM_ELEMS( _msgTunnelA )];
    _uart.TxData.Remove( written, NUM_ELEMS( _msgTunnelA ) );
    HJ_ASSERT_DATA_EQ( written, _msgTunnelA, NUM_ELEMS( _msgTunnelA ) );
}

TEST_F( TestNILOverUSARTDriver, TestWriteFails )
{
    // Clear the uart of any remaining data
    _uart.TxData.Reset();
    // Fill the uart to the maximum
    const uint32_t maxSize = _uart.TxBuffSize;
    uint8_t data[maxSize] = { 0 };
    _uart.TxData.Add( data, NUM_ELEMS( data ) );
    EXPECT_TRUE( _uart.TxData.IsFull() );
    EXPECT_FALSE( _pnil->Write( _nilFrame ) );
}

TEST_F( TestNILOverUSARTDriver, TestWriteMany )
{
    NILFrame rxFrame;

    // Clear the uart of any data
    _uart.TxData.Reset();

    for ( int i = 0; i < 10; i++ )
    {
        EXPECT_TRUE( _pnil->Write( _nilFrame ) );
        LoopBack();
    }

    // TODO: Do this after we know the read is working
    for ( int i = 0; i < 10; i++ )
    {
        //ASSERT_TRUE( _pnil->Read(rxFrame));

        //EXPECT_EQ(rxFrame.Identifier, txFrame.Identifier);
        //EXPECT_EQ(rxFrame.DLC, txFrame.DLC);
        //if (rxFrame.DLC == txFrame.DLC)
        //{
        //    // Only test this if the sizes match (to avoid an Assertion)
        //    TS_ASSERT_SAME_DATA(rxFrame.Data, txFrame.Data, rxFrame.DLC);
        //}
    }
    ASSERT_TRUE( true );
}

TEST_F( TestNILOverUSARTDriver, TestHasFramesToRead )
{
    NILFrame rxFrame;
    // Test that a message is stored for TunnelA
    ResetData();

    // Add data to the uart and check HasFramesToRead()
    EXPECT_FALSE( _pnil->HasFramesToRead() );
    _uart.RxData.Add( _msgTunnelAll, NUM_ELEMS( _msgTunnelAll ) );
    EXPECT_TRUE( _pnil->HasFramesToRead() );
    _pnil->Read( rxFrame, NIL::TunnelAll );
    EXPECT_FALSE( _pnil->HasFramesToRead() );

    // Add data to frame queue and check HasFramesToRead()
    ResetData();
    EXPECT_FALSE( _pnil->HasFramesToRead() );
    AddFrameToTunnelA( _nilFrame );
    EXPECT_TRUE( _pnil->HasFramesToRead() );
    _pnil->Read( rxFrame, NIL::TunnelA );
    EXPECT_FALSE( _pnil->HasFramesToRead() );

    // Add data to frame queue and check HasFramesToRead()
    ResetData();
    EXPECT_FALSE( _pnil->HasFramesToRead() );
    AddFrameToTunnelB( _nilFrame );
    EXPECT_TRUE( _pnil->HasFramesToRead() );
    _pnil->Read( rxFrame, NIL::TunnelB );
    EXPECT_FALSE( _pnil->HasFramesToRead() );

    // Add data to frame queue and check HasFramesToRead()
    ResetData();
    EXPECT_FALSE( _pnil->HasFramesToRead() );
    _uart.RxData.Add( _msgTunnelAll, NUM_ELEMS( _msgTunnelAll ) );
    AddFrameToTunnelA( _nilFrame );
    AddFrameToTunnelB( _nilFrame );
    EXPECT_TRUE( _pnil->HasFramesToRead() );
    _pnil->Read( rxFrame, NIL::TunnelB );
    EXPECT_TRUE( _pnil->HasFramesToRead() );
    _pnil->Read( rxFrame, NIL::TunnelA );
    EXPECT_TRUE( _pnil->HasFramesToRead() );
    _pnil->Read( rxFrame, NIL::TunnelAll );
    EXPECT_FALSE( _pnil->HasFramesToRead() );
}

TEST_F( TestNILOverUSARTDriver, TestReadWrongTunnel )
{
    NILFrame rxFrame;

    // Check that the read fails when there is no messages in the drivers
    EXPECT_FALSE( _pnil->Read( rxFrame, NIL::TunnelAll ) );

    // 'Send' a TunnelA message and check we don't read it on TunnelB
    _uart.RxData.Reset();
    _uart.RxData.Add( _msgTunnelA, NUM_ELEMS( _msgTunnelA ) );

    EXPECT_FALSE( _pnil->Read( rxFrame, NIL::TunnelB ) );
    EXPECT_FALSE( _pnil->Read( rxFrame, NIL::TunnelB ) );

    // During debugging ticket #9983 we discovered the NILOverUSARTDriver would fail when a tunnel
    // message has been received and queued(internally), but not read - this was due to a missing
    // if() in NILOverUSARTDriver::GetFrameAndTunnel() (fixed in the same changeset this test was
    // added). This would result in spurious NIL frames from Read() and also bump the RecieveErrors,
    // which is what we are testing for here
    EXPECT_EQ( _pnil->ReceiveErrors, 0 );
}