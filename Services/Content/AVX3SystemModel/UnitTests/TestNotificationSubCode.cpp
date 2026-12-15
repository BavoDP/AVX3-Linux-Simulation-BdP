/// Test the Notification Sub Code
///

// Includes
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "HJDataUtilities/Convert.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "gtest/gtest.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;


class TestNotificationSubCode : public testing::Test
{
};


// Unit Tests

TEST_F( TestNotificationSubCode, TestControlAndLocationBased )
{
    const auto areaIndex = Convert::ConstantTo<AreaIndex>( 1 );
    const auto controlStationIndex = Convert::ConstantTo<ControlStationIndex>( 2 );
    const auto operatingPositionIndex  = Convert::ConstantTo<OperatingPositionIndex>( 3 );
    const auto controlSetIndex  = Convert::ConstantTo<ControlSetIndex>( 4 );
    const auto controlSetType = ControlSetType::Targeted;
    const auto location = PropulsionLineLocation::PortInner;

    auto key = NotificationSubCode::CreateKey( areaIndex,
                                               controlStationIndex,
                                               operatingPositionIndex,
                                               controlSetType,
                                               controlSetIndex,
                                               location );

    // Don't test key directly - we don't care how NotificationSubCode encodes
    // the key, just that unpack returns the same quantities that we encoded!

    NotificationSubCode subCode;
    subCode.UnpackKey( key );

    EXPECT_EQ( areaIndex, subCode.AreaIndex );
    EXPECT_EQ( controlStationIndex, subCode.ControlStationIndex );
    EXPECT_EQ( operatingPositionIndex, subCode.OperatingPositionIndex );
    EXPECT_EQ( controlSetType, subCode.ControlSetType );
    EXPECT_EQ( controlSetIndex, subCode.ControlSetIndex );
    EXPECT_EQ( location, subCode.Location );
}

TEST_F( TestNotificationSubCode, TestControlAndInputTargetBased )
{
    const auto areaIndex = Convert::ConstantTo<AreaIndex>( 5 );
    const auto controlStationIndex = Convert::ConstantTo<ControlStationIndex>( 4 );
    const auto operatingPositionIndex  = Convert::ConstantTo<OperatingPositionIndex>( 3 );
    const auto controlSetIndex  = Convert::ConstantTo<ControlSetIndex>( 2 );
    const auto inputTarget = InputTarget::Port;
    const auto controlSetType = ControlSetType::Standard;

    auto key = NotificationSubCode::CreateKey( areaIndex,
                                               controlStationIndex,
                                               operatingPositionIndex,
                                               controlSetType,
                                               controlSetIndex,
                                               inputTarget );

    // Don't test key directly - we don't care how NotificationSubCode encodes
    // the key, just that unpack returns the same quantities that we encoded!

    NotificationSubCode subCode;
    subCode.UnpackKey( key );

    EXPECT_EQ( areaIndex, subCode.AreaIndex );
    EXPECT_EQ( controlStationIndex, subCode.ControlStationIndex );
    EXPECT_EQ( operatingPositionIndex, subCode.OperatingPositionIndex );
    EXPECT_EQ( controlSetType, subCode.ControlSetType );
    EXPECT_EQ( controlSetIndex, subCode.ControlSetIndex );
    EXPECT_EQ( inputTarget, subCode.InputTarget );
}

TEST_F( TestNotificationSubCode, TestControlAndModeAndActionBased )
{
    const auto areaIndex = Convert::ConstantTo<AreaIndex>( 1 );
    const auto controlStationIndex = Convert::ConstantTo<ControlStationIndex>( 1 );
    const auto operatingPositionIndex  = Convert::ConstantTo<OperatingPositionIndex>( 1 );
    const auto controlSetIndex  = Convert::ConstantTo<ControlSetIndex>( 1 );
    const auto controlSetType = ControlSetType::ThreeAxis;
    const auto controlMode = ControlMode::StationKeeping;
    const auto controlAction = ControlAction::Holding;

    auto key = NotificationSubCode::CreateKey( areaIndex,
                                               controlStationIndex,
                                               operatingPositionIndex,
                                               controlSetType,
                                               controlSetIndex,
                                               controlMode,
                                               controlAction );

    // Don't test key directly - we don't care how NotificationSubCode encodes
    // the key, just that unpack returns the same quantities that we encoded!

    NotificationSubCode subCode;
    subCode.UnpackKey( key );

    EXPECT_EQ( areaIndex, subCode.AreaIndex );
    EXPECT_EQ( controlStationIndex, subCode.ControlStationIndex );
    EXPECT_EQ( operatingPositionIndex, subCode.OperatingPositionIndex );
    EXPECT_EQ( controlSetType, subCode.ControlSetType );
    EXPECT_EQ( controlSetIndex, subCode.ControlSetIndex );
    EXPECT_EQ( controlMode, subCode.Mode );
    EXPECT_EQ( controlAction, subCode.Action );
}

TEST_F( TestNotificationSubCode, TestControlBased )
{
    const auto areaIndex = Convert::ConstantTo<AreaIndex>( 1 );
    const auto controlStationIndex = Convert::ConstantTo<ControlStationIndex>( 1 );
    const auto operatingPositionIndex  = Convert::ConstantTo<OperatingPositionIndex>( 1 );
    const auto controlSetIndex  = Convert::ConstantTo<ControlSetIndex>( 1 );
    const auto controlSetType = ControlSetType::None;

    auto key = NotificationSubCode::CreateKey( areaIndex,
                                               controlStationIndex,
                                               operatingPositionIndex,
                                               controlSetType,
                                               controlSetIndex );

    // Don't test key directly - we don't care how NotificationSubCode encodes
    // the key, just that unpack returns the same quantities that we encoded!

    NotificationSubCode subCode;
    subCode.UnpackKey( key );

    EXPECT_EQ( areaIndex, subCode.AreaIndex );
    EXPECT_EQ( controlStationIndex, subCode.ControlStationIndex );
    EXPECT_EQ( operatingPositionIndex, subCode.OperatingPositionIndex );
    EXPECT_EQ( controlSetType, subCode.ControlSetType );
    EXPECT_EQ( controlSetIndex, subCode.ControlSetIndex );
}

TEST_F( TestNotificationSubCode, TestLocationBased )
{
    const auto location = PropulsionLineLocation::StarboardOuter;

    auto key = NotificationSubCode::CreateKey( location );

    // Don't test key directly - we don't care how NotificationSubCode encodes
    // the key, just that unpack returns the same quantities that we encoded!

    NotificationSubCode subCode;
    subCode.UnpackKey( key );

    EXPECT_EQ( location, subCode.Location );
}

TEST_F( TestNotificationSubCode, TestInputTargetBased )
{
    const auto inputTarget = InputTarget::Centre;

    auto key = NotificationSubCode::CreateKey( inputTarget );

    // Don't test key directly - we don't care how NotificationSubCode encodes
    // the key, just that unpack returns the same quantities that we encoded!

    NotificationSubCode subCode;
    subCode.UnpackKey( key );

    EXPECT_EQ( inputTarget, subCode.InputTarget );
}

TEST_F( TestNotificationSubCode, TestModeAndActionBased )
{
    const auto controlMode = ControlMode::StationKeeping;
    const auto controlAction = ControlAction::Holding;

    auto key = NotificationSubCode::CreateKey( controlMode,
                                               controlAction );

    // Don't test key directly - we don't care how NotificationSubCode encodes
    // the key, just that unpack returns the same quantities that we encoded!

    NotificationSubCode subCode;
    subCode.UnpackKey( key );

    EXPECT_EQ( controlMode, subCode.Mode );
    EXPECT_EQ( controlAction, subCode.Action );
}

TEST_F( TestNotificationSubCode, TestElectricalSystemSubCodeBasedInstanceBased )
{
    const ElectricalSystemSubCodeKey esSubCode{ 0x4CC };

    auto key = NotificationSubCode::CreateKey( esSubCode, false );

    // Don't test key directly - we don't care how NotificationSubCode encodes
    // the key, just that unpack returns the same quantities that we encoded!

    NotificationSubCode subCode;
    subCode.UnpackKey( key );

    EXPECT_EQ( esSubCode, subCode.ElectricalSystemSubCode );
    EXPECT_EQ( false, subCode.ElectricalSystemSubCodeIsSystemAndSubSystemBased );
}
TEST_F( TestNotificationSubCode, TestElectricalSystemSubCodeBasedSystemAndSubSystemBased )
{
    const ElectricalSystemSubCodeKey esSubCode{ 0x4CC };

    auto key = NotificationSubCode::CreateKey( esSubCode, true );

    // Don't test key directly - we don't care how NotificationSubCode encodes
    // the key, just that unpack returns the same quantities that we encoded!

    NotificationSubCode subCode;
    subCode.UnpackKey( key );

    EXPECT_EQ( esSubCode, subCode.ElectricalSystemSubCode );
    EXPECT_EQ( true, subCode.ElectricalSystemSubCodeIsSystemAndSubSystemBased );
}
