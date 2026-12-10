/// Unit tests for PCA9532PWMGPIODriver
///
/// @file   TestPCA9532PWMGPIODriver.cpp
/// @date   08/08/2017
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Dummies/MockI2CDriver.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

#include "HJHAL/PCA9532PWMGPIODriver.h"
#include "HamRTime/Macros.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Timing;


// Defines

// Types

class TestPCA9532PWMGPIODriver : public testing::Test
{
protected:
    /// List of PCA9532 Register Addresses - see the Data Sheet
    /// Names come directly from the Data Sheet (hence the SHOUTY_CASE)
    enum Registers : uint32_t
    {
        INPUT0 = 0x00,     // Read-only Input Register 0
        INPUT1 = 0x01,     // Read-only Input Register 1
        PSC0 = 0x02,     // Read/Write Frequency Prescaler 0
        PWM0 = 0x03,     // Read/Write PWM Register 0
        PSC1 = 0x04,     // Read/Write Frequency Prescaler 1
        PWM1 = 0x05,     // Read/Write PWM Register 1
        LS0 = 0x06,     // Read/Write LED0 to LED3 Selector
        LS1 = 0x07,     // Read/Write LED4 to LED7 Selector
        LS2 = 0x08,     // Read/Write LED8 to LED11 Selector
        LS3 = 0x09,     // Read/Write LED12 to LED15 Selector
        AutoInc = 0x10      // "Auto-Increment" Flag
    };

    /// List of LSx Register LEDx Selector Values - see the Data Sheet
    enum LEDSelector : uint32_t
    {
        HighZ = 0x0,          // Output is set high-impedance (LED off; default)
        Input = HighZ,        // Used to indicate the Pin is an 'Input'
        OutputLOW = 0x1,          // Output is set LOW (LED on)
        Output = OutputLOW,    // Used to indicate the Pin is an 'Output'
        BlinkPWM0 = 0x2,          // Output blinks at PWM0 rate
        BlinkPWM1 = 0x3,          // Output blinks at PWM1 rate
        Mask = 0x3
    };

    static const GPIODriver::Config _IllegalConfig[];

    static const GPIODriver::Config _StandardConfig[];
};

HJ_CONTAINS_DEATH( TestPCA9532PWMGPIODriver );

const GPIODriver::Config TestPCA9532PWMGPIODriver::_IllegalConfig[] =
{
    //  0 = Input
    ( GPIODriver::Config )( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
    //  1 = Output (Initial LOW)
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::InitialLow ),
    //  2 = Output (Initial HIGH)
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::InitialHigh ),
    //  3 = PWM0
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ),
    //  4 = ALTERNATE 2!!! Illegal!!!
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 ),
    //  5 = Input PULL-UP!!! Illegal!!!
    ( GPIODriver::Config )( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
    //  6 = Output (Initial LOW)
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::InitialLow ),
    //  7 = Output (Initial HIGH) PUSH-PULL!!! Illegal!!!
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::InitialHigh ),
    //  8 = PWM0
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ),
    //  9 = PWM1
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ),
    // 10 = Input
    ( GPIODriver::Config )( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
    // 11 = Output (Initial LOW)
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::InitialLow ),
    // 12 = Output (Initial HIGH)
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::InitialHigh ),
    // 13 = PWM0
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ),
    // 14 = PWM1
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ),
    // 15 = ANALOG!!! Illegal!!!
    ( GPIODriver::Config )( GPIODriver::Config::TypeAnalog ),
};

const GPIODriver::Config TestPCA9532PWMGPIODriver::_StandardConfig[] =
{
    //  0 = Input
    ( GPIODriver::Config )( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
    //  1 = Output (Initial LOW)
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::InitialLow ),
    //  2 = Output (Initial HIGH)
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::InitialHigh ),
    //  3 = PWM0
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ),
    //  4 = PWM1
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ),
    //  5 = Input
    ( GPIODriver::Config )( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
    //  6 = Output (Initial LOW)
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::InitialLow ),
    //  7 = Output (Initial HIGH)
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::InitialHigh ),
    //  8 = PWM0
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ),
    //  9 = PWM1
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ),
    // 10 = Input
    ( GPIODriver::Config )( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
    // 11 = Output (Initial LOW)
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::InitialLow ),
    // 12 = Output (Initial HIGH)
    ( GPIODriver::Config )( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::InitialHigh ),
    // 13 = PWM0
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ),
    // 14 = PWM1
    ( GPIODriver::Config )( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ),
    // 15 = Input
    ( GPIODriver::Config )( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
};

TEST_F( TestPCA9532PWMGPIODriver, TestInitialState )
{
    /// Test that Device initialisation proceeds as expected, with no I2C Errors.
    ///
    MockI2CDriver i2c;
    PCA9532PWMGPIODriver driver( static_cast<I2CMasterDriver&>(i2c), 0x0069u, _StandardConfig, NUM_ELEMS( _StandardConfig ) );
    uint8_t receivedMessage[16];

    ASSERT_TRUE( driver.WriteErrors() == 0 );
    ASSERT_TRUE( driver.ReadErrors() == 0 );
    ASSERT_TRUE( driver.GPIODriver::Status() == ErrorNo::ErrorOK );
    ASSERT_TRUE( driver.PWMDriver::Status() == ErrorNo::ErrorOK );

    // Check for the Initial Setup messages in the TX Buffer of the I2C
    uint8_t expectedPWMSetup[] =
    //  | Address+!W | Register                           | Data                   |
        { 0xD2, 0x00, Registers::PSC0 + Registers::AutoInc, 0x00, 0x00, 0x00, 0x00 };

    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedPWMSetup ) ), sizeof( expectedPWMSetup ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedPWMSetup, sizeof( expectedPWMSetup ) );

    uint8_t expectedLEDSelectors[] =
    //  | Address+!W | Register                          | Data                   |
        { 0xD2, 0x00, Registers::LS0 + Registers::AutoInc, 0x04, 0x10, 0x40, 0x00 };
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( i2c.TxData.IsEmpty() );
}

TEST_F( TestPCA9532PWMGPIODriver, TestPWMEnable )
{
    /// Test that Enabling a PWM channel sends the correct I2C Message, and also that Enabling a
    /// non-PWM channel sends no I2C Message.
    ///
    MockI2CDriver i2c;
    PCA9532PWMGPIODriver driver( static_cast<I2CMasterDriver&>(i2c), 0x0069u, _StandardConfig, NUM_ELEMS( _StandardConfig ) );
    uint8_t receivedMessage[16];
    // Wipe out all the initialization guff - we don't care here
    i2c.TxData.Reset();
    static const uint_fast8_t _ExpectedMessageIndexOfLS0 = 3;
    static const uint_fast8_t _ExpectedMessageIndexOfLS1 = 4;
    static const uint_fast8_t _ExpectedMessageIndexOfLS2 = 5;
    static const uint_fast8_t _ExpectedMessageIndexOfLS3 = 6;
    uint8_t expectedLEDSelectors[] =
    //  | Address+!W | Register                          | Data                   |
        { 0xD2, 0x00, Registers::LS0 + Registers::AutoInc, 0x04, 0x10, 0x40, 0x00 };

    ASSERT_TRUE( driver.Enable( 3, true ) );
    ASSERT_TRUE( driver.Flush() );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS0] |= 0x80;
    // Read out the PWM Setup Data first
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    // Read out the LED Selector Data & overwrite the PWM Setup Data (we don't care about it here)
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( driver.Enable( 3, false ) );
    ASSERT_TRUE( driver.Flush() );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS0] &= ~0xC0;
    // Read out the PWM Setup Data first
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    // Read out the LED Selector Data & overwrite the PWM Setup Data (we don't care about it here)
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( driver.Enable( 3, true ) );
    ASSERT_TRUE( driver.Flush() );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS0] |= 0x80;
    // Read out the PWM Setup Data first
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    // Read out the LED Selector Data & overwrite the PWM Setup Data (we don't care about it here)
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( driver.Enable( 4, true ) );
    ASSERT_TRUE( driver.Flush() );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS1] |= 0x03;
    // Read out the PWM Setup Data first
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    // Read out the LED Selector Data & overwrite the PWM Setup Data (we don't care about it here)
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( driver.Enable( 4, false ) );
    ASSERT_TRUE( driver.Flush() );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS1] &= ~0x03;
    // Read out the PWM Setup Data first
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    // Read out the LED Selector Data & overwrite the PWM Setup Data (we don't care about it here)
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( driver.Enable( 4, true ) );
    ASSERT_TRUE( driver.Flush() );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS1] |= 0x03;
    // Read out the PWM Setup Data first
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    // Read out the LED Selector Data & overwrite the PWM Setup Data (we don't care about it here)
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );

    // Enabling non-PWM Pins should return 'Error'
    ASSERT_FALSE( driver.Enable( 5, true ) );
    ASSERT_FALSE( driver.Enable( 1, true ) );
}

TEST_F( TestPCA9532PWMGPIODriver, TestPWMSetFrequency )
{
    /// Test that changing the PWM Frequency sends the correct I2C Message.
    ///
    MockI2CDriver i2c;
    PCA9532PWMGPIODriver driver( static_cast<I2CMasterDriver&>(i2c), 0x0069u, _StandardConfig, NUM_ELEMS( _StandardConfig ) );
    uint8_t receivedMessage[16];
    // Wipe out all the initialization guff - we don't care here
    i2c.TxData.Reset();
    // When changing the Frequency, we expect BOTH PSC0 AND PSC1 to change
    static const uint_fast8_t _SizeOfExpectedMessages = 7;
    static const uint_fast8_t _ExpectedMessageIndexOfPSC0 = 3;
    static const uint_fast8_t _ExpectedMessageIndexOfPSC1 = 5;
    uint8_t expectedMessages[][_SizeOfExpectedMessages] = {
    //  | Address+!W | Register                           | Data                  |
        { 0xD2, 0x00, Registers::PSC0 + Registers::AutoInc, 0x00, 0x00, 0x00, 0x00 },
        { 0xD2, 0x00, Registers::LS0 + Registers::AutoInc,  0x04, 0x10, 0x40, 0x00 } };

    // Change the Frequency
    ASSERT_TRUE( driver.SetFrequency( driver.MinFrequency() ) );
    ASSERT_TRUE( driver.Flush() );
    // Set-up the expected I2C messages
    expectedMessages[0][_ExpectedMessageIndexOfPSC0] = expectedMessages[0][_ExpectedMessageIndexOfPSC1] = (uint8_t)((152 / driver.MinFrequency()) - 1);
    // Check we got it all
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[0] ) ), sizeof( expectedMessages[0] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[0], sizeof( expectedMessages[0] ) );
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[1] ) ), sizeof( expectedMessages[1] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[1], sizeof( expectedMessages[1] ) );
    // Check we didn't get anything else
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Change the Frequency
    ASSERT_TRUE( driver.SetFrequency( 10 ) );
    ASSERT_TRUE( driver.Flush() );
    // Set-up the expected I2C messages
    expectedMessages[0][_ExpectedMessageIndexOfPSC0] = expectedMessages[0][_ExpectedMessageIndexOfPSC1] = (uint8_t)((152 / 10) - 1);
    // Check we got it all
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[0] ) ), sizeof( expectedMessages[0] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[0], sizeof( expectedMessages[0] ) );
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[1] ) ), sizeof( expectedMessages[1] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[1], sizeof( expectedMessages[1] ) );
    // Check we didn't get anything else
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Change the Frequency
    ASSERT_TRUE( driver.SetFrequency( 50 ) );
    ASSERT_TRUE( driver.Flush() );
    // Set-up the expected I2C messages
    expectedMessages[0][_ExpectedMessageIndexOfPSC0] = expectedMessages[0][_ExpectedMessageIndexOfPSC1] = (uint8_t)((152 / 50) - 1);
    // Check we got it all
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[0] ) ), sizeof( expectedMessages[0] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[0], sizeof( expectedMessages[0] ) );
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[1] ) ), sizeof( expectedMessages[1] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[1], sizeof( expectedMessages[1] ) );
    // Check we didn't get anything else
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Change the Frequency
    ASSERT_TRUE( driver.SetFrequency( driver.MaxFrequency() ) );
    ASSERT_TRUE( driver.Flush() );
    // Set-up the expected I2C messages
    expectedMessages[0][_ExpectedMessageIndexOfPSC0] = expectedMessages[0][_ExpectedMessageIndexOfPSC1] = (uint8_t)((152 / driver.MaxFrequency()) - 1);
    // Check we got it all
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[0] ) ), sizeof( expectedMessages[0] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[0], sizeof( expectedMessages[0] ) );
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[1] ) ), sizeof( expectedMessages[1] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[1], sizeof( expectedMessages[1] ) );
    // Check we didn't get anything else
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    ASSERT_FALSE( driver.SetFrequency( driver.MaxFrequency() + 1 ) );
    ASSERT_FALSE( driver.SetFrequency( driver.MinFrequency() - 1 ) );
}

TEST_F( TestPCA9532PWMGPIODriver, TestPWMSetDutyCycle )
{
    /// Test that changing a PWM Duty Cycle sends the correct I2C Message, and also that changing a
    /// non-PWM channel sends no I2C Message.
    ///
    MockI2CDriver i2c;
    PCA9532PWMGPIODriver driver( static_cast<I2CMasterDriver&>(i2c), 0x0069u, _StandardConfig, NUM_ELEMS( _StandardConfig ) );
    uint8_t receivedMessage[16];
    // Wipe out all the initialization guff - we don't care here
    i2c.TxData.Reset();
    // When changing the Duty Cycle, we expect EITHER PWM0 OR PWM1 to change
    static const uint_fast8_t _SizeOfExpectedMessages = 7;
    static const uint_fast8_t _ExpectedMessageIndexOfPWM0 = 4;
    static const uint_fast8_t _ExpectedMessageIndexOfPWM1 = 6;
    uint8_t expectedMessages[][_SizeOfExpectedMessages] = {
    //  | Address+!W | Register                           | Data                  |
        { 0xD2, 0x00, Registers::PSC0 + Registers::AutoInc, 0x00, 0x00, 0x00, 0x00 },
        { 0xD2, 0x00, Registers::LS0 + Registers::AutoInc,  0x04, 0x10, 0x40, 0x00 } };

    // Change the Duty Cycle on a PWM0 Output
    ASSERT_TRUE( driver.SetDutyCycle( 8, 0 ) );
    // Check we didn't get anything
    ASSERT_TRUE( i2c.TxData.IsEmpty() );
    ASSERT_TRUE( driver.Flush() );
    // Check we got it all
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[0] ) ), sizeof( expectedMessages[0] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[0], sizeof( expectedMessages[0] ) );
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[1] ) ), sizeof( expectedMessages[1] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[1], sizeof( expectedMessages[1] ) );
    // Check we didn't get anything else
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Change the Duty Cycle on a PWM0 Output
    ASSERT_TRUE( driver.SetDutyCycle( 8, 0xF0 ) );
    ASSERT_TRUE( driver.Flush() );
    // Check we got it all
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[0] ) ), sizeof( expectedMessages[0] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[0], sizeof( expectedMessages[0] ) );
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[1] ) ), sizeof( expectedMessages[1] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[1], sizeof( expectedMessages[1] ) );
    // Check we didn't get anything else
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Change the Duty Cycle on a PWM1 Output
    ASSERT_TRUE( driver.SetDutyCycle( 9, 0x100 ) );
    ASSERT_TRUE( driver.Flush() );
    // Set-up the expected I2C messages
    expectedMessages[0][_ExpectedMessageIndexOfPWM1] = 0x01;
    // Check we got it all
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[0] ) ), sizeof( expectedMessages[0] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[0], sizeof( expectedMessages[0] ) );
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[1] ) ), sizeof( expectedMessages[1] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[1], sizeof( expectedMessages[1] ) );
    // Check we didn't get anything else
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Change the Duty Cycle on a PWM1 Output
    ASSERT_TRUE( driver.SetDutyCycle( 9, 0x222 ) );
    ASSERT_TRUE( driver.Flush() );
    // Set-up the expected I2C messages
    expectedMessages[0][_ExpectedMessageIndexOfPWM1] = 0x02;
    // Check we got it all
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[0] ) ), sizeof( expectedMessages[0] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[0], sizeof( expectedMessages[0] ) );
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[1] ) ), sizeof( expectedMessages[1] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[1], sizeof( expectedMessages[1] ) );
    // Check we didn't get anything else
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Change the Duty Cycle on a PWM1 Output
    ASSERT_TRUE( driver.SetDutyCycle( 9, PWMDriver::BaseFSD / 2 ) );
    ASSERT_TRUE( driver.Flush() );
    // Set-up the expected I2C messages
    expectedMessages[0][_ExpectedMessageIndexOfPWM1] = driver.FSD() / 2;
    // Check we got it all
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[0] ) ), sizeof( expectedMessages[0] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[0], sizeof( expectedMessages[0] ) );
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[1] ) ), sizeof( expectedMessages[1] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[1], sizeof( expectedMessages[1] ) );
    // Check we didn't get anything else
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Change the Duty Cycle on PWM0 and PWM1 to Max
    ASSERT_TRUE( driver.SetDutyCycle( 8, PWMDriver::BaseFSD ) );
    ASSERT_TRUE( driver.SetDutyCycle( 9, PWMDriver::BaseFSD ) );
    ASSERT_TRUE( driver.Flush() );
    // Set-up the expected I2C messages
    ASSERT_LE( driver.FSD(), UINT8_MAX );
    expectedMessages[0][_ExpectedMessageIndexOfPWM0] = expectedMessages[0][6] = (uint8_t)driver.FSD();
    // Check we got it all
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[0] ) ), sizeof( expectedMessages[0] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[0], sizeof( expectedMessages[0] ) );
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedMessages[1] ) ), sizeof( expectedMessages[1] ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedMessages[1], sizeof( expectedMessages[1] ) );
    // Check we didn't get anything else
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Attempt to change the Duty Cycle on a Non-PWM (Input) Pin
    ASSERT_FALSE( driver.SetDutyCycle( 10, 0xF00 ) );
    // Check we didn't get anything
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Attempt to change the Duty Cycle on a Non-PWM (Output) Pin
    ASSERT_FALSE( driver.SetDutyCycle( 11, 0xF00 ) );
    // Check we didn't get anything
    ASSERT_TRUE( i2c.TxData.IsEmpty() );
}

TEST_F( TestPCA9532PWMGPIODriver, TestGPIORead )
{
    /// Test that we can Read ALL Pins.
    ///
    MockI2CDriver i2c;
    PCA9532PWMGPIODriver driver( static_cast<I2CMasterDriver&>(i2c), 0x0069u, _StandardConfig, NUM_ELEMS( _StandardConfig ) );
    GPIODriver* pgpio = &driver;
    // Wipe out all the initialization guff - we don't care here
    i2c.TxData.Reset();
    static const uint_fast8_t _MockedMessageDataIndex = 3;
    uint8_t mockedMessage0[] =
    //  | Address+R  | Register        | Data |
        { 0xD3, 0x00, Registers::INPUT0, 0x00 };
    uint8_t mockedMessage1[] =
    //  | Address+R  | Register     | Data|
    { 0xD3, 0x00, Registers::INPUT1, 0x00 };
    bool reading;

    i2c.RxData.Add( mockedMessage0, sizeof( mockedMessage0 ) );
    i2c.RxData.Add( mockedMessage1, sizeof( mockedMessage1 ) );
    ASSERT_TRUE( driver.Read( 0, reading ) );
    ASSERT_FALSE( reading );
    ASSERT_EQ( pgpio->Status(), ErrorNo::ErrorOK );
    ASSERT_EQ( driver.ReadErrors(), 0 );

    mockedMessage0[_MockedMessageDataIndex] = 0x01;
    i2c.RxData.Add( mockedMessage0, sizeof( mockedMessage0 ) );
    i2c.RxData.Add( mockedMessage1, sizeof( mockedMessage1 ) );
    MockSystemTick::Wait( 10 );
    ASSERT_TRUE( driver.Read( 0, reading ) );
    ASSERT_TRUE( reading );
    ASSERT_EQ( pgpio->Status(), ErrorNo::ErrorOK );
    ASSERT_EQ( driver.ReadErrors(), 0 );

    mockedMessage1[_MockedMessageDataIndex] = 0x04;
    i2c.RxData.Add( mockedMessage0, sizeof( mockedMessage0 ) );
    i2c.RxData.Add( mockedMessage1, sizeof( mockedMessage1 ) );
    ASSERT_TRUE( driver.Read( 10, reading ) );
    ASSERT_FALSE( reading );
    ASSERT_EQ( i2c.RxData.Count(), sizeof( mockedMessage0 ) + sizeof( mockedMessage1 ) );
    MockSystemTick::Wait( 10 );
    ASSERT_TRUE( driver.Read( 0, reading ) );
    ASSERT_TRUE( reading );
    ASSERT_EQ( pgpio->Status(), ErrorNo::ErrorOK );
    ASSERT_EQ( driver.ReadErrors(), 0 );

    // Test the detection of I2C Read Errors
    // Feed in INPUT1 but not 0
    i2c.RxData.Add( mockedMessage1, sizeof( mockedMessage1 ) );
    MockSystemTick::Wait( 10 );
    // Try to read INPUTs
    ASSERT_FALSE( driver.Read( 7, reading ) );
    // Check we detected the error
    ASSERT_EQ( pgpio->Status(), ErrorNo::ErrorDevice );
    ASSERT_EQ( driver.ReadErrors(), 1 );
}

TEST_F( TestPCA9532PWMGPIODriver, TestGPIOWrite )
{
    /// Test that writing to a GPIO Output sends the correct I2C Message, and also that changing a
    /// non-Output channel sends no I2C Message.
    ///
    MockI2CDriver i2c;
    PCA9532PWMGPIODriver driver( static_cast<I2CMasterDriver&>(i2c), 0x0069u, _StandardConfig, NUM_ELEMS( _StandardConfig ) );
    uint8_t receivedMessage[16];
    // Wipe out all the initialization guff - we don't care here
    i2c.TxData.Reset();
    static const uint_fast8_t _ExpectedMessageIndexOfLS0 = 3;
    static const uint_fast8_t _ExpectedMessageIndexOfLS1 = 4;
    static const uint_fast8_t _ExpectedMessageIndexOfLS2 = 5;
    static const uint_fast8_t _ExpectedMessageIndexOfLS3 = 6;
    uint8_t expectedLEDSelectors[] =
    //  | Address+!W | Register                          | Data                   |
        { 0xD2, 0x00, Registers::LS0 + Registers::AutoInc, 0x04, 0x10, 0x40, 0x00 };

    ASSERT_TRUE( driver.Write( 1, true ) );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS0] &= ~0x0C;
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( driver.Write( 1, false ) );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS0] |= 0x04;
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( driver.Write( 2, false ) );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS0] |= 0x10;
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    // Not an Output Pin - Check for Error and no change to device
    ASSERT_FALSE( driver.Write( 10, false ) );
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Not an Output Pin - Check for Error and no change to device
    ASSERT_FALSE( driver.Write( 13, false ) );
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    ASSERT_TRUE( driver.Write( 11, false ) );
    // No change to Output Pin - Check we didn't get anything
    ASSERT_TRUE( i2c.TxData.IsEmpty() );
    ASSERT_TRUE( driver.Write( 11, true ) );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS2] &= ~0xC0;
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( driver.Write( 12, false ) );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS3] |= 0x01;
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );
}

TEST_F( TestPCA9532PWMGPIODriver, TestGPIOToggle )
{
    /// Test that toggling a GPIO Output sends the correct I2C Message, and also that changing a
    /// non-Output channel sends no I2C Message.
    ///
    MockI2CDriver i2c;
    PCA9532PWMGPIODriver driver( static_cast<I2CMasterDriver&>(i2c), 0x0069u, _StandardConfig, NUM_ELEMS( _StandardConfig ) );
    uint8_t receivedMessage[16];
    // Wipe out all the initialization guff - we don't care here
    i2c.TxData.Reset();
    static const uint_fast8_t _ExpectedMessageIndexOfLS0 = 3;
    static const uint_fast8_t _ExpectedMessageIndexOfLS1 = 4;
    static const uint_fast8_t _ExpectedMessageIndexOfLS2 = 5;
    static const uint_fast8_t _ExpectedMessageIndexOfLS3 = 6;
    uint8_t expectedLEDSelectors[] =
    //  | Address+!W | Register                          | Data                   |
        { 0xD2, 0x00, Registers::LS0 + Registers::AutoInc, 0x04, 0x10, 0x40, 0x00 };

    ASSERT_TRUE( driver.Toggle( 1 ) );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS0] &= ~0x0C;
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( driver.Toggle( 1 ) );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS0] |= 0x04;
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( driver.Toggle( 2 ) );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS0] |= 0x10;
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    // Not an Output Pin - Check for Error and no change to device
    ASSERT_FALSE( driver.Toggle( 10 ) );
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    // Not an Output Pin - Check for Error and no change to device
    ASSERT_FALSE( driver.Toggle( 13 ) );
    ASSERT_TRUE( i2c.TxData.IsEmpty() );

    ASSERT_TRUE( driver.Toggle( 11 ) );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS2] &= ~0xC0;
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );

    ASSERT_TRUE( driver.Toggle( 12 ) );
    expectedLEDSelectors[_ExpectedMessageIndexOfLS3] |= 0x01;
    ASSERT_EQ( i2c.TxData.Remove( receivedMessage, sizeof( expectedLEDSelectors ) ), sizeof( expectedLEDSelectors ) );
    HJ_ASSERT_DATA_EQ( receivedMessage, expectedLEDSelectors, sizeof( expectedLEDSelectors ) );
}

HJ_DEATH_TEST_F( TestPCA9532PWMGPIODriver, TestErrors )
{
    /// Cause some fake I2C Errors and check that the Driver reacts as expected.
    ///
    MockI2CDriver i2c;
    PCA9532PWMGPIODriver driver( static_cast<I2CMasterDriver&>(i2c), 0x0069u, _StandardConfig, NUM_ELEMS( _StandardConfig ) );
    bool dummyRead;

    ASSERT_FALSE( driver.Read( 0, dummyRead ) );
    ASSERT_EQ( driver.GPIODriver::Status(), ErrorNo::ErrorDevice );
    ASSERT_EQ( driver.ReadErrors(), 1 );
    uint8_t mockedMessage0[] =
    //  | Address+R  | Register         | Data|
        { 0xD3, 0x00, Registers::INPUT0, 0x01 };
    uint8_t mockedMessage1[] =
    //  | Address+R  | Register         | Data|
        { 0xD3, 0x00, Registers::INPUT1, 0x00 };

    i2c.RxData.Add( mockedMessage0, sizeof( mockedMessage0 ) );
    i2c.RxData.Add( mockedMessage1, sizeof( mockedMessage1 ) );
    ASSERT_TRUE( driver.Read( 0, dummyRead ) );
    ASSERT_EQ( driver.GPIODriver::Status(), ErrorNo::ErrorOK );
    ASSERT_EQ( driver.ReadErrors(), 1 );

    for ( uint_fast8_t i = 0; i2c.TxData.Count() <= (i2c.TxData.Capacity() - 7); i++ )
    {
        ASSERT_TRUE( driver.Toggle( 12 ) );
    }
    ASSERT_EQ( driver.GPIODriver::Status(), ErrorNo::ErrorOK );
    ASSERT_EQ( driver.WriteErrors(), 0 );
    ASSERT_FALSE( driver.Toggle( 12 ) );
    ASSERT_EQ( driver.GPIODriver::Status(), ErrorNo::ErrorDevice );
    ASSERT_EQ( driver.WriteErrors(), 1 );

    ASSERT_FALSE( driver.Flush() );
    ASSERT_EQ( driver.PWMDriver::Status(), ErrorNo::ErrorDevice );
    // 'Flush()' causes 2 writes - one to PSCx and 1 to PWMx
    ASSERT_EQ( driver.WriteErrors(), 3 );

    ASSERT_TRUE( driver.Enable( 8, true ) );
    ASSERT_EQ( driver.PWMDriver::Status(), ErrorNo::ErrorDevice );
    ASSERT_EQ( driver.WriteErrors(), 3 );
    ASSERT_TRUE( driver.SetFrequency( 1 ) );
    ASSERT_EQ( driver.PWMDriver::Status(), ErrorNo::ErrorDevice );
    ASSERT_EQ( driver.WriteErrors(), 3 );

    EXPECT_HJ_DEBUG_ASSERTS( PCA9532PWMGPIODriver badDriver1( static_cast<I2CMasterDriver&>(i2c), 0x0042u, nullptr, NUM_ELEMS( _IllegalConfig ) ) );
    EXPECT_HJ_DEBUG_ASSERTS( PCA9532PWMGPIODriver badDriver2( static_cast<I2CMasterDriver&>(i2c), 0x0042u, _IllegalConfig, NUM_ELEMS( _IllegalConfig ) - 1 ) );
    EXPECT_HJ_DEBUG_ASSERTS( PCA9532PWMGPIODriver badDriver3( static_cast<I2CMasterDriver&>(i2c), 0x0042u, _IllegalConfig, NUM_ELEMS( _IllegalConfig ) + 1 ) );
    EXPECT_HJ_DEBUG_ASSERTS( PCA9532PWMGPIODriver badDriver4( static_cast<I2CMasterDriver&>(i2c), 0x0042u, _IllegalConfig, NUM_ELEMS( _IllegalConfig ) ) );
    // Check we detected ALL of the illegal things:
    // - Illegal Input Pull-Up
    // - Illegal Output Type
    // - Illegal Alternate Function
    // - Illegal use of "Analog"

    // Bump-up the Coverage with some easy-as wins...
    ASSERT_FALSE( driver.Enable( driver.PinCapacity(), true ) );
    ASSERT_FALSE( driver.SetDutyCycle( driver.PinCapacity(), driver.BaseFSD ) );
    ASSERT_FALSE( driver.Read( driver.PinCapacity(), dummyRead ) );
    ASSERT_FALSE( driver.Write( driver.PinCapacity(), true ) );
    ASSERT_FALSE( driver.Toggle( driver.PinCapacity() ) );

    ASSERT_EQ( driver.MaxFrequency(), 152 );
    ASSERT_EQ( driver.MinFrequency(), 1 );
    ASSERT_EQ( driver.FSD(), 0x00FF );
    ASSERT_EQ( driver.PortCapacity(), UINT32_MAX );
    ASSERT_EQ( driver.PinCapacity(), 16 );
}
