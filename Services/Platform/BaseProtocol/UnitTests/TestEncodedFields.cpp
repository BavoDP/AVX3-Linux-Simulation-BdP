///
/// Test the NMEA2000::EncodedFields class.
///
/// @file   TestEncodedFields.cpp
/// @date   11/08/16
///

// Includes
#include <gtest/gtest.h>

#include "BaseProtocol/EncodedFields.h"
;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Protocols::BaseProtocol;

class TestEncodedFields : public testing::Test
{
};

TEST_F(TestEncodedFields, TestMakeEmpty)
{
    EncodedFields fields;
    Blob* defaultBlob = &fields.Blob();
    EXPECT_EQ( defaultBlob->Count(), 217 );
}

TEST_F(TestEncodedFields, TestPacking)
{
    EncodedFields fields;
    fields.Add(101, 0xC0018EEF, 32);
    Blob* blob = fields.Pack();
    EXPECT_EQ(blob->Byte(0), 101);
    EXPECT_EQ(blob->Byte(1), 0xEF);
    EXPECT_EQ(blob->Byte(2), 0x8E);
    EXPECT_EQ(blob->Byte(3), 0x01);
    EXPECT_EQ(blob->Byte(4), 0xC0);

    EXPECT_EQ(fields.Number(), 1);
}

TEST_F(TestEncodedFields, TestAddAsBlob)
{
    EncodedFields fields;
    Blob blob;
    uint8_t blobData[3];
    blob.Set( blobData, 3 );

    blob.SetByte(0, 0xFF);
    blob.SetByte(1, 0xEE);
    blob.SetByte(2, 0xDD);
    fields.AddBlob(blob.Clear(), 3);

    Blob* blobOut = fields.Pack();
    EXPECT_EQ(blobOut->Byte(0), 0xFF);
    EXPECT_EQ(blobOut->Byte(1), 0xEE);
    EXPECT_EQ(blobOut->Byte(2), 0xDD);

    // Set number of fields manually
    fields.SetNumber(1);
    EXPECT_EQ(fields.Number(), 1);
}

TEST_F(TestEncodedFields, TestAddVariableLength)
{
    EncodedFields fields;
    uint8_t data[5];
    data[0] = 0xAA;
    data[1] = 0xBB;
    data[2] = 0xCC;
    data[3] = 0xDD;
    data[4] = 0xEE;
    // Add with count prefix
    fields.Add(255, data, 5, true);
    // Add without count prefix
    fields.Add(0, data, 3, false);

    Blob* blobOut = fields.Pack();
    EXPECT_EQ(blobOut->Count(), 11);
    EXPECT_EQ(blobOut->Byte(0), 255);
    EXPECT_EQ(blobOut->Byte(1), 5);
    EXPECT_EQ(blobOut->Byte(2), 0xAA);
    EXPECT_EQ(blobOut->Byte(3), 0xBB);
    EXPECT_EQ(blobOut->Byte(4), 0xCC);
    EXPECT_EQ(blobOut->Byte(5), 0xDD);
    EXPECT_EQ(blobOut->Byte(6), 0xEE);

    EXPECT_EQ(blobOut->Byte(7), 0);
    EXPECT_EQ(blobOut->Byte(8), 0xAA);
    EXPECT_EQ(blobOut->Byte(9), 0xBB);
    EXPECT_EQ(blobOut->Byte(10), 0xCC);

    EXPECT_EQ(fields.Number(), 2);
}
