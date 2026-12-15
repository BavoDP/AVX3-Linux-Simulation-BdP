/// Test the bit array class.
///
/// @file   TestBitArray.cpp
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

class TestBitArray : public testing::Test
{
};
HJ_CONTAINS_DEATH( TestBitArray );

TEST_F( TestBitArray, TestNew )
{
    BitArray array( 100 );

    ASSERT_EQ( BitArray::NotFound, array.NextOneBit( 0 ) );
}

HJ_DEATH_TEST_F( TestBitArray, TestGet )
{
    BitArray array( 100 );

    array.Set( 5, true );
    array.Set( 17, true );

    ASSERT_TRUE( array.Get( 5 ) );
    ASSERT_TRUE( array.Get( 17 ) );

    ASSERT_FALSE( array.Get( 16 ) );
    ASSERT_FALSE( array.Get( 18 ) );

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( false, array.Get( 200 ) );  // out-of-bounds index should return false
}

TEST_F( TestBitArray, TestCount )
{
    BitArray array( 100 );

    ASSERT_EQ( 100, array.Count() );
}

TEST_F( TestBitArray, TestSetToOne )
{
    BitArray array( 100 );

    ASSERT_FALSE( array.Get( 7 ) );

    array.Set( 7, true );
    ASSERT_TRUE( array.Get( 7 ) );

    ASSERT_FALSE( array.Get( 13 ) );

    array.Set( 13, true );
    ASSERT_TRUE( array.Get( 13 ) );
}

TEST_F( TestBitArray, TestSetToZero )
{
    BitArray array( 100 );

    ASSERT_FALSE( array.Get( 29 ) );
    array.Set( 29, true );
    ASSERT_TRUE( array.Get( 29 ) );
    array.Set( 29, false );
    ASSERT_FALSE( array.Get( 29 ) );
}

HJ_DEATH_TEST_F( TestBitArray, TestNextOneBit )
{
    BitArray array( 100 );

    ASSERT_EQ( BitArray::NotFound, array.NextOneBit( 0 ) );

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

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( BitArray::NotFound, array.NextOneBit( BitArray::NotFound ) );
}

HJ_DEATH_TEST_F( TestBitArray, TestNextZeroBit )
{
    BitArray array( 100 );
    array.SetAll( true );

    ASSERT_EQ( BitArray::NotFound, array.NextZeroBit( 0 ) );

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

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( BitArray::NotFound, array.NextOneBit( BitArray::NotFound ) );
}

TEST_F( TestBitArray, TestHuge )
{
    BitArray array( 3000 );

    array.Set( 2999, true );
    ASSERT_EQ( 2999, array.NextOneBit( 0 ) );

    array.Set( 144, true );
    ASSERT_EQ( 144, array.NextOneBit( 0 ) );
}

TEST_F( TestBitArray, TestNative )
{
    BitArray array( 65 );

    array.Set( 2, true );
    array.Set( 32, true );
    array.Set( 63, true );
    array.Set( 64, true );

    uint32_t  count;

    const uint32_t * pbits = array.GetNative( count );
    ASSERT_EQ( 3, count );
    ASSERT_EQ( 0x4, pbits[0] );
    ASSERT_EQ( 0x80000001U, pbits[1] );
    ASSERT_EQ( 1, pbits[2] );
}

TEST_F( TestBitArray, TestAnd )
{
    BitArray a1( 60 );
    BitArray a2( 60 );
    BitArray a3( 60 );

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

TEST_F( TestBitArray, TestOr )
{
    BitArray a1( 60 );
    BitArray a2( 60 );
    BitArray a3( 60 );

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

TEST_F( TestBitArray, TestXor )
{
    BitArray a1( 60 );
    BitArray a2( 60 );
    BitArray a3( 60 );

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

    // XOR with self should give zero
    a3.Xor( a3 );
    ASSERT_EQ( 0, a3.Cardinality() );
}

TEST_F( TestBitArray, TestNot )
{
    BitArray a( 60 );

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
    ASSERT_FALSE( a.Get( 59 ) );

    // ensure ~(~0) == 0
    a.SetAll( false );
    a.Not();
    a.Not();
    ASSERT_TRUE( a.AllBitsZero() );
}

TEST_F( TestBitArray, TestAssign )
{
    BitArray a1( 60 );
    BitArray a2( 60 );
    BitArray a3( 70 );

    a1.Set( 3, true );
    a1.Set( 17, true );

    a1 = a1;  // assignment to self (should do nothing)
    ASSERT_TRUE( a1.Get( 3 ) );
    ASSERT_TRUE( a1.Get( 17 ) );
    ASSERT_EQ( 2, a1.Cardinality() );

    a2 = a1;
    ASSERT_TRUE( a2.Get( 3 ) );
    ASSERT_TRUE( a2.Get( 17 ) );
    ASSERT_EQ( 2, a2.Cardinality() );

    a2.Set( 33, true );
    ASSERT_TRUE( a2.Get( 33 ) );

    a2 = a1;
    ASSERT_FALSE( a2.Get( 33 ) );

    a3 = a1;
    ASSERT_TRUE( a3.Get( 3 ) );
    ASSERT_TRUE( a3.Get( 17 ) );
    ASSERT_EQ( 2, a3.Cardinality() );
}

TEST_F( TestBitArray, TestSetAll )
{
    BitArray a( 60 );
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

TEST_F( TestBitArray, TestAllBitsZero )
{
    BitArray array( 60 );

    ASSERT_TRUE( array.AllBitsZero() );
    array.Set( 0, true );
    ASSERT_FALSE( array.AllBitsZero() );
    array.Set( 59, true );
    ASSERT_FALSE( array.AllBitsZero() );

    array.SetAll( false );
    ASSERT_TRUE( array.AllBitsZero() );

    array.Set( 10, true );
    ASSERT_FALSE( array.AllBitsZero() );

    array.Set( 10, false );
    ASSERT_TRUE( array.AllBitsZero() );
}

TEST_F( TestBitArray, TestHighestOneBit )
{
    BitArray array( 60 );

    ASSERT_EQ( BitArray::NotFound, array.HighestOneBit() );

    array.Set( 0, true );
    ASSERT_EQ( 0, array.HighestOneBit() );

    array.Set( 1, true );
    ASSERT_EQ( 1, array.HighestOneBit() );

    array.Set( 59, true );
    ASSERT_EQ( 59, array.HighestOneBit() );

    array.Set( 5, true );
    ASSERT_EQ( 59, array.HighestOneBit() );

    array.Set( 59, false );
    ASSERT_EQ( 5, array.HighestOneBit() );
}

HJ_DEATH_TEST_F( TestBitArray, TestZeroLength )
{
    BitArray array( 0 );

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( false, array.Get( 0 ) );
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( BitArray::NotFound, array.HighestOneBit() );
    ASSERT_EQ( BitArray::NotFound, array.NextZeroBit( 0 ) );
    ASSERT_EQ( BitArray::NotFound, array.NextOneBit( 0 ) );
}

HJ_DEATH_TEST_F( TestBitArray, TestCardinality )
{
    BitArray array( 10 );
    ASSERT_EQ( 0, array.Cardinality() );

    array.Set( 0, true );
    array.Set( 5, true );
    array.Set( 9, true );
    ASSERT_EQ( 3, array.Cardinality() );

    array.Set( 4, true );
    array.Set( 5, true );
    ASSERT_EQ( 4, array.Cardinality() );

    ASSERT_HJ_DEBUG_ASSERTS( array.Set( 15, true ) );
    ASSERT_EQ( 4, array.Cardinality() );

    array.Set( 0, false );
    array.Set( 4, false );
    ASSERT_EQ( 2, array.Cardinality() );

    array.Set( 5, false );
    array.Set( 9, false );
    ASSERT_EQ( 0, array.Cardinality() );
}

HJ_DEATH_TEST_F( TestBitArray, TestEquals )
{
    BitArray a1( 10 );
    BitArray a2( 10 );
    BitArray a3( 15 );

    ASSERT_TRUE( a1.Equals( a2 ) );   // all-zero BitArrays equal
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( false, a1.Equals( a3 ) ); // different-length BitArrays never equal

    a1.Set( 5, true );
    a1.Set( 9, true );
    ASSERT_FALSE( a1.Equals( a2 ) );
    a2.Set( 9, true );
    ASSERT_FALSE( a1.Equals( a2 ) );
    a2.Set( 5, true );
    ASSERT_TRUE( a1.Equals( a2 ) );

    ASSERT_TRUE( a1.Equals( a1 ) );   // should always equal itself!
}

TEST_F( TestBitArray, TestNotOurs )
{
    uint8_t bytes[4] = { 0x01, 0x02, 0x03, 0x04 };
    BitArray b( bytes, 4 );

    ASSERT_FALSE( b.AllBitsZero() );
    ASSERT_EQ( ( 4 * 8 ), b.Count() );

    // bits 0, 9, 16, 17, 26 will be 1 if the bytes have been cast correctly
    // implemented such that if it fails you can tell from the line number which one
    for ( uint32_t i = 0; i <= b.Count(); i++ )
    {
        switch ( i )
        {
        case 0:
            ASSERT_TRUE( b.Get( i ) );
            break;
        case 9:
            ASSERT_TRUE( b.Get( i ) );
            break;
        case 16:
            ASSERT_TRUE( b.Get( i ) );
            break;
        case 17:
            ASSERT_TRUE( b.Get( i ) );
            break;
        case 26:
            ASSERT_TRUE( b.Get( i ) );
            break;
        case 32:
            ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( false, b.Get( i ) );
            break;
        default:
            ASSERT_FALSE( b.Get( i ) );
            break;
        }
    }
    b.Set( 7, true );
    ASSERT_EQ( 0x81, bytes[0] );
    b.Set( 28, true );
    b.Set( 29, true );
    b.Set( 31, true );
    ASSERT_EQ( 0xB4, bytes[3] );
}
