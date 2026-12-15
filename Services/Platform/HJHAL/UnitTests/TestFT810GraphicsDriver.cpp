/// Unit tests for FT810GraphicsDriver
///
/// @file   TestFT810GraphicsDriver.cpp
/// @date   10/1/2019
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Dummies/MockSPIDriver.h"
#include "HJHAL/Dummies/MockGPIODriver.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

#include "HJHAL/FT810GraphicsDriver.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Timing;

class TestFT810GraphicsDriver : public testing::Test
{
public:
    TestFT810GraphicsDriver() :
        _spi( 0 )
    {
    }

protected:
    template<uint32_t N>
    void LoadResponse( const int( &response )[N] )
    {
        for ( int i = 0; i < N; ++i )
        {
            uint8_t value = (uint8_t)response[i];
            _spi.RxData.Add( &value, 1 );
        }
    }

    template<uint32_t N>
    void CheckTransmission( const int( &expectedTransmission )[N] )
    {
        uint8_t actualTransmission[N];
        ASSERT_GE( _spi.TxData.Count(), N );
        _spi.TxData.Remove( actualTransmission, N );
        for ( int i = 0; i < N; ++i )
        {
            ASSERT_EQ( (uint8_t)expectedTransmission[i], actualTransmission[i] );
        }
    }

    bool ReadPin( uint32_t pin )
    {
        bool value;
        EXPECT_EQ( true, _gpioPort.Read( pin, value ) );

        return value;
    }

    MockSPIDriver _spi;
    MockGPIODriver _gpioPort;
    uint32_t _ldEnPin = 0;
    uint32_t _csPin = 1;
    uint32_t _pdPin = 2;

};

TEST_F( TestFT810GraphicsDriver, TestInitialisation )
{

    FT810GraphicsDriver graphics( _spi,
                                  _gpioPort, _ldEnPin,
                                  _gpioPort, _csPin,
                                  _gpioPort, _pdPin );
    FT810GraphicsDriver::FT810ScreenConfiguration config =
    {
        320, 240,
        408, 70, 0, 1,
        263, 13, 0, 1,
        0,
        9, 0,
        150
    };
    graphics.Configure( config );

    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Status() );

    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    EXPECT_EQ( false, ReadPin( _pdPin ) );

    MockSystemTick::Wait( 50 );
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    EXPECT_EQ( true, ReadPin( _pdPin ) );

    MockSystemTick::Wait( 50 );
    // Send Active 0x00000000
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0x00, 0x00, 0x00 } );

    // Read RegID 0x302000 expect 0x7C
    LoadResponse( { 0x00, 0x00, 0x00, 0x00, 0x7C } );
    _spi.CompleteOperation( true );

    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0x30, 0x20, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );


    // Write LCD Height = 240 (0x00F0 => HSIZE Addr. 0x2048)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x48, 0xF0, 0x0, 0x00, 0x00 } );
     _spi.CompleteOperation( true );

    // Write LCD Width = 320 (0x0140 => VSIZE Addr. 0x2034)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x34, 0x40, 0x01, 0x00, 0x00 } );
    _spi.CompleteOperation( true );


    // Write LCD HCycle = 408 (0x0198 => HCYCLE Addr. 0x202C)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x2C, 0x98, 0x01, 0x00, 0x00 } );
    _spi.CompleteOperation( true );

    // Write LCD HOffset = 70 (0x0046 => HOFFSET Addr. 0x2030)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x30, 0x46, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );

    // Write LCD HSync0 = 0 (0x0000 => HSYNC0 Addr. 0x2038)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x38, 0x00, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );

    // Write LCD HSync1 = 1 (0x0001 => HSYNC1 Addr. 0x203C)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x3C, 0x01, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );

    // Write LCD VCycle = 263 (0x0107 => VCYCLE Addr. 0x2040)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x40, 0x07, 0x01, 0x00, 0x00 } );
    _spi.CompleteOperation( true );

    // Write LCD VOffset = 13 (0x000D => VOFFSET Addr. 0x2044)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x44, 0x0D, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );

    // Write LCD VSync0 = 0 (0x0000 => VSYNC0 Addr. 0x204C)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x4C, 0x00, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );

    // Write LCD VSync1 = 1 (0x0001 => VSYNC1 Addr. 0x2050)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x50, 0x01, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );

    // Write LCD RGBSwizzle = 0 (0x0000 => SWIZZLE Addr. 0x2064)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x64, 0x00, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );

    // Write LCD PixelClockPolarity = 0 (0x0000 => PCLK_POL Addr. 0x206C)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x6C, 0x00, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );


    // Write initial DL - CLEAR_COLOR_RGB( 0, 0, 0 )
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02 } );
    _spi.CompleteOperation( true );

    // Write initial DL - CLEAR( 1, 1, 1 )
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x00, 0x04, 0x07, 0x00, 0x00, 0x26 } );
    _spi.CompleteOperation( true );

    // Write initial DL - DISPLAY()
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );

    // Write REG_DLSWAP = DLSWAP_FRAME
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x54, 0x02, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );

    // Write REG_PCLK = 9 (0x0009 => PCLK Addr. 0x2070)
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );
    CheckTransmission( { 0xB0, 0x20, 0x70, 0x09, 0x00, 0x00, 0x00 } );
    _spi.CompleteOperation( true );


    // Check still uninitialised
    EXPECT_EQ( ErrorNo::ErrorNotInitialised, graphics.Init() );

    // Check backlight init delay
    MockSystemTick::Wait( config.LCDBacklightOnDelay );

    // Initialisation complete
    EXPECT_EQ( ErrorNo::ErrorOK, graphics.Init() );
}