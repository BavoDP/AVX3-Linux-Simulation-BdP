/// We may have more than one Electrical System Interface to the same Electrical System, when there are redundant ESIUs.
/// The resulting System Model is one where there are multiple Electrical System and Energy Storage System Model Items,
/// corresponding to the same underlying Electrical System. These are identified by having the same Electrical System Scope.
/// Interrogating the System Model properly in these cases cannot rely on accessing only a single Model Item, instead
/// all Model Items of the same Scope must be considered. It is up to the application exactly how the multiple redundant Models
/// are treated, but the common theme is that this treatment requires some kind of iteration.
/// This Electrical System Lookup provides iterators and other related information to support these cases.
///
/// This Lookup is a read-only view into the System Model, and will reflect how that System Model is built.
/// Some Node Apps will build a System Model that contains all Electrical System Interfaces on the Vessel,
/// while others will only contain the single, local Electrical System Interface. Take care when using this in Common code.
///
/// This Lookup NEVER contains the Aggregated Electrical System, which is bound to a Remote Controller.
/// All Electrical and Energy Storage Systems here are bound to Electrical System Interfaces only.
///

#include "AVX3SystemModel/ElectricalSystemLookup.h"

#include <algorithm>
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types;

namespace
{
    // This converts the Vector into a kind of Set:
    template<typename T, uint32_t N>
    void AddIfUnique( FixedSizeVector<T, N>& items, const T& item )
    {
        if ( std::none_of( items.begin(), items.end(), [item]( const T& x ) { return x == item; } ) )
        {
            items.Add( item );
        }
    }
}

ElectricalSystemLookup::ElectricalSystemLookup()
{
    _electricPropulsionLines.SetAll( HJTypes::ElectricalSystemScope::None );
}

void ElectricalSystemLookup::InitIfExists( const SystemModel::ElectricalSystemInterfaceVector& interfaces )
{
    if ( !Exists() )
    {
        // This Node App has not created an instance of this Lookup.
        // This is fine.
        return;
    }
    auto& instance = Instance();

    // Always clear before re-adding. This is cheap insurance.
    // We can't use ClearIfExists though as we don't want to clear the _electricPropulsionLines.
    instance._electricalSystems.Clear();
    instance._energyStorageSystems.Clear();

    for ( const auto& interface : interfaces )
    {
        for ( const auto& system : interface.Item().ElectricalSystems() )
        {
            const auto& es = system.Item();
            const auto scope = es.Scope();

            AddIfUnique( instance._electricalSystemScopes, scope );
            instance._electricalSystems.Insert( { scope, &es } );

            if ( const auto* pess = es.EnergyStorageSystem();
                 pess != nullptr )
            {
                // Could use pess->Scope() here, but that just loops back to the same parent anyway
                instance._energyStorageSystems.Insert( { scope, pess } );
            }
        }
    }
}

void ElectricalSystemLookup::AddElectricPropulsionLineIfExists( HJTypes::PropulsionLineLocation location, HJTypes::ElectricalSystemScope scope )
{
    if ( !Exists() )
    {
        // This Node App has not created an instance of this Lookup.
        // This is fine.
        return;
    }
    auto& instance = Instance();
    if ( instance._electricPropulsionLines[location] != HJTypes::ElectricalSystemScope::None )
    {
        _DEBUG_ASSERT_( instance._electricPropulsionLines[location] == scope );
    }
    else
    {
        instance._electricPropulsionLines[location] = scope;
    }
}

void ElectricalSystemLookup::ClearIfExists()
{
    if ( !Exists() )
    {
        // This Node App has not created an instance of this Lookup.
        // This is fine.
        return;
    }
    auto& instance = Instance();
    instance._electricalSystems.Clear();
    instance._energyStorageSystems.Clear();
    instance._electricPropulsionLines.SetAll( HJTypes::ElectricalSystemScope::None );
}

/// All accessors follow the same pattern:
/// Check for existence and DEBUG_ASSERT and return the default result if not,
/// otherwise access the instance (as const) and return the required data from the relevant private member:

uint32_t ElectricalSystemLookup::ElectricalSystemScopeCount()
{
    if ( !Exists() )
    {
        _DEBUG_ASSERT_( false );
        return 0;
    }
    const auto& instance = Instance();
    return instance._electricalSystemScopes.Count();
}

Span<const HJTypes::ElectricalSystemScope*> ElectricalSystemLookup::ElectricalSystemScopes()
{
    if ( !Exists() )
    {
        _DEBUG_ASSERT_( false );
        return {};
    }
    const auto& instance = Instance();
    return instance._electricalSystemScopes;
}

HJTypes::ElectricalSystemScope ElectricalSystemLookup::ElectricalSystemScope( uint32_t index )
{
    if ( !Exists() )
    {
        _DEBUG_ASSERT_( false );
        return HJTypes::ElectricalSystemScope::Unknown;
    }
    const auto& instance = Instance();
    const auto* pitem = instance._electricalSystemScopes.ItemIfExists( index );
    return ( pitem != nullptr ) ? *pitem : HJTypes::ElectricalSystemScope::Unknown;
}

bool ElectricalSystemLookup::EnergyStorageSystemIsFitted()
{
    if ( !Exists() )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    const auto& instance = Instance();
    return !instance._energyStorageSystems.IsEmpty();
}

bool ElectricalSystemLookup::ShoreChargingIsFitted()
{
    if ( !Exists() )
    {
        _DEBUG_ASSERT_( false );
        return {};
    }
    const auto& instance = Instance();
    return std::any_of( instance._electricalSystems.begin(), instance._electricalSystems.end(),
                        []( const ElectricalSystemLookup::ElectricalSystemMap::value_type& electricalSystem )
                        {
                            return electricalSystem.Item2->ShoreChargingInletCount() > 0;
                        } );
}

Span<ElectricalSystemLookup::ElectricalSystemMap::const_iterator> ElectricalSystemLookup::ElectricalSystems( HJTypes::ElectricalSystemScope scope )
{
    if ( !Exists() )
    {
        _DEBUG_ASSERT_( false );
        return {};
    }
    const auto& instance = Instance();
    return instance._electricalSystems.EqualRange( scope );
}

Span<ElectricalSystemLookup::EnergyStorageSystemMap::const_iterator> ElectricalSystemLookup::EnergyStorageSystems( HJTypes::ElectricalSystemScope scope )
{
    if ( !Exists() )
    {
        _DEBUG_ASSERT_( false );
        return {};
    }
    const auto& instance = Instance();
    return instance._energyStorageSystems.EqualRange( scope );
}

HJTypes::ElectricalSystemScope ElectricalSystemLookup::ElectricalSystemScopeFor( HJTypes::PropulsionLineLocation electricPropulsionLine )
{
    if ( !Exists() || !IsValid( electricPropulsionLine ) )
    {
        _DEBUG_ASSERT_( false );
        return HJTypes::ElectricalSystemScope::None;
    }
    const auto& instance = Instance();
    return instance._electricPropulsionLines[electricPropulsionLine];
}

const ElectricalSystem* ElectricalSystemLookup::FirstElectricalSystem( HJTypes::ElectricalSystemScope scope )
{
    const auto electricalSystems = ElectricalSystemLookup::ElectricalSystems( scope );
    return electricalSystems.IsEmpty() ? nullptr : electricalSystems.begin()->Item2;
}

const EnergyStorageSystem* ElectricalSystemLookup::FirstEnergyStorageSystem( HJTypes::ElectricalSystemScope scope )
{
    const auto energyStorageSystems = ElectricalSystemLookup::EnergyStorageSystems( scope );
    return energyStorageSystems.IsEmpty() ? nullptr : energyStorageSystems.begin()->Item2;
}
