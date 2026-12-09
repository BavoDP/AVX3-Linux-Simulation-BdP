/// Unit tests for ADS1015ADCDriver
///
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Timing/TimerManager.h"
#include "HJHAL/Dummies/MockI2CDriver.h"

#include "HJHAL/ADS1015ADCDriver.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Types

class TestADS1015ADCDriver : public testing::Test
{

public:
    void ReadCompleteCallback( bool success, int32_t reading )
    {
        _readCompleteCalled = true;
        _asyncReading = reading;
        _asyncReadingSuccess = success;
    }

protected:
    static const uint16_t _I2CAddress = (uint16_t)0b1001000;
    static const uint32_t _StandardSampleTime = 303030;
    static constexpr float _StandardFullScaleRange = 4.096f;
    static constexpr Voltage _StandardFullScaleVoltage = Voltage::FromConstant( _StandardFullScaleRange );
    static const uint8_t _StandardPGA = (uint8_t)0b001;
    static const uint8_t _StandardDR = (uint8_t)0b110;
    static const uint8_t _ConversionRegisterAddress = 0;
    static const uint8_t _ConfigRegisterAddress = 1;

    static const uint32_t _ReadBit = 1;
    static const uint32_t _WriteBit = 0;

    static const uint16_t _StandardConfig = ( _StandardPGA << 9 ) | ( 1 << 8 ) | ( _StandardDR << 5 );

    void SetRxData( ByteMinQueue<MockI2CDriver::BufferSize>& rxData, uint16_t readingUnNormalised,
                    uint32_t notReadyReadCount = 0, bool skipConfig = false, bool skipConversion = false )
    {
        uint16_t configRegisterReady = _StandardConfig | ( 1 << 15 );
        uint16_t configRegisterNotReady = _StandardConfig | ( 0 << 15 );

        uint8_t data[MockI2CDriver::BufferSize];
        uint32_t dataIndex = 0;

        for ( uint32_t i = 0; i < notReadyReadCount; i++ )
        {
            if ( MockI2CDriver::BufferSize >= ( dataIndex + 5 ) )
            {
                // First read to check the configuration has finished
                data[dataIndex++] = (uint8_t)( _I2CAddress << 1 ) | _ReadBit;
                data[dataIndex++] = 0x00;
                data[dataIndex++] = _ConfigRegisterAddress;
                data[dataIndex++] = (uint8_t)( ( configRegisterNotReady >> 8 ) & 0xFF );
                data[dataIndex++] = (uint8_t)( ( configRegisterNotReady ) & 0xFF );
            }
        }

        if ( ( !skipConfig ) && ( MockI2CDriver::BufferSize >= ( dataIndex + 5 ) ) )
        {
            // Now the conversion has finished
            data[dataIndex++] = (uint8_t)( _I2CAddress << 1 ) | _ReadBit;
            data[dataIndex++] = 0x00;
            data[dataIndex++] = _ConfigRegisterAddress;
            data[dataIndex++] = (uint8_t)( ( configRegisterReady >> 8 ) & 0xFF );
            data[dataIndex++] = (uint8_t)( ( configRegisterReady ) & 0xFF );
        }

        if ( ( !skipConversion ) && ( MockI2CDriver::BufferSize >= ( dataIndex + 5 ) ) )
        {
            // Finally read to read the actual data
            data[dataIndex++] = (uint8_t)( _I2CAddress << 1 ) | _ReadBit;
            data[dataIndex++] = 0x00;
            data[dataIndex++] = _ConversionRegisterAddress;
            data[dataIndex++] = (uint8_t)( ( readingUnNormalised >> 4 ) & 0xFF );
            data[dataIndex++] = (uint8_t)( ( readingUnNormalised << 4 ) & 0xFF );
        }

        rxData.Add( data, dataIndex );
    }

    bool _readCompleteCalled;
    bool _asyncReadingSuccess;
    int32_t _asyncReading;
};

HJ_CONTAINS_DEATH( TestADS1015ADCDriver );


TEST_F( TestADS1015ADCDriver, TestInitialisation )
{
    /// Test that Device initialisation proceeds as expected, with no I2C Errors,
    /// and the expected data is sent
    ///
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );

    uint8_t expectedData[] = {
        // Address | WriteBit (Mock driver writes addresses as 16-bit)
        (uint8_t)( _I2CAddress << 1 ) | _WriteBit, 0x00,
        // Address Pointer Register
        _ConfigRegisterAddress,
        // Configuration register in Big-Endian byte ordering
        (uint8_t)( ( _StandardConfig >> 8 ) & 0x00FF ), (uint8_t)( _StandardConfig & 0x00FF )
    };

    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_EQ( sizeof( expectedData ), i2c.TxData.Count() );
    for ( int i = 0; i < sizeof( expectedData ); i++ )
    {
        EXPECT_EQ( *i2c.TxData.Tail(), expectedData[i] );
        i2c.TxData.Dequeue();
    }
}

TEST_F( TestADS1015ADCDriver, TestInitialisationDeviceError )
{
    /// Test tat when the driver is initialised with correct parameters, but the device doesn't respond
    /// that the driver status is set to ErrorDevice
    ///
    MockI2CDriver i2c;
    i2c.I2CError = true;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );

    EXPECT_EQ( ErrorDevice, driver.Status() );
}

HJ_DEATH_TEST_F( TestADS1015ADCDriver, TestInvalidSampleTime )
{
    /// Test that when initialised with an invalid sample time the driver TRACE_ASSERTS
    MockI2CDriver i2c;
    ASSERT_HJ_TRACE_ASSERTS( ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, 999, _StandardFullScaleVoltage ) );
}

HJ_DEATH_TEST_F( TestADS1015ADCDriver, TestInvalidFullScaleVoltage )
{
    /// Test that when initialised with an invalid full scale voltage the driver TRACE_ASSERTS
    MockI2CDriver i2c;
    ASSERT_HJ_TRACE_ASSERTS( ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, 3300 ) );
}

TEST_F( TestADS1015ADCDriver, TestSynchronous )
{
    /// Test the blocking Read method when the driver is initialised correctly
    /// and the expected data is received by the I2C
    ///
    int32_t reading;
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 0;
    int32_t readingNormalised = ADCDriver::BaseFSD;
    int32_t readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    SetRxData( i2c.RxData, readingUnNormalised );
    EXPECT_TRUE( driver.Read( channel, reading ) );
    // Need to calculate this rather than just using readingNormalised to account
    // for the lower precision of the 11-bit ADC
    int32_t readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    EXPECT_EQ( readingReNormalised, reading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );

    channel = 1;
    readingNormalised = 0;
    readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    SetRxData( i2c.RxData, readingUnNormalised );
    EXPECT_TRUE( driver.Read( channel, reading ) );
    readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    EXPECT_EQ( readingReNormalised, reading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );

    channel = 2;
    readingNormalised = 1234;
    readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    SetRxData( i2c.RxData, readingUnNormalised );
    EXPECT_TRUE( driver.Read( channel, reading ) );
    readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    EXPECT_EQ( readingReNormalised, reading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );

    channel = 3;
    readingNormalised = 1234;
    readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    SetRxData( i2c.RxData, readingUnNormalised );
    EXPECT_TRUE( driver.Read( channel, reading ) );
    readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    EXPECT_EQ( readingReNormalised, reading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );
}

TEST_F( TestADS1015ADCDriver, TestSynchronousNotReady )
{
    /// Test what happens when the device has not completed conversion after 2, then 3, then 4 times the conversion time.
    /// If the device completes conversion after 2 or 3 times the conversion time we should still get a valid reading.
    /// If it takes any longer we should get "ErrorDevice", but the driver should continue to work.
    int32_t reading;
    uint8_t rxData[10];
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 0;
    int32_t readingNormalised = 999;
    int32_t readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    // Need to calculate this rather than just using readingNormalised to account
    // for the lower precision of the 11-bit ADC
    int32_t readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;

    uint32_t notReadyReadCount = 1;
    SetRxData( i2c.RxData, readingUnNormalised, notReadyReadCount );
    EXPECT_TRUE( driver.Read( channel, reading ) );
    EXPECT_EQ( readingReNormalised, reading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );

    notReadyReadCount = 2;
    SetRxData( i2c.RxData, readingUnNormalised, notReadyReadCount );
    EXPECT_TRUE( driver.Read( channel, reading ) );
    readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    EXPECT_EQ( readingReNormalised, reading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );

    notReadyReadCount = 3;
    SetRxData( i2c.RxData, readingUnNormalised, notReadyReadCount );
    i2c.RxData.Add( rxData, sizeof( rxData ) );
    EXPECT_FALSE( driver.Read( channel, reading ) );
    EXPECT_EQ( ErrorDevice, reading );
    EXPECT_EQ( ErrorDevice, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( ErrorDevice << 16, driver.ChannelDiagnostics( channel )->LastReadValue );

    notReadyReadCount = 0;
    SetRxData( i2c.RxData, readingUnNormalised, notReadyReadCount );
    i2c.RxData.Add( rxData, sizeof( rxData ) );
    EXPECT_TRUE( driver.Read( channel, reading ) );
    readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    EXPECT_EQ( readingReNormalised, reading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );
}

TEST_F( TestADS1015ADCDriver, TestSynchronousInvalidChannel )
{
    /// Test Reading with an invalid channel. Should get ErrorIllegal.
    /// Subsequent Reads for valid channels should be fine.
    ///
    int32_t reading;
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 4;
    int32_t readingNormalised = ADCDriver::BaseFSD;
    int32_t readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    SetRxData( i2c.RxData, readingUnNormalised );
    EXPECT_FALSE( driver.Read( channel, reading ) );
    // Need to calculate this rather than just using readingNormalised to account
    // for the lower precision of the 11-bit ADC
    int32_t readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    EXPECT_EQ( ErrorIllegal, reading );
    EXPECT_EQ( ErrorIllegal, driver.Status() );
    EXPECT_EQ( nullptr, driver.ChannelDiagnostics( channel ) );

    channel = 65535;
    SetRxData( i2c.RxData, readingUnNormalised );
    EXPECT_FALSE( driver.Read( channel, reading ) );
    // Need to calculate this rather than just using readingNormalised to account
    // for the lower precision of the 11-bit ADC
    EXPECT_EQ( ErrorIllegal, reading );
    EXPECT_EQ( ErrorIllegal, driver.Status() );
    EXPECT_EQ( nullptr, driver.ChannelDiagnostics( channel ) );

    channel = 1;
    SetRxData( i2c.RxData, readingUnNormalised );
    EXPECT_TRUE( driver.Read( channel, reading ) );
    readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    EXPECT_EQ( readingReNormalised, reading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );
}

TEST_F( TestADS1015ADCDriver, TestSynchronousI2CError )
{
    /// Test Reading with an I2C error. Should get ErrorDevice.
    /// Subsequent Reads with the I2C working should be OK
    ///
    int32_t reading;
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 0;
    i2c.I2CError = true;
    int32_t readingNormalised = ADCDriver::BaseFSD;
    int32_t readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    int32_t readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    SetRxData( i2c.RxData, readingUnNormalised );
    EXPECT_FALSE( driver.Read( channel, reading ) );
    // Need to calculate this rather than just using readingNormalised to account
    // for the lower precision of the 11-bit ADC
    EXPECT_EQ( ErrorDevice, reading );
    EXPECT_EQ( ErrorDevice, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( ErrorDevice << 16, driver.ChannelDiagnostics( channel )->LastReadValue );

    channel = 1;
    SetRxData( i2c.RxData, readingUnNormalised );
    i2c.I2CError = false;
    EXPECT_TRUE( driver.Read( channel, reading ) );
    readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    EXPECT_EQ( readingReNormalised, reading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );
}

TEST_F( TestADS1015ADCDriver, TestSynchronousI2CErrorReadingConfig )
{
    /// Test Reading with an I2C error which occurs while reading the config register.
    /// Should get ErrorDevice. Subsequent Reads with the I2C working should be OK.
    ///
    int32_t reading;
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 0;
    int32_t readingNormalised = ADCDriver::BaseFSD;
    int32_t readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    int32_t readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    // Don't actually put any RxData in - the read of the config register will fail
    EXPECT_FALSE( driver.Read( channel, reading ) );
    // Need to calculate this rather than just using readingNormalised to account
    // for the lower precision of the 11-bit ADC
    EXPECT_EQ( ErrorDevice, reading );
    EXPECT_EQ( ErrorDevice, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( ErrorDevice << 16, driver.ChannelDiagnostics( channel )->LastReadValue );

    // Put in RxData, but only for reading the config register not the conversion
    i2c.RxData.Reset();
    SetRxData( i2c.RxData, readingUnNormalised, 0, false, true );
    EXPECT_FALSE( driver.Read( channel, reading ) );
    // Need to calculate this rather than just using readingNormalised to account
    // for the lower precision of the 11-bit ADC
    EXPECT_EQ( ErrorDevice, reading );
    EXPECT_EQ( ErrorDevice, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( ErrorDevice << 16, driver.ChannelDiagnostics( channel )->LastReadValue );

    // Now try reading successfully again
    i2c.RxData.Reset();
    SetRxData( i2c.RxData, readingUnNormalised );
    EXPECT_TRUE( driver.Read( channel, reading ) );
    readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    EXPECT_EQ( readingReNormalised, reading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );
}

TEST_F( TestADS1015ADCDriver, TestReadBurst )
{
    /// Test reading a burst of data
    ///
    int32_t readings[4];
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 0;
    int32_t readingNormalised0 = ADCDriver::BaseFSD;
    int32_t readingUnNormalised0 = driver.DenormaliseADCReading( channel, readingNormalised0 );
    int32_t readingReNormalised0 = readingUnNormalised0 * ADCDriver::BaseFSD / 0x7FF;

    int32_t readingNormalised1 = 1234;
    int32_t readingUnNormalised1 = driver.DenormaliseADCReading( channel, readingNormalised1 );
    int32_t readingReNormalised1 = readingUnNormalised1 * ADCDriver::BaseFSD / 0x7FF;

    int32_t readingNormalised2 = 27898;
    int32_t readingUnNormalised2 = driver.DenormaliseADCReading( channel, readingNormalised2 );
    int32_t readingReNormalised2 = readingUnNormalised2 * ADCDriver::BaseFSD / 0x7FF;

    int32_t readingNormalised3 = 9992;
    int32_t readingUnNormalised3 = driver.DenormaliseADCReading( channel, readingNormalised3 );
    int32_t readingReNormalised3 = readingUnNormalised3 * ADCDriver::BaseFSD / 0x7FF;

    // Stuff in enough data for 4 reads
    SetRxData( i2c.RxData, readingUnNormalised0 );
    SetRxData( i2c.RxData, readingUnNormalised1 );
    SetRxData( i2c.RxData, readingUnNormalised2 );
    SetRxData( i2c.RxData, readingUnNormalised3 );
    EXPECT_TRUE( driver.ReadBurst( channel, readings, 4 ) );
    EXPECT_EQ( readingReNormalised0, readings[0] );
    EXPECT_EQ( readingReNormalised1, readings[1] );
    EXPECT_EQ( readingReNormalised2, readings[2] );
    EXPECT_EQ( readingReNormalised3, readings[3] );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised3, driver.ChannelDiagnostics( channel )->LastReadValue );
}

HJ_DEATH_TEST_F( TestADS1015ADCDriver, TestReadBurstNullptr )
{
    /// Test reading a burst of data where a null pointer is passed in
    ///
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );

    ASSERT_EQ( ErrorOK, driver.Status() );
    EXPECT_HJ_DEBUG_ASSERTS_OR_EQ( false, driver.ReadBurst( 0, nullptr, 4 ) );
    ASSERT_EQ( ErrorOK, driver.Status() );
}


TEST_F( TestADS1015ADCDriver, TestAsynchronous )
{
    /// Test the asynchronous Read method when the driver is initialised correctly
    /// and the expected data is received by the I2C
    ///
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );
    Functor<TestADS1015ADCDriver, void, bool, int32_t> callback( (TestADS1015ADCDriver*)this, &TestADS1015ADCDriver::ReadCompleteCallback );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 0;
    int32_t readingNormalised = ADCDriver::BaseFSD;
    int32_t readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    // Need to calculate this rather than just using readingNormalised to account
    // for the lower precision of the 11-bit ADC
    int32_t readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    SetRxData( i2c.RxData, readingUnNormalised );
    _readCompleteCalled = false;
    EXPECT_TRUE( driver.Read( channel, callback ) );
    TimerManager::TickAll();
    EXPECT_TRUE( _readCompleteCalled );
    EXPECT_TRUE( _asyncReadingSuccess );
    EXPECT_EQ( readingReNormalised, _asyncReading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );

    readingNormalised = 5624;
    readingNormalised = ADCDriver::BaseFSD;
    readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    SetRxData( i2c.RxData, readingUnNormalised );
    _readCompleteCalled = false;
    EXPECT_TRUE( driver.Read( channel, callback ) );
    TimerManager::TickAll();
    EXPECT_TRUE( _readCompleteCalled );
    EXPECT_TRUE( _asyncReadingSuccess );
    EXPECT_EQ( readingReNormalised, _asyncReading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );
}

TEST_F( TestADS1015ADCDriver, TestAsynchronousDelayTime )
{
    /// Test the asynchronous Read applies an appropriate delay before reading the conversion
    ///
    // With the "Standard" sampling time of 333 us we expect a delay of 1 ms.
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );
    SetRxData( i2c.RxData, 0x7FF );
    Functor<TestADS1015ADCDriver, void, bool, int32_t> callback( (TestADS1015ADCDriver*)this, &TestADS1015ADCDriver::ReadCompleteCallback );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 0;
    _readCompleteCalled = false;
    EXPECT_TRUE( driver.Read( channel, callback ) );
    EXPECT_FALSE( _readCompleteCalled );
    TimerManager::TickAll();
    EXPECT_TRUE( _readCompleteCalled );

    // With a sampling time of 7.8 ms we expect a delay of 9 ms (7.8 ms + 0.5 ms headroom rounded up).
    ADS1015ADCDriver driver2( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, 7812500, _StandardFullScaleVoltage );
    SetRxData( i2c.RxData, 0x7FF );

    ASSERT_EQ( ErrorOK, driver2.Status() );

    _readCompleteCalled = false;
    EXPECT_TRUE( driver2.Read( channel, callback ) );
    for ( int i = 0; i < 9; i++ )
    {
        EXPECT_FALSE( _readCompleteCalled );
        TimerManager::TickAll();

    }
    // After 8 ticks should have called the callback
    EXPECT_TRUE( _readCompleteCalled );

    // With a sampling time of 4 ms we expect a delay of 5 ms (4 ms + 0.5 ms headroom rounded up).
    ADS1015ADCDriver driver3( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, 4000000, _StandardFullScaleVoltage );
    SetRxData( i2c.RxData, 0x7FF );

    ASSERT_EQ( ErrorOK, driver3.Status() );

    _readCompleteCalled = false;
    EXPECT_TRUE( driver3.Read( channel, callback ) );
    for ( int i = 0; i < 5; i++ )
    {
        EXPECT_FALSE( _readCompleteCalled );
        TimerManager::TickAll();

    }
    // After 4 ticks should have called the callback
    EXPECT_TRUE( _readCompleteCalled );
}

TEST_F( TestADS1015ADCDriver, TestReadAsynchronousWhileInProgress )
{
    /// Test attempting an asynchronous Read while another is already in progress
    ///
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );
    Functor<TestADS1015ADCDriver, void, bool, int32_t> callback( (TestADS1015ADCDriver*)this, &TestADS1015ADCDriver::ReadCompleteCallback );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 0;
    int32_t readingNormalised = ADCDriver::BaseFSD;
    int32_t readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    // Need to calculate this rather than just using readingNormalised to account
    // for the lower precision of the 11-bit ADC
    int32_t readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    SetRxData( i2c.RxData, readingUnNormalised );
    _readCompleteCalled = false;

    // First Read is OK
    EXPECT_TRUE( driver.Read( channel, callback ) );

    // Second read responds with false, and calls the callback straight away with an error
    EXPECT_FALSE( driver.Read( channel, callback ) );
    EXPECT_TRUE( _readCompleteCalled );
    EXPECT_FALSE( _asyncReadingSuccess );
    EXPECT_EQ( ErrorAgain, _asyncReading );
    EXPECT_EQ( ErrorAgain, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( ErrorAgain << 16, driver.ChannelDiagnostics( channel )->LastReadValue );

    // Now Tick and the first read should complete OK
    TimerManager::TickAll();
    EXPECT_TRUE( _readCompleteCalled );
    EXPECT_TRUE( _asyncReadingSuccess );
    EXPECT_EQ( readingReNormalised, _asyncReading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );
}

TEST_F( TestADS1015ADCDriver, TestReadSynchronousWhileInProgress )
{
    /// Test attempting a blocking Read while an asynchronous Read is in progress
    ///
    int32_t reading;
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );
    Functor<TestADS1015ADCDriver, void, bool, int32_t> callback( (TestADS1015ADCDriver*)this, &TestADS1015ADCDriver::ReadCompleteCallback );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 0;
    int32_t readingNormalised = ADCDriver::BaseFSD;
    int32_t readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    // Need to calculate this rather than just using readingNormalised to account
    // for the lower precision of the 11-bit ADC
    int32_t readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
    SetRxData( i2c.RxData, readingUnNormalised );
    _readCompleteCalled = false;

    // First Read is OK
    EXPECT_TRUE( driver.Read( channel, callback ) );

    // Second read responds with false and reports ErrorAgain
    EXPECT_FALSE( driver.Read( channel, reading ) );
    EXPECT_EQ( ErrorAgain, reading );
    EXPECT_EQ( ErrorAgain, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( ErrorAgain << 16, driver.ChannelDiagnostics( channel )->LastReadValue );

    // Now Tick and the first read should complete OK
    TimerManager::TickAll();
    EXPECT_TRUE( _readCompleteCalled );
    EXPECT_TRUE( _asyncReadingSuccess );
    EXPECT_EQ( readingReNormalised, _asyncReading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );
}

TEST_F( TestADS1015ADCDriver, TestAsynchronousNotReady )
{
    /// Test what happens when the device has not completed conversion after 2, then 3, then 4 times the conversion time.
    /// If the device completes conversion after 2 or 3 times the conversion time we should still get a valid reading.
    /// If it takes any longer we should get "ErrorDevice", but the driver should continue to work.
    ///
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );
    Functor<TestADS1015ADCDriver, void, bool, int32_t> callback( (TestADS1015ADCDriver*)this, &TestADS1015ADCDriver::ReadCompleteCallback );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 0;
    int32_t readingNormalised = ADCDriver::BaseFSD;
    int32_t readingUnNormalised = driver.DenormaliseADCReading( channel, readingNormalised );
    // Need to calculate this rather than just using readingNormalised to account
    // for the lower precision of the 11-bit ADC
    int32_t readingReNormalised = readingUnNormalised * ADCDriver::BaseFSD / 0x7FF;

    uint32_t notReadyReadCount = 1;
    SetRxData( i2c.RxData, readingUnNormalised, notReadyReadCount );
    _readCompleteCalled = false;
    EXPECT_TRUE( driver.Read( channel, callback ) );
    EXPECT_FALSE( _readCompleteCalled );
    // First attempt to read will fail as not ready
    TimerManager::TickAll();
    EXPECT_FALSE( _readCompleteCalled );
    // Succeeds on second attempt
    TimerManager::TickAll();
    EXPECT_TRUE( _readCompleteCalled );
    EXPECT_TRUE( _asyncReadingSuccess );
    EXPECT_EQ( readingReNormalised, _asyncReading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );

    notReadyReadCount = 2;
    SetRxData( i2c.RxData, readingUnNormalised, notReadyReadCount );
    _readCompleteCalled = false;
    EXPECT_TRUE( driver.Read( channel, callback ) );
    EXPECT_FALSE( _readCompleteCalled );
    // First attempt to read will fail as not ready
    TimerManager::TickAll();
    EXPECT_FALSE( _readCompleteCalled );
    // Second attempt to read will fail as not ready
    TimerManager::TickAll();
    EXPECT_FALSE( _readCompleteCalled );
    // Succeeds on third attempt
    TimerManager::TickAll();
    EXPECT_TRUE( _readCompleteCalled );
    EXPECT_TRUE( _asyncReadingSuccess );
    EXPECT_EQ( readingReNormalised, _asyncReading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );

    notReadyReadCount = 3;
    SetRxData( i2c.RxData, readingUnNormalised, notReadyReadCount );
    _readCompleteCalled = false;
    EXPECT_TRUE( driver.Read( channel, callback ) );
    EXPECT_FALSE( _readCompleteCalled );
    // First attempt to read will fail as not ready
    TimerManager::TickAll();
    EXPECT_FALSE( _readCompleteCalled );
    // Second attempt to read will fail as not ready
    TimerManager::TickAll();
    EXPECT_FALSE( _readCompleteCalled );
    // Third attempt also fails - expect errors
    TimerManager::TickAll();
    EXPECT_TRUE( _readCompleteCalled );
    EXPECT_FALSE( _asyncReadingSuccess );
    EXPECT_EQ( ErrorDevice, _asyncReading );
    EXPECT_EQ( ErrorDevice, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( ErrorDevice << 16, driver.ChannelDiagnostics( channel )->LastReadValue );

    // Reading with the device working normally should still work
    SetRxData( i2c.RxData, readingUnNormalised );
    _readCompleteCalled = false;
    EXPECT_TRUE( driver.Read( channel, callback ) );
    EXPECT_FALSE( _readCompleteCalled );
    TimerManager::TickAll();
    EXPECT_TRUE( _readCompleteCalled );
    EXPECT_TRUE( _asyncReadingSuccess );
    EXPECT_EQ( readingReNormalised, _asyncReading );
    EXPECT_EQ( ErrorOK, driver.Status() );
    ASSERT_NE( nullptr, driver.ChannelDiagnostics( channel ) );
    EXPECT_EQ( readingReNormalised, driver.ChannelDiagnostics( channel )->LastReadValue );
}

TEST_F( TestADS1015ADCDriver, TestReadVoltage )
{
    /// Test the blocking Voltage-based Read method when the driver is initialised correctly
    /// and the expected data is received by the I2C
    ///
    VoltageBipolarLong reading;
    MockI2CDriver i2c;
    ADS1015ADCDriver driver( static_cast<I2CMasterDriver&>( i2c ), _I2CAddress, _StandardSampleTime, _StandardFullScaleVoltage );

    ASSERT_EQ( ErrorOK, driver.Status() );

    uint16_t channel = 0;
    int32_t readingUnNormalised = ADCDriver::BaseFSD * 0x7FF / ADCDriver::BaseFSD;
    SetRxData( i2c.RxData, readingUnNormalised );
    EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
    EXPECT_EQ( VoltageBipolarLong::FromConstant( _StandardFullScaleRange ), reading );
    EXPECT_EQ( ErrorOK, driver.Status() );

    channel = 1;
    readingUnNormalised = 0 * 0x7FF / ADCDriver::BaseFSD;
    SetRxData( i2c.RxData, readingUnNormalised );
    EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
    EXPECT_EQ( VoltageBipolarLong::FromConstant( 0 ), reading );
    EXPECT_EQ( ErrorOK, driver.Status() );

    {
        channel = 2;
        constexpr auto ReadingUnNormalised = 1234 * 0x7FF / ADCDriver::BaseFSD;
        constexpr int32_t ReadingReNormalised = ReadingUnNormalised * ADCDriver::BaseFSD / 0x7FF;
        SetRxData( i2c.RxData, ReadingUnNormalised );
        EXPECT_TRUE( driver.ReadVoltage( channel, reading ) );
        EXPECT_EQ( VoltageBipolarLong::FromConstant( _StandardFullScaleRange * ReadingReNormalised / ADCDriver::BaseFSD ), reading );
        EXPECT_EQ( ErrorOK, driver.Status() );
    }
}
