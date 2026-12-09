/// Test the Reference Array class.
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/Vector.h"
#include <memory>

using namespace HamJet::RTE::Collections;

struct ITestObject
{
    virtual uint32_t ID() const = 0;
};

struct TestObject : public ITestObject
{
public:
    TestObject() = default;

    TestObject( uint32_t id ) : _id(id)
    {

    }

    uint32_t ID() const override { return _id; }

private:
    uint32_t _id;
    uint32_t _extraData[10];

};

struct ConstructorCountingTestObject : public ITestObject
{
    static inline uint32_t ExistingObjectCount = 0;
    static inline uint32_t ConstructedCount = 0;
    static inline uint32_t DestroyedCount = 0;

    ConstructorCountingTestObject() : _id( ExistingObjectCount++ ) { ConstructedCount++; }
    ~ConstructorCountingTestObject()
    {
        ExistingObjectCount--;
        DestroyedCount++;
    }

    uint32_t ID() const override { return _id; }

private:
    uint32_t _id;
};

struct CopyableButNotMovableObject
{
public:
    uint32_t ID;

    CopyableButNotMovableObject() = default;
    CopyableButNotMovableObject( uint32_t id ) : ID( id ) {}

    CopyableButNotMovableObject( const CopyableButNotMovableObject& other ) = default;
    CopyableButNotMovableObject( CopyableButNotMovableObject&& other ) = delete;

    CopyableButNotMovableObject& operator=( const CopyableButNotMovableObject& other ) = default;
    CopyableButNotMovableObject& operator=( CopyableButNotMovableObject&& other ) = default;

};

class TestReferenceVector : public testing::Test
{};

TEST_F( TestReferenceVector, TestInitialState )
{
    ReferenceVector<TestObject, 5> arr;
    EXPECT_EQ( 5, arr.Capacity() );
    EXPECT_EQ( 0, arr.Count() );
}

TEST_F( TestReferenceVector, TestAddAFew )
{
    ReferenceVector<TestObject, 5> arr;
    TestObject one{ 1 };
    TestObject two{ 2 };
    arr.Add( one );
    arr.Add( two );
    EXPECT_EQ( 2, arr.Count() );
    EXPECT_EQ( 1, arr.Item(0).ID() );
    EXPECT_EQ( 2, arr.Item(1).ID() );
}

TEST_F( TestReferenceVector, TestRangeFor )
{
    ReferenceVector<ITestObject, 5> arr;
    TestObject one{ 1 };
    TestObject two{ 2 };
    TestObject three{ 3 };

    arr.Add( one );
    arr.Add( two );
    arr.Add( three );

    EXPECT_EQ( 3, arr.Count() );
    uint32_t i = 0;
    for ( const auto& testIterator : arr )
    {
        ASSERT_EQ( i, testIterator.Index() );
        ASSERT_EQ( i + 1, testIterator.Item().ID() );
        i++;
    }

    // Tricky! Make sure we actually iterated through the whole thing!
    ASSERT_EQ( 3, i );
}

TEST_F( TestReferenceVector, TestRangeForEmpty )
{
    ReferenceVector<ITestObject, 5> arr;
    EXPECT_EQ( 0, arr.Count() );
    uint32_t i = 0;
    for ( const auto& testIterator : arr )
    {
        i++;
    }
    ASSERT_EQ( 0, i );
}

class TestFixedSizeVector : public testing::Test
{};

TEST_F( TestFixedSizeVector, TestInitialState )
{
    FixedSizeVector<TestObject, 5> arr;
    EXPECT_EQ( 5, arr.Capacity() );
    EXPECT_EQ( 0, arr.Count() );
}

TEST_F( TestFixedSizeVector, TestAddAFew )
{
    FixedSizeVector<TestObject, 5> arr;
    arr.Add( { 1 } );
    arr.Add( { 2 } );
    EXPECT_EQ( 2, arr.Count() );
    EXPECT_EQ( 1, arr.Item( 0 ).ID() );
    EXPECT_EQ( 2, arr.Item( 1 ).ID() );
}

TEST_F( TestFixedSizeVector, TestRangeFor )
{
    FixedSizeVector<TestObject, 5> arr;

    arr.Add( { 1 } );
    arr.Add( { 2 } );
    arr.Add( { 3 } );

    EXPECT_EQ( 3, arr.Count() );
    uint32_t i = 0;
    for ( const auto& testIterator : arr )
    {
        ASSERT_EQ( i + 1, testIterator.ID() );
        i++;
    }

    // Tricky! Make sure we actually iterated through the whole thing!
    ASSERT_EQ( 3, i );
}

TEST_F( TestFixedSizeVector, TestRangeForEmpty )
{
    FixedSizeVector<TestObject, 5> arr;
    EXPECT_EQ( 0, arr.Count() );
    uint32_t i = 0;
    for ( const auto& testIterator : arr )
    {
        i++;
    }
    ASSERT_EQ( 0, i );
}

TEST_F( TestFixedSizeVector, TestInsert )
{
    FixedSizeVector<uint32_t, 5> arr;

    arr.Add( 1 );
    // Insert 2 later...
    arr.Add( 3 );
    arr.Add( 4 );

    // Insert at the first position that is greater than 1 (ie, after 1)
    arr.Insert( std::upper_bound( arr.begin(), arr.end(), 1u ), 2 );

    EXPECT_EQ( 4, arr.Count() );
    uint32_t i = 0;
    for ( const auto& testIterator : arr )
    {
        ASSERT_EQ( i + 1, testIterator );
        i++;
    }

    // Tricky! Make sure we actually iterated through the whole thing!
    ASSERT_EQ( 4, i );
}
TEST_F( TestFixedSizeVector, TestInsertAtEnd )
{
    // Inserting at the end() is equivalent to an Add:
    FixedSizeVector<uint32_t, 5> arr;

    arr.Insert( arr.end(), 1 );
    arr.Insert( arr.end(), 2 );
    arr.Insert( arr.end(), 3 );
    arr.Insert( arr.end(), 4 );

    // 1, 2, 3, 4:
    EXPECT_EQ( 4, arr.Count() );
    uint32_t i = 0;
    for ( const auto& testIterator : arr )
    {
        ASSERT_EQ( i + 1, testIterator );
        i++;
    }

    // Tricky! Make sure we actually iterated through the whole thing!
    ASSERT_EQ( 4, i );
}

TEST_F( TestFixedSizeVector, TestRemove )
{
    FixedSizeVector<uint32_t, 5> arr;

    arr.Add( 1 );
    arr.Add( 2 );
    arr.Add( 3 );
    arr.Add( 4 );

    // Remove the first position that is greater than 2 (ie, after 2)
    arr.Remove( std::upper_bound( arr.begin(), arr.end(), 2u ) );

    // 1, 2, 4:
    EXPECT_EQ( 3, arr.Count() );
    uint32_t i = 0;
    for ( const auto& testIterator : arr )
    {
        if ( i <= 1 )
        {
            ASSERT_EQ( i + 1, testIterator );
        }
        else
        {
            EXPECT_EQ( i + 2, testIterator );
        }
        i++;
    }

    // Tricky! Make sure we actually iterated through the whole thing!
    ASSERT_EQ( 3, i );

    // We should be able to repeatedly remove the last item until nothing remains
    arr.Remove( arr.end() - 1 );
    EXPECT_EQ( 2, arr.Count() );

    arr.Remove( arr.end() - 1 );
    EXPECT_EQ( 1, arr.Count() );

    arr.Remove( arr.end() - 1 );
    EXPECT_EQ( 0, arr.Count() );
}

TEST_F( TestFixedSizeVector, TestRemoveAt )
{
    FixedSizeVector<uint32_t, 5> arr;

    arr.Add( 1 );
    arr.Add( 2 );
    arr.Add( 3 );
    arr.Add( 4 );

    // Remove the item at index 2
    EXPECT_TRUE( arr.RemoveAt( 2 ) );

    // 1, 2, 4:
    EXPECT_EQ( 3, arr.Count() );
    uint32_t i = 0;
    for ( const auto& testIterator : arr )
    {
        if ( i <= 1 )
        {
            ASSERT_EQ( i + 1, testIterator );
        }
        else
        {
            EXPECT_EQ( i + 2, testIterator );
        }
        i++;
    }

    // Tricky! Make sure we actually iterated through the whole thing!
    ASSERT_EQ( 3, i );

    // We should be able to repeatedly remove the last item until nothing remains
    arr.RemoveAt( arr.Count() - 1 );
    EXPECT_EQ( 2, arr.Count() );

    arr.RemoveAt( arr.Count() - 1 );
    EXPECT_EQ( 1, arr.Count() );

    arr.RemoveAt( arr.Count() - 1 );
    EXPECT_EQ( 0, arr.Count() );
}

TEST_F( TestFixedSizeVector, TestRemoveAtOutOfRange )
{
    // Note: Out Of Range here means outside the range of the current Count(),
    // not outside the memory for the Vector. The latter is UB and cannot be reliably tested.
    FixedSizeVector<uint32_t, 5> arr;

    arr.Add( 1 );
    arr.Add( 2 );
    arr.Add( 3 );
    arr.Add( 4 );

    // Try to remove the item at index 4
    EXPECT_FALSE( arr.RemoveAt( 4 ) );

    // 1, 2, 3, 4:
    EXPECT_EQ( 4, arr.Count() );
    uint32_t i = 0;
    for ( const auto& testIterator : arr )
    {
        ASSERT_EQ( i + 1, testIterator );
        i++;
    }

    // Tricky! Make sure we actually iterated through the whole thing!
    ASSERT_EQ( 4, i );
}

TEST_F( TestFixedSizeVector, TestNonTrivialDestructor )
{
    FixedSizeVector<ConstructorCountingTestObject, 5> arr;
    // Because of the implementation just using an array of default constructed items,
    // rather than a memory arena of uninitialised items, the count will be at 5.
    EXPECT_EQ( 5, ConstructorCountingTestObject::ExistingObjectCount );
    EXPECT_EQ( 5, ConstructorCountingTestObject::ConstructedCount );
    EXPECT_EQ( 0, ConstructorCountingTestObject::DestroyedCount );

    for ( uint32_t i = 0; i < 5; i++ )
    {
        arr.Add( {} );
        // Add is a copy: one new item is constructed, and one old item is destroyed
        // The new item is created before the old one is destroyed, so the ID will ALWAYS be 5.
        EXPECT_EQ( 5, arr.Item( i ).ID() );
    }
    EXPECT_EQ( 5, ConstructorCountingTestObject::ExistingObjectCount );
    EXPECT_EQ( 10, ConstructorCountingTestObject::ConstructedCount );
    EXPECT_EQ( 5, ConstructorCountingTestObject::DestroyedCount );

    // Each clear results in a re-assignment to the default constructed state, which will result
    // in one constructor call, and one destructor call, for each item.
    arr.Clear();

    EXPECT_EQ( 5, ConstructorCountingTestObject::ExistingObjectCount );
    EXPECT_EQ( 15, ConstructorCountingTestObject::ConstructedCount );
    EXPECT_EQ( 10, ConstructorCountingTestObject::DestroyedCount );

}

TEST_F( TestFixedSizeVector, TestMoveSemantics )
{
    // using std::unique_ptr as an example of a correctly written move-only type
    FixedSizeVector<std::unique_ptr<uint32_t>, 5> arr;

    // Add:
    {
        // We can Add from temporary values normally:
        arr.Add( std::make_unique<uint32_t>( 5 ) );
        ASSERT_EQ( 1, arr.Count() );
        EXPECT_EQ( 5, *arr.Item( 0 ) );

        // If we Add from a named value, we have to manually move it
        auto named = std::make_unique<uint32_t>( 10 );
        arr.Add( std::move( named ) );
        ASSERT_EQ( 2, arr.Count() );
        EXPECT_EQ( 10, *arr.Item( 1 ) );

        // And once we've done so, the original value has been emptied out:
        EXPECT_TRUE( named == nullptr );
    }

    // Insert:
    {
        // We can Insert from temporary values normally:
        arr.Insert( arr.ItemIfExists( 1 ), std::make_unique<uint32_t>( 500 ) );
        ASSERT_EQ( 3, arr.Count() );
        EXPECT_EQ( 5, *arr.Item( 0 ) );
        EXPECT_EQ( 500, *arr.Item( 1 ) );
        EXPECT_EQ( 10, *arr.Item( 2 ) );

        // If we Insert from a named value, we have to manually move it
        auto named = std::make_unique<uint32_t>( 1000 );
        arr.Insert( arr.ItemIfExists( 1 ), std::move( named ) );
        ASSERT_EQ( 4, arr.Count() );
        EXPECT_EQ( 5, *arr.Item( 0 ) );
        EXPECT_EQ( 1000, *arr.Item( 1 ) );
        EXPECT_EQ( 500, *arr.Item( 2 ) );
        EXPECT_EQ( 10, *arr.Item( 3 ) );

        // And once we've done so, the original value has been emptied out:
        EXPECT_TRUE( named == nullptr );
    }

    // Move Constructor:
    {
        FixedSizeVector<std::unique_ptr<uint32_t>, 5> movedTo = std::move( arr );
        ASSERT_EQ( 0, arr.Count() );
        ASSERT_EQ( 4, movedTo.Count() );
        EXPECT_EQ( 5, *movedTo.Item( 0 ) );
        EXPECT_EQ( 1000, *movedTo.Item( 1 ) );
        EXPECT_EQ( 500, *movedTo.Item( 2 ) );
        EXPECT_EQ( 10, *movedTo.Item( 3 ) );

        // Move assignment operator:
        FixedSizeVector<std::unique_ptr<uint32_t>, 5> assigned;
        assigned = std::move( movedTo );
        ASSERT_EQ( 0, movedTo.Count() );
        ASSERT_EQ( 4, assigned.Count() );
        EXPECT_EQ( 5, *assigned.Item( 0 ) );
        EXPECT_EQ( 1000, *assigned.Item( 1 ) );
        EXPECT_EQ( 500, *assigned.Item( 2 ) );
        EXPECT_EQ( 10, *assigned.Item( 3 ) );
    }
}

TEST_F( TestFixedSizeVector, TestMoveSemanticsWithNonMovableClass )
{
    // Using CopyableButNotMovableObject as an example of a very oddly written type.
    // We expect everything that says "move" to actually fall back to a copy.
    FixedSizeVector<CopyableButNotMovableObject, 5> arr;

    // Add:
    {
        // We can Add from temporary values normally:
        arr.Add( 5 );
        ASSERT_EQ( 1, arr.Count() );
        EXPECT_EQ( 5, arr.Item( 0 ).ID );

        // If we Add from a named value, we can still try to manually move it
        auto named = CopyableButNotMovableObject( 10 );
        arr.Add( std::move( named ) );
        ASSERT_EQ( 2, arr.Count() );
        EXPECT_EQ( 10, arr.Item( 1 ).ID );

        // And once we've done so, nothing at all has happened to the original value:
        EXPECT_EQ( 10, named.ID );
    }

    // Insert:
    {
        // We can Insert from temporary values normally:
        arr.Insert( arr.ItemIfExists( 1 ), CopyableButNotMovableObject( 500 ) );
        ASSERT_EQ( 3, arr.Count() );
        EXPECT_EQ( 5, arr.Item( 0 ).ID );
        EXPECT_EQ( 500, arr.Item( 1 ).ID );
        EXPECT_EQ( 10, arr.Item( 2 ).ID );

        // If we Insert from a named value, we can still try to manually move it
        auto named = CopyableButNotMovableObject( 1000 );
        arr.Insert( arr.ItemIfExists( 1 ), std::move( named ) );
        ASSERT_EQ( 4, arr.Count() );
        EXPECT_EQ( 5, arr.Item( 0 ).ID );
        EXPECT_EQ( 1000, arr.Item( 1 ).ID );
        EXPECT_EQ( 500, arr.Item( 2 ).ID );
        EXPECT_EQ( 10, arr.Item( 3 ).ID );

        // And once we've done so, nothing at all has happened to the original value:
        EXPECT_EQ( 1000, named.ID );

        // We can also copy it, unlike a move only type
        auto toCopy = CopyableButNotMovableObject( 2000 );
        arr.Insert( arr.ItemIfExists( 1 ), toCopy );
        ASSERT_EQ( 5, arr.Count() );
        EXPECT_EQ( 5, arr.Item( 0 ).ID );
        EXPECT_EQ( 2000, arr.Item( 1 ).ID );
        EXPECT_EQ( 1000, arr.Item( 2 ).ID );
        EXPECT_EQ( 500, arr.Item( 3 ).ID );
        EXPECT_EQ( 10, arr.Item( 4 ).ID );

        // And once we've done so, nothing at all has happened to the original value:
        EXPECT_EQ( 2000, toCopy.ID );
    }

    // Copy Constructor:
    {
        FixedSizeVector<CopyableButNotMovableObject, 5> copiedTo = arr;
        // No effect on the original array:
        EXPECT_EQ( arr.Count(), 5 );

        ASSERT_EQ( 5, copiedTo.Count() );
        EXPECT_EQ( 5, copiedTo.Item( 0 ).ID );
        EXPECT_EQ( 2000, copiedTo.Item( 1 ).ID );
        EXPECT_EQ( 1000, copiedTo.Item( 2 ).ID );
        EXPECT_EQ( 500, copiedTo.Item( 3 ).ID );
        EXPECT_EQ( 10, copiedTo.Item( 4 ).ID );

        // Copy assignment operator:
        FixedSizeVector<CopyableButNotMovableObject, 5> assigned;
        assigned = copiedTo;
        ASSERT_EQ( 5, copiedTo.Count() );

        ASSERT_EQ( 5, assigned.Count() );
        EXPECT_EQ( 5, assigned.Item( 0 ).ID );
        EXPECT_EQ( 2000, assigned.Item( 1 ).ID );
        EXPECT_EQ( 1000, assigned.Item( 2 ).ID );
        EXPECT_EQ( 500, assigned.Item( 3 ).ID );
        EXPECT_EQ( 10, assigned.Item( 4 ).ID );
    }

    // Move Constructor: Even though we can't move the type, we can still move a vector of that type,
    // which will do a copy and then clear out what's left.
    // This is a little odd, but that's because our class is a little odd. It is the consistent thing to do.
    {
        FixedSizeVector<CopyableButNotMovableObject, 5> movedTo = std::move( arr );
        EXPECT_TRUE( arr.IsEmpty() );

        ASSERT_EQ( 5, movedTo.Count() );
        EXPECT_EQ( 5, movedTo.Item( 0 ).ID );
        EXPECT_EQ( 2000, movedTo.Item( 1 ).ID );
        EXPECT_EQ( 1000, movedTo.Item( 2 ).ID );
        EXPECT_EQ( 500, movedTo.Item( 3 ).ID );
        EXPECT_EQ( 10, movedTo.Item( 4 ).ID );

        // Move assignment operator:
        FixedSizeVector<CopyableButNotMovableObject, 5> assigned;
        assigned = std::move( movedTo );
        EXPECT_TRUE( movedTo.IsEmpty() );

        ASSERT_EQ( 5, assigned.Count() );
        EXPECT_EQ( 5, assigned.Item( 0 ).ID );
        EXPECT_EQ( 2000, assigned.Item( 1 ).ID );
        EXPECT_EQ( 1000, assigned.Item( 2 ).ID );
        EXPECT_EQ( 500, assigned.Item( 3 ).ID );
        EXPECT_EQ( 10, assigned.Item( 4 ).ID );
    }
}

HJ_CONTAINS_DEATH( TestFixedSizeVector );
HJ_DEATH_TEST_F( TestFixedSizeVector, TestInsertOutOfRange )
{
    // Note: Out Of Range here means outside the range of the current Count(), not outside the memory for the Vector.
    // The latter is UB and cannot be reliably tested.
    FixedSizeVector<uint32_t, 5> arr;

    arr.Add( 1 );
    // Try to insert 3 one past the end, instead of adding 2 first...
    ASSERT_HJ_TRACE_ASSERTS( arr.Insert( arr.end() + 1, 3 ) );
}

HJ_DEATH_TEST_F( TestFixedSizeVector, TestRemoveOutOfRange )
{
    // Note: Out Of Range here means outside the range of the current Count(), not outside the memory for the Vector. The latter is UB and cannot be reliably tested.
    // The latter is UB and cannot be reliably tested.
    FixedSizeVector<uint32_t, 5> arr;

    arr.Add( 1 );
    arr.Add( 2 );
    arr.Add( 3 );
    arr.Add( 4 );

    // Remove the first position that is greater than 5 (i.e. none of them).
    // The caller should check that the position is valid before calling Remove, but if they don't, it will assert.
    auto* position = std::upper_bound( arr.begin(), arr.end(), 5u );
    ASSERT_EQ( arr.end(), position );
    ASSERT_HJ_TRACE_ASSERTS( arr.Remove( position ) );
}

