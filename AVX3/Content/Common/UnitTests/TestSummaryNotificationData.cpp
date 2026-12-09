/// Test SummaryNotificationData
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "SummaryNotificationData.h"
#include "SystemModelManager.h"
#include "ElectricalSystemSubCode.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;

using HamJet::Models::SystemModels::AVX3::NotificationSubCode;

class MockSystemModelManager : public SystemModelManager
{
public:
    MockSystemModelManager() : _unitHeap( _unitMemory, _RequiredSizeOfUnitHeap ) {}

private:
    // Inherited via SystemModelManager
    virtual HamJet::Models::SystemModels::AVX3::UnitHeap& UnitHeap() override
    {
        return _unitHeap;
    }
    virtual void UpdateSystemModel() override
    {
    }
    virtual bool FailedToAcquire() const override
    {
        return false;
    }
    virtual void ClearModel() override
    {
    }

    // Unit heap
    // This is purely to keep the compiler happy... the choice of unit is arbitrary
    HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
        HamJet::Models::SystemModels::AVX3::PropulsionControlUnit> _unitHeap;
    static const uint32_t _RequiredSizeOfUnitHeap =
        HamJet::Models::SystemModels::AVX3::UnitHeap::PCUHeapSize;
    uint8_t _unitMemory[_RequiredSizeOfUnitHeap];
};

class TestSummaryNotificationData : public testing::Test
{
private:
    MockSystemModelManager _manager;
};

HJ_CONTAINS_DEATH( TestSummaryNotificationData );

TEST_F( TestSummaryNotificationData, TestNoReplacement )
{
    const char* pstring = "Warning: L";
    SummaryNotificationData propulsionLineData( NotificationID::TooManyNotifications, NotificationData::NotificationLevel::Alarm, pstring );

    NotificationSubCode subCode;
    subCode.Location = PropulsionLineLocation::PortOuter;
    propulsionLineData.ProcessSubcode( subCode );
    EXPECT_STREQ( pstring, propulsionLineData.Summary() );
}

TEST_F( TestSummaryNotificationData, TestReplacePropulsionLineToken )
{
    const char* pstring = "Warning: [J]";
    SummaryNotificationData data( NotificationID::TooManyNotifications, NotificationData::NotificationLevel::Alarm, pstring );

    {
        NotificationSubCode subCode;
        subCode.Location = PropulsionLineLocation::PortOuter;
        data.ProcessSubcode( subCode );
        EXPECT_STREQ( "Warning: Port Out", data.Summary() );
    }
    {
        NotificationSubCode subCode;
        subCode.Location = PropulsionLineLocation::StarboardInner;
        data.ProcessSubcode( subCode );
        EXPECT_STREQ( "Warning: Stbd In", data.Summary() );
    }
    {
        NotificationSubCode subCode;
        subCode.Location = PropulsionLineLocation::Unknown;
        data.ProcessSubcode( subCode );
        EXPECT_STREQ( "Warning: Unknown", data.Summary() );
    }
}

TEST_F( TestSummaryNotificationData, TestReplaceElectricalSystemScope )
{
    const char* pstring = "Warning: [E]";
    SummaryNotificationData data( NotificationID::TooManyNotifications, NotificationData::NotificationLevel::Alarm, pstring );

    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Vessel ).Key();
        data.ProcessSubcode( subCode );
        EXPECT_STREQ( "Warning: Vessel", data.Summary() );
    }
    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Port ).Key();
        data.ProcessSubcode( subCode );
        EXPECT_STREQ( "Warning: Port", data.Summary() );
    }
    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Unknown ).Key();
        data.ProcessSubcode( subCode );
        EXPECT_STREQ( "Warning: Unknown", data.Summary() );
    }
}


TEST_F( TestSummaryNotificationData, TestReplaceOptionalElectricalSystemScope )
{
    const char* pstring = "Warning{: [E]}";
    SummaryNotificationData data( NotificationID::TooManyNotifications, NotificationData::NotificationLevel::Alarm, pstring );

    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Port ).Key();
        data.ProcessSubcode( subCode );
        EXPECT_STREQ( "Warning: Port", data.Summary() );
    }
    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Vessel ).Key();
        data.ProcessSubcode( subCode );
        // Vessel is designated as a scope that doesn't require the qualification string
        EXPECT_STREQ( "Warning", data.Summary() );
    }
    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Unknown ).Key();
        data.ProcessSubcode( subCode );
        // Unknown is invalid so also doesn't require the qualifation string
        EXPECT_STREQ( "Warning", data.Summary() );
    }
}

TEST_F( TestSummaryNotificationData, TestReplaceOptionalElectricalSystemScopeMidString )
{
    const char* pstring = "Warning {[E] }fault";
    SummaryNotificationData data( NotificationID::TooManyNotifications, NotificationData::NotificationLevel::Alarm, pstring );

    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Port ).Key();
        data.ProcessSubcode( subCode );
        EXPECT_STREQ( "Warning Port fault", data.Summary() );
    }
    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Vessel ).Key();
        data.ProcessSubcode( subCode );
        // Vessel is designated as a scope that doesn't require the qualification string
        EXPECT_STREQ( "Warning fault", data.Summary() );
    }
    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Unknown ).Key();
        data.ProcessSubcode( subCode );
        // Unknown is invalid so also doesn't require the qualification string
        EXPECT_STREQ( "Warning fault", data.Summary() );
    }
}

TEST_F( TestSummaryNotificationData, TestReplaceOptionalElectricalSystemScopeFollowedByToken )
{
    const char* pstring = "Warning{: [E]} [I]";
    SummaryNotificationData data( NotificationID::TooManyNotifications, NotificationData::NotificationLevel::Alarm, pstring );

    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Port, InstanceLonger::None ).Key();
        data.ProcessSubcode( subCode );
        EXPECT_STREQ( "Warning: Port ?", data.Summary() );
    }
    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Vessel, InstanceLonger{ 0 } ).Key();
        data.ProcessSubcode( subCode );
        // Vessel is designated as a scope that doesn't require the qualification string
        // [I] is converted to 1-based indexing for user presentation.
        EXPECT_STREQ( "Warning 1", data.Summary() );
    }
    {
        NotificationSubCode subCode;
        subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Unknown, InstanceLonger::None ).Key();
        data.ProcessSubcode( subCode );
        // Unknown is invalid so also doesn't require the qualification string
        EXPECT_STREQ( "Warning ?", data.Summary() );
    }
}

HJ_DEATH_TEST_F( TestSummaryNotificationData, TestUnterminatedToken )
{
    const char* pstring = "Warning: [E is broken";
    SummaryNotificationData data( NotificationID::TooManyNotifications, NotificationData::NotificationLevel::Alarm, pstring );

    NotificationSubCode subCode;
    subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Vessel ).Key();
    // Expect it to just give up at the unterminated token
    auto processAndGetSummary = [&data, subCode]() -> const char* { data.ProcessSubcode( subCode ); return data.Summary(); };
    EXPECT_HJ_DEBUG_ASSERTS_OR_STREQ( "Warning: Vessel", processAndGetSummary() );
}


HJ_DEATH_TEST_F( TestSummaryNotificationData, TestUnterminatedOptional )
{
    const char* pstring = "Warning{ [E] is broken";
    SummaryNotificationData data( NotificationID::TooManyNotifications, NotificationData::NotificationLevel::Alarm, pstring );

    NotificationSubCode subCode;
    subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Vessel ).Key();
    auto processAndGetSummary = [&data, subCode]() -> const char* { data.ProcessSubcode( subCode ); return data.Summary(); };
    EXPECT_HJ_DEBUG_ASSERTS_OR_STREQ( "Warning", processAndGetSummary() );
}

HJ_DEATH_TEST_F( TestSummaryNotificationData, TestUnterminatedOptionalCondition )
{
    const char* pstring = "Warning{ [E] is broken";
    SummaryNotificationData data( NotificationID::TooManyNotifications, NotificationData::NotificationLevel::Alarm, pstring );

    NotificationSubCode subCode;
    subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Vessel ).Key();
    auto processAndGetSummary = [&data, subCode]() -> const char* { data.ProcessSubcode( subCode ); return data.Summary(); };
    EXPECT_HJ_DEBUG_ASSERTS_OR_STREQ( "Warning", processAndGetSummary() );
}

HJ_DEATH_TEST_F( TestSummaryNotificationData, TestEmptyOptionalCondition )
{
    const char* pstring = "Warning {nothing }is broken";
    SummaryNotificationData data( NotificationID::TooManyNotifications, NotificationData::NotificationLevel::Alarm, pstring );

    NotificationSubCode subCode;
    subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Vessel ).Key();
    auto processAndGetSummary = [&data, subCode]() -> const char* { data.ProcessSubcode( subCode ); return data.Summary(); };
    EXPECT_HJ_DEBUG_ASSERTS_OR_STREQ( "Warning nothing is broken", processAndGetSummary() );
}

HJ_DEATH_TEST_F( TestSummaryNotificationData, TestEmptyOptionalConditionWithFollowingToken )
{
    const char* pstring = "Warning {nothing }is broken [E]";
    SummaryNotificationData data( NotificationID::TooManyNotifications, NotificationData::NotificationLevel::Alarm, pstring );

    NotificationSubCode subCode;
    subCode.ElectricalSystemSubCode = ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>( ElectricalSystemScope::Vessel ).Key();
    auto processAndGetSummary = [&data, subCode]() -> const char* { data.ProcessSubcode( subCode ); return data.Summary(); };
    EXPECT_HJ_DEBUG_ASSERTS_OR_STREQ( "Warning nothing is broken Vessel", processAndGetSummary() );
}
