/// Test the Intel Hex Decoder.
///
///

// Includes

#include "gtest/gtest.h"
#include "HamRTime/Utilities/IntelHexDecoder.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::RTE::Utilities;

class TestIntelHexDecoder : public testing::Test
{

protected:
    bool CheckDataBytes( const uint8_t* pdecodedData, const uint8_t* pexpectedData, uint_fast8_t count )
    {
        bool match = true;
        for ( uint_fast8_t i = 0; match && ( i < count ); i++ )
        {
            match &= ( pdecodedData[i] == pexpectedData[i] );
        }

        return match;
    }

};

TEST_F( TestIntelHexDecoder, TestDecodeCorrectData )
{
    {
        IntelHexDecoder decoder;
        const char* dataRecord = ":10800000000158001FD0778A5CDE0208008000085B\n";
        uint8_t expectedData[] = { 0x00, 0x01, 0x58, 0x00, 0x1F, 0xD0, 0x77, 0x8A, 0x5C, 0xDE, 0x02, 0x08, 0x00, 0x80, 0x00, 0x08 };
        ASSERT_TRUE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
        EXPECT_EQ( decoder.DecodedData.ByteCount, 0x10 );
        EXPECT_EQ( decoder.DecodedData.Address, 0x8000 );
        EXPECT_EQ( decoder.DecodedData.RecordType, IntelHexDecoder::StandardRecordType::Data );
        EXPECT_TRUE( CheckDataBytes( decoder.DecodedData.Data, expectedData, decoder.DecodedData.ByteCount ) );
    }

    {
        IntelHexDecoder decoder;
        const char* dataRecord = ":020000040800F2\n";
        uint8_t expectedData[] = { 0x08, 0x00 };
        ASSERT_TRUE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
        EXPECT_EQ( decoder.DecodedData.ByteCount, 0x02 );
        EXPECT_EQ( decoder.DecodedData.Address, 0x0000 );
        EXPECT_EQ( decoder.DecodedData.RecordType, IntelHexDecoder::StandardRecordType::ExtenedLinearAddress );
        EXPECT_TRUE( CheckDataBytes( decoder.DecodedData.Data, expectedData, decoder.DecodedData.ByteCount ) );
    }

    {
        IntelHexDecoder decoder;
        const char* dataRecord = ":04000005080084A7C4\r\n";
        uint8_t expectedData[] = { 0x08, 0x00, 0x84, 0xA7 };
        ASSERT_TRUE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
        EXPECT_EQ( decoder.DecodedData.ByteCount, 0x04 );
        EXPECT_EQ( decoder.DecodedData.Address, 0x0000 );
        EXPECT_EQ( decoder.DecodedData.RecordType, IntelHexDecoder::StandardRecordType::StartLinearAddress );
        EXPECT_TRUE( CheckDataBytes( decoder.DecodedData.Data, expectedData, decoder.DecodedData.ByteCount ) );
    }

    {
        IntelHexDecoder decoder;
        const char* dataRecord = ":00000001FF\r\n";
        ASSERT_TRUE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
        EXPECT_EQ( decoder.DecodedData.ByteCount, 0x00 );
        EXPECT_EQ( decoder.DecodedData.Address, 0x0000 );
        EXPECT_EQ( decoder.DecodedData.RecordType, IntelHexDecoder::StandardRecordType::EndOfFile );
    }

    {
        IntelHexDecoder decoder;
        const char* dataRecord = ":020000021200EA\n";
        uint8_t expectedData[] = { 0x12, 0x00 };
        ASSERT_TRUE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
        EXPECT_EQ( decoder.DecodedData.ByteCount, 0x02 );
        EXPECT_EQ( decoder.DecodedData.Address, 0x0000 );
        EXPECT_EQ( decoder.DecodedData.RecordType, IntelHexDecoder::StandardRecordType::ExtendedSegmentAddress );
        EXPECT_TRUE( CheckDataBytes( decoder.DecodedData.Data, expectedData, decoder.DecodedData.ByteCount ) );
    }

    {
        IntelHexDecoder decoder;
        const char* dataRecord = ":0400000300003800C1\r\n";
        ASSERT_TRUE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
        EXPECT_EQ( decoder.DecodedData.ByteCount, 0x04 );
        EXPECT_EQ( decoder.DecodedData.Address, 0x0000 );
        EXPECT_EQ( decoder.DecodedData.RecordType, IntelHexDecoder::StandardRecordType::StartSegmentAddress );
    }

    {
        // Wrong checksum.
        // NOTE: currently checksum is not parsed and verified
        IntelHexDecoder decoder;
        const char* dataRecord = ":0400000300003800FF\r\n";
        ASSERT_TRUE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
        EXPECT_EQ( decoder.DecodedData.ByteCount, 0x04 );
        EXPECT_EQ( decoder.DecodedData.Address, 0x0000 );
        EXPECT_EQ( decoder.DecodedData.RecordType, IntelHexDecoder::StandardRecordType::StartSegmentAddress );
    }
}

TEST_F( TestIntelHexDecoder, TestDecodeWrongData )
{
    {
        // Wrong Start Code
        IntelHexDecoder decoder;
        const char* dataRecord = "!10800000000158001FD0778A5CDE0208008000085B\r\n";
        ASSERT_FALSE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
    }

    {
        // Data Bytes > MaximumSupportedDataBytes
        IntelHexDecoder decoder;
        const char* dataRecord = ":11800000000158001FD0778A5CDE020800800000085B\n";
        ASSERT_FALSE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
    }

    {
        // Number of bytes in Data does not match Data Bytes
        IntelHexDecoder decoder;
        const char* dataRecord = ":10800000000158001FD0778A5CDE020800800008FF5B\n";
        ASSERT_FALSE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
    }

    {
        // Invalid Record Type
        IntelHexDecoder decoder;
        const char* dataRecord = ":10800006000158001FD0778A5CDE0208008000085B\n";
        ASSERT_FALSE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
    }

    {
        // Invalid Hex number
        IntelHexDecoder decoder;
        const char* dataRecord = ":02000004080XF2\n";
        ASSERT_FALSE( decoder.DecodeLine( dataRecord, StringHelper::Length( dataRecord ) ) );
    }
}