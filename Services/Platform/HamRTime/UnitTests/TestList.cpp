/// Test the list class.
///
/// @file   TestList.cpp
/// @date   30/07/07
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Collections/List.h"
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

class TestList : public testing::Test
{
protected:
    static bool Int8EqualsPredicate( const int8_t & item, const int8_t & arg )
    {
        return item == arg;
    }

    static bool EqualsPredicate( const int& item, const int& arg )
    {
        return item == arg;
    }

    static bool EqualsPredicateDirect( int item, const int& arg )
    {
        return item == arg;
    }

    static bool Int16EqualsPredicate( const int16_t & item, const int16_t & arg )
    {
        return item == arg;
    }

    static int32_t Comparator( const int& left, const int& right )
    {
        return left - right;
    }

    static int32_t Comparator( const int8_t & left, const int8_t & right )
    {
        return left - right;
    }

    static int32_t Comparator( const int16_t & left, const int16_t & right )
    {
        return left - right;
    }
};

TEST_F( TestList, TestNew )
{
    List<int> list( 10 );

    ASSERT_TRUE( list.Count() == 0 );
    ASSERT_TRUE( list.Capacity() == 10 );
}

TEST_F( TestList, TestAdd )
{
    List<int> list( 3 );
    ASSERT_TRUE( list.Count() == 0 );

    ASSERT_TRUE( list.Add( 5 ) );
    ASSERT_TRUE( list.Count() == 1 );
    ASSERT_TRUE( list.Add( 6 ) );
    ASSERT_TRUE( list.Count() == 2 );
    ASSERT_TRUE( list.Add( 7 ) );
    ASSERT_TRUE( list.Count() == 3 );

    ASSERT_FALSE( list.Add( 42 ) );
    ASSERT_TRUE( list.Count() == 3 );
}

TEST_F( TestList, TestItem )
{
    List<int> list( 10 );

    list.Add( 5 );
    list.Add( 6 );
    list.Add( 7 );

    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_EQ( *list.Item( 1 ), 6 );
    ASSERT_EQ( *list.Item( 2 ), 7 );
}

TEST_F( TestList, TestBadItem )
{
    List<int> list( 10 );

    list.Add( 5 );
    list.Add( 6 );
    list.Add( 7 );

    ASSERT_EQ( *list.Item( 2 ), 7 );
    ASSERT_EQ( list.Item( 3 ), (int *)NULL );
    ASSERT_EQ( list.Item( 4 ), (int *)NULL );
    ASSERT_EQ( list.Item( 999 ), (int *)NULL );
}

TEST_F( TestList, TestFind )
{
    List<int> list( 10 );

    // test Find on empty list
    ASSERT_EQ( list.Find( EqualsPredicate, 17 ), (int*)NULL );

    list.Add( 8 );
    list.Add( 9 );
    list.Add( 15 );

    ASSERT_EQ( list.Find( EqualsPredicate, 17 ), (int*)NULL );
    ASSERT_EQ( list.Find( EqualsPredicate, 3 ), (int*)NULL );

    ASSERT_NE( list.Find( EqualsPredicate, 8 ), (int*)NULL );
    ASSERT_EQ( *list.Find( EqualsPredicate, 8 ), 8 );
    ASSERT_NE( list.Find( EqualsPredicate, 9 ), (int*)NULL );
    ASSERT_EQ( *list.Find( EqualsPredicate, 9 ), 9 );
    ASSERT_NE( list.Find( EqualsPredicate, 15 ), (int*)NULL );
    ASSERT_EQ( *list.Find( EqualsPredicate, 15 ), 15 );
}

TEST_F( TestList, TestFindDirect )
{
    List<int> list( 10 );
    static const int NotFound = -1;

    // test Find on empty list
    ASSERT_EQ( list.Find<>( EqualsPredicateDirect, NotFound, 17 ), NotFound );

    list.Add( 8 );
    list.Add( 9 );
    list.Add( 15 );

    ASSERT_EQ( list.Find( EqualsPredicateDirect, NotFound, 17 ), NotFound );
    ASSERT_EQ( list.Find( EqualsPredicateDirect, NotFound, 3 ), NotFound );

    ASSERT_NE( list.Find( EqualsPredicateDirect, NotFound, 8 ), NotFound );
    ASSERT_EQ( list.Find( EqualsPredicateDirect, NotFound, 8 ), 8 );
    ASSERT_NE( list.Find( EqualsPredicateDirect, NotFound, 9 ), NotFound );
    ASSERT_EQ( list.Find( EqualsPredicateDirect, NotFound, 9 ), 9 );
    ASSERT_NE( list.Find( EqualsPredicateDirect, NotFound, 15 ), NotFound );
    ASSERT_EQ( list.Find( EqualsPredicateDirect, NotFound, 15 ), 15 );
}

TEST_F( TestList, TestRemove )
{
    List<int> list( 10 );

    // Removing from an empty list is fine
    ASSERT_FALSE( list.Remove( 17 ) );

    list.Add( 7 );
    // Can't remove it if it isn't there
    ASSERT_FALSE( list.Remove( 17 ) );
    ASSERT_EQ( list.Count(), 1 );

    // Can remove
    ASSERT_TRUE( list.Remove( 7 ) );
    ASSERT_EQ( list.Count(), 0 );
}

TEST_F( TestList, TestRemoveLast )
{
    List<int> list( 10 );

    list.Add( 1 );
    list.Add( 2 );
    list.Add( 3 );

    // Can remove the last
    ASSERT_TRUE( list.Remove( 3 ) );

    ASSERT_EQ( list.Count(), 2 );
    ASSERT_EQ( *list.Item( 0 ), 1 );
    ASSERT_EQ( *list.Item( 1 ), 2 );
}

TEST_F( TestList, TestRemoveMiddle )
{
    List<int> list( 10 );

    list.Add( 1 );
    list.Add( 2 );
    list.Add( 3 );

    // Can remove the middle element
    ASSERT_TRUE( list.Remove( 2 ) );

    ASSERT_EQ( list.Count(), 2 );
    ASSERT_EQ( *list.Item( 0 ), 1 );
    ASSERT_EQ( *list.Item( 1 ), 3 );
}

TEST_F( TestList, TestRemoveFirst )
{
    List<int> list( 10 );

    list.Add( 1 );
    list.Add( 2 );
    list.Add( 3 );

    // Can remove the first element
    ASSERT_TRUE( list.Remove( 1 ) );

    ASSERT_EQ( list.Count(), 2 );
    ASSERT_EQ( *list.Item( 0 ), 2 );
    ASSERT_EQ( *list.Item( 1 ), 3 );
}

TEST_F( TestList, TestRemoveMix )
{
    List<int> list( 10 );

    list.Add( 1 );
    list.Add( 2 );
    list.Add( 3 );
    list.Remove( 2 );
    ASSERT_EQ( list.Count(), 2 );
    list.Add( 5 );
    list.Add( 6 );
    ASSERT_EQ( list.Count(), 4 );
    list.Remove( 5 );
    ASSERT_EQ( list.Count(), 3 );
}

TEST_F( TestList, TestRemoveAt )
{
    List<int> list( 10 );

    // Removing from an empty list is fine
    // Just checking for Assertions here...
    list.RemoveAt( 0 );
    list.RemoveAt( 1 );

    list.Add( 7 );
    // Can't remove it if it isn't there
    list.RemoveAt( 1 );
    ASSERT_EQ( list.Count(), 1 );

    // Can remove
    list.RemoveAt( 0 );
    ASSERT_EQ( list.Count(), 0 );

    // All other conditions are checked by testing Remove()
}

TEST_F( TestList, TestClear )
{
    List<int> list( 10 );

    list.Add( 1 );
    list.Add( 2 );
    list.Add( 3 );
    ASSERT_EQ( list.Count(), 3 );

    list.Clear();
    ASSERT_EQ( list.Count(), 0 );
    ASSERT_EQ( list.Item( 0 ), (int *)NULL );
}

TEST_F( TestList, TestIndexOf )
{
    List<int> list( 10 );

    ASSERT_EQ( list.IndexOf( 2 ), list.NotFound );
    list.Add( 3 );
    list.Add( 2 );
    list.Add( 2 );
    list.Add( 1 );
    ASSERT_EQ( list.IndexOf( 3 ), 0 );
    ASSERT_EQ( list.IndexOf( 2 ), 1 );
    ASSERT_EQ( list.IndexOf( 1 ), 3 );
}

TEST_F( TestList, TestInsertIndex )
{
    List<int> list( 3 );

    ASSERT_EQ( list.Count(), 0 );

    ASSERT_TRUE( list.Add( 2 ) );
    ASSERT_EQ( *list.Item( 0 ), 2 );

    ASSERT_TRUE( list.Insert( (uint32_t)0, 1 ) );
    ASSERT_TRUE( list.Insert( (uint32_t)100, 3 ) );

    ASSERT_EQ( *list.Item( 0 ), 1 );
    ASSERT_EQ( *list.Item( 1 ), 2 );
    ASSERT_EQ( *list.Item( 2 ), 3 );

    ASSERT_FALSE( list.Insert( (uint32_t)0, 42 ) );
    ASSERT_EQ( list.Count(), 3 );
}

TEST_F( TestList, TestInsertComparator )
{
    List<int> list( 3 );

    ASSERT_TRUE( list.Insert( Comparator, 5 ) );
    ASSERT_TRUE( list.Insert( Comparator, 42 ) );
    ASSERT_TRUE( list.Insert( Comparator, -18 ) );
    ASSERT_FALSE( list.Insert( Comparator, 100 ) );

    ASSERT_EQ( list.Count(), 3 );
    ASSERT_EQ( *list.Item( 0 ), -18 );
    ASSERT_EQ( *list.Item( 1 ), 5 );
    ASSERT_EQ( *list.Item( 2 ), 42 );
}

TEST_F( TestList, TestGetRawData )
{
    List<int> list( 3 );
    int* pdata;

    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 0 );

    list.Add( 5 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == sizeof( int ) );
    ASSERT_TRUE( pdata[0] == 5 );
    list.Add( 6 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 2 * sizeof( int ) );
    ASSERT_TRUE( pdata[0] == 5 );
    ASSERT_TRUE( pdata[1] == 6 );
    list.Add( 7 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 3 * sizeof( int ) );
    ASSERT_TRUE( pdata[0] == 5 );
    ASSERT_TRUE( pdata[1] == 6 );
    ASSERT_TRUE( pdata[2] == 7 );

    list.Remove( 6 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 2 * sizeof( int ) );
    ASSERT_TRUE( pdata[0] == 5 );
    ASSERT_TRUE( pdata[1] == 7 );
    list.Remove( 7 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == sizeof( int ) );
    ASSERT_TRUE( pdata[0] == 5 );
    list.Remove( 5 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 0 );
}

TEST_F( TestList, TestByteSized )
{
    List<int8_t > list( 3 );
    int8_t * pdata;

    // Test New
    ASSERT_TRUE( list.Count() == 0 );
    ASSERT_TRUE( list.Capacity() == 3 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 0 );

    // Test Add
    ASSERT_TRUE( list.Add( 5 ) );
    ASSERT_TRUE( list.Count() == 1 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == sizeof( int8_t ) );
    ASSERT_TRUE( pdata[0] == 5 );

    ASSERT_TRUE( list.Add( 6 ) );
    ASSERT_TRUE( list.Count() == 2 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_EQ( *list.Item( 1 ), 6 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 2 * sizeof( int8_t ) );
    ASSERT_TRUE( pdata[0] == 5 );
    ASSERT_TRUE( pdata[1] == 6 );

    ASSERT_TRUE( list.Add( 7 ) );
    ASSERT_TRUE( list.Count() == 3 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_EQ( *list.Item( 1 ), 6 );
    ASSERT_EQ( *list.Item( 2 ), 7 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 3 * sizeof( int8_t ) );
    ASSERT_TRUE( pdata[0] == 5 );
    ASSERT_TRUE( pdata[1] == 6 );
    ASSERT_TRUE( pdata[2] == 7 );

    ASSERT_FALSE( list.Add( 42 ) );
    ASSERT_TRUE( list.Count() == 3 );

    // Test Find
    ASSERT_EQ( list.Find( Int8EqualsPredicate, (int8_t)42 ), (int8_t *)NULL );
    ASSERT_NE( list.Find( Int8EqualsPredicate, (int8_t)6 ), (int8_t *)NULL );
    ASSERT_EQ( *list.Find( Int8EqualsPredicate, (int8_t)6 ), 6 );

    // Test Remove
    ASSERT_FALSE( list.Remove( 42 ) );
    ASSERT_TRUE( list.Count() == 3 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_EQ( *list.Item( 1 ), 6 );
    ASSERT_EQ( *list.Item( 2 ), 7 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 3 * sizeof( int8_t ) );
    ASSERT_TRUE( pdata[0] == 5 );
    ASSERT_TRUE( pdata[1] == 6 );
    ASSERT_TRUE( pdata[2] == 7 );

    ASSERT_TRUE( list.Remove( 6 ) );
    ASSERT_TRUE( list.Count() == 2 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_EQ( *list.Item( 1 ), 7 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 2 * sizeof( int8_t ) );
    ASSERT_TRUE( pdata[0] == 5 );
    ASSERT_TRUE( pdata[1] == 7 );

    ASSERT_TRUE( list.Remove( 7 ) );
    ASSERT_TRUE( list.Count() == 1 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == sizeof( int8_t ) );
    ASSERT_TRUE( pdata[0] == 5 );

    ASSERT_TRUE( list.Remove( 5 ) );
    ASSERT_TRUE( list.Count() == 0 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 0 );

    // Test Insert Index
    ASSERT_TRUE( list.Add( 2 ) );
    ASSERT_EQ( *list.Item( 0 ), 2 );

    ASSERT_TRUE( list.Insert( (uint32_t)0, 1 ) );
    ASSERT_TRUE( list.Insert( (uint32_t)100, 3 ) );

    ASSERT_EQ( *list.Item( 0 ), 1 );
    ASSERT_EQ( *list.Item( 1 ), 2 );
    ASSERT_EQ( *list.Item( 2 ), 3 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 3 * sizeof( int8_t ) );
    ASSERT_TRUE( pdata[0] == 1 );
    ASSERT_TRUE( pdata[1] == 2 );
    ASSERT_TRUE( pdata[2] == 3 );

    ASSERT_FALSE( list.Insert( (uint32_t)0, 42 ) );
    ASSERT_EQ( list.Count(), 3 );

    // Test Insert Comparator
    list.Clear();

    ASSERT_TRUE( list.Insert( Comparator, 5 ) );
    ASSERT_TRUE( list.Insert( Comparator, 42 ) );
    ASSERT_TRUE( list.Insert( Comparator, -18 ) );
    ASSERT_FALSE( list.Insert( Comparator, 100 ) );

    ASSERT_EQ( list.Count(), 3 );
    ASSERT_EQ( *list.Item( 0 ), -18 );
    ASSERT_EQ( *list.Item( 1 ), 5 );
    ASSERT_EQ( *list.Item( 2 ), 42 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 3 * sizeof( int8_t ) );
    ASSERT_TRUE( pdata[0] == -18 );
    ASSERT_TRUE( pdata[1] == 5 );
    ASSERT_TRUE( pdata[2] == 42 );
}

TEST_F( TestList, TestWordSized )
{
    List<int16_t > list( 3 );
    int16_t * pdata;

    // Test New
    ASSERT_TRUE( list.Count() == 0 );
    ASSERT_TRUE( list.Capacity() == 3 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 0 );

    // Test Add
    ASSERT_TRUE( list.Add( 5 ) );
    ASSERT_TRUE( list.Count() == 1 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == sizeof( int16_t ) );
    ASSERT_TRUE( pdata[0] == 5 );

    ASSERT_TRUE( list.Add( 6 ) );
    ASSERT_TRUE( list.Count() == 2 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_EQ( *list.Item( 1 ), 6 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 2 * sizeof( int16_t ) );
    ASSERT_TRUE( pdata[0] == 5 );
    ASSERT_TRUE( pdata[1] == 6 );

    ASSERT_TRUE( list.Add( 7 ) );
    ASSERT_TRUE( list.Count() == 3 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_EQ( *list.Item( 1 ), 6 );
    ASSERT_EQ( *list.Item( 2 ), 7 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 3 * sizeof( int16_t ) );
    ASSERT_TRUE( pdata[0] == 5 );
    ASSERT_TRUE( pdata[1] == 6 );
    ASSERT_TRUE( pdata[2] == 7 );

    ASSERT_FALSE( list.Add( 42 ) );
    ASSERT_TRUE( list.Count() == 3 );

    // Test Find
    ASSERT_EQ( list.Find( Int16EqualsPredicate, (int16_t)42 ), (int16_t *)NULL );
    ASSERT_NE( list.Find( Int16EqualsPredicate, (int16_t)6 ), (int16_t *)NULL );
    ASSERT_EQ( *list.Find( Int16EqualsPredicate, (int16_t)6 ), 6 );

    // Test Remove
    ASSERT_FALSE( list.Remove( 42 ) );
    ASSERT_TRUE( list.Count() == 3 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_EQ( *list.Item( 1 ), 6 );
    ASSERT_EQ( *list.Item( 2 ), 7 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 3 * sizeof( int16_t ) );
    ASSERT_TRUE( pdata[0] == 5 );
    ASSERT_TRUE( pdata[1] == 6 );
    ASSERT_TRUE( pdata[2] == 7 );

    ASSERT_TRUE( list.Remove( 6 ) );
    ASSERT_TRUE( list.Count() == 2 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_EQ( *list.Item( 1 ), 7 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 2 * sizeof( int16_t ) );
    ASSERT_TRUE( pdata[0] == 5 );
    ASSERT_TRUE( pdata[1] == 7 );

    ASSERT_TRUE( list.Remove( 7 ) );
    ASSERT_TRUE( list.Count() == 1 );
    ASSERT_EQ( *list.Item( 0 ), 5 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == sizeof( int16_t ) );
    ASSERT_TRUE( pdata[0] == 5 );

    ASSERT_TRUE( list.Remove( 5 ) );
    ASSERT_TRUE( list.Count() == 0 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 0 );

    // Test Insert Index
    ASSERT_TRUE( list.Add( 2 ) );
    ASSERT_EQ( *list.Item( 0 ), 2 );

    ASSERT_TRUE( list.Insert( (uint32_t)0, 1 ) );
    ASSERT_TRUE( list.Insert( (uint32_t)100, 3 ) );

    ASSERT_EQ( *list.Item( 0 ), 1 );
    ASSERT_EQ( *list.Item( 1 ), 2 );
    ASSERT_EQ( *list.Item( 2 ), 3 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 3 * sizeof( int16_t ) );
    ASSERT_TRUE( pdata[0] == 1 );
    ASSERT_TRUE( pdata[1] == 2 );
    ASSERT_TRUE( pdata[2] == 3 );

    ASSERT_FALSE( list.Insert( (uint32_t)0, 42 ) );
    ASSERT_EQ( list.Count(), 3 );

    // Test Insert Comparator
    list.Clear();

    ASSERT_TRUE( list.Insert( Comparator, 5 ) );
    ASSERT_TRUE( list.Insert( Comparator, 42 ) );
    ASSERT_TRUE( list.Insert( Comparator, -18 ) );
    ASSERT_FALSE( list.Insert( Comparator, 100 ) );

    ASSERT_EQ( list.Count(), 3 );
    ASSERT_EQ( *list.Item( 0 ), -18 );
    ASSERT_EQ( *list.Item( 1 ), 5 );
    ASSERT_EQ( *list.Item( 2 ), 42 );
    ASSERT_TRUE( list.GetRawData( (const uint8_t **)&pdata ) == 3 * sizeof( int16_t ) );
    ASSERT_TRUE( pdata[0] == -18 );
    ASSERT_TRUE( pdata[1] == 5 );
    ASSERT_TRUE( pdata[2] == 42 );
}
