/// Test the LinkedList class.
///
/// @file   TestLinkedList.cpp
/// @date   10/04/17
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Collections/LinkedList.h"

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

class TestLinkedList : public testing::Test
{
protected:
    class TestListItem : public LinkedListNode
    {
    public:
        explicit TestListItem( uint32_t value )
            : LinkedListNode()
        {
            Value = value;
        }

        uint32_t Value;
    };

    static bool Predicate1( const TestListItem& item )
    {
        return item.Value == 42;
    }

    static bool Predicate2( const TestListItem& item, const TestListItem& arg )
    {
        return item.Value == arg.Value;
    }
};

TEST_F( TestLinkedList, TestNew )
{
    LinkedList<TestListItem> list;

    ASSERT_TRUE( list.Count() == 0 );
}

TEST_F( TestLinkedList, TestAddLast )
{
    LinkedList<TestListItem> list;
    EXPECT_EQ( list.Count(), 0 );

    TestListItem item1( 1 );
    list.AddLast( item1 );
    EXPECT_EQ( list.Count(), 1 );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.First()->Value, 1 );

    TestListItem item2( 2 );
    list.AddLast( item2 );
    EXPECT_EQ( list.Count(), 2 );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.First()->Value, 1 );
    ASSERT_EQ( list.Last()->Value, 2 );

    TestListItem item3( 3 );
    list.AddLast( item3 );
    EXPECT_EQ( list.Count(), 3 );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.First()->Value, 1 );
    ASSERT_EQ( list.Last()->Value, 3 );

    TestListItem item4( 4 );
    list.AddLast( item4 );
    EXPECT_EQ( list.Count(), 4 );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.First()->Value, 1 );
    ASSERT_EQ( list.Last()->Value, 4 );

    uint32_t i = 0;
    for ( TestListItem* pwalk = list.First(); pwalk != nullptr; pwalk = list.Next( *pwalk ) )
    {
        i++;
        ASSERT_EQ( pwalk->Value, i );
    }
    ASSERT_EQ( i, 4 );
}

TEST_F( TestLinkedList, TestAddAfter )
{
    LinkedList<TestListItem> list;
    EXPECT_EQ( list.Count(), 0 );

    TestListItem item1( 1 );
    TestListItem item2( 2 );
    TestListItem item3( 3 );
    TestListItem item4( 4 );

    list.AddLast( item1 );
    list.AddLast( item2 );
    list.AddLast( item3 );

    list.AddAfter( &item1, item4 );
    EXPECT_EQ( list.Count(), 4 );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.First()->Value, 1 );
    ASSERT_EQ( list.Last()->Value, 3 );

    ASSERT_TRUE( list.Next( *list.First() ) != nullptr );
    ASSERT_EQ( list.Next( *list.First() )->Value, 4 );

    ASSERT_TRUE( list.Previous( *list.Last() ) != nullptr );
    ASSERT_EQ( list.Previous( *list.Last() )->Value, 2 );
}

TEST_F( TestLinkedList, TestAddBefore )
{
    LinkedList<TestListItem> list;
    EXPECT_EQ( list.Count(), 0 );

    TestListItem item1( 1 );
    TestListItem item2( 2 );
    TestListItem item3( 3 );
    TestListItem item4( 4 );

    list.AddBefore( nullptr, item3 );
    EXPECT_EQ( list.Count(), 1 );
    ASSERT_TRUE( list.First() == &item3 );
    ASSERT_TRUE( list.Last() == &item3 );
    ASSERT_EQ( list.First()->Value, 3 );

    list.AddBefore( &item3, item1 );
    EXPECT_EQ( list.Count(), 2 );
    ASSERT_TRUE( list.First() == &item1 );
    ASSERT_TRUE( list.Last() == &item3 );
    ASSERT_EQ( list.First()->Value, 1 );
    ASSERT_EQ( list.Last()->Value, 3 );

    list.AddBefore( &item3, item2 );
    EXPECT_EQ( list.Count(), 3 );
    ASSERT_TRUE( list.First() == &item1 );
    ASSERT_TRUE( list.Next( *list.First() ) == &item2 );
    ASSERT_TRUE( list.Last() == &item3 );

    list.AddBefore( nullptr, item4 );
    EXPECT_EQ( list.Count(), 4 );
    ASSERT_TRUE( list.First() == &item1 );
    ASSERT_TRUE( list.Next( *list.First() ) == &item2 );
    ASSERT_TRUE( list.Previous( *list.Last() ) == &item3 );
    ASSERT_TRUE( list.Last() == &item4 );
}

TEST_F( TestLinkedList, TestAddFirst )
{
    LinkedList<TestListItem> list;
    TestListItem n1( 5 );
    TestListItem n2( 6 );

    list.AddFirst( n1 );
    ASSERT_EQ( list.Count(), 1 );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_EQ( list.First()->Value, 5 );

    list.AddFirst( n2 );
    ASSERT_EQ( list.Count(), 2 );

    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_EQ( list.First()->Value, 6 );

    ASSERT_TRUE( list.Next( *list.First() ) != nullptr );
    ASSERT_EQ( list.Next( *list.First() )->Value, 5 );

    ASSERT_TRUE( list.Next( *list.Next( *list.First() ) ) == nullptr );
}

TEST_F( TestLinkedList, TestEmpty )
{
    LinkedList<TestListItem> list;
    TestListItem n( 42 );

    ASSERT_EQ( list.Count(), 0 );
    ASSERT_TRUE( list.First() == nullptr );
    ASSERT_TRUE( list.IsEmpty() );

    list.AddFirst( n );

    ASSERT_EQ( list.Count(), 1 );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_FALSE( list.IsEmpty() );
}

TEST_F( TestLinkedList, TestRemove )
{
    LinkedList<TestListItem> list;
    TestListItem n1( 4 );
    TestListItem n2( 16 );
    TestListItem n3( 64 );

    list.AddFirst( n1 );
    list.AddFirst( n2 );
    list.AddFirst( n3 );

    ASSERT_TRUE( list.Remove( n1 ) );
    // List values should be 64 16
    ASSERT_EQ( 2, list.Count() );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_EQ( list.First()->Value, 64 );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.Last()->Value, 16 );
    ASSERT_TRUE( list.Next( *list.First() ) != nullptr );
    ASSERT_EQ( list.Next( *list.First() )->Value, 16 );
    ASSERT_TRUE( list.Previous( *list.Last() ) != nullptr );
    ASSERT_EQ( list.Previous( *list.Last() )->Value, 64 );

    ASSERT_FALSE( list.Remove( n1 ) );
    // List values should STILL be 64 16
    ASSERT_EQ( 2, list.Count() );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_EQ( list.First()->Value, 64 );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.Last()->Value, 16 );
    ASSERT_TRUE( list.Next( *list.First() ) != nullptr );
    ASSERT_EQ( list.Next( *list.First() )->Value, 16 );
    ASSERT_TRUE( list.Previous( *list.Last() ) != nullptr );
    ASSERT_EQ( list.Previous( *list.Last() )->Value, 64 );

    ASSERT_TRUE( list.Remove( n2 ) );
    // List values should be 64
    ASSERT_EQ( 1, list.Count() );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_EQ( list.First()->Value, 64 );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.Last()->Value, 64 );
    ASSERT_TRUE( list.Next( *list.First() ) == nullptr );
    ASSERT_TRUE( list.Previous( *list.Last() ) == nullptr );

    ASSERT_TRUE( list.Remove( n3 ) );
    ASSERT_EQ( 0, list.Count() );
    ASSERT_TRUE( list.First() == nullptr );
    ASSERT_TRUE( list.Last() == nullptr );
}

TEST_F( TestLinkedList, TestRemoveFirst )
{
    LinkedList<TestListItem> list;
    TestListItem n1( 4 );
    TestListItem n2( 16 );
    TestListItem n3( 64 );

    list.AddFirst( n1 );
    list.AddFirst( n2 );
    list.AddFirst( n3 );

    // List should be 64 16 4

    TestListItem* premoved = list.RemoveFirst();
    // List values should be 16 4
    ASSERT_EQ( 2, list.Count() );
    ASSERT_EQ( premoved, &n3 );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_EQ( list.First()->Value, 16 );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.Last()->Value, 4 );
    ASSERT_TRUE( list.Next( *list.First() ) != nullptr );
    ASSERT_EQ( list.Next( *list.First() )->Value, 4 );
    ASSERT_TRUE( list.Previous( *list.Last() ) != nullptr );
    ASSERT_EQ( list.Previous( *list.Last() )->Value, 16 );

    premoved = list.RemoveFirst();
    // List values should be 4
    ASSERT_EQ( 1, list.Count() );
    ASSERT_EQ( premoved, &n2 );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_EQ( list.First()->Value, 4 );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.Last()->Value, 4 );

    premoved = list.RemoveFirst();
    ASSERT_EQ( 0, list.Count() );
    ASSERT_EQ( premoved, &n1 );
    ASSERT_TRUE( list.First() == nullptr );
    ASSERT_TRUE( list.Last() == nullptr );
}

TEST_F( TestLinkedList, TestRemoveLast )
{
    LinkedList<TestListItem> list;
    TestListItem n1( 4 );
    TestListItem n2( 16 );
    TestListItem n3( 64 );

    list.AddLast( n1 );
    list.AddLast( n2 );
    list.AddLast( n3 );

    // List should be 4 16 64

    TestListItem* premoved = list.RemoveLast();
    // List values should be 4 16
    ASSERT_EQ( 2, list.Count() );
    ASSERT_EQ( premoved, &n3 );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_EQ( list.First()->Value, 4 );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.Last()->Value, 16 );
    ASSERT_TRUE( list.Next( *list.First() ) != nullptr );
    ASSERT_EQ( list.Next( *list.First() )->Value, 16 );
    ASSERT_TRUE( list.Previous( *list.Last() ) != nullptr );
    ASSERT_EQ( list.Previous( *list.Last() )->Value, 4 );

    premoved = list.RemoveLast();
    // List values should be 4
    ASSERT_EQ( 1, list.Count() );
    ASSERT_EQ( premoved, &n2 );
    ASSERT_TRUE( list.First() != nullptr );
    ASSERT_EQ( list.First()->Value, 4 );
    ASSERT_TRUE( list.Last() != nullptr );
    ASSERT_EQ( list.Last()->Value, 4 );

    premoved = list.RemoveFirst();
    ASSERT_EQ( 0, list.Count() );
    ASSERT_EQ( premoved, &n1 );
    ASSERT_TRUE( list.First() == nullptr );
    ASSERT_TRUE( list.Last() == nullptr );
}

TEST_F( TestLinkedList, TestRemoveMissing )
{
    LinkedList<TestListItem> list;
    TestListItem n1( 4 );
    TestListItem n2( 16 );
    TestListItem n3( 64 );

    // Never added
    ASSERT_FALSE( list.Remove( n1 ) );

    list.AddFirst( n2 );

    // Never added
    ASSERT_FALSE( list.Remove( n1 ) );
    ASSERT_EQ( 1, list.Count() );

    // Remove only
    ASSERT_TRUE( list.Remove( n2 ) );
    ASSERT_EQ( 0, list.Count() );
}

TEST_F( TestLinkedList, TestContains )
{
    LinkedList<TestListItem> list;
    TestListItem n1( 4 );
    TestListItem n2( 16 );
    TestListItem n3( 64 );

    ASSERT_FALSE( list.Contains( n1 ) );

    list.AddFirst( n2 );
    ASSERT_FALSE( list.Contains( n1 ) );
    ASSERT_TRUE( list.Contains( n2 ) );
}

TEST_F( TestLinkedList, TestFind1 )
{
    LinkedList<TestListItem> list;
    TestListItem n1( 1 );
    TestListItem n2( 2 );
    TestListItem n42( 42 );
    TestListItem *pnode;

    pnode = list.Find( Predicate1 );
    ASSERT_TRUE( pnode == nullptr );

    list.AddFirst( n1 );
    pnode = list.Find( Predicate1 );
    ASSERT_TRUE( pnode == nullptr );

    list.AddFirst( n42 );
    pnode = list.Find( Predicate1 );
    ASSERT_TRUE( pnode != nullptr );
    ASSERT_EQ( pnode->Value, 42 );

    list.AddFirst( n2 );
    pnode = list.Find( Predicate1 );
    ASSERT_TRUE( pnode != nullptr );
    ASSERT_EQ( pnode->Value, 42 );
}

TEST_F( TestLinkedList, TestFind2 )
{
    LinkedList<TestListItem> list;
    TestListItem n1( 1 );
    TestListItem n2( 2 );
    TestListItem n42( 42 );
    TestListItem *pnode;

    pnode = list.Find( Predicate2, n42 );
    ASSERT_TRUE( pnode == nullptr );

    list.AddFirst( n1 );
    pnode = list.Find( Predicate2, n42 );
    ASSERT_TRUE( pnode == nullptr );

    list.AddFirst( n42 );
    pnode = list.Find( Predicate2, n42 );
    ASSERT_TRUE( pnode != nullptr );
    ASSERT_EQ( pnode->Value, 42 );

    list.AddFirst( n2 );
    pnode = list.Find( Predicate2, n42 );
    ASSERT_TRUE( pnode != nullptr );
    ASSERT_EQ( pnode->Value, 42 );
}
