///
/// Test the Blob.
///
/// @file   TestBlob.cpp
/// @date   08/04/2016
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/Blob.h"

using HamJet::RTE::Collections::Blob;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestBlob : public testing::Test
{
};
HJ_CONTAINS_DEATH( TestBlob );

TEST_F( TestBlob, TestGetCount )
{
    uint8_t testArray[5] = { 0, 1, 2, 3, 4 };
    Blob blob;
    blob.Set( testArray, 5 );
    ASSERT_EQ( blob.Count(), 5 );
}

TEST_F( TestBlob, TestGetBasic )
{
    uint8_t testArray[5] = { 0, 1, 2, 3, 4 };
    Blob blob;
    blob.Set( testArray, 5 );
    ASSERT_EQ( blob.Byte( 3 ), 3 );
}

HJ_DEATH_TEST_F( TestBlob, TestGetUngettableSafe )
{
    uint8_t testArray[5] = { 0, 1, 2, 3, 4 };
    Blob blob;
    blob.Set( testArray, 5 );
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, blob.Byte( 10 ) );
}

HJ_DEATH_TEST_F( TestBlob, TestGetUninitialisedSafe )
{
    Blob blob;
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, blob.Byte( 10 ) );
}

TEST_F( TestBlob, TestSetBasic )
{
    uint8_t testArray[5] = { 0, 1, 2, 3, 4 };
    Blob blob;
    blob.Set( testArray, 5 );
    blob.SetByte( 2, 5 );
    ASSERT_EQ( blob.Byte( 2 ), 5 );
    ASSERT_EQ( testArray[2], 5 );

}

HJ_DEATH_TEST_F( TestBlob, TestSetUnsettableSafe )
{
    uint8_t testArray[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    Blob blob;
    // Only allow the blob to manipulate the first 5 bytes
    blob.Set( testArray, 5 );
    ASSERT_HJ_DEBUG_ASSERTS( blob.SetByte( 10, 5 ) );
    ASSERT_EQ( testArray[9], 9 );
}

HJ_DEATH_TEST_F( TestBlob, TestRecoverBytes )
{
    uint8_t testArray[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    Blob blob;
    blob.Set( testArray, 10 );
    blob.SetByte( 0, 100 );
    uint8_t* testArrayAgain = blob.Clear();
    ASSERT_EQ( testArray[0], testArrayAgain[0] );
    ASSERT_EQ( testArrayAgain[0], 100 );

    // check we no longer hold a pointer to the test array
    ASSERT_TRUE( blob.IsEmpty() );
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, blob.Byte( 0 ) );
}
