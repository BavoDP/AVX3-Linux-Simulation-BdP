/// Test the PropulsionLineMap class.
///
///

// Includes
#include "gtest/gtest.h"
#include "AVX3SystemModel/PropulsionLineMap.h"
#include "HamRTime/Collections/StaticMap.h"

using namespace HamJet::Models::SystemModels::AVX3;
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
};

class PerPropulsionLineTestClass
{
public:
    PerPropulsionLineTestClass() = default;

    int32_t Value() const { return _value; }
    void SetValue( int32_t value ) { _value = value; }

private:
    int32_t _value = -1;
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

TEST_F( TestPropulsionLineMap, TestPropulsionLineSpecificIteration )
{
    PropulsionLineSpecific<int32_t> perPLineInt;
    int32_t testValue = 0;

    for ( auto& pline : perPLineInt )
    {
        pline = testValue++;
    }
    EXPECT_EQ( perPLineInt[PropulsionLineLocation::PortOuter], 0 );
    EXPECT_EQ( perPLineInt[PropulsionLineLocation::StarboardOuter], 1 );
    EXPECT_EQ( perPLineInt[PropulsionLineLocation::PortInner], 2 );
    EXPECT_EQ( perPLineInt[PropulsionLineLocation::StarboardInner], 3 );
    EXPECT_EQ( perPLineInt[PropulsionLineLocation::Centre], 4 );
    EXPECT_EQ( perPLineInt[PropulsionLineLocation::CentrePort], 4 );
    EXPECT_EQ( perPLineInt[PropulsionLineLocation::CentreStarboard], 5 );
    testValue = 0;
    for ( auto pline : perPLineInt )
    {
        EXPECT_EQ( pline, testValue++ );
    }


    PropulsionLineSpecific<PerPropulsionLineTestClass> perPLineClass;
    
    testValue = 0;
    for ( auto& pline : perPLineClass )
    {
        pline.SetValue( testValue++ );
    }
    EXPECT_EQ( perPLineClass[PropulsionLineLocation::PortOuter].Value(), 0 );
    EXPECT_EQ( perPLineClass[PropulsionLineLocation::StarboardOuter].Value(), 1 );
    EXPECT_EQ( perPLineClass[PropulsionLineLocation::PortInner].Value(), 2 );
    EXPECT_EQ( perPLineClass[PropulsionLineLocation::StarboardInner].Value(), 3 );
    EXPECT_EQ( perPLineClass[PropulsionLineLocation::Centre].Value(), 4 );
    EXPECT_EQ( perPLineClass[PropulsionLineLocation::CentrePort].Value(), 4 );
    EXPECT_EQ( perPLineClass[PropulsionLineLocation::CentreStarboard].Value(), 5 );
    testValue = 0;
    for ( const auto pline : perPLineClass )
    {
        EXPECT_EQ( pline.Value(), testValue++ );
    }
}
