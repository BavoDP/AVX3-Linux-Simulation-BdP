/// Test the PropulsionLineMap class.
///
///

// Includes
#include "gtest/gtest.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "HamRTime/Collections/StaticMap.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types::HJTypes;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestPropulsionLineMap : public testing::Test
{
    // Index is a constexpr function so we can test these at compile time.
    static_assert( PropulsionLineMap::Index( HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter ) == 0 );
    static_assert( PropulsionLineMap::Index( HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter ) == 1 );
    static_assert( PropulsionLineMap::Index( HamJet::Types::HJTypes::PropulsionLineLocation::PortInner ) == 2 );
    static_assert( PropulsionLineMap::Index( HamJet::Types::HJTypes::PropulsionLineLocation::StarboardInner ) == 3 );
    static_assert( PropulsionLineMap::Index( HamJet::Types::HJTypes::PropulsionLineLocation::Centre ) == 4 );
    static_assert( PropulsionLineMap::Index( HamJet::Types::HJTypes::PropulsionLineLocation::CentrePort ) == 4 );
    static_assert( PropulsionLineMap::Index( HamJet::Types::HJTypes::PropulsionLineLocation::CentreStarboard ) == 5 );
    static_assert( PropulsionLineMap::Index( HamJet::Types::HJTypes::PropulsionLineLocation::Count ) == -1 );
};

TEST_F( TestPropulsionLineMap, TestLocationAndIndexMapping )
{
    // WHEN1: Convert a valid location and number of propulsion lines pair from a valid configuration
    //        to index then back to location.
    // THEN1: Get back the same location we started with.

    const StaticMap<PropulsionLineLocation, uint32_t> propulsionSystemConfiguration[] =
    {
        // Valid Configurations
        { PropulsionLineLocation::PortOuter, 2 },
        { PropulsionLineLocation::StarboardOuter, 2 },
        { PropulsionLineLocation::Centre, 3 },
        { PropulsionLineLocation::Centre, 5 },
        { PropulsionLineLocation::PortInner, 5 },
        { PropulsionLineLocation::StarboardOuter, 5 },
        { PropulsionLineLocation::CentrePort, 6 },
        { PropulsionLineLocation::CentreStarboard, 6 },
        { PropulsionLineLocation::StarboardInner, 6 },
    };

    for ( const auto& config : propulsionSystemConfiguration )
    {
        int32_t index = PropulsionLineMap::Index( config.Key );
        EXPECT_EQ( PropulsionLineMap::Location( index, config.Value ), config.Key );
    }
}

TEST_F( TestPropulsionLineMap, TestIsInner )
{
    // WHEN1: Check inner jet
    // THEN1: Reports inner jet
    // WHEN2: Check outer jet
    // THEN2: Report outer jet
    // WHEN2: Check unknown
    // THEN2: Report outer jet

    // WHEN 1
    // Valid Configurations
    const StaticMap<PropulsionLineLocation, uint32_t> innerJet[] =
    {
        { PropulsionLineLocation::Centre, 3 },
        { PropulsionLineLocation::PortInner, 4 },
        { PropulsionLineLocation::StarboardInner, 4 },
        { PropulsionLineLocation::Centre, 5 },
        { PropulsionLineLocation::PortInner, 5 },
        { PropulsionLineLocation::StarboardInner, 5 },
        { PropulsionLineLocation::CentrePort, 6 },
        { PropulsionLineLocation::CentreStarboard, 6 },
        { PropulsionLineLocation::PortInner, 6 },
        { PropulsionLineLocation::StarboardInner, 6 },
    };

    // THEN 1
    for ( const auto& jet : innerJet )
    {
        EXPECT_TRUE( PropulsionLineMap::IsInner( jet.Key, jet.Value ) );
    }

    // WHEN 2
    // Valid Configurations
    const StaticMap<PropulsionLineLocation, uint32_t> outerJet[] =
    {
        // Single jet
        { PropulsionLineLocation::Centre, 1 },
        { PropulsionLineLocation::PortOuter, 2 },
        { PropulsionLineLocation::StarboardOuter, 2 },
        { PropulsionLineLocation::PortOuter, 3 },
        { PropulsionLineLocation::StarboardOuter, 3 },
        { PropulsionLineLocation::PortOuter, 4 },
        { PropulsionLineLocation::StarboardOuter, 4 },
        { PropulsionLineLocation::PortOuter, 5 },
        { PropulsionLineLocation::StarboardOuter, 5 },
        { PropulsionLineLocation::PortOuter, 6 },
        { PropulsionLineLocation::StarboardOuter, 6 },
    };

    // THEN 2
    for ( const auto& jet : outerJet )
    {
        EXPECT_FALSE( PropulsionLineMap::IsInner( jet.Key, jet.Value ) );
    }

    // WEHN 3
    // THEN 3
    EXPECT_FALSE( PropulsionLineMap::IsInner( PropulsionLineLocation::Unknown, 0 ) );
}

TEST_F( TestPropulsionLineMap, TestPortStarboardIndex )
{
    auto testConfiguration = []( const StaticMap<PropulsionLineLocation, uint32_t>* configuration, uint32_t count ) -> void
    {
        // Loop over all P-Line locations and check that the returned PortStarboardIndex matches the expected values in the map.
        for ( uint8_t i = 0; i < static_cast<uint8_t>( PropulsionLineLocation::Count ); i++ )
        {
            auto location = static_cast<PropulsionLineLocation>( i );
            const uint32_t* expectedIndex = StaticMap<PropulsionLineLocation, uint32_t>::Find( configuration, count, location );

            auto index = PropulsionLineMap::PortStarboardIndex( location, count );
            if ( expectedIndex == nullptr )
            {
                // Shouldn't have this one
                ASSERT_TRUE( !index.has_value() );
            }
            else
            {
                // Make sure the index matches
                ASSERT_TRUE( index.has_value() );
                ASSERT_EQ( *expectedIndex, *index );
            }
        }
    };

    const StaticMap<PropulsionLineLocation, uint32_t> singleConfiguration[] =
    {
        { PropulsionLineLocation::Centre, 0 }
    };
    testConfiguration( singleConfiguration, std::size( singleConfiguration ) );

    const StaticMap<PropulsionLineLocation, uint32_t> twinConfiguration[] =
    {
        { PropulsionLineLocation::PortOuter, 0 },
        { PropulsionLineLocation::StarboardOuter, 1 }
    };
    testConfiguration( twinConfiguration, std::size( twinConfiguration ) );

    const StaticMap<PropulsionLineLocation, uint32_t> quadConfiguration[] =
    {
        { PropulsionLineLocation::PortOuter, 0 },
        { PropulsionLineLocation::PortInner, 1 },
        { PropulsionLineLocation::StarboardInner, 2 },
        { PropulsionLineLocation::StarboardOuter, 3 }
    };
    testConfiguration( quadConfiguration, std::size( quadConfiguration ) );

    const StaticMap<PropulsionLineLocation, uint32_t> pentaConfiguration[] =
    {
        { PropulsionLineLocation::PortOuter, 0 },
        { PropulsionLineLocation::PortInner, 1 },
        { PropulsionLineLocation::Centre, 2 },
        { PropulsionLineLocation::StarboardInner, 3 },
        { PropulsionLineLocation::StarboardOuter, 4 }
    };
    testConfiguration( pentaConfiguration, std::size( pentaConfiguration ) );

    const StaticMap<PropulsionLineLocation, uint32_t> hexaConfiguration[] =
    {
        { PropulsionLineLocation::PortOuter, 0 },
        { PropulsionLineLocation::PortInner, 1 },
        { PropulsionLineLocation::CentrePort, 2 },
        { PropulsionLineLocation::CentreStarboard, 3 },
        { PropulsionLineLocation::StarboardInner, 4 },
        { PropulsionLineLocation::StarboardOuter, 5 }
    };
    testConfiguration( hexaConfiguration, std::size( hexaConfiguration ) );
}
