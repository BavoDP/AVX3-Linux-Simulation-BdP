///
/// Test the NMEA0183 class.
///
/// @file   TestNMEA0183.cpp
/// @date   12/10/17
///

// Includes
#include "gtest/gtest.h"
#include "HJTypes/Types.h"
#include "NMEA0183Protocol/Protocol.h"
#include "BaseProtocol/NMEA0183Codec.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Math/Arithmetic.h"

using namespace HamJet::Protocols;
using namespace HamJet::Protocols::NMEA0183Protocol;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Data;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Types::NMEA0183Types;

class TestNMEA0183 : public testing::Test
{

protected:

    const uint8_t _PresetValue = 0xFF;

    template < class sentenceT >
    void CheckDecodeEncode( sentenceT* pexpectedSentence, uint8_t* psentenceData, uint8_t dataLength, TalkerID expectedTalker )
    {
        NMEA0183Codec codec;
        NMEA0183Frame frame;
        for ( uint32_t i = 0; i < dataLength; i++ )
        {
            codec.DecodeByte( psentenceData[i] );
        }

        ASSERT_TRUE( codec.HasFrame() );
        ASSERT_TRUE( codec.FetchFrame( frame ) );

        // Decode
        sentenceT sentence;
        // Using sizeof on sentence struct isn't going to give us the sum of member sizes (struct byte alignment).
        // In order to use memcmp on sizeof, we pre-set the area to 0xFF.
        memset( &sentence, _PresetValue, sizeof( sentenceT ) );
        ASSERT_TRUE( sentence.Decode( frame ) );

        ASSERT_EQ( memcmp( pexpectedSentence, &sentence, sizeof( sentenceT ) ), 0 );

        // Encode
        char encodedSentence[NMEA0183Frame::MaximumLength];
        int32_t size = sentence.PackIntoBytes( expectedTalker, ( uint8_t* )encodedSentence, NMEA0183Frame::MaximumLength );
        ASSERT_EQ( memcmp( psentenceData, encodedSentence, size ), 0 );
    }

};

TEST_F( TestNMEA0183, TestRecommendedMinimumSpecificGNSSDataDecodeEncode )
{
    // Talker = GP
    // Time = 16:12:48, Status = valid
    // Latitude = 28 degrees, 58.257 minutes, Latitude location = North
    // Longitude = 88 degrees, 6.183 minutes, Longitude location = West
    // Speed Over Ground = 0.1 knots, Course Over Ground = 0.0 degrees
    RecommendedMinimumSpecificGNSSData expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( RecommendedMinimumSpecificGNSSData ) );
    expectedSentence.UTCTime = { 16, 12, 48, Utilities::Convert::FloatTo<NMEA0183Types::CentiSeconds>( 0.0f ) };
    expectedSentence.Status = ValidState::True;
    expectedSentence.Latitude = Utilities::Convert::DoubleTo<NMEA0183Types::AngleDegreesLong>( 28.97095 );
    expectedSentence.LatitudeNS = NMEA0183Types::CardinalDirection::North;
    expectedSentence.Longitude = Utilities::Convert::DoubleTo<NMEA0183Types::AngleDegreesLong>( 88.10305 );
    expectedSentence.LongitudeEW = NMEA0183Types::CardinalDirection::West;
    expectedSentence.SpeedOverGround = Utilities::Convert::FloatTo<NMEA0183Types::SpeedKnots>( 0.1f );
    expectedSentence.CourseOverGround = Utilities::Convert::FloatTo<NMEA0183Types::AngleDegreesLong>( 0.0f );

    TalkerID expectedTalker = TalkerID::GPS;
    const uint32_t dataLength = 53;
    // This $GPRMC NMEA sentence is used when interfacing to the vShip vessel simulator.Currently vShip incorrectly formats the
    // following fields :
    //   (a) "UTC time" is formatted as "012345" omitting the decimal place and milliseconds values(ie. "012345.00").This converter
    //      should be removed when an update from vShip is rolled out to the regional offices.
    //   (b) The "Date", "Magnetic Variation" fields are all blank.
    //   (c) There is a comma separator missing for the "Magnetic Variation EW" field.
    // To test this sentence we need to adhere to the vShip format for the sentence. These workarounds should be reverted
    // when vShip can be updated and rolled out to the regional offices.-- >
    uint8_t sentenceData[dataLength + 1] = "$GPRMC,161248,A,2858.257,N,08806.183,W,0.1,0.0,,*21\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestRateOfTurnDecodeEncode )
{
    // Talker = GP
    // Rate of turn = -9.9 degrees/minutes (to port), Status = valid
    RateOfTurn expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( RateOfTurn ) );
    expectedSentence.RateOfTurnDegreesPerMinute = Utilities::Convert::FloatTo<NMEA0183Types::AngleDegreesBipolarSuperHighLongish>( -9.9f );
    expectedSentence.Status = ValidState::True;

    TalkerID expectedTalker = TalkerID::GPS;
    const uint32_t dataLength = 18;
    uint8_t sentenceData[dataLength + 1] = "$GPROT,-9.9,A*1C\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestGPROT )
{
    // Data obtained from a dump of messages from a V104
    const uint32_t gprotLength = 17;
    uint8_t gprotData[gprotLength + 1] = "$GPROT,0.0,A*31\r\n";

    NMEA0183Codec codec;
    for ( uint32_t i = 0; i < gprotLength; i++ )
    {
        codec.DecodeByte( gprotData[i] );
    }

    ASSERT_TRUE( codec.HasFrame() );
    NMEA0183Frame frame;
    ASSERT_TRUE( codec.FetchFrame(frame) );
    ASSERT_FALSE( codec.HasFrame() );
    ASSERT_TRUE( Sentence::Talker(frame) == TalkerID::GPS );
    ASSERT_TRUE( Sentence::ID(frame) == SentenceID::RateOfTurn );

    RateOfTurn rot;
    ASSERT_TRUE( rot.Decode(frame) );
    ASSERT_EQ( rot.RateOfTurnDegreesPerMinute, 0.0f );

    HemisphereReceiverInformation incorrectType1;
    ASSERT_FALSE( incorrectType1.Decode(frame) );

    HemisphereProprietary incorrectType2;
    ASSERT_FALSE( incorrectType2.Decode(frame) );
}


TEST_F( TestNMEA0183, TestPSATHPR )
{
    // Data obtained from a dump of messages from a V104
    const uint32_t hprLength = 43;
    uint8_t hprData[hprLength + 1] = "$PSAT,HPR,182332.00,143.55,-2.05,2.3,N*36\r\n";

    NMEA0183Codec codec;
    for (uint32_t i = 0; i < hprLength; i++)
    {
        codec.DecodeByte( hprData[i] );
    }

    ASSERT_TRUE( codec.HasFrame() );
    NMEA0183Frame frame;
    ASSERT_TRUE( codec.FetchFrame(frame) );
    ASSERT_FALSE( codec.HasFrame() );
    ASSERT_TRUE( Sentence::Talker(frame) == TalkerID::Proprietary );
    ASSERT_TRUE( Sentence::ID(frame) == SentenceID::HemisphereProprietary );

    HemisphereProprietary hpr;
    ASSERT_TRUE( hpr.Decode(frame) );
    ASSERT_EQ( hpr.Mode, HeadingMode::GPS );
    ASSERT_EQ( Convert::ToFloat(hpr.Heading), 143.55f );

    RateOfTurn incorrectType1;
    ASSERT_EQ( false, incorrectType1.Decode(frame) );

    HemisphereReceiverInformation incorrectType2;
    ASSERT_EQ( false, incorrectType2.Decode(frame) );

    // Data obtained from a dump of messages from a V104, modified for Gyro Mode
    uint8_t hprData2[hprLength + 1] = "$PSAT,HPR,182332.00,143.55,-2.05,2.3,G*3F\r\n";
    for ( uint32_t i = 0; i < hprLength; i++ )
    {
        codec.DecodeByte( hprData2[i] );
    }

    ASSERT_TRUE( codec.HasFrame() );
    ASSERT_TRUE( codec.FetchFrame(frame) );
    ASSERT_FALSE( codec.HasFrame() );
    ASSERT_TRUE( Sentence::Talker(frame) == TalkerID::Proprietary );
    ASSERT_TRUE( Sentence::ID(frame) == SentenceID::HemisphereProprietary );

    HemisphereProprietary hpr2;
    ASSERT_TRUE( hpr2.Decode(frame) );
    ASSERT_EQ( hpr2.Mode, HeadingMode::Gyro );
    ASSERT_EQ( Convert::ToFloat( hpr.Heading ), 143.55f );

    // Data obtained from a dump of messages from a V104, modified for Unknown Mode
    uint8_t hprData3[hprLength + 1] = "$PSAT,HPR,182332.00,143.55,-2.05,2.3,\0*78\r\n";
    for ( uint32_t i = 0; i < hprLength; i++ )
    {
        codec.DecodeByte( hprData3[i] );
    }

    ASSERT_TRUE( codec.HasFrame() );
    ASSERT_TRUE( codec.FetchFrame(frame) );
    ASSERT_FALSE( codec.HasFrame() );
    ASSERT_TRUE( Sentence::Talker(frame) == TalkerID::Proprietary );
    ASSERT_TRUE( Sentence::ID(frame) == SentenceID::HemisphereProprietary );
    HemisphereProprietary hpr3;
    ASSERT_TRUE( hpr3.Decode(frame) );
    ASSERT_EQ( hpr3.Mode, HeadingMode::Unknown );
    ASSERT_EQ( Convert::ToFloat( hpr.Heading ), 143.55f );

    // Data obtained from a dump of messages from a V104, modified for Invalid Mode
    uint8_t hprData4[hprLength + 1] = "$PSAT,HPR,182332.00,143.55,-2.05,2.3,Z*22\r\n";
    for ( uint32_t i = 0; i < hprLength; i++ )
    {
        codec.DecodeByte( hprData4[i] );
    }

    ASSERT_TRUE( codec.HasFrame() );
    ASSERT_TRUE( codec.FetchFrame(frame) );
    ASSERT_FALSE( codec.HasFrame() );
    ASSERT_TRUE( Sentence::Talker(frame) == TalkerID::Proprietary );
    ASSERT_TRUE( Sentence::ID(frame) == SentenceID::HemisphereProprietary );

    HemisphereProprietary hpr4;
    ASSERT_FALSE( hpr4.Decode(frame) );
    ASSERT_EQ( Convert::ToFloat( hpr.Heading ), 143.55f );

    // Data obtained from a dump of messages from a V104, modified for Invalid Format Mode
    const uint8_t hrpLength5 = 44;
    uint8_t hprData5[hrpLength5 + 1] = "$PSAT,HPR,182332.00,143.55,-2.05,2.3,NG*71\r\n";
    for ( uint32_t i = 0; i < hrpLength5; i++ )
    {
        codec.DecodeByte( hprData5[i] );
    }

    ASSERT_TRUE( codec.HasFrame() );
    ASSERT_TRUE( codec.FetchFrame(frame) );
    ASSERT_FALSE( codec.HasFrame() );
    ASSERT_TRUE( Sentence::Talker(frame) == TalkerID::Proprietary );
    ASSERT_TRUE( Sentence::ID(frame) == SentenceID::HemisphereProprietary );

    HemisphereProprietary hpr5;
    ASSERT_FALSE( hpr5.Decode(frame) );
    ASSERT_EQ( hpr5.Mode, HeadingMode::Invalid );
    ASSERT_EQ( Convert::ToFloat( hpr.Heading ), 143.55f );

}

TEST_F( TestNMEA0183, TestHemisphereReceiverInformationDecodeEncode )
{
    // Decode the following sentence data
    // Talker = >
    // Serial number = 452204
    // Fleet number = 1
    // Hardware version = 7
    // Production date = 02/12/2009
    // Subscription begin date = 01/01/1900
    // Subscription expiration date = 01/01/3007
    // Software version = 1.12345Pa
    // DSP version = 46
    //
    // Encode the sentence back into bytes. Got back the same data

    HemisphereReceiverInformation expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( HemisphereReceiverInformation ) );
    expectedSentence.SerialNumber = NMEA0183Types::GUID28( 452204 );
    expectedSentence.FleetNumber = NMEA0183Types::ValidatedUInt8( 1 );
    expectedSentence.HardwareVersion = NMEA0183Types::ValidatedUInt8( 7 );
    expectedSentence.ProductionDate = { 2, 12, 2009 };
    expectedSentence.SubscriptionBeginDate = { 1, 1, 1900 };
    expectedSentence.SubscriptionEndDate = { 1, 1, 3007 };
    StringHelper::Format( expectedSentence.SoftwareVersion, 10, "%s", "1.12345Pa" );
    expectedSentence.DSPVersion = NMEA0183Types::ValidatedUInt8( 46 );

    TalkerID expectedTalker = TalkerID::ReceiverResponse;
    const uint32_t dataLength = 64;
    uint8_t sentenceData[dataLength + 1] = "$>JI,452204,1,7,02122009,01/01/1900,01/01/3007,1.12345Pa,46*25\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestIncompleteSentence )
{
    NMEA0183Codec codec;
    ASSERT_FALSE( codec.HasFrame() );
    const uint32_t emptyLength = 3;
    uint8_t empty[emptyLength + 1] = "$\r\n";
    for ( uint32_t i = 0; i < emptyLength; i++ )
    {
        codec.DecodeByte( empty[i] );
    }

    ASSERT_TRUE( codec.HasFrame() );
    NMEA0183Frame emptyFrame;
    codec.FetchFrame( emptyFrame );
    ASSERT_TRUE( Sentence::Talker(emptyFrame) == TalkerID::Unknown );
    ASSERT_TRUE( Sentence::ID(emptyFrame) == SentenceID::Unknown );
    // Data obtained from a dump of messages from a V104, with the length shortened
    const uint32_t hprLength = 33;
    uint8_t hprData[hprLength + 1] = "$PSAT,HPR,182332.00,143.55,-2.05,";
    for ( uint32_t i = 0; i < hprLength; i++ )
    {
        codec.DecodeByte( hprData[i] );
    }
    ASSERT_FALSE( codec.HasFrame() );
    NMEA0183Frame frame;
    ASSERT_FALSE( codec.FetchFrame(frame) );
    ASSERT_TRUE( Sentence::ID(frame) == SentenceID::Unknown );
    HemisphereProprietary hpr;
    hpr.Mode = HeadingMode::Invalid;
    hpr.Heading = Utilities::Convert::FloatTo<NMEA0183Types::AngleDegreesBipolarHighLongish>( 0.0f );
    ASSERT_EQ( false, hpr.Decode(frame) );
    ASSERT_EQ( hpr.Mode, HeadingMode::Invalid );
    ASSERT_EQ( hpr.Heading, 0.0f );
}
//
TEST_F( TestNMEA0183, TestInvalidSentence )
{
    // Data obtained from a dump of messages from a V104, with the rate of turn changed so the checksum doesn't match
    const uint32_t gprotLength = 17;
    uint8_t gprotData[gprotLength + 1] = "$GPROT,4.2,A*31\r\n";
    NMEA0183Codec codec;
    for ( uint32_t i = 0; i < gprotLength; i++ )
    {
        codec.DecodeByte( gprotData[i] );
    }
    ASSERT_FALSE( codec.HasFrame() );
    NMEA0183Frame frame;
    ASSERT_FALSE( codec.FetchFrame(frame) );
    ASSERT_TRUE( Sentence::ID(frame) == SentenceID::Unknown );
    RateOfTurn rot( Utilities::Convert::FloatTo<NMEA0183Types::AngleDegreesBipolarSuperHighLongish>( 0.0f ), ValidState::False );
    ASSERT_FALSE( rot.Decode(frame) );
    ASSERT_EQ( rot.RateOfTurnDegreesPerMinute, 0.0f );
}
//
TEST_F( TestNMEA0183, TestUnrecognisedID )
{
    // Data obtained from a dump of messages from a V104, with a valid checksum but unknown frameID
    const uint32_t gprotLength = 17;
    uint8_t gprotData[gprotLength + 1] = "$GPRAT,4.2,A*39\r\n";
    NMEA0183Codec codec;
    for ( uint32_t i = 0; i < gprotLength; i++ )
    {
        codec.DecodeByte( gprotData[i] );
    }
    ASSERT_TRUE( codec.HasFrame() );
    NMEA0183Frame frame;
    ASSERT_TRUE( codec.FetchFrame(frame) );
    ASSERT_FALSE( codec.HasFrame() );
    ASSERT_TRUE( Sentence::Talker(frame) == TalkerID::GPS );
    ASSERT_TRUE( Sentence::ID(frame) == SentenceID::Unknown );
    RateOfTurn rot( Utilities::Convert::FloatTo<NMEA0183Types::AngleDegreesBipolarSuperHighLongish>( 0.0f ), ValidState::False );
    ASSERT_FALSE( rot.Decode(frame) );
    ASSERT_EQ( Convert::ToFloat( rot.RateOfTurnDegreesPerMinute ), 0.0f );

}
//
TEST_F( TestNMEA0183, TestBadChecksum )
{
    // Data obtained from a dump of messages from a V104, with a valid checksum but a ',' instead of a '*'
    const uint32_t gprotLength = 16;
    uint8_t gprotData[gprotLength + 1] = "GPROT,4.2,A,39\r\n";
    NMEA0183Codec codec;
    for ( uint32_t i = 0; i < gprotLength; i++ )
    {
        codec.DecodeByte( gprotData[i] );
    }
    ASSERT_FALSE( codec.HasFrame() );
    NMEA0183Frame frame;
    ASSERT_FALSE( codec.FetchFrame(frame) );
    ASSERT_TRUE( Sentence::Talker(frame) == TalkerID::Unknown );
    ASSERT_TRUE( Sentence::ID(frame) == SentenceID::Unknown );
    RateOfTurn rot( Utilities::Convert::FloatTo<NMEA0183Types::AngleDegreesBipolarSuperHighLongish>(0.0f), ValidState::False );
    ASSERT_FALSE( rot.Decode(frame) );
    ASSERT_EQ( Convert::ToFloat( rot.RateOfTurnDegreesPerMinute ), 0.0f );

    // Same deal but with an unparsable checksum
    uint8_t gprotData2[gprotLength + 1] = "GPROT,4.2,A*3Z\r\n";
    for ( uint32_t i = 0; i < gprotLength; i++ )
    {
        codec.DecodeByte( gprotData2[i] );
    }
    ASSERT_FALSE( codec.HasFrame() );
    NMEA0183Frame frame2;
    ASSERT_FALSE( codec.FetchFrame(frame2) );
    ASSERT_TRUE( Sentence::Talker(frame2) == TalkerID::Unknown );
    ASSERT_TRUE( Sentence::ID(frame2) == SentenceID::Unknown );
    RateOfTurn rot2( Utilities::Convert::FloatTo<NMEA0183Types::AngleDegreesBipolarSuperHighLongish>( 0.0f ), ValidState::False );
    ASSERT_FALSE( rot2.Decode(frame2) );
    ASSERT_EQ( Convert::ToFloat( rot.RateOfTurnDegreesPerMinute ), 0.0f );
}

TEST_F( TestNMEA0183, TestFloatHandling )
{
    // Note: Also tests frame re-use and checksums with hex characters as a side effect.
    // Data obtained from a dump of messages from a V104 with floating point values changed and the checksums corrected
    // Try a negative value
    const uint32_t hprLength = 44;
    uint8_t hprData[hprLength + 1] = "$PSAT,HPR,182332.00,-143.55,-2.05,2.3,N*1B\r\n";
    NMEA0183Codec codec;
    for ( uint32_t i = 0; i < hprLength; i++ )
    {
        codec.DecodeByte( hprData[i] );
    }
    ASSERT_TRUE( codec.HasFrame() );
    NMEA0183Frame frame;
    ASSERT_TRUE( codec.FetchFrame(frame) );
    ASSERT_TRUE( Sentence::Talker(frame) == TalkerID::Proprietary );
    ASSERT_TRUE( Sentence::ID(frame) == SentenceID::HemisphereProprietary );

    HemisphereProprietary hpr;
    ASSERT_TRUE( hpr.Decode(frame) );
    ASSERT_EQ( hpr.Mode, HeadingMode::GPS );
    ASSERT_EQ( Convert::ToFloat( hpr.Heading ), -143.55f );

    // The same data but with an 'A' in the middle of the float we want
    uint8_t hprDataInvalid[hprLength + 1] = "$PSAT,HPR,182332.00,-14A.55,-2.05,2.3,N*69\r\n";
    for ( uint32_t i = 0; i < hprLength; i++ )
    {
        codec.DecodeByte( hprDataInvalid[i] );
    }
    ASSERT_TRUE( codec.HasFrame() );
    NMEA0183Frame frame2;
    ASSERT_TRUE( codec.FetchFrame(frame2) );
    ASSERT_TRUE( Sentence::Talker(frame2) == TalkerID::Proprietary );
    ASSERT_TRUE( Sentence::ID(frame2) == SentenceID::HemisphereProprietary );

    HemisphereProprietary hprInvalid;
    ASSERT_FALSE( hprInvalid.Decode(frame2) );
    ASSERT_EQ( hprInvalid.Mode, HeadingMode::Unknown );
    ASSERT_EQ( hprInvalid.Heading, NMEA0183Types::AngleDegreesBipolarHighLongish::Error );

    // The same deal with the GPROT frame
    const uint32_t gprotLength = 17;
    uint8_t gprotData[gprotLength + 1] = "$GPROT,4.Z,A*5F\r\n";
    for ( uint32_t i = 0; i < gprotLength; i++ )
    {
        codec.DecodeByte( gprotData[i] );
    }
    ASSERT_TRUE( codec.HasFrame() );
    NMEA0183Frame frame3;
    ASSERT_TRUE( codec.FetchFrame(frame3) );
    ASSERT_TRUE( Sentence::Talker(frame3) == TalkerID::GPS );
    ASSERT_TRUE( Sentence::ID(frame3) == SentenceID::RateOfTurn );
    RateOfTurn rot;
    ASSERT_FALSE( rot.Decode(frame3) );
    ASSERT_EQ( rot.RateOfTurnDegreesPerMinute, NMEA0183Types::AngleDegreesBipolarSuperHighLongish::Error );
}

TEST_F( TestNMEA0183, TestAlarmDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // Time = 01:23:45.23, Code = 023 Active = true, Acknowledged = false, Description = "Backup Control Activated"
    // JetID = 4
    //
    // Encode the sentence back into bytes. Got back the same data.

    Alarm expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( Alarm ) );
    expectedSentence.UTCTime = { 1, 23, 45, Utilities::Convert::FloatTo<NMEA0183Types::CentiSeconds>( 0.23f ) };
    expectedSentence.Code = ( NMEA0183Types::NotificationID )( 23 );
    expectedSentence.Active = ValidState::True;
    expectedSentence.Acknowledged = ValidState::False;
    StringHelper::Copy( expectedSentence.Description, 25, "Backup Control Activated" );

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 56;
    uint8_t sentenceData[dataLength + 1] = "$PCWFALR,012345.23,023,A,V,Backup Control Activated*4D\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestRevolutionsPerMinuteDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // Source = Jet Shaft, RPM = -1234, Reverse = 100%, Valid = true
    // JetID = 3
    //
    // Encode the sentence back into bytes. Got back the same data

    RevolutionsPerMinute expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( RevolutionsPerMinute ) );
    expectedSentence.RPMSource = ShaftSpeedSource::JetShaft;
    expectedSentence.JetID = 3;
    expectedSentence.RPM = Utilities::Convert::FloatTo<NMEA0183Types::RPMBipolar>( -1234.0f );
    expectedSentence.ReverseFeedback = Utilities::Convert::FloatTo<NMEA0183Types::PercentageBipolar>( 100.0f );
    expectedSentence.DataIsValid = ValidState::True;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 31;
    uint8_t sentenceData[dataLength + 1] = "$PCWFRPM,S,3,-1234,100.0,A*46\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestPropulsionRemoteControlDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // Throttle = 65.2% & valid, RPM = 2350 & valid, Reverse = 100% & valid
    // In Control Station = B(index = 0)
    // JetID = 2
    //
    // Encode the sentence back into bytes. Got back the same data

    PropulsionRemoteControl expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( PropulsionRemoteControl ) );
    expectedSentence.ThrottleDemand = Utilities::Convert::FloatTo<NMEA0183Types::PercentageUnipolar>( 65.2f );
    expectedSentence.ThrottleDemandIsValid = ValidState::True;
    expectedSentence.RPMFeedback = Utilities::Convert::FloatTo<NMEA0183Types::RPMBipolar>( 2350.0f );
    expectedSentence.RPMFeedbackIsValid = RPMValidState::True;
    expectedSentence.ReverseDemand = Utilities::Convert::FloatTo<NMEA0183Types::PercentageBipolar>( 100.0f );
    expectedSentence.ReverseDemandIsValid = PercentageValidState::True;
    expectedSentence.InControlStation = NMEA0183Types::ControlStationID( ( uint8_t )NMEA0183Types::ControlStationName::Bridge );
    expectedSentence.JetID = 2;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 39;
    uint8_t sentenceData[dataLength + 1] = "$PCWFPRC,65.2,A,2350,R,100.0,P,B,2*44\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestRudderOrderAngleEncode )
{
    // Example from 033
    // Talker = PCWF
    // STBD Steering = -23.4% & valid, PORT Steering = 34.5% & valid
    // In Control Station = P(index = 1)
    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const char* expectedSentence = "$PCWFROR,-23.4,A,34.5,A,P*1B\r\n";

    RudderOrderAngle rudderOrderAngle;
    rudderOrderAngle.StarboardSteeringDemand = Utilities::Convert::FloatTo<NMEA0183Types::PercentageBipolar>( -23.4f );
    rudderOrderAngle.StarboardSteeringDemandIsValid = ValidState::True;
    rudderOrderAngle.PortSteeringDemand = Utilities::Convert::FloatTo<NMEA0183Types::PercentageBipolar>( 34.5f );
    rudderOrderAngle.PortSteeringDemandIsValid = ValidState::True;
    rudderOrderAngle.InControlStation = NMEA0183Types::ControlStationID( ( uint8_t )NMEA0183Types::ControlStationName::PortWing );

    char encodedSentence[NMEA0183Frame::MaximumLength];
    int32_t size = rudderOrderAngle.PackIntoBytes( expectedTalker,
        ( uint8_t* )encodedSentence,
        NMEA0183Frame::MaximumLength );

    ASSERT_EQ( memcmp( encodedSentence, expectedSentence, size ), 0 );
}

TEST_F( TestNMEA0183, TestRudderSensorAngleEncode )
{
    // Example from 033
    // Talker = PCWF
    // STBD Steering = 45.0% & valid, PORT Steering = 47.3% & valid
    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const char* expectedSentence = "$PCWFRSA,45.0,A,47.3,A*43\r\n";

    RudderSensorAngle rudderSensorAngle;
    rudderSensorAngle.StarboardSteeringFeedback = Utilities::Convert::FloatTo<NMEA0183Types::PercentageBipolar>( 45.0f );
    rudderSensorAngle.StarboardSteeringFeedbackIsValid = ValidState::True;
    rudderSensorAngle.PortSteeringFeedback = Utilities::Convert::FloatTo<NMEA0183Types::PercentageBipolar>( 47.3f );
    rudderSensorAngle.PortSteeringFeedbackIsValid = ValidState::True;

    char encodedSentence[NMEA0183Frame::MaximumLength];
    int32_t size = rudderSensorAngle.PackIntoBytes( expectedTalker,
        ( uint8_t* )encodedSentence,
        NMEA0183Frame::MaximumLength );

    ASSERT_EQ( memcmp( encodedSentence, expectedSentence, size ), 0 );
}

TEST_F( TestNMEA0183, TestTransducerJetBearingOilSwitchTempDecodeEncode )
{
    // Decode the following sentence data
    // Example from 033
    // Talker = PCWF
    // Pressure = Normal, Temperature = Not Normal, Level = Normal
    // JetID = 2
    //
    // Encode the sentence back into bytes. Got back the same data.
    TransducerJetBearingOilSwitchTemp expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( TransducerJetBearingOilSwitchTemp ) );
    expectedSentence.PressureOK = TransducerSwitchState::Normal;
    expectedSentence.TemperatureOK = TransducerSwitchState::NotNormal;
    expectedSentence.LevelOK = TransducerSwitchState::Normal;
    expectedSentence.JetID = 2;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 69;
    uint8_t sentenceData[dataLength + 1] = "$PCWFXDR,S,0,B,Bearing P 2,S,1,B,Bearing T 2,S,0,B,Bearing low 2*7A\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestTransducerJetBearingOilPT100TempDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // Pressure = Normal, Temperature = 47.8, Level = Normal
    // JetID = 1
    //
    // Encode the sentence back into bytes. Got back the same data.

    TransducerJetBearingOilPT100Temp expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( TransducerJetBearingOilPT100Temp ) );
    expectedSentence.PressureOK = TransducerSwitchState::Normal;
    expectedSentence.Temperature = Utilities::Convert::FloatTo<NMEA0183Types::TemperatureBipolarShortish>( 47.0f );
    expectedSentence.LevelOK = TransducerSwitchState::Normal;
    expectedSentence.JetID = 1;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 72;
    uint8_t sentenceData[dataLength + 1] = "$PCWFXDR,S,0,B,Bearing P 1,C,47.0,C,Bearing T 1,S,0,B,Bearing low 1*44\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestTransducerJetHydraulicOilDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // Pressure = 2340KPa->23.4Bar, Temperature = 57.6, Level = Normal
    // JetID = 4
    //
    // Encode the sentence back into bytes. Got back the same data.

    TransducerJetHydraulicOil expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( TransducerJetHydraulicOil ) );
    expectedSentence.Pressure = Utilities::Convert::FloatTo<NMEA0183Types::PressureShort>( 2340 );
    expectedSentence.Temperature = Utilities::Convert::FloatTo<NMEA0183Types::TemperatureBipolarShortish>( 57.6f );
    expectedSentence.LevelOK = TransducerSwitchState::Normal;
    expectedSentence.JetID = 4;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 63;
    uint8_t sentenceData[dataLength + 1] = "$PCWFXDR,P,23.0,B,Oil P 4,C,58.0,C,Oil T 4,S,0,B,Oil low 4*7D\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestTransducerFeedbackDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // Steering = 34 , Reverse = 95.4
    // JetID = 2
    //
    // Encode the sentence back into bytes. Got back the same data.

    TransducerFeedback expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( TransducerFeedback ) );
    expectedSentence.Steering = NMEA0183Types::PercentageBipolar::FromConstant( 34.0f );
    expectedSentence.Reverse = NMEA0183Types::PercentageBipolar::FromConstant( 95.4f );
    expectedSentence.Gearbox = NMEA0183Types::GearboxState::Drive;
    expectedSentence.JetID = 2;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 52;
    uint8_t sentenceData[dataLength + 1] = "$PCWFXDR,G,34.0,,fSt 2,G,95.4,,fRv 2,G,1,,fGb 2*67\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestTransducerDemandDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // Steering = -23.4 , Reverse = 45.7, Throttle = 15, In Control Station = S(index = 2)
    // JetID = 4
    //
    // Encode the sentence back into bytes. Got back the same data.

    TransducerDemand expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( TransducerDemand ) );
    expectedSentence.Steering = Utilities::Convert::FloatTo<NMEA0183Types::PercentageBipolar>( -23.4f );
    expectedSentence.Reverse = Utilities::Convert::FloatTo<NMEA0183Types::PercentageBipolar>( 45.7f );
    expectedSentence.Throttle = Utilities::Convert::FloatTo<NMEA0183Types::PercentageUnipolar>( 15.4f );
    expectedSentence.InControlStation = NMEA0183Types::ControlStationID( ( uint8_t )NMEA0183Types::ControlStationName::StarboardWing );
    expectedSentence.Gearbox = NMEA0183Types::GearboxState::DriveAuto;
    expectedSentence.JetID = 0;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 78;
    uint8_t sentenceData[dataLength + 1] = "$PCWFXDR,G,-23.4,,dSt 0,G,45.7,,dRv 0,G,15.4,,dTh 0,G,S,,dCt 0,G,9,,dGb 0*08\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestTimeAndDateDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // Steering = -23.4 , Reverse = 45.7, Throttle = 15, In Control Station = S(index = 2)
    // JetID = 4
    //
    // Encode the sentence back into bytes. Got back the same data.

    TimeAndDate expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( TimeAndDate ) );
    expectedSentence.UTCTime = { 23, 45, 16, Utilities::Convert::FloatTo<NMEA0183Types::CentiSeconds>( 0.12f ) };
    expectedSentence.Day = NMEA0183Types::ValidatedUInt8( 12 );
    expectedSentence.Month = NMEA0183Types::ValidatedUInt8( 12 );
    expectedSentence.Year = NMEA0183Types::ValidatedUInt16( 2018 );
    expectedSentence.LocalHours = NMEA0183Types::ValidatedInt8::Error;
    expectedSentence.LocalMinutes = NMEA0183Types::ValidatedUInt8::Error;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 36;
    uint8_t sentenceData[dataLength + 1] = "$PCWFZDA,234516.12,12,12,2018,,*7C\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestActiveFaultDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // Time = 033227.23, Unit Type = XCIU (0x0F), GUID = 20CD02ED, Node Number = 0, Fault = FE0000200001200
    // JetID = 4
    //
    // Encode the sentence back into bytes. Got back the same data.

    ActiveFault expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( ActiveFault ) );
    expectedSentence.UTCTime = { 3, 32, 27, Utilities::Convert::FloatTo<NMEA0183Types::CentiSeconds>( 0.23f ) };
    expectedSentence.UnitType = NMEA0183Types::UnitType( 0x0F );
    expectedSentence.UnitGUID = NMEA0183Types::GUID28( 0x00CD02ED );
    expectedSentence.NodeID = NMEA0183Types::NodeNumber( 0 );
    expectedSentence.Fault =
    {
        // Note that the "Second" 32 bits appears first in the text stream because a higher fault flag ID means a bigger bit shift
        NMEA0183Types::FaultFlags{ 0x0001200 },
        NMEA0183Types::FaultFlags{ 0xFE00002 },
        NMEA0183Types::FaultFlags{ 0 },
        NMEA0183Types::FaultFlags{ 0 }
    };

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 50;
    uint8_t sentenceData[dataLength + 1] = "$PCWFFLT,033227.23,F,CD02ED,0,FE0000200001200*18\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestJetSensorDataDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // JetID = 6
    // BearingOilPressureOK = false, BearingOilTemperature = 56.7C, BearingOilLevelOK=true
    // HydraulicOilPressure = 45.7Bar, HydraulicOilTemperature = 75.3C, HydraulicOilLevelOK=true
    //
    // Encode the sentence back into bytes. Got back the same data.

    JetSensorData expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( JetSensorData ) );
    expectedSentence.JetID = 6;
    expectedSentence.BearingOilPressureOK = TransducerSwitchState::NotNormal;
    expectedSentence.BearingOilTemperatureOK = TransducerSwitchState::Normal;
    expectedSentence.BearingOilTemperature = Utilities::Convert::FloatTo<NMEA0183Types::TemperatureBipolarShortish>( 56.7f );
    expectedSentence.BearingOilLevelOK = TransducerSwitchState::Normal;
    expectedSentence.HydraulicOilPressure = Utilities::Convert::FloatTo<NMEA0183Types::PressureShort>( 4570 );
    expectedSentence.HydraulicOilTemperature = Utilities::Convert::FloatTo<NMEA0183Types::TemperatureBipolarShortish>( 75.3f );
    expectedSentence.HydraulicOilLevelOK = TransducerSwitchState::Normal;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 38;
    uint8_t sentenceData[dataLength + 1] = "$PCWFJSN,6,1,0,57.0,0,46.0,75.0,0*7E\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestJetSteeringDemandDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // Steering Demand = -43.0 , Steering Demand Is Valid = true, In Control Station = C(index = 3)
    // JetID = 1
    //
    // Encode the sentence back into bytes. Got back the same data.

    JetSteeringDemand expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( JetSteeringDemand ) );
    expectedSentence.SteeringDemand = Utilities::Convert::FloatTo<NMEA0183Types::PercentageBipolar>( -43.0f );
    expectedSentence.SteeringDemandIsValid = PercentageValidState::True;
    expectedSentence.InControlStation = NMEA0183Types::ControlStationID( ( uint8_t )NMEA0183Types::ControlStationName::EngineControlRoom );
    expectedSentence.JetID = 1;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 25;
    uint8_t sentenceData[dataLength + 1] = "$PCWFRRC,-43.0,P,C,1*57\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestJetSteeringFeedbackDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // Steering Feedback = -43.7 , Steering Demand Is Valid = true
    // JetID = 5
    //
    // Encode the sentence back into bytes. Got back the same data.

    JetSteeringFeedback expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( JetSteeringFeedback ) );
    expectedSentence.SteeringFeedback = Utilities::Convert::FloatTo<NMEA0183Types::PercentageBipolar>( -43.7f );
    expectedSentence.SteeringFeedbackIsValid = ValidState::True;
    expectedSentence.JetID = 5;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 23;
    uint8_t sentenceData[dataLength + 1] = "$PCWFRSX,5,-43.7,A*30\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestStationMappingDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // 3 control stations: Fore Cabin(0), Port Main(1) and Starboard Main(2)
    //
    // Encode the sentence back into bytes. Got back the same data.

    StationMapping expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( StationMapping ) );
    expectedSentence.Identifier1 = NMEA0183Types::ControlStationID( 0 );
    expectedSentence.Name1 = HJTypes::ControlStationName::ForeCabin;
    expectedSentence.Identifier2 = NMEA0183Types::ControlStationID( 1 );
    expectedSentence.Name2 = HJTypes::ControlStationName::PortMain;
    expectedSentence.Identifier3 = NMEA0183Types::ControlStationID( 2 );
    expectedSentence.Name3 = HJTypes::ControlStationName::StbdMain;
    expectedSentence.Identifier4 = NMEA0183Types::ControlStationID::None;
    expectedSentence.Name4 = HJTypes::ControlStationName::Unknown;
    expectedSentence.Identifier5 = NMEA0183Types::ControlStationID::None;
    expectedSentence.Name5 = HJTypes::ControlStationName::Unknown;
    expectedSentence.Identifier6 = NMEA0183Types::ControlStationID::None;
    expectedSentence.Name6 = HJTypes::ControlStationName::Unknown;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 52;
    uint8_t sentenceData[dataLength + 1] = "$PCWFSMP,B,Fore Cbn,P,Prt Main,S,Stb Main,,,,,,*4F\r\n";
    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestSystemVersionDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // System = AVX3, Package Version = 300.12345678-RC
    // System Key = 0x2CD02F4A
    // Number Of Jets = 4
    // Number Of Stations = 3
    //
    // Encode the sentence back into bytes. Got back the same data.

    SystemVersion expectedSentence;
    memset( &expectedSentence, _PresetValue, sizeof( SystemVersion ) );

    expectedSentence.SystemType = SystemType::AVX;
    expectedSentence.Version = 3;
    StringHelper::Copy( expectedSentence.SoftwarePackageVersion, 25, "300.12345678-RC" );
    expectedSentence.SystemKey = NMEA0183Types::Key32( 0x2CD02F4A );
    expectedSentence.NumberOfJets = 4;
    expectedSentence.NumberOfStations = 3;

    TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
    const uint32_t dataLength = 48;
    uint8_t sentenceData[dataLength + 1] = "$PCWFSVR,AVX,3,300.12345678-RC,2CD02F4A,4,3*03\r\n";

    CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
}

TEST_F( TestNMEA0183, TestFireFightingDecodeEncode )
{
    // Decode the following sentence data
    // Talker = PCWF
    // FiFi is active, no FiFi fault, gearbox in neutral, low gear ratio
    // FiFi Throttle Demand = 49.0%, pump station throttle demand = 50%, FiFi clutch IN & valid
    // JetID = 2
    //
    // Encode the sentence back into bytes. Got back the same data
    {
        FireFighting expectedSentence;
        memset( &expectedSentence, _PresetValue, sizeof( FireFighting ) );

        expectedSentence.JetID = 2;
        expectedSentence.FiFiState = JETfighterState::Active;
        expectedSentence.FiFiFault = SwitchState::Off;
        expectedSentence.Gearbox = GearboxState::Neutral;
        expectedSentence.FiFiRatio = GearboxRatio::LowRatio;
        expectedSentence.FiFiThrottleDemand = PercentageShorter::FromConstant( 49.0 );
        expectedSentence.PumpStationThrottleDemand = Signal::FromConstant( 110.5 );
        expectedSentence.FiFiClutch = SwitchState::On;
        expectedSentence.DataIsValid = ValidState::True;

        TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
        const uint32_t dataLength = 38;
        uint8_t sentenceData[dataLength + 1] = "$PCWFFFI,2,2,0,2,1,49.0,110.5,1,A*1C\r\n";

        CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
    }

    // Now test invalid data field
    // Decode the following sentence data
    // Talker = PCWF
    // FiFi is Unknown, FiFi fault Unknown, gearbox state Unknown, gear ratio Unknown
    // FiFi Throttle Demand = Error, pump station throttle demand = Error, FiFi clutch Unknown & invalid
    // JetID = 2
    //
    // Encode the sentence back into bytes. Got back the same data
    {
        FireFighting expectedSentence;
        memset( &expectedSentence, _PresetValue, sizeof( FireFighting ) );

        expectedSentence.JetID = 2;
        expectedSentence.FiFiState = JETfighterState::Unknown;
        expectedSentence.FiFiFault = SwitchState::Unknown;
        expectedSentence.Gearbox = GearboxState::Unknown;
        expectedSentence.FiFiRatio = GearboxRatio::Unknown;
        expectedSentence.FiFiThrottleDemand = PercentageShorter::Error;
        expectedSentence.PumpStationThrottleDemand = Signal::Error;
        expectedSentence.FiFiClutch = SwitchState::Unknown;
        expectedSentence.DataIsValid = ValidState::False;

        TalkerID expectedTalker = TalkerID::CWFHamiltonCoSpecific;
        const uint32_t dataLength = 24;
        uint8_t sentenceData[dataLength + 1] = "$PCWFFFI,2,,,,,,,,V*03\r\n";

        CheckDecodeEncode( &expectedSentence, sentenceData, dataLength, expectedTalker );
    }
}
