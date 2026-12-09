
#include "DanfossECSModel/EnergyStorageSystem.h"
#include "DanfossECSModel/DanfossECSModel.h"
#include "HJTypes/Utilities.h"

using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;
using HamJet::Types::DanfossECSTypes::Power;
using HamJet::Types::DanfossECSTypes::ECSFaultFlagID;

namespace
{
    const bool CheckBatteryStringGroupIsOnline( const BatteryStringGroup& bsg )
    {
        // PENDING: Checking the DC-DC Converter is online as well as the BatteryStringGroup is probably
        //          unnecessary, but this matches the original implementation added way back in
        //          http://hamctl-reviewboard/reviews/r/3942/, which did both, but with no justification as to why.
        return bsg.OperationalStatus() == OperationalStatus::Online &&
               bsg.DCDCConverter().OperationalStatus() == OperationalStatus::Online;
    }

    const auto BatteryStringGroupIsOnline = []( const auto& iter )
    {
        return CheckBatteryStringGroupIsOnline( iter.Item() );
    };

    const auto BatteryStringGroupIsOnlineOrNotConnectable = []( const auto& iter )
    {
        const auto& bsg = iter.Item();
        return CheckBatteryStringGroupIsOnline( bsg ) || !bsg.CanBeConnected();
    };
}

bool EnergyStorageSystem::Host( IVisitor<IModelItem&>& visitor )
{
    // No sources to check!
    bool keepHosting = true;

    for ( auto& iter : _batteryStringGroups )
    {
        keepHosting = keepHosting && iter.Item().Host( visitor );
    }
    return keepHosting;
}

bool EnergyStorageSystem::Host( IVisitor<IndexedSystemFunction&>& visitor )
{
    bool keepHosting = visitor.Visit( *this );

    for ( auto& iter : _batteryStringGroups )
    {
        keepHosting = keepHosting && iter.Item().Host( visitor );
    }
    return keepHosting;
}

void EnergyStorageSystem::SetParentSystem( DanfossECSModel& parentSystem )
{
    _pparentSystem = &( parentSystem );
    parentSystem.SetEnergyStorageSystem( *this );
}

const BatteryStringGroup* EnergyStorageSystem::FindBatteryStringGroup( uint8_t groupIndex ) const
{
    return _batteryStringGroups.ItemIfExists( groupIndex );
}

bool EnergyStorageSystem::AnyBatteryStringGroupIsFaultFree() const
{
    const auto& batteryStringGroups = BatteryStringGroups();
    return std::any_of( batteryStringGroups.begin(), batteryStringGroups.end(),
                        []( const auto& iter )
                        {
                            return !iter.Item().HasFault();
                        } );
}

bool EnergyStorageSystem::AnyBatteryStringGroupIsOnline() const
{
    const auto& batteryStringGroups = BatteryStringGroups();
    return std::any_of( batteryStringGroups.begin(), batteryStringGroups.end(),
                        BatteryStringGroupIsOnline );
}

bool EnergyStorageSystem::AllBatteryStringGroupsAreOnline() const
{
    const auto& batteryStringGroups = BatteryStringGroups();
    return std::all_of( batteryStringGroups.begin(), batteryStringGroups.end(),
                        BatteryStringGroupIsOnline );
}

bool EnergyStorageSystem::AllConnectableBatteryStringGroupsAreOnline() const
{
    const auto& batteryStringGroups = BatteryStringGroups();
    return std::all_of( batteryStringGroups.begin(), batteryStringGroups.end(),
                        BatteryStringGroupIsOnlineOrNotConnectable );
}

OperationalStatus EnergyStorageSystem::OperationalStatus() const
{
    auto status = OperationalStatus::Invalid;
    for ( const auto& bsg : _batteryStringGroups )
    {
        Utilities::AggregateStatusAnyOnline( bsg.Item().OperationalStatus(), status );
    }
    return status;
}

bool EnergyStorageSystem::HasFault() const
{
    // Check String Groups
    if ( std::any_of( _batteryStringGroups.begin(), _batteryStringGroups.end(), []( const auto& iter )
         {
             return iter.Item().HasFault() || iter.Item().FilterHasFault();
         } ) )
    {
        return true;
    }

    // Check parent for ECS-wide ESS Faults:
    if ( _pparentSystem != nullptr )
    {
        static_assert( SystemConstraints::MaximumEditronControlSystems == 1 );
        const auto* pecs = _pparentSystem->EditronControlSystems().ItemIfExists( 0 );
        if ( ( pecs != nullptr ) &&
             pecs->ECSFaultWord().Contains( ECSFaultFlagID::BatterySpaceGasDetected ) )
        {
            return true;
        }
    }

    // No local registers to check
    return false;
}

bool EnergyStorageSystem::IsInLocal() const
{
    // No ESS local control for Danfoss
    return false;
}

