/// Test Cycler
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "ErrorData.h"
#include "ElectricalSystemSubCode.h"
#include "ErrorSubCode.h"
#include "Cyclers.h"
#include "HJTypes/Convert.h"
#include "Dummies/MockSystemModelManagers.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3::MockSystemModels;

using HamJet::Models::SystemModels::AVX3::NotificationSubCode;

class TestCycler : public testing::Test
{
private:
};

// PENDING: TestControlStationCycler
TEST_F( TestCycler, TesPropulsionLineCyclerTwin )
{
    TwinJetSystemModelManager modelManager;

    PropulsionLineCycler cycler;

    {
        ErrorData expected{ false, ErrorSubCode{ PropulsionLineLocation::PortOuter }.Key(), true };
        EXPECT_EQ( PropulsionLineLocation::PortOuter, cycler.Location() );
        EXPECT_EQ( expected, cycler.CreateErrorData( false ) );
    }
    {
        ErrorData expected{ true, ErrorSubCode{ PropulsionLineLocation::StarboardOuter }.Key(), false };
        EXPECT_EQ( PropulsionLineLocation::StarboardOuter, cycler.Location() );
        EXPECT_EQ( expected, cycler.CreateErrorData( true ) );
    }
    {
        ErrorData expected{ false, ErrorSubCode{ PropulsionLineLocation::PortOuter }.Key(), true };
        EXPECT_EQ( PropulsionLineLocation::PortOuter, cycler.Location() );
        EXPECT_EQ( expected, cycler.CreateErrorData( false ) );
    }
}

TEST_F( TestCycler, TestPropulsionLineCyclerQuad )
{
    QuadJetSystemModelManager modelManager;

    PropulsionLineCycler cycler;

    {
        ErrorData expected{ true, ErrorSubCode{ PropulsionLineLocation::PortOuter }.Key(), true };
        EXPECT_EQ( PropulsionLineLocation::PortOuter, cycler.Location() );
        EXPECT_EQ( expected, cycler.CreateErrorData( true ) );
    }
    {
        ErrorData expected{ true, ErrorSubCode{ PropulsionLineLocation::PortInner }.Key(), true };
        EXPECT_EQ( PropulsionLineLocation::PortInner, cycler.Location() );
        EXPECT_EQ( expected, cycler.CreateErrorData( true ) );
    }
    {
        ErrorData expected{ true, ErrorSubCode{ PropulsionLineLocation::StarboardInner }.Key(), true };
        EXPECT_EQ( PropulsionLineLocation::StarboardInner, cycler.Location() );
        EXPECT_EQ( expected, cycler.CreateErrorData( true ) );
    }
    {
        ErrorData expected{ false, ErrorSubCode{ PropulsionLineLocation::StarboardOuter }.Key(), false };
        EXPECT_EQ( PropulsionLineLocation::StarboardOuter, cycler.Location() );
        EXPECT_EQ( expected, cycler.CreateErrorData( false ) );
    }
    {
        ErrorData expected{ true, ErrorSubCode{ PropulsionLineLocation::PortOuter }.Key(), true };
        EXPECT_EQ( PropulsionLineLocation::PortOuter, cycler.Location() );
        EXPECT_EQ( expected, cycler.CreateErrorData( true ) );
    }
}
TEST_F( TestCycler, TestElectricPropulsionLineCycler )
{
    // The cycler needs a SystemodelManager to be constructed before it is constructed.
    // We want to make a temporary non-hybrid system model manager, so we can call cycler.Next()
    // a few times to check that the cycler can handle this without getting stuck.
    // In real usage this can happen if the system is (re)-bound, although in that case the System Model Manager
    // rebuilds the model rather than building a new System Model Manager, but or mock System Model Managers don't support that
    auto* ptemp = new TwinJetSystemModelManager();
    ElectricPropulsionLineCycler cycler;
    {
        // Call Next a few times with a non-hybrid model built, to test
        // that the cycler can handle this and doesn't end up "stuck"
        EXPECT_EQ( false, cycler.Next() );
        EXPECT_EQ( false, cycler.Next() );
    }
    delete ptemp;

    // Test the cycler on the "QuinHybrid" system model, which has a sneaky non-electric
    // centre jet - which the ElectricPropulsionLineCycler should ignore
    QuinHybridSystemModelManager modelManager;
    // May need to call cycler.Next after rebuilding the model for it to get back on track
    // Also, we need to get back to the start of the sequence so we know where we are for testing
    while( cycler.Next() ) {}

    {
        EXPECT_EQ( PropulsionLineLocation::PortOuter, cycler.Location() );
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::PortOuter ) );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
    }
    EXPECT_EQ( true, cycler.Next() );
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::PortInner ) );
        EXPECT_EQ( PropulsionLineLocation::PortInner, cycler.Location() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
    }
    EXPECT_EQ( true, cycler.Next() );
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::StarboardInner ) );
        EXPECT_EQ( PropulsionLineLocation::StarboardInner, cycler.Location() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
    }
    EXPECT_EQ( true, cycler.Next() );
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::StarboardOuter ) );
        EXPECT_EQ( PropulsionLineLocation::StarboardOuter, cycler.Location() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
    }
    EXPECT_EQ( false, cycler.Next() );
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::PortOuter ) );
        EXPECT_EQ( PropulsionLineLocation::PortOuter, cycler.Location() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
    }
}

TEST_F( TestCycler, TestElectricPropulsionLineCyclerNonHybrid )
{
    TwinJetSystemModelManager modelManager;

    // No electric propulsion-lines in this model, so the ElectricPropulsionLineCycler should
    // return ElectricalSystemSubCode::Invalid

    ElectricPropulsionLineCycler cycler;
    const auto expectedErrorSubCode = ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid };
    const auto expectedNotificationKey = NotificationSubCode::Invalid;

    EXPECT_EQ( PropulsionLineLocation::Unknown, cycler.Location() );
    EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );

    EXPECT_EQ( PropulsionLineLocation::Unknown, cycler.Location() );
    EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );

    EXPECT_EQ( false, cycler.Next() );
}

TEST_F( TestCycler, TestPropulsionInverterCycler )
{
    auto* ptemp = new TwinJetSystemModelManager();
    PropulsionInverterCycler cycler;
    {
        // Call Next a few times with a non-hybrid model built, to test
        // that the cycler can handle this and doesn't end up "stuck"
        EXPECT_EQ( false, cycler.Next() );
        EXPECT_EQ( false, cycler.Next() );
    }
    delete ptemp;

    // Test the cycler on the "QuinHybrid" system model, which has a sneaky non-electric
    // centre jet - which the PropulsionInverterCycler should ignore
    QuinHybridSystemModelManager modelManager;
    while( cycler.Next() ) {}

    for( uint8_t inverter = 0; inverter < QuinHybridSystemModelManager::InvertersPerEM; inverter++ )
    {
        EXPECT_EQ( PropulsionLineLocation::PortOuter, cycler.Location() );
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::PortOuter ), InstanceLonger{ inverter } );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
        EXPECT_EQ( true, cycler.Next() );
    }

    for( uint8_t inverter = 0; inverter < QuinHybridSystemModelManager::InvertersPerEM; inverter++ )
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::PortInner ), InstanceLonger{ inverter } );
        EXPECT_EQ( PropulsionLineLocation::PortInner, cycler.Location() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
        EXPECT_EQ( true, cycler.Next() );
    }

    for( uint8_t inverter = 0; inverter < QuinHybridSystemModelManager::InvertersPerEM; inverter++ )
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::StarboardInner ), InstanceLonger{ inverter } );
        EXPECT_EQ( PropulsionLineLocation::StarboardInner, cycler.Location() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
        EXPECT_EQ( true, cycler.Next() );
    }

    for( uint8_t inverter = 0; inverter < QuinHybridSystemModelManager::InvertersPerEM; inverter++ )
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::StarboardOuter ), InstanceLonger{ inverter } );
        EXPECT_EQ( PropulsionLineLocation::StarboardOuter, cycler.Location() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
        EXPECT_EQ( ( inverter < QuinHybridSystemModelManager::InvertersPerEM - 1 ), cycler.Next() );
    }

    for( uint8_t inverter = 0; inverter < QuinHybridSystemModelManager::InvertersPerEM; inverter++ )
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::PortOuter ), InstanceLonger{ inverter } );
        EXPECT_EQ( PropulsionLineLocation::PortOuter, cycler.Location() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
        EXPECT_EQ( true, cycler.Next() );
    }
}

TEST_F( TestCycler, TestPropulsionInverterCyclerNonHybrid )
{
    TwinJetSystemModelManager modelManager;

    // No electric propulsion-lines in this model, so the PropulsionInverterCycler should
    // return ElectricalSystemSubCode::Invalid

    PropulsionInverterCycler cycler;
    const auto expectedErrorSubCode = ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid };
    const auto expectedNotificationKey = NotificationSubCode::Invalid;

    EXPECT_EQ( PropulsionLineLocation::Unknown, cycler.Location() );
    EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );

    EXPECT_EQ( PropulsionLineLocation::Unknown, cycler.Location() );
    EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );

    EXPECT_EQ( false, cycler.Next() );
}

TEST_F( TestCycler, TestPropulsionInverterCyclerXCPLike )
{
    XCPLikeSystemModelManager modelManager;

    // For XCP, we do report inverter alarms, but not per-Inverter
    // We expect the cycler to cycle over propulsion-lines, but emit subcodes with InstanceLonger::None

    PropulsionInverterCycler cycler;
    while( cycler.Next() ) {}

    {
        EXPECT_EQ( PropulsionLineLocation::PortOuter, cycler.Location() );
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::PortOuter ), InstanceLonger::None );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
        EXPECT_EQ( true, cycler.Next() );
    }

    {
        EXPECT_EQ( PropulsionLineLocation::StarboardOuter, cycler.Location() );
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::StarboardOuter ), InstanceLonger::None );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
        EXPECT_EQ( false, cycler.Next() );
    }

    {
        EXPECT_EQ( PropulsionLineLocation::PortOuter, cycler.Location() );
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( Convert::ToLocationBasedElectricalSystemScope( PropulsionLineLocation::PortOuter ), InstanceLonger::None );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        const auto expectedNotifictionKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( expectedNotifictionKey, cycler.NotificationSubCode() );
        EXPECT_EQ( true, cycler.Next() );
    }
}

TEST_F( TestCycler, TestElectricalSystemCycler )
{
    auto* ptemp = new TwinJetSystemModelManager();
    ElectricalSystemCycler cycler;
    {
        // Call Next a few times with a non-hybrid model built, to test
        // that the cycler can handle this and doesn't end up "stuck"
        EXPECT_EQ( false, cycler.Next() );
        EXPECT_EQ( false, cycler.Next() );
    }
    delete ptemp;

    QuadElectricSystemModelManager modelManager;
    while( cycler.Next() ) {}

    ElectricalSystemScope scopes[]{ ElectricalSystemScope::Port, ElectricalSystemScope::Starboard };
    for ( const auto& scope : scopes )
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope );
        const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( scope, cycler.Scope() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

        bool done = ( scope == scopes[1] );
        EXPECT_EQ( !done, cycler.Next() );
    }
    // Run through again just to be sure!
    for ( const auto& scope : scopes )
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope );
        const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( scope, cycler.Scope() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

        bool done = ( scope == scopes[1] );
        EXPECT_EQ( !done, cycler.Next() );
    }
}

TEST_F( TestCycler, TestElectricalSystemCyclerNonHybrid )
{
    TwinJetSystemModelManager modelManager;

    // No electrical systems in this model, so the cycler should
    // return ElectricalSystemSubCode::Invalid etc.

    ElectricalSystemCycler cycler;
    const auto expected = ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid };
    const auto expectedNotificationKey = NotificationSubCode::Invalid;

    EXPECT_EQ( ElectricalSystemScope::Unknown, cycler.Scope() );
    EXPECT_EQ( expected, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );

    EXPECT_EQ( ElectricalSystemScope::Unknown, cycler.Scope() );
    EXPECT_EQ( expected, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );
}

TEST_F( TestCycler, TestElectricalControlSystemCycler )
{
    auto* ptemp = new TwinJetSystemModelManager();
    ElectricalControlSystemCycler cycler;
    {
        // Call Next a few times with a non-hybrid model built, to test
        // that the cycler can handle this and doesn't end up "stuck"
        EXPECT_EQ( false, cycler.Next() );
        EXPECT_EQ( false, cycler.Next() );
    }
    delete ptemp;

    QuadElectricSystemModelManager modelManager;
    while( cycler.Next() ) {}

    ElectricalSystemScope scopes[]{ ElectricalSystemScope::Port, ElectricalSystemScope::Starboard };

    for ( const auto& scope : scopes )
    {
        for ( InstanceLonger ecs{ 0 }; ecs < QuadElectricSystemModelManager::ECSCount;
              ecs = ecs + InstanceLonger{ 1 } )
        {
            const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope, ecs );
            const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
            EXPECT_EQ( scope, cycler.Scope() );
            EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
            EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

            bool done = ( scope == scopes[1] ) &&
                ( ecs == ( QuadElectricSystemModelManager::ECSCount - 1 ) );
            EXPECT_EQ( !done, cycler.Next() );
        }
    }
    // Run through again just to be sure!
    for ( const auto& scope : scopes )
    {
        for ( InstanceLonger ecs{ 0 }; ecs < QuadElectricSystemModelManager::ECSCount;
              ecs = ecs + InstanceLonger{ 1 } )
        {
            const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope, ecs );
            const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
            EXPECT_EQ( scope, cycler.Scope() );
            EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
            EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

            bool done = ( scope == scopes[1] ) &&
                ( ecs == ( QuadElectricSystemModelManager::ECSCount - 1 ) );
            EXPECT_EQ( !done, cycler.Next() );
        }
    }
}

TEST_F( TestCycler, TestElectricalControlSystemCyclerAriaLike )
{
    ElectricalControlSystemCycler cycler;
    // This model has one ECS per scope
    AriaLikeSystemModelManager modelManager;

    // Test the cycler on the "QuinHybrid" system model, which has a sneaky non-electric
    // centre jet - which the ElectricPropulsionLineCycler should ignore

    ElectricalSystemScope scopes[]{ ElectricalSystemScope::Vessel };

    for ( const auto& scope : scopes )
    {
        for ( InstanceLonger ecs{ 0 }; ecs < AriaLikeSystemModelManager::ECSCount;
              ecs = ecs + InstanceLonger{ 1 } )
        {
            const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope, ecs );
            const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
            EXPECT_EQ( scope, cycler.Scope() );
            EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
            EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

            bool done = ( scope == scopes[0] ) &&
                ( ecs == ( AriaLikeSystemModelManager::ECSCount - 1 ) );
            EXPECT_EQ( !done, cycler.Next() );
        }
    }
    // Run through again just to be sure!
    for ( const auto& scope : scopes )
    {
        for ( InstanceLonger ecs{ 0 }; ecs < AriaLikeSystemModelManager::ECSCount;
              ecs = ecs + InstanceLonger{ 1 } )
        {
            const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope, ecs );
            const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
            EXPECT_EQ( scope, cycler.Scope() );
            EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
            EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

            bool done = ( scope == scopes[0] ) &&
                ( ecs == ( AriaLikeSystemModelManager::ECSCount - 1 ) );
            EXPECT_EQ( !done, cycler.Next() );
        }
    }
}

TEST_F( TestCycler, TestElectricalControlSystemCyclerNoECS )
{
    ElectricalControlSystemCycler cycler;
    TwinHybridNoESSNoECSSystemModelManager modelManager;

    const auto expected = ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid };
    const auto expectedNotificationKey = NotificationSubCode::Invalid;

    EXPECT_EQ( ElectricalSystemScope::Unknown, cycler.Scope() );
    EXPECT_EQ( expected, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );

    EXPECT_EQ( ElectricalSystemScope::Unknown, cycler.Scope() );
    EXPECT_EQ( expected, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );
}

TEST_F( TestCycler, TestElectricalControlSystemCyclerNonHybrid )
{
    ElectricalControlSystemCycler cycler;
    TwinJetSystemModelManager modelManager;

    // No electrical systems in this model, so the cycler should
    // return ElectricalSystemSubCode::Invalid etc.

    const auto expected = ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid };
    const auto expectedNotificationKey = NotificationSubCode::Invalid;

    EXPECT_EQ( ElectricalSystemScope::Unknown, cycler.Scope() );
    EXPECT_EQ( expected, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );

    EXPECT_EQ( ElectricalSystemScope::Unknown, cycler.Scope() );
    EXPECT_EQ( expected, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );
}

TEST_F( TestCycler, TestBatteryStringGroupCycler )
{
    auto* ptemp = new TwinJetSystemModelManager();
    BatteryStringGroupCycler cycler;
    {
        // Call Next a few times with a non-hybrid model built, to test
        // that the cycler can handle this and doesn't end up "stuck"
        EXPECT_EQ( false, cycler.Next() );
        EXPECT_EQ( false, cycler.Next() );
    }
    delete ptemp;

    QuadElectricSystemModelManager modelManager;
    while( cycler.Next() ) {}

    ElectricalSystemScope scopes[]{ ElectricalSystemScope::Port, ElectricalSystemScope::Starboard };
    for ( const auto& scope : scopes )
    {
        for ( InstanceLonger stringGroup{ 0 }; stringGroup < QuadElectricSystemModelManager::StringGroupCount;
              stringGroup = stringGroup + InstanceLonger{ 1 } )
        {
            const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope, stringGroup );
            const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
            EXPECT_EQ( scope, cycler.Scope() );
            EXPECT_EQ( stringGroup, cycler.StringGroup() );
            EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
            EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

            bool done = ( stringGroup == ( QuadElectricSystemModelManager::StringGroupCount - 1 ) ) &&
                        ( scope == scopes[1] );
            EXPECT_EQ( !done, cycler.Next() );
        }
    }
    // Runt through again just to be sure!
    for ( const auto& scope : scopes )
    {
        for ( InstanceLonger stringGroup{ 0 }; stringGroup < QuadElectricSystemModelManager::StringGroupCount;
              stringGroup = stringGroup + InstanceLonger{ 1 } )
        {
            const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope, stringGroup );
            const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
            EXPECT_EQ( scope, cycler.Scope() );
            EXPECT_EQ( stringGroup, cycler.StringGroup() );
            EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
            EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

            bool done = ( stringGroup == ( QuadElectricSystemModelManager::StringGroupCount - 1 ) ) &&
                        ( scope == scopes[1] );
            EXPECT_EQ( !done, cycler.Next() );
        }
    }
}

TEST_F( TestCycler, TestBatteryStringGroupCyclerNoESS )
{
    auto* ptemp = new TwinJetSystemModelManager();
    BatteryStringGroupCycler cycler;
    {
        // Call Next a few times with a non-hybrid model built, to test
        // that the cycler can handle this and doesn't end up "stuck"
        EXPECT_EQ( false, cycler.Next() );
        EXPECT_EQ( false, cycler.Next() );
    }
    delete ptemp;

    // If no ESS is fitted, we still cycle over every scope, but return InstanceLonger::None for the String Group
    TwinHybridNoESSNoECSSystemModelManager  modelManager;
    while( cycler.Next() ) {}

    ElectricalSystemScope scopes[]{ ElectricalSystemScope::Port, ElectricalSystemScope::Starboard };
    for ( const auto& scope : scopes )
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope, InstanceLonger::None );
        const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( scope, cycler.Scope() );
        EXPECT_EQ( InstanceLonger::None, cycler.StringGroup() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

        bool done = ( scope == scopes[1] );
        EXPECT_EQ( !done, cycler.Next() );
    }
    // Runt through again just to be sure!
    for ( const auto& scope : scopes )
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope, InstanceLonger::None );
        const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( scope, cycler.Scope() );
        EXPECT_EQ( InstanceLonger::None, cycler.StringGroup() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

        bool done = ( scope == scopes[1] );
        EXPECT_EQ( !done, cycler.Next() );
    }
}

TEST_F( TestCycler, TestBatteryStringGroupCyclerNonHybrid )
{
    TwinJetSystemModelManager modelManager;
    BatteryStringGroupCycler cycler;

    // No electric propulsion-lines in this model, so the cycler should
    // return ElectricalSystemSubCode::Invalid etc.

    const auto expected = ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid };
    const auto expectedNotificationKey = NotificationSubCode::Invalid;

    EXPECT_EQ( ElectricalSystemScope::Unknown, cycler.Scope() );
    EXPECT_EQ( InstanceLonger::None, cycler.StringGroup() );
    EXPECT_EQ( expected, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );

    EXPECT_EQ( ElectricalSystemScope::Unknown, cycler.Scope() );
    EXPECT_EQ( InstanceLonger::None, cycler.StringGroup() );
    EXPECT_EQ( expected, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );
}

TEST_F( TestCycler, TestBatteryStringCycler )
{
    auto* ptemp = new TwinJetSystemModelManager();
    BatteryStringCycler cycler;
    {
        // Call Next a few times with a non-hybrid model built, to test
        // that the cycler can handle this and doesn't end up "stuck"
        EXPECT_EQ( false, cycler.Next() );
        EXPECT_EQ( false, cycler.Next() );
    }
    delete ptemp;

    QuadElectricSystemModelManager modelManager;
    while( cycler.Next() ) {}

    ElectricalSystemScope scopes[]{ ElectricalSystemScope::Port, ElectricalSystemScope::Starboard };
    for ( const auto& scope : scopes )
    {
        for ( InstanceLonger string{ 0 }; string < QuadElectricSystemModelManager::StringCount;
              string = string + InstanceLonger{ 1 } )
        {
            const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope, string );
            const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
            EXPECT_EQ( scope, cycler.Scope() );
            EXPECT_EQ( string, cycler.String() );
            EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
            EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

            bool done = ( string == ( QuadElectricSystemModelManager::StringCount - 1 ) ) &&
                        ( scope == scopes[1] );
            EXPECT_EQ( !done, cycler.Next() );
        }
    }
}

TEST_F( TestCycler, TestBatteryStringCyclerNoESS )
{
    auto* ptemp = new TwinJetSystemModelManager();
    BatteryStringCycler cycler;
    {
        // Call Next a few times with a non-hybrid model built, to test
        // that the cycler can handle this and doesn't end up "stuck"
        EXPECT_EQ( false, cycler.Next() );
        EXPECT_EQ( false, cycler.Next() );
    }
    delete ptemp;

    TwinHybridNoESSNoECSSystemModelManager modelManager;
    while( cycler.Next() ) {}

    // If no ESS is fitted, we still cycle over every scope, but return InstanceLonger::None for the String Group
    ElectricalSystemScope scopes[]{ ElectricalSystemScope::Port, ElectricalSystemScope::Starboard };
    for ( const auto& scope : scopes )
    {
        const auto expectedErrorSubCode = ElectricalSystemSubCode::CreateSubCode<cycler.SubCodeVariant>( scope, InstanceLonger::None );
        const auto expectedNotificationKey = NotificationSubCode::CreateKey( expectedErrorSubCode.Key(), false );
        EXPECT_EQ( scope, cycler.Scope() );
        EXPECT_EQ( InstanceLonger::None, cycler.String() );
        EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
        EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

        bool done = ( scope == scopes[1] );
        EXPECT_EQ( !done, cycler.Next() );
    }
}

TEST_F( TestCycler, TestBatteryStringCyclerNonHybrid )
{
    TwinJetSystemModelManager modelManager;

    // No electric propulsion-lines in this model, so the cycler should
    // return ElectricalSystemSubCode::Invalid etc.

    BatteryStringCycler cycler;
    const auto expectedErrorSubCode = ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid };
    const auto expectedNotificationKey = NotificationSubCode::Invalid;

    EXPECT_EQ( ElectricalSystemScope::Unknown, cycler.Scope() );
    EXPECT_EQ( InstanceLonger::None, cycler.String() );
    EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );

    EXPECT_EQ( ElectricalSystemScope::Unknown, cycler.Scope() );
    EXPECT_EQ( InstanceLonger::None, cycler.String() );
    EXPECT_EQ( expectedErrorSubCode, cycler.ErrorSubCode() );
    EXPECT_EQ( expectedNotificationKey, cycler.NotificationSubCode() );

    EXPECT_EQ( false, cycler.Next() );
}
