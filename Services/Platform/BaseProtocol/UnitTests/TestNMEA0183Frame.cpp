///
/// Test the NMEA0183Frame class.
///
/// @file   TestNMEA0183Frame.cpp
/// @date   05/08/19
///

// Includes
#include <gtest/gtest.h>

#include "BaseProtocol/NMEA0183Frame.h"
#include "BaseProtocol/NMEA0183Codec.h"

using namespace HamJet::Protocols::BaseProtocol;

class TestNMEA0183Frame : public testing::Test
{
};

TEST_F(TestNMEA0183Frame, TestSetAndGetFields)
{
    // WHEN 1: A frame is created. Talker, ID and fields are set.
    // THEN 1: Get Talker, ID and fields from frame. They are the same as what we set.
    static constexpr uint8_t talkerLength = 4;
    static constexpr uint8_t idLength = 3;

    NMEA0183Frame frame;
    char talker[] =  "PCWF";
    char id[] = "CID";
    char data[] = {'1', '2', '3'};
    frame.SetTalker( ( uint8_t * )talker, talkerLength );
    frame.SetID( ( uint8_t * )id, idLength );
    frame.SetNextField( ( uint8_t * )&data[0], 1 );
    frame.SetNextField( ( uint8_t * )&data[1], 1 );
    frame.SetNextField( ( uint8_t * )&data[2], 1 );

    frame.Rewind();

    EXPECT_TRUE( memcmp( frame.Talker(), ( uint8_t * )&talker, sizeof( uint8_t ) ) * talkerLength == 0 );
    EXPECT_TRUE( memcmp( frame.ID(), ( uint8_t * )&id, sizeof( uint8_t ) ) * idLength == 0 );
    EXPECT_TRUE( memcmp( frame.GetNextField(), ( uint8_t * )&data[0], sizeof( uint8_t ) ) == 0 );
    EXPECT_TRUE( memcmp( frame.GetNextField(), ( uint8_t * )&data[1], sizeof( uint8_t ) ) == 0 );
    EXPECT_TRUE( memcmp( frame.GetNextField(), ( uint8_t * )&data[2], sizeof( uint8_t ) ) == 0 );
    EXPECT_EQ( frame.GetNextField(), nullptr );
}

TEST_F( TestNMEA0183Frame, TestSetFieldsFull )
{
    // WHEN 1: A frame is created. Data is set but it exceeds the data length limit.
    // THEN 1: Get field returns nullptr as all fields are cleared.

    NMEA0183Frame frame;
    static constexpr uint8_t tooBigDataLength = NMEA0183Frame::MaximumDataLength + 1;
    char dataTooBig[ tooBigDataLength + 1 ] = {'1'};

    frame.SetNextField( ( uint8_t * )&dataTooBig[1], tooBigDataLength );
    frame.Rewind();
    EXPECT_EQ( frame.GetNextField(), nullptr );
}

TEST_F( TestNMEA0183Frame, TestNullFields )
{
    // WHEN 1: A frame is created. Data is set with mixture of non-null and null fields
    // THEN 1: Data getting from the fields are the same as what we set.

    NMEA0183Frame frame;
    char nullData = '\0';
    char normalData = '1';

    frame.SetNextField( ( uint8_t * )&nullData, 0 );
    frame.SetNextField( ( uint8_t * )&nullData, 0 );
    frame.SetNextField( ( uint8_t * )&normalData, 1 );
    frame.SetNextField( ( uint8_t * )&nullData, 0 );
    frame.Rewind();

    EXPECT_TRUE( memcmp( frame.GetNextField(), ( uint8_t * )&nullData, sizeof( uint8_t ) ) == 0 );
    EXPECT_TRUE( memcmp( frame.GetNextField(), ( uint8_t * )&nullData, sizeof( uint8_t ) ) == 0 );
    EXPECT_TRUE( memcmp( frame.GetNextField(), ( uint8_t * )&normalData, sizeof( uint8_t ) ) == 0 );
    EXPECT_TRUE( memcmp( frame.GetNextField(), ( uint8_t * )&nullData, sizeof( uint8_t ) ) == 0 );
    EXPECT_EQ( frame.GetNextField(), nullptr );
}