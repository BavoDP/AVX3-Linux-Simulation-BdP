/// Unit tests for TLE7242ConstantCurrentDriver
///
///

// Includes
#include "gtest/gtest.h"
#include "HJHAL/Dummies/MockSPIDriver.h"
#include "HJHAL/Dummies/MockGPIODriver.h"

#include "HJHAL/TLE7242ConstantCurrentDriver.h"
#include "HJHAL/Extensions/STM32F3xxGPIODriver.h"

using namespace HamJet::Drivers;


// Local Functions

class TestTLE7242ConstantCurrentDriver : public testing::Test
{
protected:
    MockSPIDriver _spid = MockSPIDriver( SPIMasterDriver::Config::DataBits8 );
    MockGPIODriver _cs;
    MockGPIODriver _en;
    MockGPIODriver _rst;
    MockGPIODriver _sync;

    const uint32_t _rSense = 100;
    const uint32_t _FClk = 24000000;

};


TEST_F( TestTLE7242ConstantCurrentDriver, TestSetCurrentChannel )
{
    // Initialisation is sent to the driver IC during construction.
    //
    // PENDING: For initialisation to complete without an error, the mock
    // SPI driver needs to be stuffed with the correct responses before
    // the constructor is called or the SPI driver needs to have some
    // intelligence built into it.
    // Neither is a priority at the moment and it doesn't affect the functionality being tested here.
    TLE7242ConstantCurrentDriver ccDrv = TLE7242ConstantCurrentDriver( _spid, _cs, 0, _en, 1, _rst, 2, _sync, 3, _rSense, _FClk );

    // Clear SPI transmit, expect the driver set to send 4 bytes
    _spid.TxData.Reset();

    // Set channel 3 to 1000 mA
    ccDrv.SetCurrentDemand( 3, 1000 );
    ASSERT_EQ( _spid.TxData.Count(), 4 );

    // Read back SPI bytes that were sent to ensure correct message sent on SPI
    // To actually do this properly, need to know Rsense value to calculate sent current correctly
    // Test assumes Rsense of 0R1
    uint8_t written[4];
    _spid.TxData.Remove( written, 4 );
    EXPECT_EQ( written[0], 0x8F );	// R/W - 1, Message Id 3, channel 3
    EXPECT_EQ( written[1], 0x00 ); // EN = 0, ON/OFF = 0, Dither Step Size 9:4 = 0
    EXPECT_EQ( written[2], 0x02 ); // Dither Step Size 3:0 = 0, Current Set Point 10:8 = 2
    EXPECT_EQ( written[3], 0x80 ); // Current Set Point 7:0 = 128, Current Set Point 10:0 == 640 (100mA @ Rsense = 0R1)
}

TEST_F( TestTLE7242ConstantCurrentDriver, TestReadChannelCurrent )
{
    // Initialisation is sent to the driver IC during construction.
    TLE7242ConstantCurrentDriver ccDrv = TLE7242ConstantCurrentDriver( _spid, _cs, 0, _en, 1, _rst, 2, _sync, 3, _rSense, _FClk );

    // Set up SPI for reading current
    _spid.RxData.Reset();
    uint8_t write[4] =
    {
        0x29,	// R/W = 0, MSG_ID = 10, CH = 1
        0x00,
        0x14,	// Current Read = 0x1400 = 5120 = 1000mA @ Rsense = 0R1
        0x00
    };
    _spid.RxData.Add( write, 4 );

    // Read the channel current
    ErrorNo ret;
    uint16_t Iread;
    ret = ccDrv.GetChannelProperty( 1, ConstantCurrentDriver::ChannelProperty::MeasuredCurrent, Iread );
    EXPECT_EQ( ret, ErrorOK );
    EXPECT_EQ( Iread, 1000 );
}

/* PENDING: This isn't a test! It doesn't matter what coverage you get if you don't check the values.
   Besides, as the dither isn't being configured it debug asserts anyway!
TEST_F( TestTLE7242ConstantCurrentDriver, TestSetDithering )
{
    // PENDING:  Can't test these until dither values are locked down for good but should be tested
    //           Test is same similar to TestSetCurrentChannel.
    TLE7242ConstantCurrentDriver ccDrv = TLE7242ConstantCurrentDriver( &_spid, &_cs, 0, &_en, 1, &_rst, 2, &_sync, 3, _rSense, _FClk );

    // Need to do these three calls to get full coverage
    ccDrv.SetDitherAmplitude( 2, 100 );
    ccDrv.SetDitherEnabled( 2, 1 );
    ccDrv.SetCurrentDemand( 2, 1000 );
}
*/
