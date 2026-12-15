/// Unit tests for AD575xAACDriver
///
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Dummies/MockSPIDriver.h"
#include "HJHAL/Dummies/MockGPIODriver.h"

#include "HJHAL/AD575xAACDriver.h"
#include "HamRTime/Macros.h"

using namespace HamJet::Drivers;


// Types

class TestAD575xAACDriver : public testing::Test
{
protected:
    // D11 should always be 0 and D12 should always be 1.
    static constexpr uint8_t _MockResponse[] = { 0x10, 0x00 };

    template<uint32_t N>
    void LoadResponse( MockSPIDriver& spi, const uint8_t( &response )[N] )
    {
        spi.RxData.Add( response, N );
    }

    template<uint32_t N>
    void CheckTransmission( MockSPIDriver& spi, const uint8_t( &expectedTransmission )[N] )
    {
        uint8_t actualTransmission[N];
        ASSERT_GE( spi.TxData.Count(), N );
        spi.TxData.Remove( actualTransmission, N );
        HJ_ASSERT_DATA_EQ( expectedTransmission, actualTransmission, N );
    }
};

TEST_F( TestAD575xAACDriver, TestUnconfiguredConfig )
{
    uint8_t mockAddress = 0;
    MockSPIDriver spi( 0 );
    MockGPIODriver csPort;
    uint32_t csPin = 0;
    AD575xAACDriver::Config mockConfig = AD575xAACDriver::Unconfigured;

    LoadResponse( spi, _MockResponse );
    AD575xAACDriver driver( mockAddress, spi, csPort, csPin, mockConfig );
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, driver.Status() );

    uint8_t expectedTransmission[] = { 0x10, 0x00 };
    CheckTransmission( spi, expectedTransmission );

    LoadResponse( spi, _MockResponse );
    EXPECT_FALSE( driver.Enable( 0, true ) );
    uint8_t expectedConfigureTransmission[] = { 0x10, 0x00 };
    CheckTransmission( spi, expectedConfigureTransmission );
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, driver.Status() );
}

TEST_F( TestAD575xAACDriver, TestConfigAtConstruction )
{
    uint8_t mockAddress = 0;
    MockSPIDriver spi( 0 );
    MockGPIODriver csPort;
    uint32_t csPin = 0;
    AD575xAACDriver::Config mockConfig = AD575xAACDriver::Output0to5V;

    LoadResponse( spi, _MockResponse );
    AD575xAACDriver driver( mockAddress, spi, csPort, csPin, mockConfig );
    EXPECT_EQ( ErrorNo::ErrorOK, driver.Status() );

    uint8_t expectedTransmission[] = { 0x12, 0x80 };
    CheckTransmission( spi, expectedTransmission );
}

TEST_F( TestAD575xAACDriver, TestZeroToFiveVolts )
{
    uint8_t mockAddress = 0;
    MockSPIDriver spi( 0 );
    MockGPIODriver csPort;
    uint32_t csPin = 0;
    AD575xAACDriver::Config mockConfig = AD575xAACDriver::Unconfigured;

    LoadResponse( spi, _MockResponse );
    AD575xAACDriver driver( mockAddress, spi, csPort, csPin, mockConfig );
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, driver.Status() );

    uint8_t expectedConstructionTransmission[] = { 0x10, 0x00 };
    CheckTransmission( spi, expectedConstructionTransmission );

    // A reconfigure will result in two TX/RX
    // One to disable the output with the existing config, the next to reconfigure (and optionally re-enable)
    LoadResponse( spi, _MockResponse );
    LoadResponse( spi, _MockResponse );
    HamJet::Types::HJTypes::Voltage maxVoltage( 4500 );
    EXPECT_TRUE( driver.ConfigureOutput( 0, maxVoltage, false ) );
    uint8_t expectedConfigureTransmission[] = { 0x10, 0x00, 0x12, 0x80 };
    CheckTransmission( spi, expectedConfigureTransmission );
    EXPECT_EQ( ErrorNo::ErrorOK, driver.Status() );
    EXPECT_EQ( 5000, maxVoltage );

    LoadResponse( spi, _MockResponse );
    EXPECT_TRUE( driver.Enable( 0, true ) );
    uint8_t expectedEnableTransmission[] = { 0x12, 0xA0 };
    CheckTransmission( spi, expectedEnableTransmission );
    EXPECT_EQ( ErrorNo::ErrorOK, driver.Status() );
}

TEST_F( TestAD575xAACDriver, TestZeroToTenVolts )
{
    uint8_t mockAddress = 0;
    MockSPIDriver spi( 0 );
    MockGPIODriver csPort;
    uint32_t csPin = 0;
    AD575xAACDriver::Config mockConfig = AD575xAACDriver::Unconfigured;

    LoadResponse( spi, _MockResponse );
    AD575xAACDriver driver( mockAddress, spi, csPort, csPin, mockConfig );
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, driver.Status() );

    uint8_t expectedConstructionTransmission[] = { 0x10, 0x00 };
    CheckTransmission( spi, expectedConstructionTransmission );

    // A reconfigure will result in two TX/RX
    // One to disable the output with the existing config, the next to reconfigure (and optionally re-enable)
    LoadResponse( spi, _MockResponse );
    LoadResponse( spi, _MockResponse );
    HamJet::Types::HJTypes::Voltage maxVoltage( 9000 );
    EXPECT_TRUE( driver.ConfigureOutput( 0, maxVoltage, false ) );
    uint8_t expectedConfigureTransmission[] = { 0x10, 0x00, 0x13, 0x00 };
    CheckTransmission( spi, expectedConfigureTransmission );
    EXPECT_EQ( ErrorNo::ErrorOK, driver.Status() );
    EXPECT_EQ( 10000, maxVoltage );

    LoadResponse( spi, _MockResponse );
    EXPECT_TRUE( driver.Enable( 0, true ) );
    uint8_t expectedEnableTransmission[] = { 0x13, 0x20 };
    CheckTransmission( spi, expectedEnableTransmission );
    EXPECT_EQ( ErrorNo::ErrorOK, driver.Status() );
}

TEST_F( TestAD575xAACDriver, TestFourToTwentyMilliAmps )
{
    uint8_t mockAddress = 0;
    MockSPIDriver spi( 0 );
    MockGPIODriver csPort;
    uint32_t csPin = 0;
    AD575xAACDriver::Config mockConfig = (AD575xAACDriver::Config)( AD575xAACDriver::Config::Output0to5V + AD575xAACDriver::Config::InitialDisabled );

    LoadResponse( spi, _MockResponse );
    AD575xAACDriver driver( mockAddress, spi, csPort, csPin, mockConfig );
    EXPECT_EQ( ErrorNo::ErrorOK, driver.Status() );

    uint8_t expectedConstructionTransmission[] = { 0x12, 0x80 };
    CheckTransmission( spi, expectedConstructionTransmission );

    // A reconfigure will result in two TX/RX
    // One to disable the output with the existing config, the next to reconfigure (and optionally re-enable)
    LoadResponse( spi, _MockResponse );
    LoadResponse( spi, _MockResponse );
    HamJet::Types::HJTypes::CurrentUltraLow minCurrent( 5000 );
    HamJet::Types::HJTypes::CurrentUltraLow maxCurrent( 15000 );
    EXPECT_TRUE( driver.ConfigureOutput( 0, minCurrent, maxCurrent ) );
    uint8_t expectedConfigureTransmission[] = { 0x12, 0x80, 0x10, 0x08 };
    CheckTransmission( spi, expectedConfigureTransmission );
    EXPECT_EQ( ErrorNo::ErrorOK, driver.Status() );
    EXPECT_EQ( 4000, minCurrent );
    EXPECT_EQ( 20000, maxCurrent );

    LoadResponse( spi, _MockResponse );
    EXPECT_TRUE( driver.Enable( 0, true ) );
    uint8_t expectedEnableTransmission[] = { 0x10, 0x28 };
    CheckTransmission( spi, expectedEnableTransmission );
    EXPECT_EQ( ErrorNo::ErrorOK, driver.Status() );
}
