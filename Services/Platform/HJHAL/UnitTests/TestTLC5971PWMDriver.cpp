/// Unit tests for TLC5971PWMDriver
///
/// @file   TestTLC5971PWMDriver.cpp
/// @date   06/05/2016
///

// Includes
#include "gtest/gtest.h"
#include "HJHAL/Dummies/MockUSARTDriver.h"
#include "HJHAL/Dummies/MockGPIODriver.h"

#include "HJHAL/TLC5971PWMDriver.h"

using namespace HamJet::Drivers;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestTLC5971PWMDriver : public testing::Test
{
};

TEST_F( TestTLC5971PWMDriver, TestConstructionSendsInitialControl )
{
    MockUSARTDriver usrt;
    MockGPIODriver gpio;
    TLC5971PWMDriver tlc = TLC5971PWMDriver( &usrt, &gpio, 0, 1 );
    (void)tlc;
    const uint8_t nControlBytes = 28;
    uint8_t written[nControlBytes];
    EXPECT_EQ( usrt.TxData.Count(), nControlBytes );
    // do this so that a failure here doesn't break other unit tests with the same queue
    if ( usrt.TxData.Count() == nControlBytes )
    {
        usrt.TxData.Remove( written, nControlBytes );
    }
    else
    {
        usrt.TxData.Reset();
    }

    ASSERT_EQ( written[0], 0x94 );
    ASSERT_EQ( written[1], 0x5F );
    ASSERT_EQ( written[2], 0xFF );
    ASSERT_EQ( written[3], 0xFF );
    for ( uint8_t i = 4; i < nControlBytes; i++ )
    {
        ASSERT_EQ( written[i], 0x00 );
    }
}

TEST_F( TestTLC5971PWMDriver, TestFullBrightnessOneChannel )
{
    MockUSARTDriver usrt;
    MockGPIODriver gpio;
    TLC5971PWMDriver tlc = TLC5971PWMDriver( &usrt, &gpio, 0, 1 );
    (void)tlc;
    const uint8_t nControlBytes = 28;
    uint8_t written[nControlBytes];
    EXPECT_EQ( usrt.TxData.Count(), nControlBytes );
    // do this so that a failure here doesn't break other unit tests with the same queue
    if ( usrt.TxData.Count() == nControlBytes )
    {
        usrt.TxData.Remove( written, nControlBytes );
    }
    else
    {
        usrt.TxData.Reset();
    }

    // initial 0
    ASSERT_EQ( written[0], 0x94 );
    ASSERT_EQ( written[1], 0x5F );
    ASSERT_EQ( written[2], 0xFF );
    ASSERT_EQ( written[3], 0xFF );
    for ( uint8_t i = 4; i < nControlBytes; i++ )
    {
        ASSERT_EQ( written[i], 0x00 );
    }

    // set channel 10 to full : should still be off as not enabled
    tlc.SetDutyCycle( 10, UINT16_MAX );
    tlc.Flush();
    ASSERT_EQ( usrt.TxData.Count(), nControlBytes );
    usrt.TxData.Remove( written, nControlBytes );
    for ( uint8_t i = 4; i < nControlBytes; i++ )
    {
        ASSERT_EQ( written[i], 0x00 );
    }

    // enable channel 10 and see that it is set
    tlc.Enable( 10, true );
    tlc.Flush();
    EXPECT_EQ( usrt.TxData.Count(), nControlBytes );
    // do this so that a failure here doesn't break other unit tests with the same queue
    if ( usrt.TxData.Count() == nControlBytes )
    {
        usrt.TxData.Remove( written, nControlBytes );
    }
    else
    {
        usrt.TxData.Reset();
    }

    ASSERT_EQ( written[4], 0x00 );
    ASSERT_EQ( written[5], 0x00 );
    ASSERT_EQ( written[6], 0xFF );
    ASSERT_EQ( written[7], 0xFF );
    for ( uint8_t i = 8; i < nControlBytes; i++ )
    {
        ASSERT_EQ( written[i], 0x00 );
    }
}
