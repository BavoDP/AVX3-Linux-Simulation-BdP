/// Tests the TraceDatabase implementation.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Diagnostics/TraceDatabase.h"
#include "HJDataUtilities/String.h"
#include "HamRTime/Collections/Pair.h"
#include <optional>

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Diagnostics;

class TestTraceDatabase : public testing::Test
{
public:
    TestTraceDatabase() = default;

    enum class Title
    {
        Example,
        Lines,
    };
    static constexpr HamJet::RTE::Collections::Pair<Title, const char*> TitleAndText[] {
        { Title::Example, "Example" },
        { Title::Lines, "Lines" }
    };

    struct TryParseTitle
    {
        constexpr std::optional<Title> operator()( const char* pstring )
        {
            for ( const auto& [title, text] : TitleAndText )
            {
                if ( HamJet::RTE::Utilities::StringHelper::CompareCaseSensitive( pstring, text ) == 0 )
                {
                    return title;
                }
            }
            return {};
        }
    };

    TraceDatabase<Title, TryParseTitle,
        std::size( TitleAndText ),
        HamJet::Data::Utilities::String::MaximumLength( "Sample Text", "Line 0\nLine 1\nLine 2" )
    > Database;
};

TEST_F( TestTraceDatabase, TestEmpty )
{
    ASSERT_STREQ( "", Database.Get( Title::Example ) );
}

TEST_F( TestTraceDatabase, TestAdd )
{
    Database.Add( "Example" );
    EXPECT_STREQ( "", Database.Get( Title::Example ) );
    Database.Add( "Sample Text" );
    EXPECT_STREQ( "Sample Text", Database.Get( Title::Example ) );
}

TEST_F( TestTraceDatabase, TestAddMultipleLines )
{
    Database.Add( "Lines" );
    EXPECT_STREQ( "", Database.Get( Title::Lines ) );
    for ( uint32_t i = 0; i < 3; i++ )
    {
        Database.Add( "Line %u\n", i );
    }

    EXPECT_STREQ( "Line 0\nLine 1\nLine 2", Database.Get( Title::Lines ) );
}

TEST_F( TestTraceDatabase, TestAddMultipleLinesWithExtraControlCharacters )
{
    // There is a single \n inserted between calls to Add. Any extra \n, \r, \t will be filtered out.
    Database.Add( "Lines" );
    EXPECT_STREQ( "", Database.Get( Title::Lines ) );
    for ( uint32_t i = 0; i < 3; i++ )
    {
        Database.Add( "\n\tLine \n%u\n\n\n\t\r\n", i );
    }

    EXPECT_STREQ( "Line 0\nLine 1\nLine 2", Database.Get( Title::Lines ) );
}

TEST_F( TestTraceDatabase, TestAddMultipleEntries )
{
    Database.Add( "Lines" );
    EXPECT_STREQ( "", Database.Get( Title::Lines ) );
    for ( uint32_t i = 0; i < 3; i++ )
    {
        Database.Add( "Line %u\n", i );
    }

    EXPECT_STREQ( "Line 0\nLine 1\nLine 2", Database.Get( Title::Lines ) );

    Database.Add( "Example" );
    Database.Add( "Sample Text" );
    EXPECT_STREQ( "Sample Text", Database.Get( Title::Example ) );

    EXPECT_STREQ( "Line 0\nLine 1\nLine 2", Database.Get( Title::Lines ) );
}

TEST_F( TestTraceDatabase, TestAddUpdateEntry)
{
    Database.Add( "Lines" );
    EXPECT_STREQ( "", Database.Get( Title::Lines ) );
    for ( uint32_t i = 0; i < 3; i++ )
    {
        Database.Add( "Line %u\n", i );
    }

    EXPECT_STREQ( "Line 0\nLine 1\nLine 2", Database.Get( Title::Lines ) );

    Database.Add( "Lines" );
    EXPECT_STREQ( "", Database.Get( Title::Lines ) );
    for ( uint32_t i = 0; i < 3; i++ )
    {
        Database.Add( "Line %u\n", i+3 );
    }

    EXPECT_STREQ( "Line 3\nLine 4\nLine 5", Database.Get( Title::Lines ) );
}

