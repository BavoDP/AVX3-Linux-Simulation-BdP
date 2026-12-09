#include "Cyclers.h"
#include "ErrorData.h"
#include "ErrorSubCode.h"
#include "ElectricalSystemSubCode.h"
#include "SystemModelManager.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Convert.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Models;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Data;

using HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey;

ControlStationCycler::ControlStationCycler( bool errorMayBeControlStationIndependent ) :
    _ErrorMayBeControlStationIndependent( errorMayBeControlStationIndependent ),
    _globalControlStationIndex( errorMayBeControlStationIndependent ? GlobalControlStationIndexNone : 0 )
{}

GlobalControlStationIndex ControlStationCycler::ControlStationIndex() const
{
    return _globalControlStationIndex;
}

ErrorData ControlStationCycler::CreateErrorData( bool isPresent )
{
    const auto& systemModel = SystemModelManager::Instance().SystemModel();

    auto areaIndex = static_cast<AreaIndex>( AreaIndex::None );
    auto controlStationIndex = static_cast<HJTypes::ControlStationIndex>( ControlStationIndex::None );
    if ( _globalControlStationIndex == GlobalControlStationIndexNone )
    {
        _globalControlStationIndex = 0;
    }
    else
    {
        const auto& controlStation = systemModel.ControlStations().Item( _globalControlStationIndex );
        areaIndex = controlStation.AreaIndex();
        controlStationIndex = controlStation.Index();

        _globalControlStationIndex++;
    }
    ErrorSubCode subCode{ areaIndex, controlStationIndex };

    bool moreToDo = true;
    if ( _globalControlStationIndex >= systemModel.ControlStations().Count() )
    {
        moreToDo = false;
        _globalControlStationIndex = _ErrorMayBeControlStationIndependent ? GlobalControlStationIndexNone : 0;
    }
    return { isPresent, subCode.Key(), moreToDo };
}

PropulsionLineCycler::PropulsionLineCycler() :
    _propulsionLineIndex( 0 )
{}

PropulsionLineLocation PropulsionLineCycler::Location() const
{
    const auto& systemModel = SystemModelManager::Instance().SystemModel();
    const auto* ppropulsionLine = systemModel.PropulsionLines().ItemIfExists( _propulsionLineIndex );
    return ( ppropulsionLine != nullptr ) ? ppropulsionLine->BoundLocation()
        : PropulsionLineLocation::Unknown;
}

ErrorData PropulsionLineCycler::CreateErrorData( bool isPresent )
{
    const auto& systemModel = SystemModelManager::Instance().SystemModel();
    ErrorSubCode subCode{ Location() };
    bool moreToDo = true;
    if ( ++_propulsionLineIndex >= systemModel.PropulsionLines().Count() )
    {
        moreToDo = false;
        _propulsionLineIndex = 0;
    }
    return { isPresent, subCode.Key(), moreToDo };
}

DPICycler::DPICycler( PropulsionLineLocation location ) :
    _ppropulsionLine( SystemModelManager::Instance().SystemModel().FindPropulsionLine( location ) ),
    _priority( DirectPropulsionControlPriority::One )
{
}

DirectPropulsionControlPriority DPICycler::DPPriority() const
{
    if ( (_ppropulsionLine != nullptr) &&
        (_ppropulsionLine->DirectPropulsionController( _priority ) != nullptr) )
    {
        return _priority;
    }
    return DirectPropulsionControlPriority::None;
}

ErrorData DPICycler::CreateErrorData( bool isPresent )
{
    ErrorSubCode subCode{ _ppropulsionLine == nullptr ? PropulsionLineLocation::Unknown
                                                      : _ppropulsionLine->BoundLocation(),
                          DPPriority() };
    bool moreToDo = true;
    if ( _priority = (DirectPropulsionControlPriority)((uint_fast8_t)_priority + 1);
        // We could catch this with the final check being nullptr, but it's faster this way...
        (_priority == DirectPropulsionControlPriority::None) ||
        (_ppropulsionLine == nullptr) ||
        (_ppropulsionLine->DirectPropulsionController( _priority ) == nullptr) )
    {
        moreToDo = false;
        _priority = DirectPropulsionControlPriority::One;
    }
    return { isPresent, subCode.Value, moreToDo };
}

ElectricPropulsionLineCycler::ElectricPropulsionLineCycler() :
    _propulsionLineIndex( 0 )
{
    First();
}

PropulsionLineLocation ElectricPropulsionLineCycler::Location() const
{
    const auto* ppropulsionLine = PropulsionLine();
    return ( ppropulsionLine != nullptr ) ? ppropulsionLine->BoundLocation()
        : PropulsionLineLocation::Unknown;
}

const PropulsionLine* ElectricPropulsionLineCycler::PropulsionLine() const
{
    // Only return a Propulsion-Line if it actually has an Electric Machine Interface
    const auto& systemModel = SystemModelManager::Instance().SystemModel();
    if ( const auto* ppline = systemModel.PropulsionLines().ItemIfExists( _propulsionLineIndex );
         ppline != nullptr && ppline->ElectricMachineInterfaces().Count() > 0 )
    {
        return ppline;
    }
    return nullptr;
}

ElectricalSystemSubCode ElectricPropulsionLineCycler::ErrorSubCode() const
{
    if ( Location() == PropulsionLineLocation::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid, SubCodeVariant };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>( HJTypes::Convert::ToLocationBasedElectricalSystemScope( Location() ) );
}

NotificationSubCode::Key ElectricPropulsionLineCycler::NotificationSubCode() const
{
    if ( Location() == PropulsionLineLocation::Unknown )
    {
        return NotificationSubCode::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

NotificationSubCode::Key ElectricPropulsionLineCycler::PropulsionLineLocationBasedNotificationSubCode() const
{
    if ( Location() == PropulsionLineLocation::Unknown )
    {
        return NotificationSubCode::Invalid;
    }
    return NotificationSubCode::CreateKey( Location() );
}

bool ElectricPropulsionLineCycler::Next()
{
    const auto& systemModel = SystemModelManager::Instance().SystemModel();

    bool moreToDo = true;

    // Move to the next propulsion-line - but only if it actually has an Electric Machine Interface
    while( ++_propulsionLineIndex < systemModel.PropulsionLines().Count() &&
           !IsElectric( _propulsionLineIndex ) )
    { }

    if ( _propulsionLineIndex >= systemModel.PropulsionLines().Count() )
    {
        moreToDo = false;
        First();
    }
    return moreToDo;
}

bool ElectricPropulsionLineCycler::IsElectric( uint32_t index )
{
    return SystemModelManager::Instance().SystemModel().PropulsionLines().
           Item( index ).ElectricMachineInterfaces().Count();
}

void ElectricPropulsionLineCycler::First()
{
    const auto& plines = SystemModelManager::Instance().SystemModel().PropulsionLines();

    // Reset to the first Propulsion-Line that has an Electric Machine Interface
    for ( _propulsionLineIndex = 0;
          _propulsionLineIndex < plines.Count();
          _propulsionLineIndex++ )
    {
        bool found = IsElectric( _propulsionLineIndex );
        if ( found )
        {
            break;
        }
    }
}

PropulsionInverterCycler::PropulsionInverterCycler() :
    _inverterIndex( 0 )
{}

InstanceLonger PropulsionInverterCycler::Instance() const
{
    return _inverterIndex;
}

ElectricalSystemSubCode PropulsionInverterCycler::ErrorSubCode() const
{
    if ( Location() == PropulsionLineLocation::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid, SubCodeVariant };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>( HJTypes::Convert::ToLocationBasedElectricalSystemScope( Location() ),
                                                                   Instance() );
}

NotificationSubCode::Key PropulsionInverterCycler::NotificationSubCode() const
{
    const auto errorSubCode = ErrorSubCode().Key();
    if ( errorSubCode == ElectricalSystemSubCodeKey::Invalid )
    {
        return NotificationSubCode::Invalid;
    }

    return NotificationSubCode::CreateKey( errorSubCode, ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool PropulsionInverterCycler::Next()
{
    const auto* ppline = PropulsionLine();
    bool moreToDo = true;
    // ppline could be nullptr if the System Model changed under us.
    // We still need to call ElectricPropulsionLineCycler::Next in this circumstance
    // as we need to get into a position to work with the new System Model
    //
    const CountShorter inverterCount = ( ppline != nullptr ) ? ppline->ElectricMachineInterfaces().Item( 0 ).InverterCount() :
        CountShorter::Error;
    if ( ( !IsInRange( inverterCount ) ) || ( ++_inverterIndex >= inverterCount ) )
    {
        // Note - on some systems (e.g. AVX with Hybrid Interface aka XCP) we don't report faults per-Inverter,
        // but we do still report Inverter faults. In these cases we expect InverterCount to be Unknown,
        // and the sub-code should have the Instance set to None
        _inverterIndex = IsInRange( inverterCount ) ? HamJet::Data::Utilities::Zero<InstanceLonger> :
                                                      InstanceLonger::None;
        moreToDo = ElectricPropulsionLineCycler::Next();
    }
    return moreToDo;
}

ElectricalSystemInterfaceCycler::ElectricalSystemInterfaceCycler() :
    _interfaceIndex( 0 )
{}

HJTypes::ElectricalSystemInterfaceIdentifier ElectricalSystemInterfaceCycler::Identifier() const
{
    const auto& esInterfaces = SystemModelManager::Instance().SystemModel().ElectricalSystemInterfaces();
    if ( _interfaceIndex < esInterfaces.Count() )
    {
        return esInterfaces.Item( _interfaceIndex ).Identifier();
    }
    return HJTypes::ElectricalSystemInterfaceIdentifier{ HJTypes::ElectricalSystemScope::Unknown,
        HJTypes::SystemInstance::None };
}

const ElectricalSystemInterface* ElectricalSystemInterfaceCycler::ElectricalSystemInterface() const
{
    const auto& esInterfaces = SystemModelManager::Instance().SystemModel().ElectricalSystemInterfaces();
    if ( _interfaceIndex < esInterfaces.Count() )
    {
        return &( esInterfaces.Item( _interfaceIndex ) );
    }
    return nullptr;
}

ElectricalSystemSubCode ElectricalSystemInterfaceCycler::ErrorSubCode() const
{
    const auto position = Identifier();
    if ( position.Position == ElectricalSystemScope::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid, SubCodeVariant };
    }

    // The ESI Identifier has a HJTypes::SystemInstance, here we convert it to an HJTypes::InstanceLonger for the SubCode.
    // InstanceLonger is a larger width field, there's no possibility of information loss here.
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>(
        position.Position,
        Utilities::Convert::InstanceTo<HJTypes::InstanceLonger>( position.Instance ) );
}

NotificationSubCode::Key ElectricalSystemInterfaceCycler::NotificationSubCode() const
{
    const auto position = Identifier();
    if ( position.Position == ElectricalSystemScope::Unknown )
    {
        return NotificationSubCode::Key::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool ElectricalSystemInterfaceCycler::Next()
{
    bool moreToDo = true;
    if ( ++_interfaceIndex >= SystemModelManager::Instance().SystemModel().ElectricalSystemInterfaces().Count() )
    {
        _interfaceIndex = 0;
        moreToDo = false;
    }
    return moreToDo;
}


ElectricalSystemCycler::ElectricalSystemCycler() :
    _scopeIndex( 0 )
{}

HJTypes::ElectricalSystemScope ElectricalSystemCycler::Scope() const
{
    return ElectricalSystemLookup::ElectricalSystemScope( _scopeIndex );
}

ElectricalSystemSubCode ElectricalSystemCycler::ErrorSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid, SubCodeVariant };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>( Scope() );
}

NotificationSubCode::Key ElectricalSystemCycler::NotificationSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return NotificationSubCode::Key::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool ElectricalSystemCycler::Next()
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return false;
    }
    bool moreToDo = true;
    if ( ++_scopeIndex >= ElectricalSystemLookup::ElectricalSystemScopeCount() )
    {
        _scopeIndex = 0;
        moreToDo = false;
    }
    return moreToDo;
}

ElectricalControlSystemCycler::ElectricalControlSystemCycler() :
    _scopeIndex( 0 ),
    _instance( 0 )
{}

HJTypes::ElectricalSystemScope ElectricalControlSystemCycler::Scope() const
{
    const auto scope = ElectricalSystemLookup::ElectricalSystemScope( _scopeIndex );
    // Return Unknown unless the current _scope and _instance are valid
    if ( scope != ElectricalSystemScope::Unknown )
    {
        // All usage of ElectricalSystem here (and elsewhere in this file) is checking Properties, not Sources.
        // Properties are likely going to be the same across instances with the same Scope.
        // This code does not currently support heterogeneous Properties. This is protected by Node Record Content Checks.
        const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( scope );
        if ( ( pecs != nullptr ) &&
             ( _instance < pecs->ElectricalControlSystemCount() ) )
        {
            return scope;
        }
    }
    return HJTypes::ElectricalSystemScope::Unknown;
}

HJTypes::InstanceLonger ElectricalControlSystemCycler::Instance() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return HJTypes::InstanceLonger::None;
    }
    return static_cast<HJTypes::InstanceLonger>( _instance );
}

ElectricalSystemSubCode ElectricalControlSystemCycler::ErrorSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return ElectricalSystemSubCode{  ElectricalSystemSubCodeKey::Invalid, SubCodeVariant };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>( Scope(), Instance() );
}

NotificationSubCode::Key ElectricalControlSystemCycler::NotificationSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return NotificationSubCode::Key::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool ElectricalControlSystemCycler::Next()
{
    bool moreToDo = true;
    const uint32_t scopeCount = ElectricalSystemLookup::ElectricalSystemScopeCount();
    const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
    if ( ( pecs == nullptr ) ||
         ( ++_instance >= pecs->ElectricalControlSystemCount() ) )
    {
        _instance = 0;

        const auto hasElectricalControlSystem = []( HJTypes::ElectricalSystemScope scope ) -> bool
        {
            const auto* pelectricalSystem = ElectricalSystemLookup::FirstElectricalSystem( scope );
            return ( pelectricalSystem != nullptr ) &&
                ( pelectricalSystem->ElectricalControlSystemCount() != 0 );

        };
        // Move to the next Electrical System - but only if it actually has an ECS
        while ( ( ++_scopeIndex ) < scopeCount &&
                !hasElectricalControlSystem( Scope() ) )
        {
        }

        if ( _scopeIndex >= scopeCount )
        {
            moreToDo = false;
            First();
        }
    }
    return moreToDo;
}

void ElectricalControlSystemCycler::First()
{
    const uint32_t scopeCount = ElectricalSystemLookup::ElectricalSystemScopeCount();

    // Reset to the first Electrical System that has an ECS
    for ( _scopeIndex = 0; _scopeIndex < scopeCount; _scopeIndex++ )
    {
        if ( const auto* pelectricalSystem = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
             pelectricalSystem != nullptr && pelectricalSystem->ElectricalControlSystemCount() > 0 )
        {
            break;
        }
    }
}

AVX3::BatteryStringGroupCycler::BatteryStringGroupCycler() :
    _stringGroupIndex( 0 )
{
}

HJTypes::InstanceLonger BatteryStringGroupCycler::StringGroup() const
{
    const auto* pess = ElectricalSystemLookup::FirstEnergyStorageSystem( Scope() );
    if ( ( pess == nullptr ) ||
         ( pess->StringGroupCount() == 0 ) )
    {
        // We return None if this isn't a valid Scope (no Electrical Systems fitted)
        // or the EnergyStorageSystem isn't bound, or is bound with zero string group count.
        // In those cases, we can still report on battery string group related errors,
        // but we don't know which string group they relate to so we use "None"
        // to mean "Unknown".
        return HJTypes::InstanceLonger::None;
    }
    return HJTypes::InstanceLonger( _stringGroupIndex );
}

ElectricalSystemSubCode BatteryStringGroupCycler::ErrorSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid, SubCodeVariant };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>( Scope(), StringGroup() );
}

NotificationSubCode::Key BatteryStringGroupCycler::NotificationSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return NotificationSubCode::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool BatteryStringGroupCycler::Next()
{
    const auto* pess = ElectricalSystemLookup::FirstEnergyStorageSystem( Scope() );
    bool moreToDo = true;
    if ( ( pess == nullptr ) ||
         ( ++_stringGroupIndex >= pess->StringGroupCount() ) )
    {
        // If there's no ESS, we still cycle over each Electrical System once
        // with Instance=None. Some interfaces (e.g. XCP) don't provide string group level information,
        // but do still provide faults related to battery string groups
        _stringGroupIndex = 0;
        moreToDo = ElectricalSystemCycler::Next();
    }
    return moreToDo;
}

BatteryStackCycler::BatteryStackCycler() :
    _stackIndex( 0 )
{}

HJTypes::InstanceLonger BatteryStackCycler::Stack() const
{
    const auto* pess = ElectricalSystemLookup::FirstEnergyStorageSystem( Scope() );
    if ( ( pess == nullptr ) ||
         ( pess->StackCount() == 0 ) )
    {
        // We return None if this isn't a valid Scope (no Electrical Systems fitted)
        // or the EnergyStorageSystem isn't bound, or is bound with zero stack count.
        // In those cases, we may still be able to report on battery stack related errors,
        // but we don't know which stack they relate to so we use "None"
        // to mean "Unknown".
        return HJTypes::InstanceLonger::None;
    }
    return HJTypes::InstanceLonger( _stackIndex );
}

ElectricalSystemSubCode BatteryStackCycler::ErrorSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid, SubCodeVariant };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>( Scope(), Stack() );
}

NotificationSubCode::Key BatteryStackCycler::NotificationSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return NotificationSubCode::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool BatteryStackCycler::Next()
{
    const auto* pess = ElectricalSystemLookup::FirstEnergyStorageSystem( Scope() );
    bool moreToDo = true;
    if ( ( pess == nullptr ) ||
         ( ++_stackIndex >= pess->StackCount() ) )
    {
        // If there's no ESS, we still cycle over each Electrical System once
        // with Instance=None. Some interfaces (e.g. XCP, Corvus Gen1) don't provide stack level information,
        // but may still be able to provide faults related to battery stacks.
        _stackIndex = 0;
        moreToDo = ElectricalSystemCycler::Next();
    }
    return moreToDo;
}

BatteryStringCycler::BatteryStringCycler() :
    _stringIndex( 0 )
{
}

HJTypes::InstanceLonger BatteryStringCycler::String() const
{
    const auto* pess = ElectricalSystemLookup::FirstEnergyStorageSystem( Scope() );
    if ( ( pess == nullptr ) ||
         ( pess->StringCount() == 0 ) )
    {
        // We return None if this isn't a valid Scope (no Electrical Systems fitted)
        // or the EnergyStorageSystem isn't bound, or is bound with zero string count.
        // In those cases, we can still report on battery string related errors,
        // but we don't know which string they relate to so we use "None"
        // to mean "Unknown"
        return HJTypes::InstanceLonger::None;
    }
    return HJTypes::InstanceLonger( _stringIndex );
}

ElectricalSystemSubCode BatteryStringCycler::ErrorSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid, SubCodeVariant };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>( Scope(), String() );
}

NotificationSubCode::Key BatteryStringCycler::NotificationSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return NotificationSubCode::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool BatteryStringCycler::Next()
{
    const auto* pess = ElectricalSystemLookup::FirstEnergyStorageSystem( Scope() );
    bool moreToDo = true;
    if ( ( pess == nullptr ) ||
         ( ++_stringIndex >= pess->StringCount() ) )
    {
        // If there's no ESS, we still cycle over each Electrical System once
        // with Instance=None. Some interfaces (e.g. XCP) don't provide string level information,
        // but do still provide faults related to battery strings.
        _stringIndex = 0;
        moreToDo = ElectricalSystemCycler::Next();
    }
    return moreToDo;
}

GensetCycler::GensetCycler() :
    _gensetIndex( 0 )
{}

HJTypes::SystemInstance GensetCycler::Genset() const
{
    const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
    if ( ( pecs == nullptr ) ||
         ( pecs->GensetCount() == 0 ) )
    {
        // We return None if this isn't a valid Scope (no Electrical Systems fitted)
        // or the Electrical System isn't bound, or is bound with zero Genset Inverter count.
        return HJTypes::SystemInstance::None;
    }
    return HJTypes::SystemInstance( _gensetIndex );
}

ElectricalSystemSubCode GensetCycler::ErrorSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid, SubCodeVariant };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>(
        Scope(),
        // Even though Genset is actually a SystemInstance, we need to promote it to an InstanceLonger to fit the SubcodeVariant.
        // There is no ScopeAndSystemInstance variant.
        // This is fine though, as InstanceLonger is a superset we will never lose information.
        // It just means when comparing Genset and Genset Inverter SubCodes, the Genset will be an Instance in the former,
        // and a System Instance in the latter.
        Utilities::Convert::InstanceTo<HJTypes::InstanceLonger>( Genset() )
    );
}

NotificationSubCode::Key GensetCycler::NotificationSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return NotificationSubCode::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool GensetCycler::Next()
{
    const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
    bool moreToDo = true;
    if ( ( pecs == nullptr ) ||
         ( ++_gensetIndex >= pecs->GensetCount() ) )
    {
        _gensetIndex = 0;
        moreToDo = ElectricalSystemCycler::Next();
    }
    return moreToDo;
}

GensetInverterCycler::GensetInverterCycler() :
    _inverterIndex( 0 )
{}

HJTypes::SubSystemInstance GensetInverterCycler::Inverter() const
{
    const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
    if ( ( pecs == nullptr ) ||
         ( pecs->GensetInverterCount() == 0 ) )
    {
        // We return None if this isn't a valid Scope (no Electrical Systems fitted)
        // or the EnergyStorageSystem isn't bound, or is bound with no Gensets/Inverters.
        return HJTypes::SubSystemInstance::None;
    }
    return HJTypes::SubSystemInstance( _inverterIndex );
}

ElectricalSystemSubCode GensetInverterCycler::ErrorSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>( Scope(), Genset(), Inverter() );
}

NotificationSubCode::Key GensetInverterCycler::NotificationSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return NotificationSubCode::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool GensetInverterCycler::Next()
{
    const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
    bool moreToDo = true;
    if ( ( pecs == nullptr ) ||
         ( ++_inverterIndex >= pecs->GensetInverterCount() ) )
    {
        _inverterIndex = 0;
        moreToDo = GensetCycler::Next();
    }
    return moreToDo;
}
/////////////////////////////
HouseLoadCycler::HouseLoadCycler() :
    _houseLoadIndex( 0 )
{}

HJTypes::SystemInstance HouseLoadCycler::HouseLoad() const
{
    const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
    if ( ( pecs == nullptr ) ||
         ( pecs->HouseLoadCount() == 0 ) )
    {
        // We return None if this isn't a valid Scope (no Electrical Systems fitted)
        // or the Electrical System isn't bound, or is bound with zero House Load count.
        return HJTypes::SystemInstance::None;
    }
    return HJTypes::SystemInstance( _houseLoadIndex );
}

ElectricalSystemSubCode HouseLoadCycler::ErrorSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid, SubCodeVariant };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>(
        Scope(),
        // Even though House Load is actually a SystemInstance, we need to promote it to an InstanceLonger to fit the SubcodeVariant.
        // There is no ScopeAndSystemInstance variant.
        // This is fine though, as InstanceLonger is a superset we will never lose information.
        // It just means when comparing House Load and House Load Inverter SubCodes, the House Load will be an Instance in the former,
        // and a System Instance in the latter.
        Utilities::Convert::InstanceTo<HJTypes::InstanceLonger>( HouseLoad() )
    );
}

NotificationSubCode::Key HouseLoadCycler::NotificationSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return NotificationSubCode::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool HouseLoadCycler::Next()
{
    const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
    bool moreToDo = true;
    if ( ( pecs == nullptr ) ||
         ( ++_houseLoadIndex >= pecs->HouseLoadCount() ) )
    {
        _houseLoadIndex = 0;
        moreToDo = ElectricalSystemCycler::Next();
    }
    return moreToDo;
}

HouseLoadInverterCycler::HouseLoadInverterCycler() :
    _inverterIndex( 0 )
{}

HJTypes::SubSystemInstance HouseLoadInverterCycler::Inverter() const
{
    const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
    if ( ( pecs == nullptr ) ||
         ( pecs->HouseLoadInverterCount() == 0 ) )
    {
        // We return None if this isn't a valid Scope (no Electrical Systems fitted)
        // or is bound with no House Load/Inverters.
        return HJTypes::SubSystemInstance::None;
    }
    return HJTypes::SubSystemInstance( _inverterIndex );
}

ElectricalSystemSubCode HouseLoadInverterCycler::ErrorSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>( Scope(), HouseLoad(), Inverter() );

}

NotificationSubCode::Key HouseLoadInverterCycler::NotificationSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return NotificationSubCode::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool HouseLoadInverterCycler::Next()
{
    const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
    bool moreToDo = true;
    if ( ( pecs == nullptr ) ||
         ( ++_inverterIndex >= pecs->HouseLoadInverterCount() ) )
    {
        _inverterIndex = 0;
        moreToDo = HouseLoadCycler::Next();
    }
    return moreToDo;
}

ShoreChargingInletCycler::ShoreChargingInletCycler() :
    _inletIndex( 0 )
{}

HJTypes::InstanceLonger ShoreChargingInletCycler::Inlet() const
{
    const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
    if ( ( pecs == nullptr ) ||
         ( pecs->ShoreChargingInletCount() == 0 ) )
    {
        // We return None if this isn't a valid Scope (no Electrical Systems fitted)
        // or the Electrical System isn't bound, or is bound with zero Shore Charging Inlet count.
        return HJTypes::InstanceLonger::None;
    }
    return HJTypes::InstanceLonger( _inletIndex );
}

ElectricalSystemSubCode ShoreChargingInletCycler::ErrorSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return ElectricalSystemSubCode{ ElectricalSystemSubCodeKey::Invalid, SubCodeVariant };
    }
    return ElectricalSystemSubCode::CreateSubCode<SubCodeVariant>( Scope(), Inlet() );
}

NotificationSubCode::Key ShoreChargingInletCycler::NotificationSubCode() const
{
    if ( Scope() == ElectricalSystemScope::Unknown )
    {
        return NotificationSubCode::Invalid;
    }
    return NotificationSubCode::CreateKey( ErrorSubCode().Key(), ElectricalSystemSubCode::IsSystemAndSubSystemBased<SubCodeVariant> );
}

bool ShoreChargingInletCycler::Next()
{
    const auto* pecs = ElectricalSystemLookup::FirstElectricalSystem( Scope() );
    bool moreToDo = true;
    if ( ( pecs == nullptr ) ||
         ( ++_inletIndex >= pecs->ShoreChargingInletCount() ) )
    {
        _inletIndex = 0;
        moreToDo = ElectricalSystemCycler::Next();
    }
    return moreToDo;
}
