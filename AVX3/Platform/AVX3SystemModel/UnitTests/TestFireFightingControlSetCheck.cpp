/// Test the FireFightingControlSetCheck class.
///

// Includes
#include "gtest/gtest.h"
#include "AVX3SystemModel/Layout/Checks/FireFightingControlSetCheck.h"
#include "Dummies/MockSystemModels.h"


using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


class TestFireFightingControlSetCheck : public testing::Test
{
public:
};

TEST_F( TestFireFightingControlSetCheck, TestEmpty )
{
    // Build the Model
    MockSystemModels::EmptySystemModel model;
    uint32_t controlStationIndex = 0;
    uint32_t fifiControlSetIndex = 0;

    // Define the check
    Function<bool, FireFightingControlSet&> isFifiOnOffInputButtonStateIsStuck( []( FireFightingControlSet& fifiControlSet )
    {
        return ( fifiControlSet.OnOffInput().Value( ButtonState::IsUnknown ) == ButtonState::IsStuck);
    } );

    Function<bool, FireFightingControlSet&> isFifiThrottleIdleInputButtonStateIsStuck( []( FireFightingControlSet& fifiControlSet )
    {
        return ( fifiControlSet.ThrottleIdleInput().Value( ButtonState::IsUnknown ) == ButtonState::IsStuck );
    } );

    // Test
    {
        FireFightingControlSetCheck check( model, controlStationIndex, fifiControlSetIndex, isFifiOnOffInputButtonStateIsStuck );

        EXPECT_EQ( false, check.HasChecked() );
        EXPECT_EQ( false, check.MoreToCheck() );
        EXPECT_EQ( false, check.Result() );
        EXPECT_EQ( 0, controlStationIndex );

        EXPECT_EQ( AreaIndex::None, check.AreaIndex );
        EXPECT_EQ( ControlStationIndex::None, check.ControlStationIndex );
    }

    {
        FireFightingControlSetCheck check( model, controlStationIndex, fifiControlSetIndex, isFifiThrottleIdleInputButtonStateIsStuck );

        EXPECT_EQ( false, check.HasChecked() );
        EXPECT_EQ( false, check.MoreToCheck() );
        EXPECT_EQ( false, check.Result() );
        EXPECT_EQ( 0, controlStationIndex );

        EXPECT_EQ( AreaIndex::None, check.AreaIndex );
        EXPECT_EQ( ControlStationIndex::None, check.ControlStationIndex );

    }
}

TEST_F( TestFireFightingControlSetCheck, TestFireFightingControlSet )
{
    // Build the Model: This one has one OperatorHMI and one FireFighting control set
    MockSystemModels::OneStandardControlSetWithFireFightingControlSetSystemModel model;

    uint32_t controlStationIndex = 0;
    uint32_t fifiControlSetIndex = 0;

    // Define the check
    Function<bool, FireFightingControlSet&> isFifiTargetCentre( []( FireFightingControlSet& fifiControlSet )
    {
        return ( fifiControlSet.TargetPropulsionLine() == PropulsionLineLocation::Centre );
    } );

    // Test
    {
        FireFightingControlSetCheck check( model, controlStationIndex, fifiControlSetIndex, isFifiTargetCentre );

        EXPECT_EQ( true, check.HasChecked() );
        EXPECT_EQ( false, check.MoreToCheck() );
        EXPECT_EQ( true, check.Result() );
        EXPECT_EQ( 0, controlStationIndex );

        EXPECT_EQ( 0, check.AreaIndex );
        EXPECT_EQ( 0, check.ControlStationIndex );
        EXPECT_EQ( PropulsionLineLocation::Centre, check.TargetLocation );
    }
}
