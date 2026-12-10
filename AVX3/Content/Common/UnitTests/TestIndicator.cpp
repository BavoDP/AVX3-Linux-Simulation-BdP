/// Test the Indicator and its derived classes
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "Indicator.h"
#include "GPIOIndicator.h"
#include "PWMIndicator.h"

#include "HJHAL/Dummies/MockHAL.mock.h"

using namespace AVX3;
using namespace HamJet::Drivers;

// Local Functions

class TestIndicator : public testing::Test
{
public:


protected:

    // mock the HAL Pins
    static constexpr HamJet::Drivers::HWMap::OutputPin _LEDGPIOPin = HamJet::Drivers::HWMap::OutputPin( 0 );
    static constexpr HamJet::Drivers::HWMap::PWMChannel _LEDPWMChannel = HamJet::Drivers::HWMap::PWMChannel( 0 );

    void TickFlash( uint_fast8_t numOfTicks )
    {
        for ( uint_fast8_t i = 0; i < numOfTicks; i++ )
        {
            FlashableIndicator::TickAll();
        }
    }

    // This needs to be static so it lives for as long as ALL of the Tests and can therefore be Tick'ed by TickAll()
    // We can't have these going out-of-scope as there will still be a reference to them in Flashers()
    static FlashableIndicator _flashable;

};

FlashableIndicator TestIndicator::_flashable;


// Unit Tests
TEST_F( TestIndicator, TestFlashableGPIOIndicator )
{
    GPIOIndicator indicator( _LEDGPIOPin );
    _flashable.SetIndicator( indicator );

    Indicator::EnableIndication( true );

    // Initially OFF
    EXPECT_EQ( MockHAL::OutputPins[_LEDGPIOPin], false );
    // Flashing with initial ON
    _flashable.Set( FlashableIndicator::OnOff );
    // Tick#1 to take effect
    TickFlash( 1 );
    // LED ON
    EXPECT_EQ( MockHAL::OutputPins[_LEDGPIOPin], true );

    // Tick #2
    TickFlash( 1 );
    // Still ON
    EXPECT_EQ( MockHAL::OutputPins[_LEDGPIOPin], true );

    // Tick #7
    TickFlash( 5 );
    // OFF
    EXPECT_EQ( MockHAL::OutputPins[_LEDGPIOPin], false );

    TickFlash( 6 );
    // Back to ON
    EXPECT_EQ( MockHAL::OutputPins[_LEDGPIOPin], true );

    // Turn off flashing - constant On
    _flashable.Set( FlashableIndicator::On );
    // Still ON
    EXPECT_EQ( MockHAL::OutputPins[_LEDGPIOPin], true );
    // Tick #1
    TickFlash( 1 );
    // Still ON
    EXPECT_EQ( MockHAL::OutputPins[_LEDGPIOPin], true );

    TickFlash( 7 );
    // Stays ON
    EXPECT_EQ( MockHAL::OutputPins[_LEDGPIOPin], true );

    // Tick to start of next cycle (just to simplify the Tests)
    TickFlash( 3 );
}

TEST_F( TestIndicator, TestFlashablePWMIndicator )
{
    PWMIndicator indicator( _LEDPWMChannel );
    _flashable.SetIndicator( indicator );

    Indicator::EnableIndication( true );

    // Initially OFF
    EXPECT_EQ( MockHAL::PWMEnabled[_LEDPWMChannel], false );
    // Flashing with initial OFF
    _flashable.Set( FlashableIndicator::OffOn );
    // Tick#1 to take effect
    TickFlash( 1 );
    // LED OFF
    EXPECT_EQ( MockHAL::PWMEnabled[_LEDPWMChannel], false );

    // Tick #2
    TickFlash( 1 );
    // Still OFF
    EXPECT_EQ( MockHAL::PWMEnabled[_LEDPWMChannel], false );

    // Tick #7
    TickFlash( 5 );
    // ON
    EXPECT_EQ( MockHAL::PWMEnabled[_LEDPWMChannel], true );

    // Turn off flashing - constant On
    _flashable.Set( FlashableIndicator::On );
    // Still ON
    EXPECT_EQ( MockHAL::PWMEnabled[_LEDPWMChannel], true );
    // Tick #1
    TickFlash( 1 );
    // Still ON
    EXPECT_EQ( MockHAL::PWMEnabled[_LEDPWMChannel], true );

    TickFlash( 7 );
    // Stays ON
    EXPECT_EQ( MockHAL::PWMEnabled[_LEDPWMChannel], true );

    // Tick to start of next cycle (just to simplify the Tests)
    TickFlash( 3 );
}
