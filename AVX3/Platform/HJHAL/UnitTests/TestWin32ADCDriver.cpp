/// Unit tests for Win32ADCDriver
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "HJHAL/Extensions/Win32ADCDriver.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;


class MockADCDataHandler : public IWin32ADCDataHandler
{
public:
    bool Read( uint16_t port, uint16_t channel, uint16_t& reading ) override
    {
        if ( channel < NumChannels )
        {
            reading = ChannelReadings[channel];
            return true;
        }
        return false;
    }

    static constexpr uint_fast8_t NumChannels = 8;

    uint16_t ChannelReadings[NumChannels];

    void Reset()
    {
        for ( auto& reading : ChannelReadings )
        {
            reading = 0;
        }
    }

};


class TestWin32ADCDriver : public testing::Test
{
public:
    void SetUp() override
    {
        _mockDataHandler.Reset();
    }

protected:
    MockADCDataHandler _mockDataHandler;

};

TEST_F( TestWin32ADCDriver, TestReadV )
{
    Win32ADCDriver testADC( 0, _mockDataHandler, Voltage::FromConstant( 3.3 ) );
    VoltageBipolarLong result;

    _mockDataHandler.ChannelReadings[0] = 0;
    EXPECT_TRUE( testADC.ReadVoltage( 0, result ) );
    EXPECT_EQ( result, VoltageBipolarLong::FromConstant( 0 ) );

    _mockDataHandler.ChannelReadings[0] = 0x7FFF;
    EXPECT_TRUE( testADC.ReadVoltage( 0, result ) );
    // Can't quite get exactly half of an odd number (FSD = 65535)
    EXPECT_EQ( result, VoltageBipolarLong::FromConstant( 1.649975 ) );

    _mockDataHandler.ChannelReadings[0] = 0xFFFF;
    EXPECT_TRUE( testADC.ReadVoltage( 0, result ) );
    EXPECT_EQ( result, VoltageBipolarLong::FromConstant( 3.3 ) );
}
