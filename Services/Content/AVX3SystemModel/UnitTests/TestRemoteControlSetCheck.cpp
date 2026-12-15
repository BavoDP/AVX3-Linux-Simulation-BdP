/// Test the RemoteControlSetCheck class.
///
/// @file   TestRemoteControlSetCheck.cpp
/// @date   13/03/19
///

// Includes
#include "gtest/gtest.h"
#include "AVX3SystemModel/Layout/Checks/RemoteControlSetCheck.h"
#include "Dummies/MockSystemModels.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Patterns;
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

class TestRemoteControlSetCheck : public testing::Test
{
public:
};

// Standard:
TEST_F( TestRemoteControlSetCheck, TestEmptyStandardControlSet )
{
    // Build the Model
    MockSystemModels::EmptySystemModel model;
    uint32_t controlSetIndex = 0;

    // Define the check
    Function<bool, StandardControlSet&> isStandard( []( StandardControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::Standard;
    } );

    // Test
    RemoteControlSetCheck check( model, controlSetIndex, isStandard );

    EXPECT_EQ( false, check.HasChecked() );
    EXPECT_EQ( false, check.MoreToCheck() );
    EXPECT_EQ( false, check.Result() );
    EXPECT_EQ( 0, controlSetIndex );

    EXPECT_EQ( AreaIndex::None, check.AreaIndex );
    EXPECT_EQ( ControlStationIndex::None, check.ControlStationIndex );
    EXPECT_EQ( OperatingPositionIndex::None, check.OperatingPositionIndex );
    EXPECT_EQ( ControlSetType::None, check.ControlSetType );
    EXPECT_EQ( ControlSetIndex::None, check.ControlSetIndex );
}

TEST_F( TestRemoteControlSetCheck, TestEmptyStandardControlSetAsRemote )
{
    MockSystemModels::EmptySystemModel model;

    // Define the check
    uint32_t controlSetIndex = 0;
    ControlSetType controlSetType = ControlSetType::Standard;
    Function<bool, RemoteControlSet&> isStandard( []( RemoteControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::Standard;
    } );

    // Test
    RemoteControlSetCheck check( model, controlSetIndex, controlSetType, isStandard );

    EXPECT_EQ( false, check.HasChecked() );
    EXPECT_EQ( false, check.MoreToCheck() );
    EXPECT_EQ( false, check.Result() );
    EXPECT_EQ( 0, controlSetIndex );
    EXPECT_EQ( ControlSetType::Standard, controlSetType );

    EXPECT_EQ( AreaIndex::None, check.AreaIndex );
    EXPECT_EQ( ControlStationIndex::None, check.ControlStationIndex );
    EXPECT_EQ( OperatingPositionIndex::None, check.OperatingPositionIndex );
    EXPECT_EQ( ControlSetType::None, check.ControlSetType );
    EXPECT_EQ( ControlSetIndex::None, check.ControlSetIndex );
}

TEST_F( TestRemoteControlSetCheck, TestOneStandardControlSet )
{
    // Build the Model
    MockSystemModels::OneStandardControlSetSystemModel model;

    // Define the check
    uint32_t controlSetIndex = 0;
    Function<bool, StandardControlSet&> isStandard( []( StandardControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::Standard;
    } );

    // Test
    RemoteControlSetCheck check( model, controlSetIndex, isStandard );

    EXPECT_EQ( true, check.HasChecked() );
    EXPECT_EQ( false, check.MoreToCheck() );
    EXPECT_EQ( true, check.Result() );
    EXPECT_EQ( 0, controlSetIndex );

    EXPECT_EQ( 0, check.AreaIndex );
    EXPECT_EQ( 0, check.ControlStationIndex );
    EXPECT_EQ( 0, check.OperatingPositionIndex );
    EXPECT_EQ( ControlSetType::Standard, check.ControlSetType );
    EXPECT_EQ( 0, check.ControlSetIndex );
}

TEST_F( TestRemoteControlSetCheck, TestOneStandardControlSetAsRemote )
{
    MockSystemModels::OneStandardControlSetSystemModel model;

    // Define the check
    uint32_t controlSetIndex = 0;
    ControlSetType controlSetType = ControlSetType::Standard;
    Function<bool, RemoteControlSet&> isStandard( []( RemoteControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::Standard;
    } );

    // Test
    RemoteControlSetCheck check( model, controlSetIndex, controlSetType, isStandard );

    EXPECT_EQ( true, check.HasChecked() );
    EXPECT_EQ( false, check.MoreToCheck() );
    EXPECT_EQ( true, check.Result() );
    EXPECT_EQ( 0, controlSetIndex );
    EXPECT_EQ( ControlSetType::Standard, controlSetType );

    EXPECT_EQ( 0, check.AreaIndex );
    EXPECT_EQ( 0, check.ControlStationIndex );
    EXPECT_EQ( 0, check.OperatingPositionIndex );
    EXPECT_EQ( ControlSetType::Standard, check.ControlSetType );
    EXPECT_EQ( 0, check.ControlSetIndex );
}

TEST_F( TestRemoteControlSetCheck, TestTwoStandardControlSet )
{
    // Build the Model
    MockSystemModels::TwoStandardControlSetSystemModel model;

    // Define the check
    uint32_t controlSetIndex = 0;
    Function<bool, StandardControlSet&> isStandard( []( StandardControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::Standard;
    } );

    // Test
    {
        RemoteControlSetCheck check( model, controlSetIndex, isStandard );

        EXPECT_EQ( true, check.HasChecked() );
        EXPECT_EQ( true, check.MoreToCheck() );
        EXPECT_EQ( true, check.Result() );
        EXPECT_EQ( 1, controlSetIndex );

        EXPECT_EQ( 0, check.AreaIndex );
        EXPECT_EQ( 0, check.ControlStationIndex );
        EXPECT_EQ( 0, check.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::Standard, check.ControlSetType );
        EXPECT_EQ( 0, check.ControlSetIndex );
    }

    {
        RemoteControlSetCheck check2( model, controlSetIndex, isStandard );

        EXPECT_EQ( true, check2.HasChecked() );
        EXPECT_EQ( false, check2.MoreToCheck() );
        EXPECT_EQ( true, check2.Result() );
        EXPECT_EQ( 0, controlSetIndex );

        EXPECT_EQ( 0, check2.AreaIndex );
        EXPECT_EQ( 1, check2.ControlStationIndex );
        EXPECT_EQ( 0, check2.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::Standard, check2.ControlSetType );
        EXPECT_EQ( 0, check2.ControlSetIndex );
    }
}

TEST_F( TestRemoteControlSetCheck, TestTwoStandardControlSetAsRemote )
{
    // Build the Model
    MockSystemModels::TwoStandardControlSetSystemModel model;

    // Define the check
    uint32_t controlSetIndex = 0;
    ControlSetType controlSetType = ControlSetType::Standard;
    Function<bool, RemoteControlSet&> isStandard( []( RemoteControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::Standard;
    } );

    // Test
    {
        RemoteControlSetCheck check( model, controlSetIndex, controlSetType, isStandard );

        EXPECT_EQ( true, check.HasChecked() );
        EXPECT_EQ( true, check.MoreToCheck() );
        EXPECT_EQ( true, check.Result() );
        EXPECT_EQ( 1, controlSetIndex );
        EXPECT_EQ( ControlSetType::Standard, controlSetType );

        EXPECT_EQ( 0, check.AreaIndex );
        EXPECT_EQ( 0, check.ControlStationIndex );
        EXPECT_EQ( 0, check.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::Standard, check.ControlSetType );
        EXPECT_EQ( 0, check.ControlSetIndex );
    }

    {
        RemoteControlSetCheck check2( model, controlSetIndex, controlSetType, isStandard );

        EXPECT_EQ( true, check2.HasChecked() );
        EXPECT_EQ( false, check2.MoreToCheck() );
        EXPECT_EQ( true, check2.Result() );
        EXPECT_EQ( 0, controlSetIndex );
        EXPECT_EQ( ControlSetType::Standard, controlSetType );

        EXPECT_EQ( 0, check2.AreaIndex );
        EXPECT_EQ( 1, check2.ControlStationIndex );
        EXPECT_EQ( 0, check2.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::Standard, check2.ControlSetType );
        EXPECT_EQ( 0, check2.ControlSetIndex );
    }
}

// Three Axis:
TEST_F( TestRemoteControlSetCheck, TestEmptyThreeAxisControlSet )
{
    // Build the Model
    MockSystemModels::EmptySystemModel model;
    uint32_t controlSetIndex = 0;

    // Define the check
    Function<bool, ThreeAxisControlSet&> isThreeAxis( []( ThreeAxisControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::ThreeAxis;
    } );

    // Test
    {
        RemoteControlSetCheck check( model, controlSetIndex, isThreeAxis );

        EXPECT_EQ( false, check.HasChecked() );
        EXPECT_EQ( false, check.MoreToCheck() );
        EXPECT_EQ( false, check.Result() );
        EXPECT_EQ( 0, controlSetIndex );

        EXPECT_EQ( AreaIndex::None, check.AreaIndex );
        EXPECT_EQ( ControlStationIndex::None, check.ControlStationIndex );
        EXPECT_EQ( OperatingPositionIndex::None, check.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::None, check.ControlSetType );
        EXPECT_EQ( ControlSetIndex::None, check.ControlSetIndex );
    }
}

TEST_F( TestRemoteControlSetCheck, TestEmptyThreeAxisControlSetAsRemote )
{
    MockSystemModels::EmptySystemModel model;

    // Define the check
    uint32_t controlSetIndex = 0;
    ControlSetType controlSetType = ControlSetType::Standard;
    Function<bool, RemoteControlSet&> isThreeAxis( []( RemoteControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::ThreeAxis;
    } );

    // Test
    RemoteControlSetCheck check( model, controlSetIndex, controlSetType, isThreeAxis );

    {
        EXPECT_EQ( false, check.HasChecked() );
        EXPECT_EQ( false, check.MoreToCheck() );
        EXPECT_EQ( false, check.Result() );
        EXPECT_EQ( 0, controlSetIndex );
        EXPECT_EQ( ControlSetType::Standard, controlSetType );

        EXPECT_EQ( AreaIndex::None, check.AreaIndex );
        EXPECT_EQ( ControlStationIndex::None, check.ControlStationIndex );
        EXPECT_EQ( OperatingPositionIndex::None, check.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::None, check.ControlSetType );
        EXPECT_EQ( ControlSetIndex::None, check.ControlSetIndex );
    }
}

TEST_F( TestRemoteControlSetCheck, TestOneThreeAxisControlSet )
{
    // Build the Model
    MockSystemModels::OneThreeAxisControlSetSystemModel model;

    // Define the check
    uint32_t controlSetIndex = 0;
    Function<bool, ThreeAxisControlSet&> isThreeAxis( []( ThreeAxisControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::ThreeAxis;
    } );

    // Test
    {
        RemoteControlSetCheck check( model, controlSetIndex, isThreeAxis );

        EXPECT_EQ( true, check.HasChecked() );
        EXPECT_EQ( false, check.MoreToCheck() );
        EXPECT_EQ( true, check.Result() );
        EXPECT_EQ( 0, controlSetIndex );

        EXPECT_EQ( 0, check.AreaIndex );
        EXPECT_EQ( 0, check.ControlStationIndex );
        EXPECT_EQ( 0, check.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::ThreeAxis, check.ControlSetType );
        EXPECT_EQ( 0, check.ControlSetIndex );
    }
}

TEST_F( TestRemoteControlSetCheck, TestOneThreeAxisControlSetAsRemote )
{
    MockSystemModels::OneThreeAxisControlSetSystemModel model;

    // Define the check
    uint32_t controlSetIndex = 0;
    ControlSetType controlSetType = ControlSetType::Standard;
    Function<bool, RemoteControlSet&> isThreeAxis( []( RemoteControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::ThreeAxis;
    } );

    // Test
    {
        RemoteControlSetCheck check( model, controlSetIndex, controlSetType, isThreeAxis );

        EXPECT_EQ( true, check.HasChecked() );
        EXPECT_EQ( false, check.MoreToCheck() );
        EXPECT_EQ( true, check.Result() );
        EXPECT_EQ( 0, controlSetIndex );
        EXPECT_EQ( ControlSetType::Standard, controlSetType );

        EXPECT_EQ( 0, check.AreaIndex );
        EXPECT_EQ( 0, check.ControlStationIndex );
        EXPECT_EQ( 0, check.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::ThreeAxis, check.ControlSetType );
        EXPECT_EQ( 0, check.ControlSetIndex );
    }
}

TEST_F( TestRemoteControlSetCheck, TestTwoThreeAxisControlSet )
{
    // Build the Model
    MockSystemModels::TwoThreeAxisControlSetSystemModel model;

    // Define the check
    uint32_t controlSetIndex = 0;
    Function<bool, ThreeAxisControlSet&> isThreeAxis( []( ThreeAxisControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::ThreeAxis;
    } );

    // Test
    {
        RemoteControlSetCheck check( model, controlSetIndex, isThreeAxis );

        EXPECT_EQ( true, check.HasChecked() );
        EXPECT_EQ( true, check.MoreToCheck() );
        EXPECT_EQ( true, check.Result() );
        EXPECT_EQ( 1, controlSetIndex );

        EXPECT_EQ( 0, check.AreaIndex );
        EXPECT_EQ( 0, check.ControlStationIndex );
        EXPECT_EQ( 0, check.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::ThreeAxis, check.ControlSetType );
        EXPECT_EQ( 0, check.ControlSetIndex );
    }

    {
        RemoteControlSetCheck check2( model, controlSetIndex, isThreeAxis );

        EXPECT_EQ( true, check2.HasChecked() );
        EXPECT_EQ( false, check2.MoreToCheck() );
        EXPECT_EQ( true, check2.Result() );
        EXPECT_EQ( 0, controlSetIndex );

        EXPECT_EQ( 0, check2.AreaIndex );
        EXPECT_EQ( 1, check2.ControlStationIndex );
        EXPECT_EQ( 0, check2.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::ThreeAxis, check2.ControlSetType );
        EXPECT_EQ( 0, check2.ControlSetIndex );
    }
}

TEST_F( TestRemoteControlSetCheck, TestTwoThreeAxisControlSetAsRemote )
{
    // Build the Model
    MockSystemModels::TwoThreeAxisControlSetSystemModel model;

    // Define the check
    uint32_t controlSetIndex = 0;
    ControlSetType controlSetType = ControlSetType::Standard;
    Function<bool, RemoteControlSet&> isThreeAxis( []( RemoteControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::ThreeAxis;
    } );

    // Test
    {
        RemoteControlSetCheck check( model, controlSetIndex, controlSetType, isThreeAxis );

        EXPECT_EQ( true, check.HasChecked() );
        EXPECT_EQ( true, check.MoreToCheck() );
        EXPECT_EQ( true, check.Result() );
        EXPECT_EQ( 1, controlSetIndex );
        EXPECT_EQ( ControlSetType::ThreeAxis, controlSetType );

        EXPECT_EQ( 0, check.AreaIndex );
        EXPECT_EQ( 0, check.ControlStationIndex );
        EXPECT_EQ( 0, check.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::ThreeAxis, check.ControlSetType );
        EXPECT_EQ( 0, check.ControlSetIndex );
    }

    {
        RemoteControlSetCheck check2( model, controlSetIndex, controlSetType, isThreeAxis );

        EXPECT_EQ( true, check2.HasChecked() );
        EXPECT_EQ( false, check2.MoreToCheck() );
        EXPECT_EQ( true, check2.Result() );
        EXPECT_EQ( 0, controlSetIndex );
        EXPECT_EQ( ControlSetType::Standard, controlSetType );

        EXPECT_EQ( 0, check2.AreaIndex );
        EXPECT_EQ( 1, check2.ControlStationIndex );
        EXPECT_EQ( 0, check2.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::ThreeAxis, check2.ControlSetType );
        EXPECT_EQ( 0, check2.ControlSetIndex );
    }
}

TEST_F( TestRemoteControlSetCheck, TestZimmerframeAsRemote )
{
    // Build the Model
    MockSystemModels::ZimmerframeSystemModel model;

    // Define the check
    uint32_t controlSetIndex = 0;
    ControlSetType controlSetType = ControlSetType::Standard;
    Function<bool, RemoteControlSet&> isThreeAxis( []( RemoteControlSet& controlSet )
    {
        return controlSet.Type() == ControlSetType::ThreeAxis;
    } );

    // Test
    // Check 1: Standard 0
    {
        RemoteControlSetCheck check1( model, controlSetIndex, controlSetType, isThreeAxis );

        EXPECT_EQ( true, check1.HasChecked() );
        EXPECT_EQ( true, check1.MoreToCheck() );
        EXPECT_EQ( false, check1.Result() );
        EXPECT_EQ( 1, controlSetIndex );
        EXPECT_EQ( ControlSetType::Standard, controlSetType );

        EXPECT_EQ( 0, check1.AreaIndex );
        EXPECT_EQ( 0, check1.ControlStationIndex );
        EXPECT_EQ( 0, check1.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::Standard, check1.ControlSetType );
        EXPECT_EQ( 0, check1.ControlSetIndex );
    }

    // Check 2: Standard 1
    {
        RemoteControlSetCheck check2( model, controlSetIndex, controlSetType, isThreeAxis );

        EXPECT_EQ( true, check2.HasChecked() );
        EXPECT_EQ( true, check2.MoreToCheck() );
        EXPECT_EQ( false, check2.Result() );
        EXPECT_EQ( 0, controlSetIndex );
        EXPECT_EQ( ControlSetType::ThreeAxis, controlSetType );

        EXPECT_EQ( 0, check2.AreaIndex );
        EXPECT_EQ( 1, check2.ControlStationIndex );
        EXPECT_EQ( 0, check2.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::Standard, check2.ControlSetType );
        EXPECT_EQ( 0, check2.ControlSetIndex );
    }

    // Check 3: ThreeAxis 0
    {
        RemoteControlSetCheck check3( model, controlSetIndex, controlSetType, isThreeAxis );

        EXPECT_EQ( true, check3.HasChecked() );
        EXPECT_EQ( true, check3.MoreToCheck() );
        EXPECT_EQ( true, check3.Result() );
        EXPECT_EQ( 1, controlSetIndex );
        EXPECT_EQ( ControlSetType::ThreeAxis, controlSetType );

        EXPECT_EQ( 0, check3.AreaIndex );
        EXPECT_EQ( 0, check3.ControlStationIndex );
        EXPECT_EQ( 0, check3.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::ThreeAxis, check3.ControlSetType );
        EXPECT_EQ( 0, check3.ControlSetIndex );
    }

    // Check 3: ThreeAxis 1
    {
        RemoteControlSetCheck check4( model, controlSetIndex, controlSetType, isThreeAxis );

        EXPECT_EQ( true, check4.HasChecked() );
        EXPECT_EQ( false, check4.MoreToCheck() );
        EXPECT_EQ( true, check4.Result() );
        EXPECT_EQ( 0, controlSetIndex );
        EXPECT_EQ( ControlSetType::Standard, controlSetType );

        EXPECT_EQ( 0, check4.AreaIndex );
        EXPECT_EQ( 1, check4.ControlStationIndex );
        EXPECT_EQ( 0, check4.OperatingPositionIndex );
        EXPECT_EQ( ControlSetType::ThreeAxis, check4.ControlSetType );
        EXPECT_EQ( 0, check4.ControlSetIndex );
    }
}
