/// Test the ControlSetContext classes.
///
/// @file   TestControlSetContext.cpp
/// @date   05/07/19
///

// Includes
#include "gtest/gtest.h"
#include "AVX3SystemModel/Layout/ControlSetContext.h"

using namespace HamJet::Models::SystemModels::AVX3;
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

class TestControlSetContext : public testing::Test
{
};

TEST_F( TestControlSetContext, TestEquality )
{
    ControlSetContext standard0( 0, 0, 0, 0, ControlSetType::Standard );
    ControlSetContext standard1( 0, 0, 0, 1, ControlSetType::Standard );
    ControlSetContext threeAxis0( 0, 0, 0, 0, ControlSetType::ThreeAxis );

    ControlSetContext inControl( 0, 0, 0, 0, ControlSetType::Standard );

    ASSERT_TRUE( inControl == standard0 );
    ASSERT_FALSE( inControl == standard1 );
    ASSERT_FALSE( inControl == threeAxis0 );
}

TEST_F( TestControlSetContext, TestExtended )
{
    ControlSetContext standard0( 0, 0, 0, 0, ControlSetType::Standard );
    ControlSetContext standard1( 0, 0, 0, 1, ControlSetType::Standard );
    ControlSetContext standard2( 0, 0, 0, 2, ControlSetType::Standard );

    ControlSetIndex extendedIndices[] = { 1 };
    ExtendedControlSetContext shared01( 0, 0, 0, 0, extendedIndices, 1, ControlSetType::Standard );

    ASSERT_TRUE( shared01.Matches( standard0 ) );
    ASSERT_TRUE( shared01.Matches( standard1 ) );
    ASSERT_FALSE( shared01.Matches( standard2 ) );
}

