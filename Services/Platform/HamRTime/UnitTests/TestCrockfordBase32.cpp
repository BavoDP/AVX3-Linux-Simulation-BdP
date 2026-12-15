#include "gtest/gtest.h"
#include "HamRTime/Utilities/CrockfordBase32.h"

using namespace HamJet::RTE::Utilities;

// All test values verified against an online reference implemetation:
// https://cryptii.com/pipes/crockford-base32
// Note that this tool does not create the checksum, but fortunately this is easy to manually verify.

class TestCrockfordBase32 : public testing::Test
{};

TEST_F( TestCrockfordBase32, TestEncode0 )
{
    CrockfordBase32::Buffer buffer = "";
    CrockfordBase32::Encode( 0u, buffer );
    ASSERT_STREQ( "00000000", buffer );
}

TEST_F( TestCrockfordBase32, TestEncode )
{
    CrockfordBase32::Buffer buffer = "";
    CrockfordBase32::Encode( 1234567890u, buffer );
    ASSERT_STREQ( "96B05MGV", buffer );
}

TEST_F( TestCrockfordBase32, TestEncodeMax )
{
    CrockfordBase32::Buffer buffer = "";
    CrockfordBase32::Encode( UINT32_MAX, buffer );
    ASSERT_STREQ( "ZZZZZZR6", buffer );
}

TEST_F( TestCrockfordBase32, TestDecode0 )
{
    uint32_t result = UINT32_MAX;
    bool success = CrockfordBase32::Decode( "00000000", result );
    EXPECT_TRUE( success );
    ASSERT_EQ( 0u, result );
}

TEST_F( TestCrockfordBase32, TestDecode )
{
    uint32_t result = UINT32_MAX;
    bool success = CrockfordBase32::Decode( "96B05MGV", result );
    EXPECT_TRUE( success );
    ASSERT_EQ( 1234567890u, result );
}

TEST_F( TestCrockfordBase32, TestDecodeMax )
{
    uint32_t result = UINT32_MAX;
    bool success = CrockfordBase32::Decode( "ZZZZZZR6", result );
    EXPECT_TRUE( success );
    ASSERT_EQ( UINT32_MAX, result );
}

TEST_F( TestCrockfordBase32, TestDecodeCaseInsensitive )
{
    uint32_t result = UINT32_MAX;
    bool success = CrockfordBase32::Decode( "96b05mgv", result );
    EXPECT_TRUE( success );
    ASSERT_EQ( 1234567890u, result );
}

TEST_F( TestCrockfordBase32, TestDecodeSubstitutions )
{
    // 1=>i
    {
        uint32_t result = UINT32_MAX;
        bool success = CrockfordBase32::Decode( "Jp0Cs4iW", result );
        EXPECT_TRUE( success );
        ASSERT_EQ( 2508246160u, result );
    }
    // 1=>l
    {
        uint32_t result = UINT32_MAX;
        bool success = CrockfordBase32::Decode( "Jp0Cs4lW", result );
        EXPECT_TRUE( success );
        ASSERT_EQ( 2508246160u, result );
    }
    // 0=>o
    {
        uint32_t result = UINT32_MAX;
        bool success = CrockfordBase32::Decode( "JpoCs41W", result );
        EXPECT_TRUE( success );
        ASSERT_EQ( 2508246160u, result );
    }
}

TEST_F( TestCrockfordBase32, TestDecodeRealExample )
{
    uint32_t result = UINT32_MAX;
    bool success = CrockfordBase32::Decode( "P85MJB83", result );
    EXPECT_TRUE( success );
    ASSERT_EQ( 0xB20B492D, result );
}

TEST_F( TestCrockfordBase32, TestDecodeInvalid)
{
    uint32_t result = UINT32_MAX;
    bool success = CrockfordBase32::Decode( "P85MUB83", result );
    EXPECT_FALSE( success );
    ASSERT_EQ( 0u, result );
}
