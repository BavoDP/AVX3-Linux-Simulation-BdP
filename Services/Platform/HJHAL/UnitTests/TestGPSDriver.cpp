/// Unit tests for VectorVx0xGPSCompassDriver
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Math/Math.h"
#include "HJHAL/GPSDriver.h"
#include "HJHAL/Dummies/MockUSARTDriver.h"
#include "HJHAL/Dummies/MockRTCDriver.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

using namespace HamJet::RTE;
using namespace HamJet::Drivers;
using HamJet::RTE::Timing::MockSystemTick;
using namespace HamJet::Types::HJTypes;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions
class TestGPSDriver : public testing::Test
{};

TEST_F( TestGPSDriver, TestPosition )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VectorV123 );
    double latitude = 0.0;
    double longitude = 0.0;
    float vNorth = 0.0;
    float vEast = 0.0;
    CountShorter satelliteCount = 0;
    ASSERT_FALSE( gps.Latitude( latitude ) );
    ASSERT_FALSE( gps.Longitude( longitude ) );
    ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
    ASSERT_FALSE( gps.VelocityEast( vEast ) );
    ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );

    // Data obtained from a dump of messages from a Vx0x
    const uint8_t bin1Length = 64;
    //                                    B     I     N    01
    uint8_t bin1[bin1Length] =  { '$', 0x42, 0x49, 0x4e, 0x01, 0x00, 0x34, 0x00, 0x00,
                                 0x09, 0xb1, 0x07, 0x5c, 0x33, 0x33, 0x33, 0xd7,
                                 0x22, 0x19, 0x41, 0xe2, 0xc9, 0x66, 0x2e, 0x47,
                                 0xc5, 0x45, 0xc0, 0x25, 0x10, 0x7a, 0x76, 0x6f,
                                 0x92, 0x65, 0x40, 0xe1, 0x90, 0xe4, 0x41, 0x78,
                                 0x89, 0x98, 0x3c, 0x0f, 0xb2, 0x02, 0x3c, 0x7d,
                                 0xdd, 0xe3, 0x3b, 0x55, 0x32, 0x5f, 0x3f, 0x02,
                                 0x00, 0x00, 0x00, 0x2d, 0x13, 0x0d, 0x0a
                                };
    // The coordinates should be from on the roof by the pool, with the receiver just blowing in the wind a little
    double poolLatitude = -43.541234779538868;
    double poolLongitude = 172.57610629883234;
    float windVNorth = 0.0186f;
    float windVEast = 0.0079f;

    uart.RxData.Add( bin1, bin1Length );
    EXPECT_TRUE( gps.Latitude( latitude ) );
    EXPECT_TRUE( gps.Longitude( longitude ) );
    EXPECT_TRUE( gps.VelocityNorth( vNorth ) );
    EXPECT_TRUE( gps.VelocityEast( vEast ) );
    EXPECT_TRUE( gps.SatelliteCount( satelliteCount ) );

    EXPECT_EQ( poolLatitude, latitude );
    EXPECT_EQ( poolLongitude, longitude );
    EXPECT_NEAR( windVNorth, vNorth, 0.0001 );
    EXPECT_NEAR( windVEast, vEast, 0.0001 );
    EXPECT_EQ( 9, satelliteCount );
}

TEST_F( TestGPSDriver, TestDOPs )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VectorV123 );
    PercentageLowShort hdop = 0;
    ASSERT_FALSE( gps.HDOP( hdop ) );

    // Data obtained from a dump of messages from a Vx0x
    const uint8_t bin2Length = 28;
    //                                    B     I     N    02
    uint8_t bin2[bin2Length] =  { '$', 0x42, 0x49, 0x4e, 0x02, 0x00, 0x10, 0x00, 0x01,
                                 0x2e, 0x82, 0xc0, 0x01, 0x2e, 0x82, 0xc0, 0x12,
                                 0x00, 0x09, 0x00, 0x0d, 0x00, 0xe3, 0x49, 0x36,
                                 0x04, 0x0d, 0x0a
                                };

    uart.RxData.Add( bin2, bin2Length );

    ASSERT_TRUE( gps.HDOP( hdop ) );
    ASSERT_EQ( 0.9f * PercentageLowShort::Scale, hdop );


    // Check the message timeout
    const uint32_t ExpiryTicks = 4000;
    MockSystemTick::Wait( ExpiryTicks );

    ASSERT_FALSE( gps.HDOP( hdop ) );
}

TEST_F( TestGPSDriver, TestHeading )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VectorV123 );
    float heading = 0.0;
    ASSERT_FALSE( gps.Heading( heading ) );

    // Data obtained from a dump of messages from a Vx0x
    const uint32_t hprLength = 43;
    uint8_t hprData[hprLength + 1] = "$PSAT,HPR,182332.00,143.55,-2.05,2.3,N*36\r\n";

    uart.RxData.Add( hprData, hprLength );

    ASSERT_TRUE( gps.Heading( heading ) );
    ASSERT_EQ( 2.50542014124f, heading );
}

TEST_F( TestGPSDriver, TestRateOfTurn )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VectorV123 );
    float rateOfTurn = 0.0;
    ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) );

    // Data obtained from a dump of messages from a Vx0x and modified for a more interesting value than 0.0
    const uint32_t gprotLength = 17;
    uint8_t gprotData[gprotLength + 1] = "$GPROT,4.2,A*37\r\n";

    // 60s timeout on ROT on startup (after first message)
    for ( uint32_t i = 0; i < 60000; i++ )
    {
        uart.RxData.Add( gprotData, gprotLength );
        MockSystemTick::Tick();
        ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) );
    }

    uart.RxData.Add( gprotData, gprotLength );
    MockSystemTick::Tick();
    ASSERT_TRUE( gps.RateOfTurn( rateOfTurn ) );
    ASSERT_EQ( 0.00122173049f, rateOfTurn );
}

TEST_F( TestGPSDriver, TestReceiverInfo )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VectorV123 );
    const char* softwareVersion = nullptr;

    ASSERT_FALSE( gps.SoftwareVersion( &softwareVersion ) );
    ASSERT_EQ( nullptr, softwareVersion );

    // We should see the request in the Mock's TXBuffer.
    uint32_t length = uart.TxData.Count();
    HamJet::RTE::Collections::ByteMinQueue<256>& tx = uart.TxData;

    ASSERT_EQ( 5u, length );
    ASSERT_TRUE( '$' == *tx.Tail() );
    tx.Dequeue();
    ASSERT_TRUE( 'J' == *tx.Tail() );
    tx.Dequeue();
    ASSERT_TRUE( 'I' == *tx.Tail() );
    tx.Dequeue();
    ASSERT_TRUE( '\r' == *tx.Tail() );
    tx.Dequeue();
    ASSERT_TRUE( '\n' == *tx.Tail() );
    tx.Dequeue();
    ASSERT_TRUE( tx.IsEmpty() );

    // Data from the Hemisphere GNSS Technical Reference Guide.
    const uint32_t jiLength = 63;
    uint8_t jiData[jiLength + 1] = "$>JI,452204,1,7,02122009,01/01/1900,01/01/3007,1.5Qg22u,46*53\r\n";

    uart.RxData.Add( jiData, jiLength );

    ASSERT_TRUE( gps.SoftwareVersion( &softwareVersion ) );
    ASSERT_STREQ( "1.5Qg22u", softwareVersion );
}

TEST_F( TestGPSDriver, TestMissing )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VectorV123 );
    ASSERT_EQ( gps.Status(), ErrorInvalid );

    float rateOfTurn = 0.0;
    ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) );

    // Data obtained from a dump of messages from a Vx0x and modified for a more interesting value than 0.0
    const uint32_t gprotLength = 17;
    uint8_t gprotData[gprotLength + 1] = "$GPROT,4.2,A*37\r\n";

    // 60s timeout on ROT on startup (after first message)
    for ( uint32_t i = 0; i < 60000; i++ )
    {
        uart.RxData.Add( gprotData, gprotLength );
        MockSystemTick::Tick();
        ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) );
    }

    uart.RxData.Add( gprotData, gprotLength );
    MockSystemTick::Tick();
    ASSERT_TRUE( gps.RateOfTurn( rateOfTurn ) );
    ASSERT_EQ( 0.00122173049f, rateOfTurn );

    ASSERT_EQ( gps.Status(), ErrorInvalidDevice );

    const uint32_t ExpiryTicks = 400;
    MockSystemTick::Wait( ExpiryTicks );


    // Check the message timeout
    ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) );
    ASSERT_EQ( gps.Status(), ErrorInvalid );
}

TEST_F( TestGPSDriver, TestRecoveryAfterMissing )
{
    // Identical to TestMissing:
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VectorV123 );
    ASSERT_EQ( gps.Status(), ErrorInvalid );

    float rateOfTurn = 0.0;
    ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) );

    // Data obtained from a dump of messages from a Vx0x and modified for a more interesting value than 0.0
    const uint32_t gprotLength = 17;
    uint8_t gprotData[gprotLength + 1] = "$GPROT,4.2,A*37\r\n";

    // 60s timeout on ROT on startup (after first message)
    for ( uint32_t i = 0; i < 60000; i++ )
    {
        uart.RxData.Add( gprotData, gprotLength );
        MockSystemTick::Tick();
        ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) );
    }

    uart.RxData.Add( gprotData, gprotLength );
    MockSystemTick::Tick();
    ASSERT_TRUE( gps.RateOfTurn( rateOfTurn ) );
    ASSERT_EQ( 0.00122173049f, rateOfTurn );

    ASSERT_EQ( gps.Status(), ErrorInvalidDevice );

    const uint32_t ExpiryTicks = 4000;
    MockSystemTick::Wait( ExpiryTicks );

    rateOfTurn = 0.0f;
    ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) );
    ASSERT_EQ( 0.0f, rateOfTurn );
    ASSERT_EQ( gps.Status(), ErrorInvalid );

    // Recovery (the new part for this test):
    // 60s timeout on ROT on startup (after first message)
    for ( uint32_t i = 0; i < 60000; i++ )
    {
        uart.RxData.Add( gprotData, gprotLength );
        MockSystemTick::Tick();
        ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) ) << "on tick " << i;
    }

    uart.RxData.Add( gprotData, gprotLength );
    MockSystemTick::Tick();
    ASSERT_TRUE( gps.RateOfTurn( rateOfTurn ) );
    ASSERT_EQ( 0.00122173049f, rateOfTurn );
}

TEST_F( TestGPSDriver, TestJunkTolerance )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VectorV123 );
    float rateOfTurn = 0.0;
    ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) );

    const uint32_t junkLength = 52;
    uint8_t junkData[junkLength + 1] = "\r\n$kajnf,asfnka,jga,f,asgamg${$$\r\n\t\r\n$\r\n$oapkgagka\r\n";
    // Data obtained from a dump of messages from a Vx0x and modified for a more interesting value than 0.0
    const uint32_t gprotLength = 17;
    uint8_t gprotData[gprotLength + 1] = "$GPROT,4.2,A*37\r\n";

    // Add the junk data in and hope it doesn't mess with the state
    uart.RxData.Add( junkData, junkLength );

    // 60s timeout on ROT on startup (after first message)
    for ( uint32_t i = 0; i < 60000; i++ )
    {
        uart.RxData.Add( gprotData, gprotLength );
        MockSystemTick::Tick();
        ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) ) << "on tick " << i;
    }

    uart.RxData.Add( gprotData, gprotLength );
    MockSystemTick::Tick();
    ASSERT_TRUE( gps.RateOfTurn( rateOfTurn ) );
    ASSERT_EQ( 0.00122173049f, rateOfTurn );
}

TEST_F( TestGPSDriver, TestHeadingMode )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VectorV123 );
    float heading = 0.0;
    ASSERT_FALSE( gps.Heading( heading ) );

    // Data obtained from a dump of messages from a Vx0x
    const uint32_t hprLength = 43;
    uint8_t hprData[hprLength + 1] = "$PSAT,HPR,182332.00,143.55,-2.05,2.3,N*36\r\n";

    uart.RxData.Add( hprData, hprLength );

    ASSERT_TRUE( gps.Heading( heading ) );
    ASSERT_EQ( 2.50542014124f, heading );

    // Data obtained from a dump of messages from a Vx0x, modified for Unknown Mode
    const uint32_t hprUnknownLength = 43;
    uint8_t hprUnknownData[hprUnknownLength + 1] = "$PSAT,HPR,182332.00,143.55,-2.05,2.3,\0*78\r\n";

    uart.RxData.Add( hprUnknownData, hprUnknownLength );

    heading = 0.0f;
    ASSERT_TRUE( gps.Heading( heading ) );
    ASSERT_EQ( 2.50542014124f, heading );

    uart.RxData.Add( hprUnknownData, hprUnknownLength );

    heading = 0.0f;
    ASSERT_TRUE( gps.Heading( heading ) );
    ASSERT_EQ( 2.50542014124f, heading );

    uart.RxData.Add( hprUnknownData, hprUnknownLength );

    heading = 0.0f;
    ASSERT_TRUE( gps.Heading( heading ) );
    ASSERT_EQ( 2.50542014124f, heading );

    uart.RxData.Add( hprUnknownData, hprUnknownLength );

    heading = 0.0f;
    ASSERT_TRUE( gps.Heading( heading ) );
    ASSERT_EQ( 2.50542014124f, heading );

    uart.RxData.Add( hprUnknownData, hprUnknownLength );

    heading = 0.0f;
    ASSERT_TRUE( gps.Heading( heading ) );
    ASSERT_EQ( 2.50542014124f, heading );

    // It will go away after the 5th try
    uart.RxData.Add( hprUnknownData, hprUnknownLength );

    heading = 0.0f;
    ASSERT_FALSE( gps.Heading( heading ) );
    ASSERT_EQ( 0.0f, heading );

    // And it should come back on the first valid mode
    uart.RxData.Add( hprData, hprLength );

    ASSERT_TRUE( gps.Heading( heading ) );
    ASSERT_EQ( 2.50542014124f, heading );


    // Check the message timeout
    const uint32_t ExpiryTicks = 400;
    MockSystemTick::Wait( ExpiryTicks );

    ASSERT_FALSE( gps.Heading( heading ) );
    ASSERT_EQ( gps.Status(), ErrorInvalid );
}

TEST_F( TestGPSDriver, TestDateAndTime )
{
    MockRTCDriver rtc;
    rtc.Invalidate();
    MockHAL::SetMockRTCDriver( rtc );

    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VectorV123 );

    // Data obtained according to NMEA0183 Spec and choosing a random time on my 50th Birthday
    const uint32_t gpzdaLength = 39;
    uint8_t gpzdaData[gpzdaLength + 1] = "$GPZDA,012345.56,20,08,2019,+12,00*4C\r\n";

    UnixTime time = 0;
    CentiSeconds secondsFraction = 0;

    ASSERT_FALSE( HAL::Time( time, secondsFraction ) );
    uart.RxData.Add( gpzdaData, gpzdaLength );
    // Use the Software Version as a dummy read to trigger reading the Date And Time message
    const char* softwareVersion = nullptr;
    ASSERT_FALSE( gps.SoftwareVersion( &softwareVersion ) );

    ASSERT_TRUE( HAL::Time( time, secondsFraction ) );
    ASSERT_EQ( time, 1566264225 );
    ASSERT_EQ( secondsFraction, 56 );
}

TEST_F( TestGPSDriver, TestTrueHeading )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::Generic );
    float heading = 0.0;
    HeadingMode headingmode = HeadingMode::Unknown;
    ASSERT_FALSE( gps.Heading( heading ) );
    ASSERT_FALSE( gps.HeadingMode( headingmode ) );

    // Data obtained from a dump of messages from a Vx0x
    const uint32_t hdtLength = 17;
    uint8_t hdtData[hdtLength + 1] = "$GPHDT,0.9,T*3C\r\n";

    uart.RxData.Add( hdtData, hdtLength );

    ASSERT_TRUE( gps.Heading( heading ) );
    ASSERT_EQ( 0.0157079622f, heading );
    ASSERT_TRUE( gps.HeadingMode( headingmode ) );
    ASSERT_EQ( HeadingMode::GPS, headingmode );


    // Check the message timeout
    const uint32_t ExpiryTicks = 400;
    MockSystemTick::Wait( ExpiryTicks );

    ASSERT_FALSE( gps.Heading( heading ) );
    ASSERT_EQ( gps.Status(), ErrorInvalid );
}

TEST_F( TestGPSDriver, TestGGA )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::Generic );
    double latitude = 0.0;
    double longitude = 0.0;
    CountShorter satelliteCount = 0;
    PercentageLowShort hdop = 0;
    PositionFixStatus fixStatus = PositionFixStatus::Unknown;
    ASSERT_FALSE( gps.Latitude( latitude ) );
    ASSERT_FALSE( gps.Longitude( longitude ) );
    ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
    ASSERT_FALSE( gps.HDOP( hdop ) );
    ASSERT_FALSE( gps.FixStatus( fixStatus ) );

    const uint32_t ggaLength = 90;

    // Test1: Malformed data, Direction of Latitude not 'S' or 'E' but 'X'
    {
        uint8_t ggaData[ggaLength + 1] = "$GPGGA,040805.30,4332.4720465,X,17234.5659931,E,2,9,0.6,18.752,M,9.087,M,,*44\r\n";

        uart.RxData.Add( ggaData, ggaLength );

        ASSERT_FALSE( gps.Latitude( latitude ) );
        ASSERT_FALSE( gps.Longitude( longitude ) );
        ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
        ASSERT_FALSE( gps.HDOP( hdop ) );
        ASSERT_FALSE( gps.FixStatus( fixStatus ) );
    }

    // Test2: Malformed data, Direction of Longitude not 'E' or 'W' but '?'
    {
        uint8_t ggaData[ggaLength + 1] = "$GPGGA,040805.30,4332.4720465,S,17234.5659931,?,2,9,0.6,18.752,M,9.087,M,,*35\r\n";

        uart.RxData.Add( ggaData, ggaLength );

        ASSERT_FALSE( gps.Latitude( latitude ) );
        ASSERT_FALSE( gps.Longitude( longitude ) );
        ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
        ASSERT_FALSE( gps.HDOP( hdop ) );
        ASSERT_FALSE( gps.FixStatus( fixStatus ) );
    }

    // Test3: Malformed data, Latitude exceeds 90 degrees
    {
        uint8_t ggaData[ggaLength + 1] = "$GPGGA,040805.30,9332.4720465,N,17234.5659931,E,2,9,0.6,18.752,M,9.087,M,,*5F\r\n";

        uart.RxData.Add( ggaData, ggaLength );

        ASSERT_FALSE( gps.Latitude( latitude ) );
        ASSERT_FALSE( gps.Longitude( longitude ) );
        ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
        ASSERT_FALSE( gps.HDOP( hdop ) );
        ASSERT_FALSE( gps.FixStatus( fixStatus ) );
    }

    // Test4: Malformed data, Longitude exceeds 180 degrees
    {
        uint8_t ggaData[ggaLength + 1] = "$GPGGA,040805.30,4332.4720465,S,99999.9999999,W,2,9,0.6,18.752,M,9.087,M,,*5A\r\n";

        uart.RxData.Add( ggaData, ggaLength );

        ASSERT_FALSE( gps.Latitude( latitude ) );
        ASSERT_FALSE( gps.Longitude( longitude ) );
        ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
        ASSERT_FALSE( gps.HDOP( hdop ) );
        ASSERT_FALSE( gps.FixStatus( fixStatus ) );
    }

    // Test5: Malformed data, Latitude and Longitude just above their acceptable limits
    {
        uint8_t ggaData[ggaLength + 1] = "$GPGGA,040805.30,9000.00001,N,18000.00001,W,2,9,0.6,18.752,M,9.087,M,,*47\r\n";

        uart.RxData.Add( ggaData, ggaLength );

        ASSERT_FALSE( gps.Latitude( latitude ) );
        ASSERT_FALSE( gps.Longitude( longitude ) );
        ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
        ASSERT_FALSE( gps.HDOP( hdop ) );
        ASSERT_FALSE( gps.FixStatus( fixStatus ) );
    }

    // Test6: Malformed data, Number of satellites non numerical "TWO"
    {
        uint8_t ggaData[ggaLength + 1] = "$GPGGA,040805.30,4332.4720465,S,17234.5659931,E,2,TWO,0.6,18.752,M,9.087,M,,*3A\r\n";

        uart.RxData.Add( ggaData, ggaLength );

        ASSERT_FALSE( gps.Latitude( latitude ) );
        ASSERT_FALSE( gps.Longitude( longitude ) );
        ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
        ASSERT_FALSE( gps.HDOP( hdop ) );
        ASSERT_FALSE( gps.FixStatus( fixStatus ) );
    }

    // Test7: Malformed data, HDOP non numerical "h"
    {
        uint8_t ggaData[ggaLength + 1] = "$GPGGA,040805.30,4332.4720465,S,17234.5659931,E,2,9,h,18.752,M,9.087,M,,*0F\r\n";

        uart.RxData.Add( ggaData, ggaLength );

        ASSERT_FALSE( gps.Latitude( latitude ) );
        ASSERT_FALSE( gps.Longitude( longitude ) );
        ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
        ASSERT_FALSE( gps.HDOP( hdop ) );
        ASSERT_FALSE( gps.FixStatus( fixStatus ) );
    }

    // Test8: Correct data, Latitude and Longitude at their limits
    {
        uint8_t ggaData[ggaLength + 1] = "$GPGGA,040805.30,9000.0,S,18000.0,E,3,12,0.75,12.345,M,9.876,M,,*49\r\n";

        uart.RxData.Add( ggaData, ggaLength );

        ASSERT_TRUE( gps.Latitude( latitude ) );
        ASSERT_TRUE( gps.Longitude( longitude ) );
        EXPECT_NEAR( -90.0, latitude, 0.0000005 );
        EXPECT_NEAR( 180.0, longitude, 0.0000005 );
    }

    // Test9: Correct data obtained from a physical Vx0x GNSS compass, location Christchurch
    {
        uint8_t ggaData[ggaLength + 1] = "$GPGGA,040805.30,4332.4720465,S,17234.5659931,E,2,9,0.6,18.752,M,9.087,M,,*4F\r\n";

        double poolLatitude = -43.5412007;
        double poolLongitude = 172.5760999;

        uart.RxData.Add( ggaData, ggaLength );

        ASSERT_TRUE( gps.Latitude( latitude ) );
        ASSERT_TRUE( gps.Longitude( longitude ) );
        ASSERT_TRUE( gps.SatelliteCount( satelliteCount ) );
        ASSERT_TRUE( gps.HDOP( hdop ) );
        ASSERT_TRUE( gps.FixStatus( fixStatus ) );

        EXPECT_NEAR( poolLatitude, latitude, 0.0000005 );
        EXPECT_NEAR( poolLongitude, longitude, 0.0000005 );
        ASSERT_EQ( 9, satelliteCount );
        ASSERT_EQ( PositionFixStatus::Fix3DDifferential, fixStatus );
        ASSERT_EQ( 0.6f * PercentageLowShort::Scale, hdop );
    }


    // Check the message timeout
    const uint32_t ExpiryTicksFast = 400;
    const uint32_t ExpiryTicksSlow = 4000;
    MockSystemTick::Wait( ExpiryTicksFast );

    ASSERT_FALSE( gps.Latitude( latitude ) );
    ASSERT_FALSE( gps.Longitude( longitude ) );
    ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
    ASSERT_FALSE( gps.FixStatus( fixStatus ) );
    ASSERT_TRUE( gps.HDOP( hdop ) );
    ASSERT_EQ( gps.Status(), ErrorInvalidDevice );

    MockSystemTick::Wait( ExpiryTicksSlow - ExpiryTicksFast );
    ASSERT_FALSE( gps.HDOP( hdop ) );
    ASSERT_EQ( gps.Status(), ErrorInvalid );
}


TEST_F( TestGPSDriver, TestVTG )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::Generic );
    float vNorth = 0.0;
    float vEast = 0.0;
    ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
    ASSERT_FALSE( gps.VelocityEast( vEast ) );

    // Data obtained from HJDemonstrator at highish speed.
    const uint32_t vtgLength = 47;
    uint8_t vtgData[vtgLength + 1] = "$GPVTG,155.63,T,131.23,M,26.74,N,49.53,K,A*29\r\n";

    uart.RxData.Add( vtgData, vtgLength );

    double expectedVelocityNorth = -12.530549;
    double expectedVelocityEast = 5.6762004;

    ASSERT_TRUE( gps.VelocityNorth( vNorth ) );
    ASSERT_TRUE( gps.VelocityEast( vEast ) );
    EXPECT_FLOAT_EQ( (float)expectedVelocityNorth, vNorth );
    EXPECT_FLOAT_EQ( (float)expectedVelocityEast, vEast );
}


TEST_F( TestGPSDriver, TestMOT )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VShip );
    float vNorth = 0.0;
    float vEast = 0.0;
    ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
    ASSERT_FALSE( gps.VelocityEast( vEast ) );
 
    // Test1: $PRMOT without checksum
    {
        // Data obtained from vShip simulator. Note: vShip doesn't add a checksum to the message
        // which is handled by the NMEA decoder.
        const uint32_t rmcLength = 53;
        uint8_t rmcData[rmcLength + 1] = "$GPRMC,161248,A,2858.257,N,08806.183,W,0.1,0.0,,*21\r\n";

        const uint32_t motLength = 25;
        uint8_t motData[motLength + 1] = "$PRMOT,2.34,0.5,6.78,\r\n";

        // The PRMOT requires a valid _fixStatus for the velocity North and velocity East to be considered
        // valid, hence start with sending the $GPRMC sentence
        uart.RxData.Add( rmcData, rmcLength );
        uart.RxData.Add( motData, motLength );

        double expectedVelocityNorth = 6.78;
        double expectedVelocityEast = 2.34;

        ASSERT_TRUE( gps.VelocityNorth( vNorth ) );
        ASSERT_TRUE( gps.VelocityEast( vEast ) );
        EXPECT_FLOAT_EQ( (float)expectedVelocityNorth, vNorth );
        EXPECT_FLOAT_EQ( (float)expectedVelocityEast, vEast );
    }
    
    // Test2: $PRMOT with correct checksum
    {
        const uint32_t rmcLength = 53;
        uint8_t rmcData[rmcLength + 1] = "$GPRMC,161248,A,2858.257,N,08806.183,W,0.1,0.0,,*21\r\n";

        const uint32_t motLength = 30;
        uint8_t motData[motLength + 1] = "$PRMOT,-0.59,0.00,-2.48,*64\r\n";

        // The PRMOT requires a valid _fixStatus for the velocity North and velocity East to be considered
        // valid, hence start with sending the $GPRMC sentence
        uart.RxData.Add( rmcData, rmcLength );
        uart.RxData.Add( motData, motLength );

        double expectedVelocityNorth = -2.48;
        double expectedVelocityEast = -0.59;

        ASSERT_TRUE( gps.VelocityNorth( vNorth ) );
        ASSERT_TRUE( gps.VelocityEast( vEast ) );
        EXPECT_FLOAT_EQ( (float)expectedVelocityNorth, vNorth );
        EXPECT_FLOAT_EQ( (float)expectedVelocityEast, vEast );
    }
}

TEST_F( TestGPSDriver, TestDID )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VShip );
    float heading = 0.0;
    float rateOfTurn = 0.0;
    ASSERT_FALSE( gps.Heading( heading ) );
    ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) );

    const uint32_t Ticks5Hz = 200;
    float timespan5Hz = (float)Ticks5Hz / 1000.0f;

    // Test1: $PRDID without checksum, positive rate of turn
    {
        // Data obtained from vShip simulator. Note: vShip doesn't add a checksum to the message. A NMEA
        // sentence with no checksum is handled by the NMEA decoder.
        const uint32_t didLength = 26;
        uint8_t didData1[didLength + 1] = "$PRDID,2.04,-0.86,250.7,\r\n";
        uint8_t didData2[didLength + 1] = "$PRDID,-1.74,1.53,251.9,\r\n";
        
        // 60s timeout on DID on startup (after first message)
        for ( uint32_t i = 0; i < 60000; i++ )
        {
            uart.RxData.Add( didData1, didLength );
            MockSystemTick::Tick();
            ASSERT_FALSE( gps.RateOfTurn( rateOfTurn ) );
        }
        
        uart.RxData.Add( didData1, didLength );
        MockSystemTick::Wait( Ticks5Hz );
        uart.RxData.Add( didData2, didLength );
        
        float expectedHeading = Math::DegreesToRadians( 251.9f );
        float expectedRateOfTurn = Math::DegreesToRadians( (((251.9f - 250.7f) / timespan5Hz) * 60.0f) / 60.0f );
        
        ASSERT_TRUE( gps.Heading( heading ) );
        ASSERT_TRUE( gps.RateOfTurn( rateOfTurn ) );
        EXPECT_FLOAT_EQ( expectedHeading, heading );
        EXPECT_FLOAT_EQ( expectedRateOfTurn, rateOfTurn );
    }

    // Test2: $PRDID without checksum, negative rate of turn
    {
        // Data obtained from vShip simulator. Note: vShip doesn't add a checksum to the message. A NMEA
        // sentence with no checksum is handled by the NMEA decoder.
        const uint32_t didLength = 26;
        uint8_t didData1[didLength + 1] = "$PRDID,-3.48,1.22,164.3,\r\n";
        uint8_t didData2[didLength + 1] = "$PRDID,-0.11,5.02,160.7,\r\n";

        uart.RxData.Add( didData1, didLength );
        MockSystemTick::Wait( Ticks5Hz );
        uart.RxData.Add( didData2, didLength );

        float expectedHeading = Math::DegreesToRadians( 160.7f );
        float expectedRateOfTurn = Math::DegreesToRadians( (((160.7f - 164.3f) / timespan5Hz) * 60.0f) / 60.0f );

        ASSERT_TRUE( gps.Heading( heading ) );
        ASSERT_TRUE( gps.RateOfTurn( rateOfTurn ) );
        EXPECT_FLOAT_EQ( expectedHeading, heading );
        EXPECT_FLOAT_EQ( expectedRateOfTurn, rateOfTurn );
    }

    // Test3: $PRDID with correct checksum, positive rate of turn, crossing the 360-0 degree boundary
    {
        const uint32_t didLength = 28;
        uint8_t didData1[didLength + 1] = "$PRDID,0.7,-0.66,355.5*55\r\n";
        uint8_t didData2[didLength + 1] = "$PRDID,0.61,-0.0,002.7*56\r\n";

        uart.RxData.Add( didData1, didLength );
        MockSystemTick::Wait( Ticks5Hz );
        uart.RxData.Add( didData2, didLength );

        float expectedHeading = Math::DegreesToRadians( 2.7f );
        float expectedRateOfTurn = Math::DegreesToRadians( (((2.7f - 355.5f + 360.0f) / timespan5Hz) * 60.0f) / 60.0f );

        ASSERT_TRUE( gps.Heading( heading ) );
        ASSERT_TRUE( gps.RateOfTurn( rateOfTurn ) );
        EXPECT_FLOAT_EQ( expectedHeading, heading );
        EXPECT_FLOAT_EQ( expectedRateOfTurn, rateOfTurn );
    }

    // Test4: $PRDID with correct checksum, negative rate of turn, crossing 360-0 degree boundary
    {
        const uint32_t didLength = 28;
        uint8_t didData1[didLength + 1] = "$PRDID,-0.01,-2.66,7.3*4E\r\n";
        uint8_t didData2[didLength + 1] = "$PRDID,0.61,-0.0,359.1*5D\r\n";

        uart.RxData.Add( didData1, didLength );
        MockSystemTick::Wait( Ticks5Hz );
        uart.RxData.Add( didData2, didLength );

        float expectedHeading = Math::DegreesToRadians( 359.1f );
        float expectedRateOfTurn = Math::DegreesToRadians( (((359.1f - 7.3f - 360.0f) / timespan5Hz) * 60.0f) / 60.0f );

        ASSERT_TRUE( gps.Heading( heading ) );
        ASSERT_TRUE( gps.RateOfTurn( rateOfTurn ) );
        EXPECT_FLOAT_EQ( expectedHeading, heading );
        EXPECT_FLOAT_EQ( expectedRateOfTurn, rateOfTurn );
    }
}

TEST_F( TestGPSDriver, TestRMC )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );
    gps.SetGPSType( GPSType::VShip );
    double latitude = 0.0;
    double longitude = 0.0;
    CountShorter satelliteCount = 0;
    PercentageLowShort hdop = 0;
    PositionFixStatus fixStatus = PositionFixStatus::Unknown;
    ASSERT_FALSE( gps.Latitude( latitude ) );
    ASSERT_FALSE( gps.Longitude( longitude ) );
    ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
    ASSERT_FALSE( gps.HDOP( hdop ) );
    ASSERT_FALSE( gps.FixStatus( fixStatus ) );


    // Data obtained from vShip simulator. Note: vShip always has the checksum set to *21 which is incorrect.
    const uint32_t rmcLength = 53;
    uint8_t rmcData[rmcLength + 1] = "$GPRMC,161248,A,2858.257,N,08806.183,W,0.1,0.0,,*21\r\n";

    uart.RxData.Add( rmcData, rmcLength );

    ASSERT_TRUE( gps.Latitude( latitude ) );
    ASSERT_TRUE( gps.Longitude( longitude ) );

    ASSERT_TRUE( gps.SatelliteCount( satelliteCount ) );
    ASSERT_TRUE( gps.HDOP( hdop ) );
    ASSERT_TRUE( gps.FixStatus( fixStatus ) );

    EXPECT_NEAR( 28.97095, latitude, 0.0000005 );
    EXPECT_NEAR( 88.10305, longitude, 0.0000005 );

    // The following values are hard coded in GPSdriver.cpp
    ASSERT_EQ( 10, satelliteCount );
    ASSERT_EQ( PositionFixStatus::Fix3D, fixStatus );
    ASSERT_EQ( 0.5f * PercentageLowShort::Scale, hdop );

    // Check the message timeout
    const uint32_t ExpiryTicksSlow = 4000;
    MockSystemTick::Wait( ExpiryTicksSlow );

    ASSERT_FALSE( gps.Latitude( latitude ) );
    ASSERT_FALSE( gps.Longitude( longitude ) );
    ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
    ASSERT_FALSE( gps.FixStatus( fixStatus ) );
    ASSERT_FALSE( gps.HDOP( hdop ) );
    ASSERT_EQ( gps.Status(), ErrorInvalid );
}


TEST_F( TestGPSDriver, TestSentenceFilteringByGPSType )
{
    MockUSARTDriver uart;
    GPSDriver gps( &uart );

    // Test1: Test the NMEA sentences relating to position ($BIN1, $GPGGA, $GPRMC) are filtered depending on GPS type
    {
        // Data source: Vector V104, V123, V200 - position data from Hemisphere Vector Vx0x GPS, $BIN1 sentence
        const uint8_t bin1Length = 64;
        //                                        B     I     N     01
        uint8_t vectorBIN1[bin1Length] = { '$', 0x42, 0x49, 0x4e, 0x01, 0x00, 0x34, 0x00, 0x00,
                                     0x09, 0xb1, 0x07, 0x5c, 0x33, 0x33, 0x33, 0xd7,
                                     0x22, 0x19, 0x41, 0xe2, 0xc9, 0x66, 0x2e, 0x47,
                                     0xc5, 0x45, 0xc0, 0x25, 0x10, 0x7a, 0x76, 0x6f,
                                     0x92, 0x65, 0x40, 0xe1, 0x90, 0xe4, 0x41, 0x78,
                                     0x89, 0x98, 0x3c, 0x0f, 0xb2, 0x02, 0x3c, 0x7d,
                                     0xdd, 0xe3, 0x3b, 0x55, 0x32, 0x5f, 0x3f, 0x02,
                                     0x00, 0x00, 0x00, 0x2d, 0x13, 0x0d, 0x0a
        };
        // The coordinates should be from on the roof by the pool, with the receiver just blowing in the wind a little
        double vectorLatitude = -43.541234779538868;
        double vectorLongitude = 172.57610629883234;

        // Data source: Generic GPS - position data from generic GPS $GPGGA sentence
        const uint8_t ggaLength = 90;
        uint8_t genericGGAData[ggaLength + 1] = "$GPGGA,040805.30,4332.4720465,S,17234.5659931,E,2,9,0.6,18.752,M,9.087,M,,*4F\r\n";

        double genericLatitude = -43.5412007;
        double genericLongitude = 172.5760999;

        // Data source: vShip simulator - position data from $GPRMC sentence
        const uint32_t rmcLength = 53;
        uint8_t vshipRMCData[rmcLength + 1] = "$GPRMC,161248,A,2858.257,N,08806.183,W,0.1,0.0,,*21\r\n";

        double vshipLatitude = 28.97095;
        double vshipLongitude = 88.10305;


        double latitude = 0.0;
        double longitude = 0.0;
        ASSERT_FALSE( gps.Latitude( latitude ) );
        ASSERT_FALSE( gps.Longitude( longitude ) );

        // TestA: VectorV104
        {
            gps.SetGPSType( GPSType::VectorV104 );

            // Add the unexpected NMEA position sentences
            uart.RxData.Add( genericGGAData, ggaLength );
            uart.RxData.Add( vshipRMCData, rmcLength );

            ASSERT_FALSE( gps.Latitude( latitude ) );
            ASSERT_FALSE( gps.Longitude( longitude ) );

            // Add the expected NMEA position sentence
            uart.RxData.Add( vectorBIN1, bin1Length );

            ASSERT_TRUE( gps.Latitude( latitude ) );
            ASSERT_TRUE( gps.Longitude( longitude ) );
            EXPECT_NEAR( vectorLatitude, latitude, 0.0000005 );
            EXPECT_NEAR( vectorLongitude, longitude, 0.0000005 );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.Latitude( latitude ) );
            ASSERT_FALSE( gps.Longitude( longitude ) );
        }

        // TestB: VectorV123
        {
            gps.SetGPSType( GPSType::VectorV123 );

            // Add the unexpected NMEA position sentences
            uart.RxData.Add( genericGGAData, ggaLength );
            uart.RxData.Add( vshipRMCData, rmcLength );

            ASSERT_FALSE( gps.Latitude( latitude ) );
            ASSERT_FALSE( gps.Longitude( longitude ) );

            // Add the expected NMEA position sentence
            uart.RxData.Add( vectorBIN1, bin1Length );

            ASSERT_TRUE( gps.Latitude( latitude ) );
            ASSERT_TRUE( gps.Longitude( longitude ) );
            EXPECT_NEAR( vectorLatitude, latitude, 0.0000005 );
            EXPECT_NEAR( vectorLongitude, longitude, 0.0000005 );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.Latitude( latitude ) );
            ASSERT_FALSE( gps.Longitude( longitude ) );
        }

        // TestC: VectorV200
        {
            gps.SetGPSType( GPSType::VectorV200 );

            // Add the unexpected NMEA position sentences
            uart.RxData.Add( genericGGAData, ggaLength );
            uart.RxData.Add( vshipRMCData, rmcLength );

            ASSERT_FALSE( gps.Latitude( latitude ) );
            ASSERT_FALSE( gps.Longitude( longitude ) );

            // Add the expected NMEA position sentence
            uart.RxData.Add( vectorBIN1, bin1Length );

            ASSERT_TRUE( gps.Latitude( latitude ) );
            ASSERT_TRUE( gps.Longitude( longitude ) );
            EXPECT_NEAR( vectorLatitude, latitude, 0.0000005 );
            EXPECT_NEAR( vectorLongitude, longitude, 0.0000005 );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.Latitude( latitude ) );
            ASSERT_FALSE( gps.Longitude( longitude ) );
        }

        // TestD: Generic
        {
            gps.SetGPSType( GPSType::Generic );

            // Add the unexpected NMEA position sentences
            uart.RxData.Add( vectorBIN1, bin1Length ); 
            uart.RxData.Add( vshipRMCData, rmcLength );

            ASSERT_FALSE( gps.Latitude( latitude ) );
            ASSERT_FALSE( gps.Longitude( longitude ) );

            // Add the expected NMEA position sentence
            uart.RxData.Add( genericGGAData, ggaLength );

            ASSERT_TRUE( gps.Latitude( latitude ) );
            ASSERT_TRUE( gps.Longitude( longitude ) );
            EXPECT_NEAR( genericLatitude, latitude, 0.0000005 );
            EXPECT_NEAR( genericLongitude, longitude, 0.0000005 );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.Latitude( latitude ) );
            ASSERT_FALSE( gps.Longitude( longitude ) );
        }

        // TestE: VShip
        {
            gps.SetGPSType( GPSType::VShip );

            // Add the unexpected NMEA position sentences
            uart.RxData.Add( vectorBIN1, bin1Length );
            uart.RxData.Add( genericGGAData, ggaLength ); 

            ASSERT_FALSE( gps.Latitude( latitude ) );
            ASSERT_FALSE( gps.Longitude( longitude ) );

            // Add the expected NMEA position sentence
            uart.RxData.Add( vshipRMCData, rmcLength );

            ASSERT_TRUE( gps.Latitude( latitude ) );
            ASSERT_TRUE( gps.Longitude( longitude ) );
            EXPECT_NEAR( vshipLatitude, latitude, 0.0000005 );
            EXPECT_NEAR( vshipLongitude, longitude, 0.0000005 );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 4000;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.Latitude( latitude ) );
            ASSERT_FALSE( gps.Longitude( longitude ) );
        }
    }

    // Test2: Test the NMEA sentences relating to velocity ($BIN1, $GPVTG, $PRMOT) are filtered depending on GPS type
    {
        // Data source: Vector V104, V123, V200 - velocity data from Hemisphere Vector Vx0x GPS, $BIN1 sentence
        const uint8_t bin1Length = 64;
        //                                        B     I     N     01
        uint8_t vectorBIN1[bin1Length] = { '$', 0x42, 0x49, 0x4e, 0x01, 0x00, 0x34, 0x00, 0x00,
                                     0x09, 0xb1, 0x07, 0x5c, 0x33, 0x33, 0x33, 0xd7,
                                     0x22, 0x19, 0x41, 0xe2, 0xc9, 0x66, 0x2e, 0x47,
                                     0xc5, 0x45, 0xc0, 0x25, 0x10, 0x7a, 0x76, 0x6f,
                                     0x92, 0x65, 0x40, 0xe1, 0x90, 0xe4, 0x41, 0x78,
                                     0x89, 0x98, 0x3c, 0x0f, 0xb2, 0x02, 0x3c, 0x7d,
                                     0xdd, 0xe3, 0x3b, 0x55, 0x32, 0x5f, 0x3f, 0x02,
                                     0x00, 0x00, 0x00, 0x2d, 0x13, 0x0d, 0x0a
        };

        float vectorVNorth = 0.018620238f;
        float vectorVEast = 0.00797702f;

        // Data source: Generic GPS - velocity data from generic GPS $GPVTG sentence
        const uint32_t vtgLength = 33;
        uint8_t genericVTGData[vtgLength + 1] = "$GPVTG,4.2,T,0,M,2.2,N,0,K,A*25\r\n";

        float genericVNorth = 1.12873733f;
        float genericVEast = 0.0828892887f;

        // Data source: vShip simulator - velocity data from $PRMOT sentence
        const uint32_t motLength = 25;
        uint8_t vshipMOTData[motLength + 1] = "$PRMOT,1.23,0.4,5.67\r\n";

        float vshipVNorth = 5.67f;
        float vshipVEast = 1.23f;


        float vNorth = 0.0f;
        float vEast = 0.0f;
        ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
        ASSERT_FALSE( gps.VelocityEast( vEast ) );

        // TestA: VectorV104
        {
            gps.SetGPSType( GPSType::VectorV104 );

            // Add the unexpected NMEA velocity sentences
            uart.RxData.Add( genericVTGData, vtgLength );
            uart.RxData.Add( vshipMOTData, motLength );

            ASSERT_FALSE( gps.VelocityNorth( vNorth ) ); 
            ASSERT_FALSE( gps.VelocityEast( vEast ) );

            // Add the expected NMEA velocity sentence
            uart.RxData.Add( vectorBIN1, bin1Length );

            ASSERT_TRUE( gps.VelocityNorth( vNorth ) );
            ASSERT_TRUE( gps.VelocityEast( vEast ) );
            EXPECT_FLOAT_EQ( vectorVNorth, vNorth );
            EXPECT_FLOAT_EQ( vectorVEast, vEast );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
            ASSERT_FALSE( gps.VelocityEast( vEast ) );
        }

        // TestB: VectorV123
        {
            gps.SetGPSType( GPSType::VectorV123 );

            // Add the unexpected NMEA velocity sentences
            uart.RxData.Add( genericVTGData, vtgLength );
            uart.RxData.Add( vshipMOTData, motLength );

            ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
            ASSERT_FALSE( gps.VelocityEast( vEast ) );

            // Add the expected NMEA velocity sentence
            uart.RxData.Add( vectorBIN1, bin1Length );

            ASSERT_TRUE( gps.VelocityNorth( vNorth ) );
            ASSERT_TRUE( gps.VelocityEast( vEast ) );
            EXPECT_FLOAT_EQ( vectorVNorth, vNorth );
            EXPECT_FLOAT_EQ( vectorVEast, vEast );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
            ASSERT_FALSE( gps.VelocityEast( vEast ) );
        }

        // TestC: VectorV200
        {
            gps.SetGPSType( GPSType::VectorV200 );

            // Add the unexpected NMEA velocity sentences
            uart.RxData.Add( genericVTGData, vtgLength );
            uart.RxData.Add( vshipMOTData, motLength );

            ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
            ASSERT_FALSE( gps.VelocityEast( vEast ) );

            // Add the expected NMEA velocity sentence
            uart.RxData.Add( vectorBIN1, bin1Length );

            ASSERT_TRUE( gps.VelocityNorth( vNorth ) );
            ASSERT_TRUE( gps.VelocityEast( vEast ) );
            EXPECT_FLOAT_EQ( vectorVNorth, vNorth );
            EXPECT_FLOAT_EQ( vectorVEast, vEast );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
            ASSERT_FALSE( gps.VelocityEast( vEast ) );
        }

        // TestD: Generic
        {
            gps.SetGPSType( GPSType::Generic );

            // Add the unexpected NMEA velocity sentences
            uart.RxData.Add( vectorBIN1, bin1Length ); 
            uart.RxData.Add( vshipMOTData, motLength );

            ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
            ASSERT_FALSE( gps.VelocityEast( vEast ) );

            // Add the expected NMEA velocity sentence
            uart.RxData.Add( genericVTGData, vtgLength );

            ASSERT_TRUE( gps.VelocityNorth( vNorth ) );
            ASSERT_TRUE( gps.VelocityEast( vEast ) );
            EXPECT_FLOAT_EQ( genericVNorth, vNorth );
            EXPECT_FLOAT_EQ( genericVEast, vEast );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
            ASSERT_FALSE( gps.VelocityEast( vEast ) );
        }

        // TestE: VShip
        {
            gps.SetGPSType( GPSType::VShip );

            // Add the unexpected NMEA velocity sentences
            uart.RxData.Add( vectorBIN1, bin1Length );
            //uart.RxData.Add( genericVTGData, vtgLength );

            ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
            ASSERT_FALSE( gps.VelocityEast( vEast ) );

            // Add the expected NMEA velocity sentence
            uart.RxData.Add( vshipMOTData, motLength );

            ASSERT_TRUE( gps.VelocityNorth( vNorth ) );
            ASSERT_TRUE( gps.VelocityEast( vEast ) );
            EXPECT_FLOAT_EQ( vshipVNorth, vNorth );
            EXPECT_FLOAT_EQ( vshipVEast, vEast );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 4000;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.VelocityNorth( vNorth ) );
            ASSERT_FALSE( gps.VelocityEast( vEast ) );
        }
    }

    // Test3: Test the NMEA sentences relating to heading ($PSAT,HPR, $HEHDT, $PRDID) are filtered depending on GPS type
    {
        // Data source: Vector V104, V123, V200 - heading data from Hemisphere Vector Vx0x GPS, $PSAT,HPR sentence
        const uint32_t hprLength = 43;
        uint8_t vectorHPRData[hprLength + 1] = "$PSAT,HPR,182332.00,143.55,-2.05,2.3,N*36\r\n";

        float vectorHeading = 2.50542014124f;

        // Data source: Generic GPS - heading data from generic GPS $HEHDT sentence
        const uint32_t hdtLength = 17;
        uint8_t genericHDTData[hdtLength + 1] = "$GPHDT,0.9,T*3C\r\n";

        float genericHeading = 0.0157079622f;

        // Data source: vShip simulator - heading data from $PRDID sentence
        const uint32_t didLength = 26;
        uint8_t vshipDIDData[didLength + 1] = "$PRDID,-1.74,1.53,251.9,\r\n";

        float vshipHeading = 4.3964844f;

        float heading = 0.0f;
        ASSERT_FALSE( gps.Heading( heading ) );

        // TestA: VectorV104
        {
            gps.SetGPSType( GPSType::VectorV104 );

            // Add the unexpected NMEA heading sentences
            uart.RxData.Add( genericHDTData, hdtLength );
            uart.RxData.Add( vshipDIDData, didLength );

            ASSERT_FALSE( gps.Heading( heading ) );

            // Add the expected NMEA heading sentence
            uart.RxData.Add( vectorHPRData, hprLength );

            ASSERT_TRUE( gps.Heading( heading ) );
            EXPECT_FLOAT_EQ( vectorHeading, heading );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.Heading( heading ) );
        }

        // TestB: VectorV123
        {
            gps.SetGPSType( GPSType::VectorV123 );

            // Add the unexpected NMEA heading sentences
            uart.RxData.Add( genericHDTData, hdtLength );
            uart.RxData.Add( vshipDIDData, didLength );

            ASSERT_FALSE( gps.Heading( heading ) );

            // Add the expected NMEA heading sentence
            uart.RxData.Add( vectorHPRData, hprLength );

            ASSERT_TRUE( gps.Heading( heading ) );
            EXPECT_FLOAT_EQ( vectorHeading, heading );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.Heading( heading ) );
        }

        // TestC: VectorV200
        {
            gps.SetGPSType( GPSType::VectorV200 );

            // Add the unexpected NMEA heading sentences
            uart.RxData.Add( genericHDTData, hdtLength );
            uart.RxData.Add( vshipDIDData, didLength );

            ASSERT_FALSE( gps.Heading( heading ) );

            // Add the expected NMEA heading sentence
            uart.RxData.Add( vectorHPRData, hprLength );

            ASSERT_TRUE( gps.Heading( heading ) );
            EXPECT_FLOAT_EQ( vectorHeading, heading );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.Heading( heading ) );
        }

        // TestD: Generic
        {
            gps.SetGPSType( GPSType::Generic );

            // Add the unexpected NMEA heading sentences
            uart.RxData.Add( vectorHPRData, hprLength );
            uart.RxData.Add( vshipDIDData, didLength );

            ASSERT_FALSE( gps.Heading( heading ) );

            // Add the expected NMEA heading sentence
            uart.RxData.Add( genericHDTData, hdtLength );

            ASSERT_TRUE( gps.Heading( heading ) );
            EXPECT_FLOAT_EQ( genericHeading, heading );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 400;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.Heading( heading ) );
        }

        // TestE: VShip
        {
            gps.SetGPSType( GPSType::VShip );

            // Add the unexpected NMEA heading sentences
            uart.RxData.Add( vectorHPRData, hprLength );
            uart.RxData.Add( genericHDTData, hdtLength );

            ASSERT_FALSE( gps.Heading( heading ) );

            // Add the expected NMEA heading sentence
            uart.RxData.Add( vshipDIDData, didLength );

            ASSERT_TRUE( gps.Heading( heading ) );
            EXPECT_FLOAT_EQ( vshipHeading, heading );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 4000;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.Heading( heading ) );
        }
    }

    // Test4: Test the NMEA sentences relating to GPS quality of service ($BIN2, $GPGGA, $GPRMC) are filtered depending on GPS type
    {
        // Data source: Vector V104, V123, V200 - quality of service data from Hemisphere Vector Vx0x GPS, $BIN1 and BIN2 sentences
        const uint8_t bin1Length = 64;
        //                                        B     I     N     01
        uint8_t vectorBIN1[bin1Length] = { '$', 0x42, 0x49, 0x4e, 0x01, 0x00, 0x34, 0x00, 0x00,
                                     0x09, 0xb1, 0x07, 0x5c, 0x33, 0x33, 0x33, 0xd7,
                                     0x22, 0x19, 0x41, 0xe2, 0xc9, 0x66, 0x2e, 0x47,
                                     0xc5, 0x45, 0xc0, 0x25, 0x10, 0x7a, 0x76, 0x6f,
                                     0x92, 0x65, 0x40, 0xe1, 0x90, 0xe4, 0x41, 0x78,
                                     0x89, 0x98, 0x3c, 0x0f, 0xb2, 0x02, 0x3c, 0x7d,
                                     0xdd, 0xe3, 0x3b, 0x55, 0x32, 0x5f, 0x3f, 0x02,
                                     0x00, 0x00, 0x00, 0x2d, 0x13, 0x0d, 0x0a
        };
        
        const uint8_t bin2Length = 28;
        //                                  B     I     N     02
        uint8_t vectorBIN2[bin2Length] = { '$', 0x42, 0x49, 0x4e, 0x02, 0x00, 0x10, 0x00, 0x01,
                                     0x2e, 0x82, 0xc0, 0x01, 0x2e, 0x82, 0xc0, 0x12,
                                     0x00, 0x09, 0x00, 0x0d, 0x00, 0xe3, 0x49, 0x36,
                                     0x04, 0x0d, 0x0a
        };

        CountShorter vectorSatelliteCount = 9;
        float vectorHdop = 0.9f;

        // Data source: Generic - quality of service data from $GPGGA sentence
        const uint8_t ggaLength = 80;
        uint8_t genericGGAData[ggaLength + 1] = "$GPGGA,040805.30,4332.4720465,S,17234.5659931,E,2,4,0.6,18.752,M,9.087,M,,*42\r\n";

        CountShorter genericSatelliteCount = 4;
        float genericHdop = 0.6f;

        // Data source: VShip - quality of service data is hard coded when the from $GPRMC sentence is received
        const uint32_t rmcLength = 53;
        uint8_t vshipRMCData[rmcLength + 1] = "$GPRMC,161248,A,2858.257,N,08806.183,W,0.1,0.0,,*21\r\n";

        CountShorter vshipSatelliteCount = 10;
        float vshipHdop = 0.5f;


        CountShorter satelliteCount = 0;
        PercentageLowShort hdop = 0;

        ASSERT_FALSE( gps.SatelliteCount( satelliteCount) );
        ASSERT_FALSE( gps.HDOP( hdop ) );

        // TestA: VectorV104
        {
            gps.SetGPSType( GPSType::VectorV104 );

            // Add the unexpected NMEA quality of service sentences
            uart.RxData.Add( genericGGAData, ggaLength );
            uart.RxData.Add( vshipRMCData, rmcLength );

            ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_FALSE( gps.HDOP( hdop ) );

            // Add the expected NMEA quality of service sentence
            uart.RxData.Add( vectorBIN1, bin1Length ); 
            uart.RxData.Add( vectorBIN2, bin2Length );

            ASSERT_TRUE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_TRUE( gps.HDOP( hdop ) );
            EXPECT_EQ( vectorSatelliteCount, satelliteCount );
            EXPECT_EQ( vectorHdop * PercentageLowShort::Scale, hdop );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 4000;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_FALSE( gps.HDOP( hdop ) );
        }

        // TestB: VectorV123
        {
            gps.SetGPSType( GPSType::VectorV123 );

            // Add the unexpected NMEA quality of service sentences
            uart.RxData.Add( genericGGAData, ggaLength );
            uart.RxData.Add( vshipRMCData, rmcLength );

            ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_FALSE( gps.HDOP( hdop ) );

            // Add the expected NMEA quality of service sentence
            uart.RxData.Add( vectorBIN1, bin1Length );
            uart.RxData.Add( vectorBIN2, bin2Length );

            ASSERT_TRUE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_TRUE( gps.HDOP( hdop ) );
            EXPECT_EQ( vectorSatelliteCount, satelliteCount );
            EXPECT_EQ( vectorHdop * PercentageLowShort::Scale, hdop );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 4000;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_FALSE( gps.HDOP( hdop ) );
        }

        // TestC: VectorV200
        {
            gps.SetGPSType( GPSType::VectorV200 );

            // Add the unexpected NMEA quality of service sentences
            uart.RxData.Add( genericGGAData, ggaLength );
            uart.RxData.Add( vshipRMCData, rmcLength );

            ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_FALSE( gps.HDOP( hdop ) );

            // Add the expected NMEA quality of service sentence
            uart.RxData.Add( vectorBIN1, bin1Length ); 
            uart.RxData.Add( vectorBIN2, bin2Length );

            ASSERT_TRUE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_TRUE( gps.HDOP( hdop ) );
            EXPECT_EQ( vectorSatelliteCount, satelliteCount );
            EXPECT_EQ( vectorHdop * PercentageLowShort::Scale, hdop );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 4000;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_FALSE( gps.HDOP( hdop ) );
        }

        // TestD: Generic
        {
            gps.SetGPSType( GPSType::Generic );

            // Add the unexpected NMEA quality of service sentences
            uart.RxData.Add( vectorBIN1, bin1Length ); 
            uart.RxData.Add( vectorBIN2, bin2Length );
            uart.RxData.Add( vshipRMCData, rmcLength );

            ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_FALSE( gps.HDOP( hdop ) );

            // Add the expected NMEA quality of service sentence
            uart.RxData.Add( genericGGAData, ggaLength );

            ASSERT_TRUE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_TRUE( gps.HDOP( hdop ) );
            EXPECT_EQ( genericSatelliteCount, satelliteCount );
            EXPECT_EQ( genericHdop * PercentageLowShort::Scale, hdop );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 4000;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_FALSE( gps.HDOP( hdop ) );
        }

        // TestE: VShip
        {
            gps.SetGPSType( GPSType::VShip );

            // Add the unexpected NMEA quality of service sentences
            uart.RxData.Add( vectorBIN1, bin1Length ); 
            uart.RxData.Add( vectorBIN2, bin2Length );
            uart.RxData.Add( genericGGAData, ggaLength );

            ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_FALSE( gps.HDOP( hdop ) );

            // Add the expected NMEA quality of service sentence
            uart.RxData.Add( vshipRMCData, rmcLength );

            ASSERT_TRUE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_TRUE( gps.HDOP( hdop ) );
            EXPECT_EQ( vshipSatelliteCount, satelliteCount );
            EXPECT_EQ( vshipHdop * PercentageLowShort::Scale, hdop );

            // Timeout the NMEA data
            const uint32_t ExpiryTicks = 4000;
            MockSystemTick::Wait( ExpiryTicks );

            ASSERT_FALSE( gps.SatelliteCount( satelliteCount ) );
            ASSERT_FALSE( gps.HDOP( hdop ) );
        }
    }
}
