/// Unit tests for AD7327ADCDriver
///
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Dummies/MockSPIDriver.h"
#include "HJHAL/Dummies/MockGPIODriver.h"

#include "HJHAL/Dummies/MockHAL.mock.h"
#include "HJHAL/AD7327ADCDriver.h"
#include "HJHAL/HAL.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;


// Types

class TestAD7327ADCDriver : public testing::Test
{
public:
    TestAD7327ADCDriver() :
        _spi( 0 )
    { }

    void SetUp() override
    {
        MockHAL::ADCDriverIsBipolar = true;
    }

    // NOTE: No Async Read Tests for this device - it doesn't support that function

protected:
    const uint8_t _DefaultRange1[2] = { 0b1010'0000, 0b0000'0000 };
    const uint8_t _DefaultRange2[2] = { 0b1100'0000, 0b0000'0000 };
    void CreateReadCommand( uint32_t channel, bool isUnipolarRange, uint8_t( &command )[2] )
    {
        command[0] = 0b1000'0000 | ( ( channel & 0x07 ) << 2 );
        command[1] = isUnipolarRange ? 0b0011'0000
                                     : 0b0001'0000;
    }

    void LoadResponse( uint16_t data )
    {
        uint8_t* pdata = (uint8_t*)&data;
        _spi.RxData.Add( &pdata[1], 1 );
        _spi.RxData.Add( &pdata[0], 1 );
    }

    template<uint32_t N>
    void CheckTransmission( const uint8_t( &expectedTransmission )[N] )
    {
        uint8_t actualTransmission[N];
        ASSERT_GE( _spi.TxData.Count(), N );
        _spi.TxData.Remove( actualTransmission, N );
        for ( int i = 0; i < N; ++i )
        {
            ASSERT_EQ( expectedTransmission[i], actualTransmission[i] );
        }
    }

    void ClearTransmissionQueue()
    {
        _spi.TxData.Reset();
    }

    MockSPIDriver _spi;
    MockGPIODriver _gpioPort;
    const uint32_t _csPin = 1;
};


TEST_F( TestAD7327ADCDriver, TestReadVBasic )
{
    AD7327ADCDriver driver( _spi, _gpioPort,_csPin );
    CheckTransmission( _DefaultRange1 );
    CheckTransmission( _DefaultRange2 );
    uint8_t readCommand[2];
    CreateReadCommand( 0, false, readCommand );
    CheckTransmission( readCommand );

    const uint16_t channel = 0;
    int32_t value;
    int32_t denormalisedValue;

    // This is a SIGNED ADC - i.e -32768 to 32767 (Normalised)
    value = ADCDriver::BaseFSD / 2;
    denormalisedValue = driver.DenormaliseADCReading( (HWMap::ADCChannel) channel, value );
    {
        int32_t reading = 0;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_EQ( reading, value );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( reading, VoltageBipolarLong::FromConstant( 10 ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }

    value = ADCDriver::BaseFSD / -2 - 1;
    denormalisedValue = driver.DenormaliseADCReading( (HWMap::ADCChannel) channel, value );
    {
        int32_t reading = 0;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_EQ( reading, value );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( reading, VoltageBipolarLong::FromConstant( -10 ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }

    value = 0;
    denormalisedValue = driver.DenormaliseADCReading( (HWMap::ADCChannel) channel, value );
    {
        int32_t reading = 0;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_EQ( reading, value );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( reading, VoltageBipolarLong::FromConstant( 0 ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }

    value = 6689;
    denormalisedValue = driver.DenormaliseADCReading( (HWMap::ADCChannel) channel, value );
    {
        int32_t reading = 0;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_NEAR( reading, value, 10 );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    auto expectedVoltage = VoltageBipolarLong::FromConstant( driver.FullScaleVoltage( channel ).ToFloat() * value / ( ADCDriver::BaseFSD / 2 ) );
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_NEAR( reading, expectedVoltage, VoltageBipolarLong::FromConstant( 0.01 ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
}

TEST_F( TestAD7327ADCDriver, TestChangeRange )
{
    AD7327ADCDriver driver( _spi, _gpioPort, _csPin );
    CheckTransmission( _DefaultRange1 );
    CheckTransmission( _DefaultRange2 );
    uint8_t readCommand[2];
    CreateReadCommand( 0, false, readCommand );
    CheckTransmission( readCommand );

    uint16_t channel;
    int32_t value;
    int32_t denormalisedValue;

    // Set Channel 1 to +/-2.5 V range
    channel = 1;
    LoadResponse( 0 );
    LoadResponse( 0x0000 + ( channel << 13 ) );
    driver.ConfigureInput( channel, Voltage::FromConstant( 2 ), true );
    CheckTransmission( { 0b1010'0100, 0b0000'0000 } );
    CreateReadCommand( channel, false, readCommand );
    CheckTransmission( readCommand );

    // Roughly half way in the positive range
    value = 16383;
    denormalisedValue = driver.DenormaliseADCReading( (HWMap::ADCChannel) channel, value );
    // Do some readings...
    {
        int32_t reading = 0;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_NEAR( reading, value, 10 );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    auto expectedVoltage = VoltageBipolarLong::FromConstant( driver.FullScaleVoltage( channel ).ToFloat() * value / ( ADCDriver::BaseFSD / 2 ) );
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_NEAR( reading, expectedVoltage, VoltageBipolarLong::FromConstant( 0.01 ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
    ClearTransmissionQueue();

    // Set Channel 2 to +/-5 V range
    channel = 2;
    LoadResponse( 0 );
    LoadResponse( 0x0000 + ( channel << 13 ) );
    driver.ConfigureInput( channel, Voltage::FromConstant( 4 ), true );
    // Check that Channel 1 is still set to +/-2.5 V!
    CheckTransmission( { 0b1010'0100, 0b1000'0000 } );
    CreateReadCommand( channel, false, readCommand );
    CheckTransmission( readCommand );

    // Do some readings...
    {
        int32_t reading = 0;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_NEAR( reading, value, 10 );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    expectedVoltage = VoltageBipolarLong::FromConstant( driver.FullScaleVoltage( channel ).ToFloat() * value / ( ADCDriver::BaseFSD / 2 ) );
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_NEAR( reading, expectedVoltage, VoltageBipolarLong::FromConstant( 0.01 ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
    ClearTransmissionQueue();

    // Set Channel 3 to 0 - +10 V range
    channel = 3;
    LoadResponse( 0 );
    LoadResponse( 0x0000 + ( channel << 13 ) );
    driver.ConfigureInput( channel, Voltage::FromConstant( 10 ), false );
    // Check that Channel 1 and 2 are still set correctly!
    CheckTransmission( { 0b1010'0100, 0b1110'0000 } );
    CreateReadCommand( channel, true, readCommand );
    CheckTransmission( readCommand );

    // Do some readings...
    // We need to DOUBLE the ADC count to get the same reading as the +/-10 V range - this range works on 0 to 8191 FSD
    value *=2;
    denormalisedValue = driver.DenormaliseADCReading( (HWMap::ADCChannel) channel, value );
    {
        int32_t reading = 0;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_NEAR( reading, value, 10 );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        LoadResponse( ( denormalisedValue & 0x1FFF ) + ( channel << 13 ) );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_NEAR( reading, VoltageBipolarLong::FromConstant( 10.0f * value / 32767 ), VoltageBipolarLong::FromConstant( 0.01 ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
    ClearTransmissionQueue();
}
