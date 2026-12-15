/// Test the short bit array class.
///
/// @file   TestShortBitArray.cpp
/// @date   30/07/07
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/BitArray.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Collections;

class TestShortBitArray : public testing::Test
{
};

HJ_CONTAINS_DEATH( TestShortBitArray );

TEST_F( TestShortBitArray, TestNew )
{
    BitArray32 array;

    ASSERT_TRUE( array.NextOneBit( 0 ) == BitArray32::NotFound );
}

TEST_F( TestShortBitArray, TestGet )
{
    BitArray32 array;

    array.Set( 5, true );
    array.Set( 17, true );

    ASSERT_TRUE( array.Get( 5 ) );
    ASSERT_TRUE( array.Get( 17 ) );

    ASSERT_FALSE( array.Get( 16 ) );
    ASSERT_FALSE( array.Get( 18 ) );
}

TEST_F( TestShortBitArray, TestCount )
{
    BitArray32 array;

    ASSERT_EQ( 32, array.Count() );
}

TEST_F( TestShortBitArray, TestSetToOne )
{
    BitArray32 array;

    ASSERT_FALSE( array.Get( 7 ) );

    array.Set( 7, true );
    ASSERT_TRUE( array.Get( 7 ) );

    ASSERT_FALSE( array.Get( 13 ) );

    array.Set( 13, true );
    ASSERT_TRUE( array.Get( 13 ) );
}

TEST_F( TestShortBitArray, TestSetToZero )
{
    BitArray32 array;

    ASSERT_FALSE( array.Get( 29 ) );
    array.Set( 29, true );
    ASSERT_TRUE( array.Get( 29 ) );
    array.Set( 29, false );
    ASSERT_FALSE( array.Get( 29 ) );
}

TEST_F( TestShortBitArray, TestSetFirst )
{
    {
        BitArray32 array;
        array.SetFirst( 5, true );
        for ( uint32_t i = 0; i < 32; i++ )
        {
            ASSERT_EQ( ( i < 5 ), array.Get( i ) );
        }
    }

    {
        BitArray32 array;
        array.SetAll( true );
        array.SetFirst( 5, false );
        for ( uint32_t i = 0; i < 32; i++ )
        {
            ASSERT_EQ( ( i >= 5 ), array.Get( i ) );
        }
    }

    {
        BitArray32 array;
        array.SetFirst( 32, true );
        for ( uint32_t i = 0; i < 32; i++ )
        {
            ASSERT_TRUE( array.Get( i ) );
        }
    }

    {
        BitArray32 array;
        array.SetAll( true );
        array.SetFirst( 32, false );
        for ( uint32_t i = 0; i < 32; i++ )
        {
            ASSERT_FALSE( array.Get( i ) );
        }
    }
}

HJ_DEATH_TEST_F( TestShortBitArray, TestNextOneBit )
{
    BitArray32 array;

    ASSERT_EQ( array.NextOneBit( 0 ), BitArray32::NotFound );

    array.Set( 29, true );
    ASSERT_EQ( 29, array.NextOneBit( 0 ) );

    array.Set( 17, true );
    ASSERT_EQ( 17, array.NextOneBit( 0 ) );

    array.Set( 3, true );
    ASSERT_EQ( 3, array.NextOneBit( 0 ) );

    array.Set( 0, true );
    ASSERT_EQ( 0, array.NextOneBit( 0 ) );

    ASSERT_EQ( 3, array.NextOneBit( 1 ) );
    ASSERT_EQ( 17, array.NextOneBit( 4 ) );
    ASSERT_EQ( 29, array.NextOneBit( 18 ) );

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( BitArray32::NotFound, array.NextOneBit( BitArray32::NotFound ) );
}

HJ_DEATH_TEST_F( TestShortBitArray, TestNextZeroBit )
{
    BitArray32 array;
    array.SetAll( true );

    ASSERT_EQ( array.NextZeroBit( 0 ), BitArray32::NotFound );

    array.Set( 29, false );
    ASSERT_EQ( 29, array.NextZeroBit( 0 ) );

    array.Set( 17, false );
    ASSERT_EQ( 17, array.NextZeroBit( 0 ) );

    array.Set( 3, false );
    ASSERT_EQ( 3, array.NextZeroBit( 0 ) );

    array.Set( 0, false );
    ASSERT_EQ( 0, array.NextZeroBit( 0 ) );

    ASSERT_EQ( 3, array.NextZeroBit( 1 ) );
    ASSERT_EQ( 17, array.NextZeroBit( 4 ) );
    ASSERT_EQ( 29, array.NextZeroBit( 18 ) );

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( BitArray32::NotFound, array.NextZeroBit( BitArray32::NotFound ) );
}

TEST_F( TestShortBitArray, TestAllBitsZero )
{
    BitArray32 array;

    ASSERT_TRUE( array.AllBitsZero() );
    array.Set( 0, true );
    ASSERT_FALSE( array.AllBitsZero() );
    array.Set( 31, true );
    ASSERT_FALSE( array.AllBitsZero() );

    array.SetAll( false );
    ASSERT_TRUE( array.AllBitsZero() );

    array.Set( 10, true );
    ASSERT_FALSE( array.AllBitsZero() );

    array.Set( 10, false );
    ASSERT_TRUE( array.AllBitsZero() );
}

TEST_F( TestShortBitArray, TestHighestOneBit )
{
    BitArray32 array;

    ASSERT_EQ( BitArray32::NotFound, array.HighestOneBit() );

    array.Set( 0, true );
    ASSERT_EQ( 0, array.HighestOneBit() );

    array.Set( 1, true );
    ASSERT_EQ( 1, array.HighestOneBit() );

    array.Set( 31, true );
    ASSERT_EQ( 31, array.HighestOneBit() );

    array.Set( 5, true );
    ASSERT_EQ( 31, array.HighestOneBit() );

    array.Set( 31, false );
    ASSERT_EQ( 5, array.HighestOneBit() );
}

TEST_F( TestShortBitArray, TestAnd )
{
    BitArray32 a1;
    BitArray32 a2;
    BitArray32 a3;

    // AND of disjoint bits gives nothing
    a1.Set( 3, true );
    a2.Set( 4, true );

    a3 = a1;
    a3.And( a2 );

    ASSERT_TRUE( a1.Get( 3 ) );
    ASSERT_TRUE( a2.Get( 4 ) );
    ASSERT_FALSE( a3.Get( 3 ) );
    ASSERT_FALSE( a3.Get( 4 ) );

    // but other bits should still be zero
    ASSERT_FALSE( a3.Get( 2 ) );
    ASSERT_FALSE( a3.Get( 5 ) );

    // AND of one in common gives one
    a2.Set( 3, true );

    a3 = a1;
    a3.And( a2 );

    ASSERT_TRUE( a1.Get( 3 ) );
    ASSERT_TRUE( a2.Get( 4 ) );
    ASSERT_TRUE( a3.Get( 3 ) );
    ASSERT_FALSE( a3.Get( 4 ) );
}

TEST_F( TestShortBitArray, TestOr )
{
    BitArray32 a1;
    BitArray32 a2;
    BitArray32 a3;

    // OR of disjoint bits gives both bits
    a1.Set( 3, true );
    a2.Set( 4, true );

    a3 = a1;
    a3.Or( a2 );

    ASSERT_TRUE( a1.Get( 3 ) );
    ASSERT_TRUE( a2.Get( 4 ) );
    ASSERT_TRUE( a3.Get( 3 ) );
    ASSERT_TRUE( a3.Get( 4 ) );

    // but other bits should still be zero
    ASSERT_FALSE( a3.Get( 2 ) );
    ASSERT_FALSE( a3.Get( 5 ) );

    // OR of one bit in common gives one bit
    a2.Set( 3, true );

    a3 = a1;
    a3.Or( a2 );

    ASSERT_TRUE( a1.Get( 3 ) );
    ASSERT_TRUE( a2.Get( 4 ) );
    ASSERT_TRUE( a3.Get( 3 ) );
    ASSERT_TRUE( a3.Get( 4 ) );
}

TEST_F( TestShortBitArray, TestXor )
{
    BitArray32 a1;
    BitArray32 a2;
    BitArray32 a3;

    // XOR of disjoint bits gives both bits
    a1.Set( 3, true );
    a2.Set( 4, true );

    a3 = a1;
    a3.Or( a2 );

    ASSERT_TRUE( a1.Get( 3 ) );
    ASSERT_TRUE( a2.Get( 4 ) );
    ASSERT_TRUE( a3.Get( 3 ) );
    ASSERT_TRUE( a3.Get( 4 ) );

    // but other bits should still be zero
    ASSERT_FALSE( a3.Get( 2 ) );
    ASSERT_FALSE( a3.Get( 5 ) );

    // XOR of one bit in common gives zero bit
    a2.Set( 3, true );

    a3 = a1;
    a3.Xor( a2 );

    ASSERT_TRUE( a1.Get( 3 ) );
    ASSERT_TRUE( a2.Get( 4 ) );
    ASSERT_FALSE( a3.Get( 3 ) );
    ASSERT_TRUE( a3.Get( 4 ) );
}

TEST_F( TestShortBitArray, TestNot )
{
    BitArray32 a;

    // NOT of all zeros (init value) gives all ones
    a.Not();
    for ( uint32_t i = 0; i < a.Count(); i++ )
    {
        ASSERT_TRUE( a.Get( i ) );
    }

    // NOT a value with only a couple of bits zero
    a.SetAll( true );
    a.Set( 0, false );
    a.Set( 15, false );
    a.Not();
    ASSERT_TRUE( a.Get( 0 ) );
    ASSERT_TRUE( a.Get( 15 ) );
    ASSERT_FALSE( a.Get( 1 ) );
    ASSERT_FALSE( a.Get( 14 ) );
    ASSERT_FALSE( a.Get( 16 ) );
    ASSERT_FALSE( a.Get( 31 ) );

    // ensure ~(~0) == 0
    a.SetAll( false );
    a.Not();
    a.Not();
    ASSERT_TRUE( a.AllBitsZero() );
}

TEST_F( TestShortBitArray, TestSetAll )
{
    BitArray32 a;
    ASSERT_TRUE( a.AllBitsZero() );

    a.SetAll( true );
    for ( uint32_t i = 0; i < a.Count(); i++ )
    {
        ASSERT_TRUE( a.Get( i ) );
    }

    a.SetAll( false );
    for ( uint32_t i = 0; i < a.Count(); i++ )
    {
        ASSERT_FALSE( a.Get( i ) );
    }
}

TEST_F( TestShortBitArray, TestNative )
{
    BitArray32 array;

    array.Set( 0, true );
    array.Set( 10, true );
    array.Set( 15, true );
    array.Set( 31, true );

    ASSERT_EQ( 0x80008401UL, array.GetNative() );
}
