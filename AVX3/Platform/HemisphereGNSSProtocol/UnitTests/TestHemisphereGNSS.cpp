///
/// Test the HemisphereGNSS Protocol class.
///
/// @file   TestHemisphereGNSS.cpp
/// @date   12/10/17
///

// Includes
#include "gtest/gtest.h"


#include "HemisphereGNSSProtocol/Protocol.h"
#include "BaseProtocol/HemisphereGNSSCodec.h"

using namespace HamJet::Protocols::HemisphereGNSSProtocol;
using namespace HamJet::Protocols::BaseProtocol;

class TestNMEA0183 : public testing::Test
{};

TEST_F( TestNMEA0183, TestBINOne )
{
    // Data obtained from a dump of messages from a V104
    const uint8_t bin1Length = 64;
    //                             $      B     I     N    01      
    uint8_t bin1[bin1Length] = { 0x24, 0x42, 0x49, 0x4e, 0x01, 0x00, 0x34, 0x00, 0x00,
        0x09, 0xb1, 0x07, 0x5c, 0x33, 0x33, 0x33, 0xd7,
        0x22, 0x19, 0x41, 0xe2, 0xc9, 0x66, 0x2e, 0x47,
        0xc5, 0x45, 0xc0, 0x25, 0x10, 0x7a, 0x76, 0x6f,
        0x92, 0x65, 0x40, 0xe1, 0x90, 0xe4, 0x41, 0x78,
        0x89, 0x98, 0x3c, 0x0f, 0xb2, 0x02, 0x3c, 0x7d,
        0xdd, 0xe3, 0x3b, 0x55, 0x32, 0x5f, 0x3f, 0x02,
        0x00, 0x00, 0x00, 0x2d, 0x13, 0x0d, 0x0a };

    HemisphereGNSSCodec codec;
    for ( uint32_t i = 0; i < bin1Length; i++ )
    {
        codec.DecodeByte( bin1[i] );
    }
    ASSERT_TRUE( codec.HasFrame() );

    HemisphereGNSSFrame frame;
    ASSERT_TRUE( codec.FetchFrame( frame ) );
    ASSERT_EQ( Message::ID( frame ),  MessageID::GNSSPosition );
    GNSSPosition position;
    ASSERT_TRUE( position.Decode( frame ) );
    // The coordinates should be from on the roof by the pool, with the receiver just blowing in the wind a little
    double poolLatitude = -43.541234779538868;
    double poolLongitude = 172.57610629883234;
    float windVNorth = 0.018620238f;
    float windVEast = 0.0079770228f;

    ASSERT_EQ( poolLatitude, position.Latitude );
    ASSERT_EQ( poolLongitude, position.Longitude );
    ASSERT_FLOAT_EQ( windVNorth, position.VNorth );
    ASSERT_FLOAT_EQ( windVEast, position.VEast );
    ASSERT_EQ( (uint8_t)0, position.AgeOfDiff );
    ASSERT_EQ( (uint8_t)9, position.NumOfSats );
    ASSERT_TRUE( NavigationMode::Fix3DNoDiff == position.NavMode );
    ASSERT_TRUE( 0 == position.ExtendedAgeOfDiff );

    GPSDOPs dop;
    ASSERT_FALSE( dop.Decode( frame ) );
}

TEST_F( TestNMEA0183, TestBINTwo )
{
    // Data obtained from a dump of messages from a V104
    const uint8_t bin2Length = 28;
    //                              $     B     I     N    02      
    uint8_t bin2[bin2Length] = { 0x24, 0x42, 0x49, 0x4e, 0x02, 0x00, 0x10, 0x00, 0x01,
        0x2e, 0x82, 0xc0, 0x01, 0x2e, 0x82, 0xc0, 0x12,
        0x00, 0x09, 0x00, 0x0d, 0x00, 0xe3, 0x49, 0x36,
        0x04, 0x0d, 0x0a };

    HemisphereGNSSCodec codec;
    for ( uint32_t i = 0; i < bin2Length; i++ )
    {
        codec.DecodeByte( bin2[i] );
    }
    ASSERT_TRUE( codec.HasFrame() );

    HemisphereGNSSFrame frame;
    ASSERT_TRUE( codec.FetchFrame( frame ) );
    ASSERT_EQ( Message::ID( frame ),  MessageID::GPSDOPs );

    GPSDOPs dop;
    ASSERT_TRUE( dop.Decode( frame ) );
    ASSERT_TRUE( 9 == dop.HDOPTimesTen );

    GNSSPosition position;
    ASSERT_FALSE( position.Decode( frame ) );
}

TEST_F( TestNMEA0183, TestNotBIN )
{
    // Data obtained from a dump of messages from a V104, with "BIN" changed to "BAN"
    const uint8_t banLength = 28;
    //                            $     B     A     N    02      
    uint8_t ban[banLength] = { 0x24, 0x42, 0x41, 0x4e, 0x02, 0x00, 0x10, 0x00, 0x01,
        0x2e, 0x82, 0xc0, 0x01, 0x2e, 0x82, 0xc0, 0x12,
        0x00, 0x09, 0x00, 0x0d, 0x00, 0xe3, 0x49, 0x36,
        0x04, 0x0d, 0x0a };

    HemisphereGNSSCodec codec;
    for ( uint32_t i = 0; i < banLength; i++ )
    {
        codec.DecodeByte( ban[i] );
    }
    ASSERT_FALSE( codec.HasFrame() );
    HemisphereGNSSFrame frame;
    ASSERT_FALSE( codec.FetchFrame( frame ) );
    ASSERT_EQ( Message::ID( frame ),  MessageID::Unknown );

    GPSDOPs dop;
    ASSERT_FALSE( dop.Decode( frame ) );

    GNSSPosition position;
    ASSERT_FALSE( position.Decode( frame ) );
}

TEST_F( TestNMEA0183, TestIncomplete )
{
    // Data obtained from a dump of messages from a V104
    const uint8_t bin2Length = 28;
    //                              $     B     I     N    02      
    uint8_t bin2[bin2Length] = { 0x24, 0x42, 0x49, 0x4e, 0x02, 0x00, 0x10, 0x00, 0x01,
        0x2e, 0x82, 0xc0, 0x01, 0x2e, 0x82, 0xc0, 0x12,
        0x00, 0x09, 0x00, 0x0d, 0x00, 0xe3, 0x49, 0x36,
        0x04, 0x0d, 0x0a };

    // Run the test against a bunch of lengths and see that the output is correct
    const uint8_t lessThanSpecifier = 3;
    const uint8_t exactlySpecifier = 4;
    const uint8_t lessThanDataLength = 7;
    const uint8_t exactlyDataLength = 8;
    const uint8_t lessThanTotalLength = 27;
    const uint8_t tooMuch = 29;

    HemisphereGNSSCodec codec;
    for ( uint32_t i = 0; i < bin2Length; i++ )
    {
        codec.DecodeByte( bin2[i] );
        if ( i < ( bin2Length - 1 ) )
        {
            ASSERT_FALSE( codec.HasFrame() );
        }
    }

    ASSERT_TRUE( codec.HasFrame() );

    codec.DecodeByte( 0xFF );

    ASSERT_FALSE( codec.HasFrame() );
}
