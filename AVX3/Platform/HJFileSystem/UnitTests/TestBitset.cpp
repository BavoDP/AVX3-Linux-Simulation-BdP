/// Test for the Bitset class in HJFileSystem
///
/// @file   TestBitset.cpp
/// @date   22/08/2016
///

// Includes

#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJDataUtilities/DataHelpers.h"

#include "Bitset.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace BitsetTester
{
// For reference:
/*struct BitsetData
{
public:
    uint32_t Version;
    uint64_t SequenceNumber;
    uint8_t Bits[32];
    uint8_t Reserved[16];
    uint32_t CRC;
};
*/
    const uint32_t DataSize = 64;
    uint8_t MockData[DataSize] =
    {
        0x02, 0x00, 0x00, 0x00, // Version
        0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, // SequenceNumber
        0x01, 0x00, 0x00, 0x80, // Bits[0:3]
        0x01, 0x00, 0x00, 0x80, // Bits[4:7]
        0x01, 0x00, 0x00, 0x80, // Bits[8:11]
        0x01, 0x00, 0x00, 0x80, // Bits[12:15]
        0x01, 0x00, 0x00, 0x80, // Bits[16:19]
        0x01, 0x00, 0x00, 0x80, // Bits[20:23]
        0x01, 0x00, 0x00, 0x80, // Bits[24:27]
        0x01, 0x00, 0x00, 0x80, // Bits[28:31]
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // Reserved[0:7]
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // Reserved[8:15]
        0xB7, 0x8A, 0x8B, 0x32, // CRC
    };

    uint64_t SequenceNumber = 0x1122334455667788;
}

class TestBitset : public testing::Test
{
};

HJ_CONTAINS_DEATH( TestBitset );

TEST_F( TestBitset, TestSequenceNumber )
{
    uint64_t sequenceNumber = 0x0102030405060708;
    uint8_t expectedDataOut[] = { 0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01 };
    HamJet::DataAccess::Bitset bs( sequenceNumber );
    EXPECT_EQ( bs.SequenceNumber(), sequenceNumber );
    const uint8_t* pdataOut = bs.DataOut();
    HJ_ASSERT_DATA_EQ( (pdataOut+4), expectedDataOut, NUM_ELEMS(expectedDataOut) );

    sequenceNumber += 1;
    expectedDataOut[0] += 1;
    bs.IncrementSequenceNumber();
    EXPECT_EQ( bs.SequenceNumber(), sequenceNumber );
    pdataOut = bs.DataOut();
    HJ_ASSERT_DATA_EQ( (pdataOut+4), expectedDataOut, NUM_ELEMS(expectedDataOut) );
}

TEST_F( TestBitset, TestValidate )
{
    HamJet::DataAccess::Bitset bs;
    EXPECT_TRUE( bs.DataSize() == BitsetTester::DataSize );

    uint8_t* pdataIn = bs.DataIn();
    for ( uint8_t i = 0; i < bs.DataSize(); i++ )
    {
        pdataIn[i] = BitsetTester::MockData[i];
    }
    bool dataValid = bs.Validate();
    EXPECT_TRUE( dataValid == true );
    EXPECT_EQ( bs.SequenceNumber(), BitsetTester::SequenceNumber );

    for ( uint32_t i = 0; i < (32 * 8); i++ )
    {
        // MockData is set up such that the first and last bit of every 4 byte section is 1, all else 0
        switch ( i )
        {
            case 0:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 31:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 32:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 63:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 64:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 95:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 96:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 127:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 128:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 159:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 160:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 191:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 192:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 223:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 224:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            case 255:
                EXPECT_EQ( bs.Get( i ), true );
                break;
            default:
                EXPECT_EQ( bs.Get( i ), false );
                break;
        }
    }

    // Check we can modify the data and that the CRC is updated
    // modify the first bit of the 3rd byte
    bs.Set( ( 2 * 8 ), true );

    const uint8_t* pdataOut = bs.DataOut();
    ASSERT_EQ( pdataOut[12 + 2], 0x01 );
    const uint8_t expectedDataOut[] = { 0x3D, 0x59, 0xA3, 0x56 };
    HJ_ASSERT_DATA_EQ( (pdataOut+60), expectedDataOut, NUM_ELEMS(expectedDataOut) );
}

HJ_DEATH_TEST_F( TestBitset, TestLoadBadData )
{
    // copy the good data then corrupt it a little
    uint8_t temp[BitsetTester::DataSize];
    for ( uint32_t i = 0; i < BitsetTester::DataSize; i++ )
    {
        temp[i] = BitsetTester::MockData[i];
    }
    temp[12] = 0xBA;
    temp[50] = 0xDC;

    // Load the data in
    HamJet::DataAccess::Bitset bs;
    ASSERT_TRUE( bs.DataSize() == BitsetTester::DataSize );

    uint8_t* pdataIn = bs.DataIn();
    for ( uint8_t i = 0; i < bs.DataSize(); i++ )
    {
        pdataIn[i] = temp[i];
    }
    bool dataValid = bs.Validate();
    ASSERT_TRUE( dataValid == false );

    // Set operation will fail
    EXPECT_HJ_DEBUG_ASSERTS(
    {
        bs.Set( (2 * 8), true );
        ASSERT_EQ( bs.Get( ( 2 * 8 ) ), false );
        // And Get will always return false
        ASSERT_EQ( bs.Get( 0 ), false );
        // And SequenceNumber will always return 0
        ASSERT_EQ( bs.SequenceNumber(), (uint64_t)0 );

        // And when we try to get data to write out we get nullptr!
        const uint8_t* pdataOut = bs.DataOut();
        ASSERT_EQ( pdataOut, nullptr );

        // Once we load in good data we should be able to work as normal
        pdataIn = bs.DataIn();
        for ( uint8_t i = 0; i < bs.DataSize(); i++ )
        {
            pdataIn[i] = BitsetTester::MockData[i];
        }
        dataValid = bs.Validate();

        ASSERT_TRUE( dataValid == true );

        // Set operation will succeed
        bs.Set( ( 2 * 8 ), true );
        ASSERT_EQ( bs.Get( ( 2 * 8 ) ), true );

        // And it will be reflected in the raw data
        pdataOut = bs.DataOut();
        ASSERT_EQ( pdataOut[12 + 2], 0x01 );
    } );

}
