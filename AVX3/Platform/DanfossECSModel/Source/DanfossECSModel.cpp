#include "DanfossECSModel/DanfossECSModel.h"
#include "SystemModelBase/FindSourceOwnerVisitor.h"
#include "SystemModelBase/FindSourceVisitor.h"
#include "HJTypes/Convert.h"

using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::Types;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Data::Utilities;


DanfossECSModel::DanfossECSModel() :
    _penergyStorageSystem { nullptr },
    _scope { HJTypes::ElectricalSystemScope::Unknown }
{
}

void DanfossECSModel::Clear()
{
    // Clear all Top-Level Lists and Pointers
    _electricPropulsionLineMap.SetAll( nullptr );
    _electricPropulsionLines.Clear();
    _editronControlSystems.Clear();
    _acHouseLoads.Clear();

    _penergyStorageSystem = nullptr;

    // Doesn't have to do ANYTHING else - everything is constructed from NEW every time.
}

bool DanfossECSModel::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;

    HostInAll( _electricPropulsionLines, visitor, keepHosting );
    HostInAll( _editronControlSystems, visitor, keepHosting );
    HostInAll( _acHouseLoads, visitor, keepHosting );

    HostIn( _penergyStorageSystem, visitor, keepHosting );
    HostIn( _pgenset, visitor, keepHosting );
    HostIn( _pdcLink, visitor, keepHosting );
    HostIn( _psystemControl, visitor, keepHosting );

    return keepHosting;
}

bool DanfossECSModel::Host( IVisitor<IndexedSystemFunction&>& visitor )
{
    bool keepHosting = true;

    IndexedSystemFunction::HostInAll( _electricPropulsionLines, visitor, keepHosting );
    IndexedSystemFunction::HostInAll( _editronControlSystems, visitor, keepHosting );
    IndexedSystemFunction::HostInAll( _acHouseLoads, visitor, keepHosting );

    IndexedSystemFunction::HostIn( _penergyStorageSystem, visitor, keepHosting );
    IndexedSystemFunction::HostIn( _pgenset, visitor, keepHosting );
    IndexedSystemFunction::HostIn( _pdcLink, visitor, keepHosting );
    IndexedSystemFunction::HostIn( _psystemControl, visitor, keepHosting );

    return keepHosting;
}

const ElectricPropulsionLine* DanfossECSModel::FindElectricPropulsionLine( uint32_t index ) const
{
    return _electricPropulsionLines.ItemIfExists( index );
}

ElectricPropulsionLine* DanfossECSModel::FindElectricPropulsionLine( uint32_t index )
{
    return _electricPropulsionLines.ItemIfExists( index );
}

const ElectricPropulsionLine* DanfossECSModel::FindElectricPropulsionLine( HJTypes::PropulsionLineLocation location ) const
{
    return IsValid( location ) ? _electricPropulsionLineMap[location] : nullptr;
}

ElectricPropulsionLine* DanfossECSModel::FindElectricPropulsionLine( HJTypes::PropulsionLineLocation location )
{
    return IsValid( location ) ? _electricPropulsionLineMap[location] : nullptr;
}

ElectricMachine* DanfossECSModel::FindElectricMachine( uint32_t electricPropulsionLineIndex, uint32_t index )
{
    return const_cast<ElectricMachine*>( const_cast<const DanfossECSModel*>( this )->FindElectricMachine( electricPropulsionLineIndex, index ) );
}

const ElectricMachine* DanfossECSModel::FindElectricMachine( uint32_t electricPropulsionLineIndex, uint32_t index ) const
{
    // PENDING IPA - "index" is currently unused, but in the future there may be more than one machine
    // per p-line
    (void)index;
    auto* pelectricPropulsionLine = _electricPropulsionLines.ItemIfExists( electricPropulsionLineIndex );
    if ( pelectricPropulsionLine != nullptr )
    {
        return &pelectricPropulsionLine->ElectricMachine();
    }
    return nullptr;
}

EditronControlSystem* DanfossECSModel::FindEditronControlSystem( uint32_t index )
{
    return _editronControlSystems.ItemIfExists( index );
}

const EditronControlSystem* DanfossECSModel::FindEditronControlSystem( uint32_t index ) const
{
    return _editronControlSystems.ItemIfExists( index );
}

const ACHouseLoad* DanfossECSModel::FindACHouseLoad( uint32_t index ) const
{
    return _acHouseLoads.ItemIfExists( index );
}

const BatteryStringGroup* DanfossECSModel::FindBatteryStringGroup( uint32_t index ) const
{
    return ( _penergyStorageSystem != nullptr ) ? _penergyStorageSystem->BatteryStringGroups().ItemIfExists( index ) :
                                                  nullptr;
}

Inverter* DanfossECSModel::FindInverter( HJTypes::ElectricalSystemFunction ownerFunction, uint32_t ownerIndex, uint32_t index )
{
    return const_cast<Inverter*>( const_cast<const DanfossECSModel*>( this )->FindInverter( ownerFunction, ownerIndex, index ) );
}

const Inverter* DanfossECSModel::FindInverter( HJTypes::ElectricalSystemFunction ownerFunction, uint32_t ownerIndex, uint32_t index ) const
{
    const Inverter* pinverter = nullptr;
    switch ( ownerFunction )
    {
        case HJTypes::ElectricalSystemFunction::ElectricPropulsionLine:
        {
            auto* ppline = FindElectricPropulsionLine( ownerIndex );
            if ( ppline != nullptr )
            {
                pinverter = ppline->Inverters().ItemIfExists( index );
            }
            break;
        }
        case HJTypes::ElectricalSystemFunction::ACHouseLoad:
        {
            auto* pacHouseLoad = FindACHouseLoad( ownerIndex );
            if ( pacHouseLoad != nullptr )
            {
                pinverter = pacHouseLoad->Inverters().ItemIfExists( index );
            }
            break;
        }
        case HJTypes::ElectricalSystemFunction::Genset:
        {
            if ( _pgenset != nullptr )
            {
                pinverter = _pgenset->Inverters().ItemIfExists( index );
            }
            break;
        }
        case HJTypes::ElectricalSystemFunction::DCHouseLoad:
        case HJTypes::ElectricalSystemFunction::BatteryStringGroup:
        default:
        {
            break;
        }
    }
    return pinverter;
}

DCDCConverter* DanfossECSModel::FindDCDCConverter( HJTypes::ElectricalSystemFunction ownerFunction, uint32_t ownerIndex, uint32_t index )
{
    return const_cast<DCDCConverter*>( const_cast<const DanfossECSModel*>( this )->FindDCDCConverter( ownerFunction, ownerIndex, index ) );
}

const DCDCConverter* DanfossECSModel::FindDCDCConverter( HJTypes::ElectricalSystemFunction ownerFunction, uint32_t ownerIndex, uint32_t index ) const
{
    // PENDING IPA - "index" is currently unused, but in the future there may
    // be more than one DC-DC converter per owner
    (void)index;
    const DCDCConverter* pconverter = nullptr;
    switch ( ownerFunction )
    {
        {
        case HJTypes::ElectricalSystemFunction::BatteryStringGroup:
            if ( _penergyStorageSystem != nullptr )
            {
                auto* batteryStringGroup = _penergyStorageSystem->BatteryStringGroups().ItemIfExists( ownerIndex );
                if ( batteryStringGroup != nullptr )
                {
                    pconverter = &batteryStringGroup->DCDCConverter();
                }
            }
            break;
        }
        // Don't currently support DC House Loads
        case HJTypes::ElectricalSystemFunction::DCHouseLoad:
        case HJTypes::ElectricalSystemFunction::ACHouseLoad:
        case HJTypes::ElectricalSystemFunction::ElectricPropulsionLine:
        default:
        {
            break;
        }
    }
    return pconverter;
}

const IModelItem* DanfossECSModel::FindModelItem( HJTypes::ExternalElectricalSystemFunctionIndex ownerIndex,
                                                  HJTypes::DiagnosticCode diagnosticCode )
{
    FindSourceOwnerVisitor findSystemFunction { ownerIndex };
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

void DanfossECSModel::AddElectricPropulsionLine( ElectricPropulsionLine& pline )
{
    if ( !IsValid( pline.Location() ) )
    {
        return;
    }
    _electricPropulsionLineMap[pline.Location()] = &pline;
    _electricPropulsionLines.Add( pline );
}
