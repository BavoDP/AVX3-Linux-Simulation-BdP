#include "CorvusESSModel/CorvusESSModel.h"
#include "SystemModelBase/FindSourceOwnerVisitor.h"
#include "SystemModelBase/FindSourceVisitor.h"
#include "HJTypes/Utilities.h"

using namespace HamJet::Models::System::CorvusESS;
using namespace HamJet::Models::System;
using namespace HamJet::Types;
using namespace HamJet::RTE::Patterns;

CorvusESSModel::CorvusESSModel() :
    _scope{  HJTypes::ElectricalSystemScope::Unknown }
{
}

void CorvusESSModel::Clear()
{
    // Clear all Top-Level Lists and Pointers
    _scope = HJTypes::ElectricalSystemScope::Unknown;
    _batteryStringGroups.Clear();
    _allBatteryStrings.Clear();
    _batterystacks.Clear();
    // Doesn't have to do ANYTHING else - everything is constructed from NEW every time.
}

bool CorvusESSModel::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;

    for ( auto iter = _batteryStringGroups.begin(); iter != _batteryStringGroups.end() && keepHosting; ++iter )
    {
        auto& bsc = iter.Item().BatterySystemController();
        HostIn( &bsc, visitor, keepHosting );
    }

    HostInAll( _allBatteryStrings, visitor, keepHosting );
    HostInAll( _batterystacks, visitor, keepHosting );
    return keepHosting;
}

bool CorvusESSModel::Host( IVisitor<IndexedSystemFunction&>& visitor )
{
    bool keepHosting = true;

    for ( auto iter = _batteryStringGroups.begin(); iter != _batteryStringGroups.end() && keepHosting; ++iter )
    {
        auto& bsc = iter.Item().BatterySystemController();
        IndexedSystemFunction::HostIn( &bsc, visitor, keepHosting );
    }

    IndexedSystemFunction::HostInAll( _allBatteryStrings, visitor, keepHosting );
    IndexedSystemFunction::HostInAll( _batterystacks, visitor, keepHosting );
    return keepHosting;
}

const IModelItem* CorvusESSModel::FindModelItem( HJTypes::ExternalElectricalSystemFunctionIndex ownerIndex,
                                                 HJTypes::DiagnosticCode diagnosticCode )
{
    FindSourceOwnerVisitor findSystemFunction{ ownerIndex };
    Host( findSystemFunction );

    if ( auto* psystemFunction = findSystemFunction.SystemFunction();
         findSystemFunction.Found() && psystemFunction != nullptr )
    {
        FindSourceVisitor findSource{ diagnosticCode };
        psystemFunction->Host( findSource );
        if ( findSource.Found() )
        {
            // Got it!
            return findSource.Source();
        }
    }
    return nullptr;
}

const BatteryStringGroup* CorvusESSModel::FindBatteryStringGroup( uint8_t groupIndex ) const
{
    return _batteryStringGroups.ItemIfExists( groupIndex );
}

BatteryStringGroup* CorvusESSModel::FindBatteryStringGroup( uint8_t groupIndex )
{
    return _batteryStringGroups.ItemIfExists( groupIndex );
}

const BatteryString* CorvusESSModel::FindBatteryStringInGroup( uint8_t groupIndex, uint8_t stringIndex ) const
{
    const auto* pstringGroup = FindBatteryStringGroup( groupIndex );
    if ( pstringGroup != nullptr )
    {
        return pstringGroup->BatteryStrings().ItemIfExists( stringIndex );
    }

    return nullptr;
}

const BatteryStack* CorvusESSModel::FindBatteryStack( uint8_t stackIndex ) const
{
    return _batterystacks.ItemIfExists( stackIndex );
}

void CorvusESSModel::AddBatteryStringGroup( BatteryStringGroup& batteryStringGroup )
{
    _batteryStringGroups.Add( batteryStringGroup );
}

void CorvusESSModel::AddBatteryString( BatteryStringGroup& batteryStringGroup, BatteryString& batteryString )
{
    batteryStringGroup.AddBatteryString( batteryString );
    _allBatteryStrings.Add( batteryString );
}

void CorvusESSModel::AddBatteryStack( BatteryStack& batteryStack )
{
    _batterystacks.Add( batteryStack );
}

HJTypes::OperationalStatus CorvusESSModel::OperationalStatus() const
{
    // PENDING: Could use std::accumulate here, but needs to be
    // checked for embedded suitability and ratified by HLDM
    HJTypes::OperationalStatus aggregateStatus = HJTypes::OperationalStatus::Invalid;
    for( const auto& batteryStringGroup : _batteryStringGroups )
    {
        HJTypes::Utilities::AggregateStatusAnyOnline( batteryStringGroup.Item().OperationalStatus(), aggregateStatus );
    }
    return aggregateStatus;
}

bool CorvusESSModel::HasFault() const
{
    const auto hasFault = [] ( const auto& iter )
    {
        return iter.Item().HasFault();
    };

    return std::any_of( _batteryStringGroups.begin(), _batteryStringGroups.end(), hasFault ) ||
           std::any_of( _batterystacks.begin(), _batterystacks.end(), hasFault );
}
