/// Test the WPA2Passkey class.
///
/// @file   TestWPA2Passkey.cpp
/// @date   22/11/2017
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/WPA2Passkey.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Utilities;

class TestWPA2Passkey : public testing::Test
{
};

TEST_F( TestWPA2Passkey, TestSimple )
{
    // This is really a regression test. It tests that the class gives the same key
    // for a given input as it did in AVX3Firmware-6.227
    WPA2Passkey passkey1( "12345", 5, "SDU-16229300", 12 );
    EXPECT_STREQ( passkey1.GetPasskey(), "<DJLQ]LdLGYnrGL[NCfSk@\\ndbAlIR@APxEIlovCYI?" );

    // Different access code
    WPA2Passkey passkey2( "99999", 5, "SDU-16229300", 12 );
    EXPECT_STREQ( passkey2.GetPasskey(), "=_TA_Xldo`mOfIbKO<umTFEI;cgfwn>O_[nlN:<ewAH" );

    // Different pepper
    WPA2Passkey passkey3( "99999", 5, "SDU-17079536", 12 );
    EXPECT_STREQ( passkey3.GetPasskey(), "TFyc:wxj?ytb]K]yc[xTW=VhXpu?`ZNk?RD`TRP;?pI" );
}
