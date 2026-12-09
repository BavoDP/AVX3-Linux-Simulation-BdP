/// Test the OperatorHMICheck class.
///
/// @file   TestOperatorHMICheck.cpp
/// @date   13/03/19
///

// Includes
#include "gtest/gtest.h"
#include "AVX3SystemModel/Layout/Checks/OperatorHMICheck.h"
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
namespace
{
    Function<bool, OperatorHMI&> isPrimary( []( OperatorHMI& operatorHMI )
    {
        return ( operatorHMI.Role == HamJet::Types::AVX3Types::OperatorHMIRole::Primary );
    } );

    Function<bool, OperatorHMI&> isExternalAssociated( []( OperatorHMI& operatorHMI )
    {
        return ( operatorHMI.Role == HamJet::Types::AVX3Types::OperatorHMIRole::ExternalAssociated );
    } );

    Function<bool, OperatorHMI&> isExternal( []( OperatorHMI& operatorHMI )
    {
        return ( operatorHMI.Role == HamJet::Types::AVX3Types::OperatorHMIRole::External );
    } );
}

class TestOperatorHMICheck : public testing::Test
{
public:
};

TEST_F( TestOperatorHMICheck, TestEmpty )
{
    // Build the Model
    MockSystemModels::EmptySystemModel model;
    uint32_t operatorHMIIndex = 0;

    // Define the check
    Function<bool, OperatorHMI&> isCentreGearboxInputBound( []( OperatorHMI& operatorHMI )
    {
        return ( operatorHMI.GearboxInput( PropulsionLineLocation::Centre ) != nullptr );
    } );

    // Test
    {
        OperatorHMICheck check( model, operatorHMIIndex, isCentreGearboxInputBound, isPrimary );

        EXPECT_EQ( false, check.HasChecked() );
        EXPECT_EQ( false, check.MoreToCheck() );
        EXPECT_EQ( false, check.Result() );
        EXPECT_EQ( 0, operatorHMIIndex );

        EXPECT_EQ( AreaIndex::None, check.AreaIndex );
        EXPECT_EQ( ControlStationIndex::None, check.ControlStationIndex );
        EXPECT_EQ( OperatingPositionIndex::None, check.OperatingPositionIndex );
    }
}

TEST_F( TestOperatorHMICheck, TestOneOperatorHMI )
{
    // Build the Model: This one has one OperatorHMI
    MockSystemModels::OneStandardControlSetSystemModel model;
    uint32_t operatorHMIIndex = 0;

    // Define the check
    Function<bool, OperatorHMI&> isCentreGearboxInputBound( []( OperatorHMI& operatorHMI )
    {
        return ( operatorHMI.GearboxInput( PropulsionLineLocation::Centre ) != nullptr );
    } );

    // Test
    {
        OperatorHMICheck check( model, operatorHMIIndex, isCentreGearboxInputBound, isPrimary );

        EXPECT_EQ( true, check.HasChecked() );
        EXPECT_EQ( false, check.MoreToCheck() );
        EXPECT_EQ( false, check.Result() );
        EXPECT_EQ( 0, operatorHMIIndex );

        EXPECT_EQ( 0, check.AreaIndex );
        EXPECT_EQ( 0, check.ControlStationIndex );
        EXPECT_EQ( 0, check.OperatingPositionIndex );
    }
}

TEST_F( TestOperatorHMICheck, TestTwoOperatorHMI )
{
    // Build the Model: This one has two OperatorHMIs
    MockSystemModels::ZimmerframeSystemModel model;
    uint32_t operatorHMIIndex = 0;

    // Define the check
    Function<bool, OperatorHMI&> isCentreGearboxInputBound( []( OperatorHMI& operatorHMI )
    {
        return ( operatorHMI.GearboxInput( PropulsionLineLocation::Centre ) != nullptr );
    } );

    // Test
    {
        OperatorHMICheck check( model, operatorHMIIndex, isCentreGearboxInputBound, isPrimary );

        EXPECT_EQ( true, check.HasChecked() );
        EXPECT_EQ( true, check.MoreToCheck() );
        EXPECT_EQ( false, check.Result() );
        EXPECT_EQ( 1, operatorHMIIndex );

        EXPECT_EQ( 0, check.AreaIndex );
        EXPECT_EQ( 0, check.ControlStationIndex );
        EXPECT_EQ( 0, check.OperatingPositionIndex );
    }

    {
        OperatorHMICheck check2( model, operatorHMIIndex, isCentreGearboxInputBound, isPrimary );

        EXPECT_EQ( true, check2.HasChecked() );
        EXPECT_EQ( false, check2.MoreToCheck() );
        EXPECT_EQ( false, check2.Result() );
        EXPECT_EQ( 0, operatorHMIIndex );

        EXPECT_EQ( 0, check2.AreaIndex );
        EXPECT_EQ( 1, check2.ControlStationIndex );
        EXPECT_EQ( 0, check2.OperatingPositionIndex );
    }
}

TEST_F( TestOperatorHMICheck, TestTwoOperatingPositionsFourOperatorHMI )
{
    // Build the Model: This one has two OperatingPositions with two Operator HMIs each: One Primary and one External Associated
    MockSystemModels::FullersSystemModel model;

    // Define the check
    Function<bool, OperatorHMI&> isCentreGearboxInputBound( []( OperatorHMI& operatorHMI )
                                                            {
                                                                return ( operatorHMI.GearboxInput( PropulsionLineLocation::Centre ) != nullptr );
                                                            } );

    // Test ignoring the external associated
    {
        uint32_t operatorHMIIndex = 0;
        // First happens to be a Primary, so the check runs and gives us the next:
        {
            OperatorHMICheck check( model, operatorHMIIndex, isCentreGearboxInputBound, isPrimary );

            EXPECT_EQ( true, check.HasChecked() );
            EXPECT_EQ( true, check.MoreToCheck() );
            EXPECT_EQ( false, check.Result() );
            EXPECT_EQ( 1, operatorHMIIndex );

            EXPECT_EQ( 0, check.AreaIndex );
            EXPECT_EQ( 0, check.ControlStationIndex );
            EXPECT_EQ( 0, check.OperatingPositionIndex );
        }
        // The second is not Primary, so the check skips over it and gives us the result of the third, which is Primary.
        // Even though there are no more Primary HMIs after the third, it doesn't look ahead so it still tells us more to check.
        {
            OperatorHMICheck check( model, operatorHMIIndex, isCentreGearboxInputBound, isPrimary );

            EXPECT_EQ( true, check.HasChecked() );
            EXPECT_EQ( true, check.MoreToCheck() );
            EXPECT_EQ( false, check.Result() );
            EXPECT_EQ( 3, operatorHMIIndex );

            EXPECT_EQ( 0, check.AreaIndex );
            EXPECT_EQ( 0, check.ControlStationIndex );
            EXPECT_EQ( 1, check.OperatingPositionIndex );
        }
        // The fourth is not a Primary, so the check doesn't run, and now that there are no more to check, the cycle completes.
        {
            OperatorHMICheck check( model, operatorHMIIndex, isCentreGearboxInputBound, isPrimary );

            EXPECT_EQ( false, check.HasChecked() );
            EXPECT_EQ( false, check.MoreToCheck() );
            EXPECT_EQ( false, check.Result() );
            // Back to the start
            EXPECT_EQ( 0, operatorHMIIndex );

            EXPECT_EQ( AreaIndex::None, check.AreaIndex );
            EXPECT_EQ( ControlStationIndex::None, check.ControlStationIndex );
            EXPECT_EQ( OperatingPositionIndex::None, check.OperatingPositionIndex );
        }
    }

    // Test ignoring the primary
    {
        uint32_t operatorHMIIndex = 0;
        // The first is not External Associated, so the check skips over it and gives us the result of the second, which is External Associated:
        {
            OperatorHMICheck check( model, operatorHMIIndex, isCentreGearboxInputBound, isExternalAssociated );

            EXPECT_EQ( true, check.HasChecked() );
            EXPECT_EQ( true, check.MoreToCheck() );
            EXPECT_EQ( false, check.Result() );
            EXPECT_EQ( 2, operatorHMIIndex );

            EXPECT_EQ( 0, check.AreaIndex );
            EXPECT_EQ( 0, check.ControlStationIndex );
            EXPECT_EQ( 0, check.OperatingPositionIndex );
        }
        // The third is not External Associated,  so the check skips over it and gives us the result of the fourth, which is External Associated.
        // This is also the last, so this finishes the cycle:
        {
            OperatorHMICheck check( model, operatorHMIIndex, isCentreGearboxInputBound, isExternalAssociated );

            EXPECT_EQ( true, check.HasChecked() );
            EXPECT_EQ( false, check.MoreToCheck() );
            EXPECT_EQ( false, check.Result() );
            // Back to the start
            EXPECT_EQ( 0, operatorHMIIndex );

            EXPECT_EQ( 0, check.AreaIndex );
            EXPECT_EQ( 0, check.ControlStationIndex );
            EXPECT_EQ( 1, check.OperatingPositionIndex );
        }
    }

    // Test where nothing matches the filter:
    {
        uint32_t operatorHMIIndex = 0;
        {
            OperatorHMICheck check( model, operatorHMIIndex, isCentreGearboxInputBound, isExternal );

            EXPECT_EQ( false, check.HasChecked() );
            EXPECT_EQ( false, check.MoreToCheck() );
            EXPECT_EQ( false, check.Result() );
            EXPECT_EQ( 0, operatorHMIIndex );

            EXPECT_EQ( AreaIndex::None, check.AreaIndex );
            EXPECT_EQ( ControlStationIndex::None, check.ControlStationIndex );
            EXPECT_EQ( OperatingPositionIndex::None, check.OperatingPositionIndex );
        }
    }

}
