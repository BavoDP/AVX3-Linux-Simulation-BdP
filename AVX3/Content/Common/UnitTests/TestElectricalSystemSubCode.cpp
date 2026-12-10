/// Test the Electrical System Sub-Code class
///
///

// Includes
#include "gtest/gtest.h"

#include "ElectricalSystemSubCode.h"
#include "Dummies/MockSystemModelManagers.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"

using namespace HamJet::Types::HJTypes;
using namespace AVX3;
using HamJet::Models::SystemModels::AVX3::NotificationSubCode;


class TestElectricalSystemSubCode : public testing::Test
{
};

TEST_F( TestElectricalSystemSubCode, TestDefault )
{
    ElectricalSystemSubCode subCode{};
    EXPECT_EQ( HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey::Invalid, subCode.Key() );
    EXPECT_EQ( ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance, subCode.Variant() );
    EXPECT_EQ( InstanceLonger::None, subCode.Instance() );
    EXPECT_EQ( ElectricalSystemScope::Unknown, subCode.Scope() );
}

TEST_F( TestElectricalSystemSubCode, TestInstanceBased )
{
    const InstanceLonger instance{ 2 };
    const auto scope = ElectricalSystemScope::Centre;
    const auto subCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( scope, instance );
    // Check the Instance and Scope are correct.
    // We don't care about the values of System and SubSystem for Instance based sub-codes,
    // so we don't check them.
    EXPECT_EQ( instance, subCode.Instance() );
    EXPECT_EQ( scope, subCode.Scope() );

    // Check that we can encode into a key and then get the correct values back from it
    const auto key = subCode.Key();
    EXPECT_TRUE( HamJet::Types::IsInRange( key ) );
    const ElectricalSystemSubCode subCodeDecoded{ key };
    EXPECT_EQ( instance, subCodeDecoded.Instance() );
    EXPECT_EQ( scope, subCodeDecoded.Scope() );
}

TEST_F( TestElectricalSystemSubCode, TestSystemBased )
{
    const SystemInstance system{ 2 };
    const SubSystemInstance subSystem{ 14 };
    const auto scope = ElectricalSystemScope::Centre;
    const auto subCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndSystemAndInstance>( scope, system, subSystem );
    // Check the Instance, System and Sub-System are correct.
    // We don't care about the value of Instance for System based sub-codes,
    // so we don't check them.
    EXPECT_EQ( system, subCode.SystemInstance() );
    EXPECT_EQ( subSystem, subCode.SubSystemInstance() );
    EXPECT_EQ( scope, subCode.Scope() );

    // Check that we can encode into a key and then get the correct values back from it
    const auto key = subCode.Key();
    EXPECT_TRUE( HamJet::Types::IsInRange( key ) );
    const ElectricalSystemSubCode subCodeDecoded{ key, ElectricalSystemSubCode::SubCodeVariant::ScopeAndSystemAndInstance };
    EXPECT_EQ( system, subCodeDecoded.SystemInstance() );
    EXPECT_EQ( subSystem, subCodeDecoded.SubSystemInstance() );
    EXPECT_EQ( scope, subCodeDecoded.Scope() );
}

TEST_F( TestElectricalSystemSubCode, TestToNotificationSubCodeBatteryStringGroup )
{
    // Use the QuadElectricSystemModel, which is the biggest and weirdest,
    // having 13 String Groups, 12 with 2 Strings each and the last one having 5
    QuadElectricSystemModelManager modelManager;
    constexpr auto errorComponent = ElectricalSystemComponent::BatteryString;
    constexpr auto notificationComponent = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( errorComponent );
    static_assert( notificationComponent == ElectricalSystemComponent::BatteryStringGroup,
                   "Expect promotion of a Battery String based Error SubCode to a Battery String Group based Notification SubCode" );

    ElectricalSystemScope scopes[]{ ElectricalSystemScope::Port, ElectricalSystemScope::Starboard };
    for ( const auto& scope : scopes )
    {
        for ( InstanceLonger string{ 0 }; string < QuadElectricSystemModelManager::StringCount;
              string = string + InstanceLonger{ 1 } )
        {
            const auto errorSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::VariantFromComponent( errorComponent )>( scope, string );
            // We aren't testing CreateSubCode here, but it needs to work for the rest of the test to be valid.
            ASSERT_EQ( scope, errorSubCode.Scope() );
            ASSERT_TRUE( errorSubCode.Variant() == ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance );
            ASSERT_EQ( string, errorSubCode.Instance() );

            // Create a NotificationKey, promoting the Battery String component to Battery String Group, then unpack into a Notification SubCode to inspect the result.
            const auto notificationKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( errorSubCode.Key(), errorComponent );
            const auto notification = NotificationSubCode::FromKey( notificationKey );

            ASSERT_FALSE( notification.ElectricalSystemSubCodeIsSystemAndSubSystemBased );
            const auto notificationSubCode = ElectricalSystemSubCode{ notification.ElectricalSystemSubCode, ElectricalSystemSubCode::VariantFromComponent( notificationComponent ) };

            EXPECT_EQ( errorSubCode.Scope(), notificationSubCode.Scope() );

            constexpr auto firstStringOfLastGroup = ( QuadElectricSystemModelManager::StringGroupCount * QuadElectricSystemModelManager::NominalStringCountPerStringGroup );
            // We don't use the function already built into the ESS: that's the Unit Under Test.
            // The String Group should be the (string / 2) for all but the last 5 strings, where it should be 12.
            const auto expectedStringGroup = ( string < firstStringOfLastGroup ) ?
                ( string / QuadElectricSystemModelManager::NominalStringCountPerStringGroup ) :
                QuadElectricSystemModelManager::StringGroupCount - 1;
            EXPECT_EQ( expectedStringGroup, notificationSubCode.Instance() );

        }
    }
}