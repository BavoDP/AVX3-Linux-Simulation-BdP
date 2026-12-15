/// Unit tests for ISL28023ADCDriver
///
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Dummies/MockI2CDriver.h"

#include "HJHAL/ISL28023ADCDriver.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types::HJTypes;


// Types

// ISL28023 Register numbers
enum RegisterAddress : uint8_t
{
    READ_VBUS = 0x8B,
    READ_VSENSE = 0xD6,
    READ_VBUS_AUX = 0xE1,
    READ_VSENSE_AUX = 0xE0,
    READ_TEMP = 0x8D,
    SET_DPM_MODE = 0xD2,
    OVER_VOLTAGE_THRESHOLD_REGISTER = 0xDA,
    UNDER_VOLTAGE_THRESHOLD_REGISTER = 0xDB,
    CONFIGURE_INTERRUPTS_REGISTER = 0xDD,
    FORCE_FEEDTHROUGH_ALERT_REGISTER = 0xDE,
    SMBALERT_MASK_REGISTER = 0x1B,
    SMBALERT2_MASK_REGISTER = 0xDF,
    STATUS_VOUT_REGISTER = 0x7A,
    CONFIGURE_EXTERNAL_CLOCK = 0xE5,
};


class TestISL28023ADCDriver : public testing::Test
{
public:
    // NOTE: No Async Read Tests yet - when we add them, we'll need a Callback...

protected:
    static const uint16_t _I2CAddress = (uint16_t)0b1001000;
    static const uint8_t _StandardDPMMode = 0x0F;

    static const uint32_t _ReadBit = 1;
    static const uint32_t _WriteBit = 0;

    void SetRxData( ByteMinQueue<MockI2CDriver::BufferSize>& rxData, RegisterAddress channel, uint16_t reading )
    {
        uint8_t data[MockI2CDriver::BufferSize];
        uint32_t dataIndex = 0;

        data[dataIndex++] = (uint8_t)( _I2CAddress << 1 ) | _ReadBit;
        data[dataIndex++] = 0x00;
        data[dataIndex++] = SET_DPM_MODE;
        data[dataIndex++] = _StandardDPMMode;
        // This device reads data BIG-Endian
        data[dataIndex++] = (uint8_t)( _I2CAddress << 1 ) | _ReadBit;
        data[dataIndex++] = 0x00;
        data[dataIndex++] = channel;
        data[dataIndex++] = (uint8_t)( reading >> 8 );
        data[dataIndex++] = (uint8_t)( reading >> 0 );

        rxData.Add( data, dataIndex );
    }

};


TEST_F( TestISL28023ADCDriver, TestReadVBus )
{
    MockI2CDriver i2c;
    ISL28023ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, ISL28023ADCDriver::Alert::None, ISL28023ADCDriver::Alert::None );

    const uint16_t channel = (uint16_t)ISL28023ADCDriver::Channel::READ_VBUS;
    const RegisterAddress regAddress = RegisterAddress::READ_VBUS;
    int32_t value;

    // 16-bit unsigned value; 1mV / bit
    value = ADCDriver::BaseFSD;
    {
        int32_t reading = 0;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_EQ( reading, value );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( reading, VoltageBipolarLong::FromConstant( 65.535f ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
    value = 0;
    {
        int32_t reading = 0;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_EQ( reading, value );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( reading, VoltageBipolarLong::FromConstant( 0 ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
    value = 32767;
    {
        int32_t reading = 0;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_EQ( reading, value );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        // Floats and Doubles are really annoying when trying to check them against integer math...
        // Apparently VoltageBipolarLong::FromConstant( 32.767000f ) evaluates to 32766998
        EXPECT_NEAR( reading, VoltageBipolarLong::FromConstant( 32.767f ), 4 );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
}

TEST_F( TestISL28023ADCDriver, TestReadVSense )
{
    MockI2CDriver i2c;
    ISL28023ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, ISL28023ADCDriver::Alert::None, ISL28023ADCDriver::Alert::None );

    const uint16_t channel = (uint16_t)ISL28023ADCDriver::Channel::READ_VSENSE;
    const RegisterAddress regAddress = RegisterAddress::READ_VSENSE;
    int32_t value;

    // 16-bit signed value; 2.5uV / bit, scaled to 1 uV / bit - NOTE that the scaling means this can go ABOVE the nominal signed FSD of 32767!
    value = ADCDriver::BaseFSD / 2;
    {
        int32_t reading = 0;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_EQ( reading, 81917 );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( reading, VoltageBipolarLong::FromConstant( 0.081917f ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
    value = 0;
    {
        int32_t reading = 0;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_EQ( reading, value );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( reading, VoltageBipolarLong::FromConstant( 0 ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
    value = -32768;
    {
        int32_t reading = 0;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_EQ( reading, -81920 );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( reading, VoltageBipolarLong::FromConstant( -0.081920f ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
}

TEST_F( TestISL28023ADCDriver, TestReadVBusAux )
{
    MockI2CDriver i2c;
    ISL28023ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, ISL28023ADCDriver::Alert::None, ISL28023ADCDriver::Alert::None );

    const uint16_t channel = (uint16_t)ISL28023ADCDriver::Channel::READ_VBUS_AUX;
    const RegisterAddress regAddress = RegisterAddress::READ_VBUS_AUX;
    int32_t value;

    // 16-bit unsigned value; 100uV / bit, scaled to 1 mV / bit.  Range is (usually) 0 to Vcc.
    value = ADCDriver::BaseFSD;
    {
        int32_t reading = 0;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_EQ( reading, 6553 );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        // We lose the last digit 'cos of the scaling...
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( reading, VoltageBipolarLong::FromConstant( 6.553f ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
    value = 0;
    {
        int32_t reading = 0;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        EXPECT_EQ( reading, value );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( reading, VoltageBipolarLong::FromConstant( 0 ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
    value = ADCDriver::BaseFSD / 2;
    {
        int32_t reading = 0;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.Read( channel, reading ) );
        // We lose the last digit 'cos of the scaling...
        EXPECT_EQ( reading, 3276 );
        EXPECT_EQ( ErrorOK, driver.Status() );
        ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
        EXPECT_EQ( reading, driver.ChannelDiagnostics( channel )->LastReadValue );
    }
    {
        VoltageBipolarLong reading = VoltageBipolarLong::NotFitted;
        SetRxData( i2c.RxData, regAddress, value );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( reading, VoltageBipolarLong::FromConstant( 3.276f ) );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
}
