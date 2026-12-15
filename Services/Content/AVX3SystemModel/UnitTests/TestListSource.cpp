/// Test the List Source class.
///

// Includes
#include "AVX3SystemModel/Layout/Source/ListSource.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

#include "gtest/gtest.h"


// Local Functions

namespace ListSourceTester
{
    struct TestListItem : public HamJet::Models::SystemModels::AVX3::ListSourceItem
    {
        uint32_t ID;
        bool Active;

        TestListItem() :
            ID( 0 ),
            Active( false )

        {}

        TestListItem( uint32_t id, bool active )
            : ID( id ), Active( active )
        {}

        bool IsActive( uint32_t itemTimeout ) override
        {
            if ( !Active )
            {
                return false;
            }
            return ListSourceItem::IsActive( itemTimeout );
        }

        bool operator == ( const TestListItem& other )
        {
            return this->ID == other.ID;
        }

        TestListItem& operator = ( const TestListItem& rhs )
        {
            this->ID = rhs.ID;
            this->Active = rhs.Active;

            return *this;
        }

        bool operator != ( const TestListItem& rhs )
        {
            return ( this->ID != rhs.ID ) ||
                ( this->Active != rhs.Active );
        }
    };


}

class TestListSource : public testing::Test
{
public:
    using TestSource = HamJet::Models::SystemModels::AVX3::AutoListSource<ListSourceTester::TestListItem, 10>;
};


// Unit Tests

TEST_F( TestListSource, TestConstruction )
{
    TestSource testSource( HamJet::Types::AVX3Types::DiagnosticCode::None );

    EXPECT_EQ( testSource.Value().Count(), 0 );
    EXPECT_TRUE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    HamJet::Models::SystemModels::AVX3::ListSource<ListSourceTester::TestListItem>* ptestSource = &testSource;
    EXPECT_EQ( ptestSource->Value().Count(), 0 );
    EXPECT_TRUE( ptestSource->IsDysfunctional() );
    EXPECT_FALSE( ptestSource->LostRedundancy() );
    EXPECT_FALSE( ptestSource->LostFunctionality() );
}

TEST_F( TestListSource, TestUpdate )
{
    TestSource testSource( HamJet::Types::AVX3Types::DiagnosticCode::None );

    HamJet::Models::SystemModels::AVX3::SourceEvents eventFlags;
    ListSourceTester::TestListItem item( 0, true );

    // Update from source 0, this will cause it to latch to 0
    testSource.Update( item, 0, eventFlags );
    EXPECT_EQ( testSource.Value().Count(), 1 );

    EXPECT_TRUE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );

    // Update from source 1, this will cause it to assign 1 as deputy
    eventFlags = HamJet::Models::SystemModels::AVX3::SourceEvents();
    testSource.Update( item, 1, eventFlags );
    EXPECT_EQ( testSource.Value().Count(), 1 );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );
}

TEST_F( TestListSource, TestUpdateWithInactive )
{
    TestSource testSource( HamJet::Types::AVX3Types::DiagnosticCode::None );

    HamJet::Models::SystemModels::AVX3::SourceEvents eventFlags;
    ListSourceTester::TestListItem item( 0, true );

    testSource.Update( item, 0, eventFlags );
    EXPECT_EQ( testSource.Value().Count(), 1 );

    item.Active = false;
    testSource.Update( item, 0, eventFlags );
    EXPECT_EQ( testSource.Value().Count(), 1 );
    testSource.Tick( eventFlags );
    EXPECT_EQ( testSource.Value().Count(), 0 );
}

TEST_F( TestListSource, TestMultipleUpdate )
{
    TestSource testSource( HamJet::Types::AVX3Types::DiagnosticCode::None );

    HamJet::Models::SystemModels::AVX3::SourceEvents eventFlags;
    ListSourceTester::TestListItem item( 0, true );

    testSource.Update( item, 0, eventFlags );
    EXPECT_EQ( testSource.Value().Count(), 1 );
    for ( uint_fast8_t i = 1; i <= 5; i++ )
    {
        item.ID = i;
        testSource.Update( item, 0, eventFlags );
        EXPECT_EQ( testSource.Value().Count(), i + 1 );
    }

    item.ID = 3;
    item.Active = false;
    testSource.Update( item, 0, eventFlags );

    const HamJet::RTE::Collections::List<ListSourceTester::TestListItem>& list = testSource.Value();
    EXPECT_EQ( list.Count(), 6 );
    testSource.Tick( eventFlags );
    EXPECT_EQ( list.Count(), 5 );
    EXPECT_EQ( list.Item( 0 )->ID, 0 );
    EXPECT_EQ( list.Item( 1 )->ID, 1 );
    EXPECT_EQ( list.Item( 2 )->ID, 2 );
    EXPECT_EQ( list.Item( 3 )->ID, 4 );
    EXPECT_EQ( list.Item( 4 )->ID, 5 );
}

TEST_F( TestListSource, TestItemExpiry )
{
    TestSource testSource( HamJet::Types::AVX3Types::DiagnosticCode::None );

    HamJet::Models::SystemModels::AVX3::SourceEvents eventFlags;
    ListSourceTester::TestListItem item( 0, true );

    // Fill up the ListSource
    for ( uint_fast8_t i = 0; i < 5; i++ )
    {
        item.ID = i;
        testSource.Update( item, 0, eventFlags );
        EXPECT_EQ( testSource.Value().Count(), i + 1 );
    }
    const uint32_t expiryTimeout = 3000;
    // Refresh ALL items except #2 (we really don't like #2)
    for ( uint32_t i = 0; i < expiryTimeout; i++ )
    {
        HamJet::RTE::Timing::MockSystemTick::Tick();
        item.ID = i % 5;
        if ( item.ID != 2 )
        {
            testSource.Update( item, 0, eventFlags );
        }
        EXPECT_EQ( testSource.Value().Count(), 5 );
        eventFlags = HamJet::Models::SystemModels::AVX3::SourceEvents();
        testSource.Tick( eventFlags );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    }
    // Once more!
    HamJet::RTE::Timing::MockSystemTick::Tick();
    eventFlags = HamJet::Models::SystemModels::AVX3::SourceEvents();
    testSource.Tick( eventFlags );
    // Check effects - Latched Source should not have expired, but Item #2 should have
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_EQ( testSource.Value().Count(), 4 );
    const HamJet::RTE::Collections::List<ListSourceTester::TestListItem>& list = testSource.Value();
    EXPECT_EQ( list.Count(), 4 );
    EXPECT_EQ( list.Item( 0 )->ID, 0 );
    EXPECT_EQ( list.Item( 1 )->ID, 1 );
    EXPECT_EQ( list.Item( 2 )->ID, 3 );
    EXPECT_EQ( list.Item( 3 )->ID, 4 );

    // Now repeat but from other Source
    for ( uint32_t i = 0; i < expiryTimeout; i++ )
    {
        HamJet::RTE::Timing::MockSystemTick::Tick();
        item.ID = i % 5;
        if ( item.ID != 2 )
        {
            testSource.Update( item, 1, eventFlags );
        }
        EXPECT_EQ( testSource.Value().Count(), 4 );
        eventFlags = HamJet::Models::SystemModels::AVX3::SourceEvents();
        testSource.Tick( eventFlags );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    }
    // Once more!
    HamJet::RTE::Timing::MockSystemTick::Tick();
    eventFlags = HamJet::Models::SystemModels::AVX3::SourceEvents();
    testSource.Tick( eventFlags );
    // Check effects - Latched Source should NOW have expired, and List should be the same
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_EQ( testSource.Value().Count(), 4 );
}
