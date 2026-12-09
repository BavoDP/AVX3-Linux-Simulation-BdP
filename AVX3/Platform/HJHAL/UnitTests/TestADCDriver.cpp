/// Unit tests for the BASE ADCDriver
///
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "HJHAL/ADCDriver.h"
#include "HJHAL/HAL.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;


// Types

class MockADCDriver : public ADCDriver
{
public:
    MockADCDriver( uint16_t fsd, bool isBipolar = false ) :
        _fsd( fsd ),
        _isBipolar( isBipolar )
    { }

    bool Reinitialise() override
    { return true; }
    bool Read( uint16_t channel, int32_t& reading ) override
    {
        reading = NormaliseToBaseFSD( Value, FSD(), IsBipolar() );
        return true;
    }
    bool ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count ) override
    { return true; }
    bool Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback ) override
    { return false; }

    VoltageBipolarLong FullScaleVoltage( uint_fast16_t channel ) const override
    {
        return VoltageBipolarLong::FromConstant( 10 );
    }

    /// Get the FSD value of this type of ADC.
    /// @see    ADCDriver::FSD()
    ///
    uint16_t FSD() const override { return _fsd; }

    // Generally ADCs use uint16_t, but we need to test bipolar ADCs, and this is big enough for our porpoises (we're not
    // testing up to the full 16 bits).
    int16_t Value;

protected:
    bool IsBipolar() const override { return _isBipolar; }

    const uint16_t _fsd;
    const bool _isBipolar;
};


class TestADCDriver : public testing::Test
{
};


TEST_F( TestADCDriver, Test12Bit )
{
    // FSD = 4095
    MockADCDriver adc( 0xFFF );
    MockHAL::ADCDriverIsBipolar = false;

    int32_t reading;
    VoltageBipolarLong asV;

    adc.Value = 0xFFF;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, ADCDriver::BaseFSD );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( 10 ) );

    adc.Value = adc.FSD() / 2;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 32759 );
    (void)adc.ReadVoltage( 0, asV );
    // 2047 / 4095 * 10 V - And within 200 uV thanks to integer math...
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 4.998778f ), 200 );

    adc.Value = adc.FSD() >> 4;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 4080 );
    (void)adc.ReadVoltage( 0, asV );
    // 255 / 4095 * 10 V - And within 200 uV thanks to integer math...
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 0.622710f ), 200 );

    adc.Value = 0x1;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 16 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 10 ) / 4095, 2 );

    adc.Value = 0;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 0 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( 0 ) );
}

TEST_F( TestADCDriver, Test12BitSigned )
{
    // FSD = +4095 / -4096
    MockADCDriver adc( 0xFFF, true );
    MockHAL::ADCDriverIsBipolar = true;

    int32_t reading;
    VoltageBipolarLong asV;

    adc.Value = 0xFFF;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, ADCDriver::BaseFSD / 2 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( 10 ) );

    adc.Value = 0x800;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 16387 );
    (void)adc.ReadVoltage( 0, asV );
    // 2048 / 4095 * 10 V - And within 200 uV thanks to integer math...
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 5.001221f ), 200 );

    adc.Value = 0x0FF;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 2040 );
    (void)adc.ReadVoltage( 0, asV );
    // 255 / 4095 * 10 V - And within 200 uV thanks to integer math...
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 0.622710f ), 200 );

    adc.Value = 0x1;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 8 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 10 ) / 4095, 2 );

    adc.Value = 0;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 0 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( 0 ) );

    adc.Value = -1;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, -8 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 10 ) / -4096, 2 );

    adc.Value = -255;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, -2040 );
    (void)adc.ReadVoltage( 0, asV );
    // -255 / 4096 * 10 V - And within 200 uV thanks to integer math...
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( -0.622558f ), 200 );

    adc.Value = (int16_t)( 0xF800 );
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, -16384 );
    (void)adc.ReadVoltage( 0, asV );
    // -2048 / 4096 * 10 V
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( -5 ) );

    adc.Value = (int16_t)( 0xF000 );
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, -32768 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( -10 ) );
}


TEST_F( TestADCDriver, Test13Bit )
{
    // FSD = 8191
    MockADCDriver adc( 0x1FFF );
    MockHAL::ADCDriverIsBipolar = false;

    int32_t reading;
    VoltageBipolarLong asV;

    adc.Value = adc.FSD();
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, ADCDriver::BaseFSD );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( 10 ) );

    adc.Value = adc.FSD() / 2;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 32763 );
    (void)adc.ReadVoltage( 0, asV );
    // 4095 / 8191 * 10 V - And within 200 uV thanks to integer math...
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 4.999389f ), 200 );

    adc.Value = adc.FSD() >> 4;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 4088 );
    (void)adc.ReadVoltage( 0, asV );
    // 511 / 8191 * 10 V - And within 200 uV thanks to integer math...
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 0.623855f ), 200 );

    adc.Value = 0x1;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 8 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 10 ) / 8191, 2 );

    adc.Value = 0;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 0 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( 0 ) );
}

TEST_F( TestADCDriver, Test13BitSigned )
{
    // FSD = +8191 / -8192
    MockADCDriver adc( 0x1FFF, true );
    MockHAL::ADCDriverIsBipolar = true;

    int32_t reading;
    VoltageBipolarLong asV;

    adc.Value = adc.FSD();
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, ADCDriver::BaseFSD / 2 );
    EXPECT_EQ( adc.DenormaliseADCReading( (HWMap::ADCChannel)0, reading ), adc.Value );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( 10 ) );

    adc.Value = 0x1000;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 16385 );
    EXPECT_NEAR( adc.DenormaliseADCReading( (HWMap::ADCChannel) 0, reading ), adc.Value, 1 );
    (void)adc.ReadVoltage( 0, asV );
    // 4096 / 8191 * 10 V - And within 200 uV thanks to integer math...
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 5.000610f ), 200 );

    adc.Value = 0x01FF;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 2044 );
    EXPECT_NEAR( adc.DenormaliseADCReading( (HWMap::ADCChannel) 0, reading ), adc.Value, 1 );
    (void)adc.ReadVoltage( 0, asV );
    // 511 / 8191 * 10 V - And within 200 uV thanks to integer math...
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 0.623855f ), 200 );

    adc.Value = 0x1;
    (void)adc.Read( 0, reading );
    EXPECT_NEAR( adc.DenormaliseADCReading( (HWMap::ADCChannel) 0, reading ), adc.Value, 1 );
    EXPECT_EQ( reading, 4 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 10 ) / 8191, 2 );

    adc.Value = 0;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, 0 );
    EXPECT_NEAR( adc.DenormaliseADCReading( (HWMap::ADCChannel) 0, reading ), adc.Value, 1 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( 0 ) );

    adc.Value = -1;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, -4 );
    EXPECT_NEAR( adc.DenormaliseADCReading( (HWMap::ADCChannel) 0, reading ), adc.Value, 1 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( 10 ) / -8192, 2 );

    adc.Value = -511;
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, -2044 );
    EXPECT_NEAR( adc.DenormaliseADCReading( (HWMap::ADCChannel) 0, reading ), adc.Value, 1 );
    (void)adc.ReadVoltage( 0, asV );
    // -511 / 8192 * 10 V - And within 200 uV thanks to integer math...
    EXPECT_NEAR( asV, VoltageBipolarLong::FromConstant( -0.623779f ), 200 );

    adc.Value = (int16_t)( 0xF000 );
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, -16384 );
    EXPECT_NEAR( adc.DenormaliseADCReading( (HWMap::ADCChannel) 0, reading ), adc.Value, 1 );
    (void)adc.ReadVoltage( 0, asV );
    // -4096 / 8192 * 10 V
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( -5 ) );

    adc.Value = (int16_t)( 0xE000 );
    (void)adc.Read( 0, reading );
    EXPECT_EQ( reading, -32768 );
    EXPECT_NEAR( adc.DenormaliseADCReading( (HWMap::ADCChannel) 0, reading ), adc.Value, 1 );
    (void)adc.ReadVoltage( 0, asV );
    EXPECT_EQ( asV, VoltageBipolarLong::FromConstant( -10 ) );
}
