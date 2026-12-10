#include "AVX3Types/Types.h"

#include "XCPElectricalSystemModel.h"

#include "SystemModelBase/FindSourceVisitor.h"

using namespace HamJet::Models::System;
using namespace AVX3::XCPElectricalSystemModel;
using namespace HamJet::Protocols;
using namespace HamJet::Types;

void ElectricalSystemModel::Clear()
{
    // Clear all Top-Level Lists and Pointers
    _electricPropulsionLineMap.SetAll( nullptr );
    _electricPropulsionLines.Clear();
    _penergyStorageSystem = nullptr;
    _pelectricalSystemController = nullptr;
    _scope = HJTypes::ElectricalSystemScope::Unknown;

    // Doesn't have to do ANYTHING else - everything is constructed from NEW every time.
}

void ElectricalSystemModel::Tick()
{
    TickAll( _electricPropulsionLines );
    if ( _pelectricalSystemController != nullptr )
    {
        _pelectricalSystemController->Tick();
    }
    if ( _penergyStorageSystem != nullptr )
    {
        _penergyStorageSystem->Tick();
    }
}

bool ElectricalSystemModel::Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;

    HostInAll( _electricPropulsionLines, visitor, keepHosting );
    HostIn( _penergyStorageSystem, visitor, keepHosting );
    HostIn( _pelectricalSystemController, visitor, keepHosting );

    return keepHosting;
}

ElectricPropulsionLine* ElectricalSystemModel::FindElectricPropulsionLine( uint32_t index )
{
    return _electricPropulsionLines.ItemIfExists( index );
}

const ElectricPropulsionLine* ElectricalSystemModel::FindElectricPropulsionLine( uint32_t index ) const
{
    return _electricPropulsionLines.ItemIfExists( index );
}

const ElectricPropulsionLine* ElectricalSystemModel::FindElectricPropulsionLine( HJTypes::PropulsionLineLocation location ) const
{
    if ( !IsValid( location ) )
    {
        return nullptr;
    }
    return _electricPropulsionLineMap[location];
}

ElectricPropulsionLine* ElectricalSystemModel::FindElectricPropulsionLine( HJTypes::PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return nullptr;
    }
    return _electricPropulsionLineMap[location];
}

void ElectricalSystemModel::AddElectricPropulsionLine( ElectricPropulsionLine& pline )
{
    if ( !IsValid( pline.Location() ) )
    {
        return;
    }
    _electricPropulsionLineMap[pline.Location()] = &pline;
    _electricPropulsionLines.Add( pline );
}

ElectricPropulsionLine::ElectricPropulsionLine( HJTypes::PropulsionLineLocation location ) :
    _location{ location },
    _faults{},
    _electricMachineModeFeedback{ static_cast<HJTypes::DiagnosticCode>( AVX3Types::DiagnosticCode::XCPElectricMachineModeFeedback ) },
    _electricMachineRPMFeedback{ static_cast<HJTypes::DiagnosticCode>( AVX3Types::DiagnosticCode::XCPElectricMachineRPMFeedback ) },
    _ptiModeActive{ static_cast<HJTypes::DiagnosticCode>( AVX3Types::DiagnosticCode::XCPElectricMachinePTIModeIsActive ) },
    _ptoModeActive{ static_cast<HJTypes::DiagnosticCode>( AVX3Types::DiagnosticCode::XCPElectricMachinePTOModeIsActive  ) },
    _gearboxInterlock{ static_cast<HJTypes::DiagnosticCode>( AVX3Types::DiagnosticCode::XCPElectricMachineGearboxInterlock ) },
    _electricModeAvailable{ static_cast<HJTypes::DiagnosticCode>( AVX3Types::DiagnosticCode::XCPElectricMachinePTIModeIsAvailable ) },
    _generationModeAvailable{ static_cast<HJTypes::DiagnosticCode>( AVX3Types::DiagnosticCode::XCPElectricMachinePTOModeIsAvailable ) },
    _pparent{ nullptr }
{}

void ElectricPropulsionLine::SetParent( ElectricalSystemModel& parent )
{
    _pparent = &( parent);
    parent.AddElectricPropulsionLine( *this );
}

void ElectricPropulsionLine::UpdateElectricMachineSources( const XCProtocol::ElectricMachineFeedback& message, bool pullTrigger )
{
    {
        SourceEvents eventFlags;
        _electricMachineModeFeedback.Update( message.OperatingMode, eventFlags );
        _electricMachineRPMFeedback.Update( message.RPM, eventFlags );
        PullUpdatedTriggerIfRelevant<ElectricPropulsionLine>( ElectricMachineFeedbackUpdated, *this, eventFlags );
    }

    {
        SourceEvents eventFlags;
        // Note that if the Electric Machine Gearbox Interlock feature is not fitted,
        // this source will be disabled and will silently refuse the update - which
        // is exactly what we want!
        _gearboxInterlock.Update( message.GearboxInterlock, eventFlags );
        _electricModeAvailable.Update( message.ElectricModeAvailable, eventFlags );
        _generationModeAvailable.Update( message.GenerationModeAvailable, eventFlags );
        PullUpdatedTriggerIfRelevant<ElectricPropulsionLine>( ElectricPropulsionModeAvailabilityUpdated, *this, eventFlags );
    }
}

void ElectricPropulsionLine::UpdateElectricMachineSources( const XCProtocol::ElectricMachineFeedbackFlagBased& message, bool pullTrigger )
{
    {
        SourceEvents eventFlags;
        _ptiModeActive.Update( message.PTIModeActive, eventFlags );
        _ptoModeActive.Update( message.PTOModeActive, eventFlags );
        _electricMachineRPMFeedback.Update( message.RPM, eventFlags );
        PullUpdatedTriggerIfRelevant<ElectricPropulsionLine>( ElectricMachineFeedbackUpdated, *this, eventFlags );
    }

    {
        SourceEvents eventFlags;
        _electricModeAvailable.Update( message.PTIModeAvailable, eventFlags );
        _generationModeAvailable.Update( message.PTOModeAvailable, eventFlags );
        PullUpdatedTriggerIfRelevant<ElectricPropulsionLine>( ElectricPropulsionModeAvailabilityUpdated, *this, eventFlags );
    }
}

void ElectricPropulsionLine::UpdateElectricPropulsionFaultSources( const XCProtocol::ElectricPropulsionFaults& message, bool pullTrigger )
{
    {
        SourceEvents eventFlags;
        _faults.Update( ElectricPropulsionFaultFlags{ message.Faults }, eventFlags );
        PullUpdatedTriggerIfRelevant<ElectricPropulsionLine>( ElectricPropulsionFaultsUpdated, *this, eventFlags );
    }
}

void ElectricPropulsionLine::Tick()
{
    {
        SourceEvents eventFlags;
         _faults.Tick( eventFlags );
        PullUpdatedTriggerIfRelevant<ElectricPropulsionLine>( ElectricPropulsionFaultsUpdated, *this, eventFlags );
    }

    {
        SourceEvents eventFlags;
        _electricMachineModeFeedback.Tick( eventFlags );
        _electricMachineRPMFeedback.Tick( eventFlags );

        _ptiModeActive.Tick( eventFlags );
        _ptoModeActive.Tick( eventFlags );
        PullUpdatedTriggerIfRelevant<ElectricPropulsionLine>( ElectricMachineFeedbackUpdated, *this, eventFlags );
    }

    {
        SourceEvents eventFlags;
        _gearboxInterlock.Tick( eventFlags );
        _electricModeAvailable.Tick( eventFlags );
        _generationModeAvailable.Tick( eventFlags );
        PullUpdatedTriggerIfRelevant<ElectricPropulsionLine>( ElectricPropulsionModeAvailabilityUpdated, *this, eventFlags );
    }
}

bool ElectricPropulsionLine::Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;

    keepHosting = keepHosting && visitor.Visit( _faults );

    keepHosting = keepHosting && visitor.Visit( _electricMachineModeFeedback );
    keepHosting = keepHosting && visitor.Visit( _electricMachineRPMFeedback );

    keepHosting = keepHosting && visitor.Visit( _ptiModeActive );
    keepHosting = keepHosting && visitor.Visit( _ptoModeActive );

    keepHosting = keepHosting && visitor.Visit( _gearboxInterlock );
    keepHosting = keepHosting && visitor.Visit( _electricModeAvailable );
    keepHosting = keepHosting && visitor.Visit( _generationModeAvailable );

    return keepHosting;
}

void ElectricalSystemController::Tick()
{
    {
        SourceEvents eventFlags;
        _faults.Tick( eventFlags );
        PullUpdatedTriggerIfRelevant<ElectricalSystemController>( ElectricalSystemFaultsUpdated, *this, eventFlags );
    }
}

bool ElectricalSystemController::Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;

    keepHosting = keepHosting && visitor.Visit( _faults );

    return keepHosting;
}

void ElectricalSystemController::SetParent( ElectricalSystemModel& parent )
{
    parent.SetElectricalSystemController( *this );
    _pparent = &parent;
}
void ElectricalSystemController::UpdateElectricalSystemFaultSources( const XCProtocol::ElectricalSystemFaults& message, bool pullTrigger )
{
    {
        SourceEvents eventFlags;
        _faults.Update( ElectricalSystemFaultFlags{ message.Faults }, eventFlags );
        PullUpdatedTriggerIfRelevant<ElectricalSystemController>( ElectricalSystemFaultsUpdated, *this, eventFlags );
    }
}

EnergyStorageSystem::EnergyStorageSystem() :
    _soc{ static_cast<HJTypes::DiagnosticCode>( AVX3Types::DiagnosticCode::XCPEnergyStorageSystemStateOfCharge ) },
    _dischargePower{ static_cast<HJTypes::DiagnosticCode>( AVX3Types::DiagnosticCode::XCPEnergyStorageSystemDischargePower ) },
    _status{ static_cast<HJTypes::DiagnosticCode>( AVX3Types::DiagnosticCode::XCPEnergyStorageSystemStatus ) },
    _pparent{ nullptr }
{}

void EnergyStorageSystem::Tick()
{
    {
        SourceEvents eventFlags;
        _soc.Tick( eventFlags );
        _dischargePower.Tick( eventFlags );
        _status.Tick( eventFlags );
        PullUpdatedTriggerIfRelevant<EnergyStorageSystem>( EnergyStorageSystemStatusUpdated, *this, eventFlags );
    }
}

bool EnergyStorageSystem::Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;

    keepHosting = keepHosting && visitor.Visit( _soc );
    keepHosting = keepHosting && visitor.Visit( _dischargePower );
    keepHosting = keepHosting && visitor.Visit( _status );

    return keepHosting;
}

void EnergyStorageSystem::SetParent( ElectricalSystemModel& parent )
{
    parent.SetEnergyStorageSystem( *this );
    _pparent = &parent;
}

void EnergyStorageSystem::UpdateEnergyStorageSystemStatusSources( const XCProtocol::EnergyStorageSystemStatus& message, bool pullTrigger )
{
    {
        SourceEvents eventFlags;
        _soc.Update( message.StateOfCharge, eventFlags );
        _dischargePower.Update( message.DischargePower, eventFlags );
        _status.Update( message.Status, eventFlags );

        PullUpdatedTriggerIfRelevant<EnergyStorageSystem>( EnergyStorageSystemStatusUpdated, *this, eventFlags );
    }
}
