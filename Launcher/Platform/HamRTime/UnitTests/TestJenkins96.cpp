/// Tests the Jenkins-96 implementation.
///
/// Note that this MUST match the C# implementation in HJDataUtilities (HamJet.Data.Utilities.DataHelpers)
///

// Includes
#include "gtest/gtest.h"
#include <HamRTime/Utilities/Jenkins96.h>


// Local Functions

using namespace HamJet::RTE::Utilities;

class TestJenkins96 : public testing::Test
{
};

TEST_F( TestJenkins96, TestBasic )
{
    Jenkins96 hash;
    uint8_t c = 1;

    ASSERT_EQ( 0, hash.Hash() );

    hash.ComputeHash( &c, sizeof( c ) );
    ASSERT_TRUE( hash.Hash() != 0 );

    uint32_t last = hash.Hash();

    hash.ComputeHash( &c, sizeof( c ) );
    ASSERT_TRUE( hash.Hash() != 0 );
    ASSERT_TRUE( hash.Hash() != last );
}

TEST_F( TestJenkins96, TestKnownValue )
{
    // NOTE: This Test ensures correlation between the C++ and C# implementations.
    // If you need to change the C++ implementation or this Test, be sure to change the corresponding C# ones in HJDataUtilities!

    Jenkins96 hash;
    // This is the Vessel Identifier for "Pacific Drifter - Jet Tuning" and is equivalent to "6fc637fc-993c-45d2-b222-7b1b79bf7f4e"...
    //                "6fc637fc              - 993c      - 45d2      - b222      - 7b1b79bf7f4e"
    uint8_t data[] = { 0xfc, 0x37, 0xc6, 0x6f, 0x3c, 0x99, 0xd2, 0x45, 0xb2, 0x22, 0x7b, 0x1b, 0x79, 0xbf, 0x7f, 0x4e };
    hash.ComputeHash( data, sizeof( data ) );
    // And this is the Pacific Drifter's Vessel Key...
    ASSERT_EQ( hash.Hash(), 125139556uL );
}

TEST_F( TestJenkins96, TestViaConstructor )
{
    uint8_t data[] = { 1, 2, 3, 4, 5, 6 };

    Jenkins96 hash( data, sizeof( data ) );
    Jenkins96 hash2;

    hash2.ComputeHash( data, sizeof( data ) );

    ASSERT_EQ( hash2.Hash(), hash.Hash() );
}

TEST_F( TestJenkins96, TestClear )
{
    uint8_t data[] = { 0xF0, 0xF1 };

    Jenkins96 hash( data, sizeof( data ) );

    ASSERT_TRUE( hash.Hash() != 0 );

    hash.Clear();
    ASSERT_EQ( hash.Hash(), 0 );
}
