/// Tests the protocol encoders and decoders implementation.
///
/// @file   TestProtocol.cpp
/// @date   20/10/2015
///

// Includes
#include "gtest/gtest.h"
#include "HJProtocol/Protocol.h"
#include "HJProtocol/PGN.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJDataUtilities/DataHelpers.h"


// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::Protocols::HJProtocol;
using namespace HamJet::RTE::Collections;

class TestProtocol : public testing::Test
{
};

TEST_F( TestProtocol, TestHWVCommandCreation )
{
    uint8_t buf[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    Blob blob;
    blob.Set(buf, NUM_ELEMS(buf));
    HWVCommand hwvCommand = HWVCommand(&blob);
    
    ASSERT_EQ(hwvCommand.EncodedSize(), NUM_ELEMS(buf));
    for (uint_fast8_t i = 0; i < NUM_ELEMS(buf); i++)
    {
        ASSERT_EQ(hwvCommand.Text.Byte(i), buf[i]);
    }
}

TEST_F( TestProtocol, TestHWVCommandPriority )
{
    uint8_t buf[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    Blob blob;
    blob.Set(buf, NUM_ELEMS(buf));
    HWVCommand hwvCommand = HWVCommand(&blob);

    ASSERT_EQ(hwvCommand.Priority(), 6);
}

TEST_F( TestProtocol, TestHWVCommandEncodedSize )
{
    uint8_t buf[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    Blob blob;
    blob.Set(buf, NUM_ELEMS(buf));
    HWVCommand hwvCommand = HWVCommand(&blob);

    ASSERT_EQ(hwvCommand.EncodedSize(), NUM_ELEMS(buf));
}

TEST_F( TestProtocol, TestHWVCommandIsFastPacket )
{
    uint8_t buf[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    Blob blob;
    blob.Set(buf, NUM_ELEMS(buf));
    HWVCommand hwvCommand = HWVCommand(&blob);

    ASSERT_EQ(hwvCommand.IsFastPacket(), true);
}

TEST_F( TestProtocol, TestHWVCommandPackIntoBytes )
{
    uint8_t buf[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    Blob blob;
    blob.Set(buf, NUM_ELEMS(buf));
    HWVCommand hwvCommand = HWVCommand(&blob);

    uint8_t buf2[NUM_ELEMS(buf)] = { 0 };

    ASSERT_EQ(hwvCommand.PackIntoBytes(buf2, NUM_ELEMS(buf2)), NUM_ELEMS(buf));
    for (uint_fast8_t i = 0; i < NUM_ELEMS(buf); i++)
    {
        ASSERT_EQ(buf2[i], buf[i]);
    }
}

TEST_F( TestProtocol, TestHWVCommandUnpackFromBytes )
{
    uint8_t buf[10] = { 0 };
    Blob blob;
    blob.Set(buf, NUM_ELEMS(buf));
    HWVCommand hwvCommand = HWVCommand(&blob);

    uint8_t buf2[] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20 };
    ASSERT_TRUE( hwvCommand.UnpackFromBytes(buf2, NUM_ELEMS(buf2)) );

    ASSERT_EQ(hwvCommand.EncodedSize(), NUM_ELEMS(buf2));
    HJ_ASSERT_DATA_EQ(hwvCommand.Text.Data(), buf2, NUM_ELEMS(buf2));
}

TEST_F( TestProtocol, TestIsFastPacketPGN )
{
    ASSERT_EQ(IsFastPacketPGN(PGNumber::PGNHWVCommand), true);
    ASSERT_EQ(IsFastPacketPGN(PGNumber::PGNHWVData), true);
    ASSERT_EQ(IsFastPacketPGN(PGNumber::PGNHWVCommandBlock), false);
    ASSERT_EQ(IsFastPacketPGN(PGNumber::PGNHWVDataBlock), false);
    ASSERT_EQ(IsFastPacketPGN(PGNumber::PGNumberInvalid), false);
}

TEST_F( TestProtocol, TestPDUEndPadding )
{
    uint8_t testBuffer[8] = { 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC };
    CANTermination testPG( 12345, false, HamJet::Types::HJTypes::Discrete::On );

    ASSERT_EQ( testPG.PackIntoBytes( testBuffer, sizeof ( testBuffer ) ), CANTermination::MaxEncodedSize );
    // 12345 = 0x3039
    // On = 0x01
    // => 0011 1001 | .0011 0000 | FFFF F.01.0
    ASSERT_EQ( testBuffer[0], 0x39 );
    ASSERT_EQ( testBuffer[1], 0x30 );
    // Check that the final 5 bits are padded with '1'
    ASSERT_EQ( testBuffer[2], 0xFA );
    // Nothing else should be touched...
    ASSERT_EQ( testBuffer[3], 0xCC );
    ASSERT_EQ( testBuffer[4], 0xCC );
    ASSERT_EQ( testBuffer[5], 0xCC );
    ASSERT_EQ( testBuffer[6], 0xCC );
    ASSERT_EQ( testBuffer[7], 0xCC );
}
