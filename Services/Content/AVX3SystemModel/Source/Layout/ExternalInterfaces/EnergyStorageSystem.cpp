/// An Energy Storage System in the System Model - owned by an Electrical System
/// or by a Remote Controller (to provide vessel-scope combined Energy Storage System status)
///

#include "AVX3SystemModel/Layout/ExternalInterfaces/EnergyStorageSystem.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystem.h"
#include "AVX3SystemModel/Physical/Units/ElectricalSystemInterfaceUnit.h"
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::Models::System;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Types;

namespace
{
    EnergyStorageSystem* FindSourceOwner( Node* psourceNode, HJTypes::ElectricalSystemScope scope )
    {
        EnergyStorageSystem* psourceOwner = nullptr;

        if ( ElectricalSystemInterface* pelectricalSystemInterface = psourceNode->BaseUnit().ElectricalSystemInterface();
             pelectricalSystemInterface != nullptr )
        {
            auto* pelectricalSystem = pelectricalSystemInterface->FindElectricalSystem( scope );
            psourceOwner = ( pelectricalSystem != nullptr ) ? pelectricalSystem->EnergyStorageSystem() : nullptr;
        }
        else if ( RemoteController* premoteController = psourceNode->BaseUnit().RemoteController();
                  premoteController != nullptr )
        {
            auto* paggregated = premoteController->AggregatedElectricalSystem();
            psourceOwner = ( paggregated != nullptr ) ? paggregated->EnergyStorageSystem() : nullptr;
        }
        // else the sender doesn't have the appropriate system function bound

        return psourceOwner;
    }
}

EnergyStorageSystem::EnergyStorageSystem() :
    _essStatusGroupData(),
    _pessStatusSources( nullptr )
{}

void EnergyStorageSystem::Tick()
{
    // Tick Battery Status sources
    if ( _pessStatusSources != nullptr )
    {
        SourceEvents eventFlags;
        _pessStatusSources->StateOfCharge.Tick( eventFlags );
        _pessStatusSources->DischargePower.Tick( eventFlags );
        _pessStatusSources->BatteryStatus.Tick( eventFlags );
        _pessStatusSources->TimeRemainingAtCurrentDischargePower.Tick( eventFlags );
        _pessStatusSources->TimeToFullCharge.Tick( eventFlags );
        _pessStatusSources->ChargeLevel.Tick( eventFlags );
        _pessStatusSources->HasFault.Tick( eventFlags );
        // Always Tick the GroupedSourceData LAST!
        _essStatusGroupData.Tick();
        PullUpdatedTriggerIfRelevant<EnergyStorageSystem>( EnergyStorageSystemStatusUpdated, *this, eventFlags );
    }
}

bool EnergyStorageSystem::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;

    if ( keepHosting && _pessStatusSources != nullptr )
    {
        keepHosting = ( visitor.Visit( _pessStatusSources->StateOfCharge ) ) &&
                      ( visitor.Visit( _pessStatusSources->DischargePower ) ) &&
                      ( visitor.Visit( _pessStatusSources->BatteryStatus ) ) &&
                      ( visitor.Visit( _pessStatusSources->TimeRemainingAtCurrentDischargePower ) ) &&
                      ( visitor.Visit( _pessStatusSources->TimeToFullCharge ) ) &&
                      ( visitor.Visit( _pessStatusSources->ChargeLevel ) ) &&
                      ( visitor.Visit( _pessStatusSources->HasFault ) );
    }

    return keepHosting;
}

void EnergyStorageSystem::Update( const AVX3Protocol::EnergyStorageSystemStatus& message,
                                  Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
{
    if ( psourceNode == nullptr )
    {
        return;
    }

    EnergyStorageSystem* psourceOwner = FindSourceOwner( psourceNode, message.Scope );

    if ( psourceOwner != nullptr )
    {
        // Update Sources (using the message Network Reference as Source 'Identifier')
        SourceEvents status;

        if ( psourceOwner->_pessStatusSources != nullptr )
        {
            psourceOwner->_pessStatusSources->StateOfCharge.Update( message.StateOfCharge, sourceNetwork, status );
            psourceOwner->_pessStatusSources->DischargePower.Update( message.DischargePower, sourceNetwork, status );
            psourceOwner->_pessStatusSources->BatteryStatus.Update( message.Status, sourceNetwork, status );
            psourceOwner->_pessStatusSources->TimeRemainingAtCurrentDischargePower.Update( message.TimeRemainingAtCurrentDischargePower, sourceNetwork, status );
            psourceOwner->_pessStatusSources->TimeToFullCharge.Update( message.TimeToFullCharge, sourceNetwork, status );
            psourceOwner->_pessStatusSources->ChargeLevel.Update( message.ChargeLevel, sourceNetwork, status );
            psourceOwner->_pessStatusSources->HasFault.Update( message.HasFault, sourceNetwork, status );
        }

        // Notify users of potential changes, ONLY if this Node is the Leader
        PullUpdatedTriggerIfRelevant<EnergyStorageSystem>( EnergyStorageSystemStatusUpdated, *psourceOwner, status, pullTrigger );
    }
}

HJTypes::ElectricalSystemScope EnergyStorageSystem::Scope() const
{
    return ( _pparent != nullptr ) ? _pparent->Scope() : HJTypes::ElectricalSystemScope::Unknown;
}

uint8_t EnergyStorageSystem::StringCountInGroup( uint8_t stringGroupIndex ) const
{
    if ( stringGroupIndex >= _stringGroupCount )
    {
        // Out of Range:
        _DEBUG_ASSERT_( false );
        return 0;
    }
    else if ( stringGroupIndex == ( _stringGroupCount - 1 ) )
    {
        // The last one, this one could also be nominal but could be the odd one out too.
        // Calculate the remaining strings: the total number of strings, minus the number of strings in all previous groups.
        return _totalStringCount - ( _nominalStringCountPerGroup * stringGroupIndex );
    }
    else
    {
        // All except the last are assumed to have the nominal amount
        return _nominalStringCountPerGroup;
    }
}

uint8_t EnergyStorageSystem::StringGroupContaining( uint8_t stringIndex ) const
{
    _DEBUG_ASSERT_( stringIndex < _totalStringCount );
    // Integer division almost perfectly gives us what we want here.
    // If there are 2 strings nominal per group, then 0 and 1 => 0, 1 and 2 => 1, ...
    // If the last string group has the nominal number of strings or fewer, then that will work too.
    // If it has more, we need to do a Min so that we don't create imaginary StringGroups: any stringIndex
    // that would "fall off the end" is assigned to the last string group.
    return HamJet::RTE::Math::Min<uint8_t>( stringIndex / _nominalStringCountPerGroup, _stringGroupCount - 1 );
}

const Source<HamJet::Types::HJTypes::PercentageShorter>& EnergyStorageSystem::StateOfCharge() const
{
    _TRACE_ASSERT_( _pessStatusSources != nullptr );
    return _pessStatusSources->StateOfCharge;
}

const Source<HamJet::Types::HJTypes::PowerUltraHighBipolar>& EnergyStorageSystem::DischargePower() const
{
    _TRACE_ASSERT_( _pessStatusSources != nullptr );
    return _pessStatusSources->DischargePower;
}

const Source<HamJet::Types::HJTypes::EnergyStorageSystemStatus>& EnergyStorageSystem::BatteryStatus() const
{
    _TRACE_ASSERT_( _pessStatusSources != nullptr );
    return _pessStatusSources->BatteryStatus;
}

const Source<HJTypes::TimeIntervalSuperHighShortish>& EnergyStorageSystem::TimeRemainingAtCurrentDischargePower() const
{
    _TRACE_ASSERT_( _pessStatusSources != nullptr );
    return _pessStatusSources->TimeRemainingAtCurrentDischargePower;
}

const Source<HJTypes::TimeIntervalSuperHighShortisher>& EnergyStorageSystem::TimeToFullCharge() const
{
    _TRACE_ASSERT_( _pessStatusSources != nullptr );
    return _pessStatusSources->TimeToFullCharge;
}

const Source<HJTypes::BatteryChargeLevel>& EnergyStorageSystem::ChargeLevel() const
{
    _TRACE_ASSERT_( _pessStatusSources != nullptr );
    return _pessStatusSources->ChargeLevel;
}

const Source<bool>& EnergyStorageSystem::HasFault() const
{
    _TRACE_ASSERT_( _pessStatusSources != nullptr );
    return _pessStatusSources->HasFault;
}

void EnergyStorageSystem::AddEnergyStorageSystemStatusSources( HamJet::RTE::Memory::Heap& sourceHeap )
{
    _pessStatusSources = new(sourceHeap) EnergyStorageSystemStatusSources( _essStatusGroupData );
}

EnergyStorageSystem::EnergyStorageSystemStatusSources::EnergyStorageSystemStatusSources( AVX3PotentialSourceData& groupedSourceData )  :
    StateOfCharge( AVX3Types::DiagnosticCode::BatterySOC, groupedSourceData ),
    DischargePower( AVX3Types::DiagnosticCode::BatteryDischargePower, groupedSourceData ),
    BatteryStatus( AVX3Types::DiagnosticCode::BatteryStatus, groupedSourceData ),
    TimeRemainingAtCurrentDischargePower( AVX3Types::DiagnosticCode::TimeRemainingAtCurrentDischargePower, groupedSourceData ),
    TimeToFullCharge( AVX3Types::DiagnosticCode::TimeToFullCharge, groupedSourceData ),
    ChargeLevel( AVX3Types::DiagnosticCode::ChargeLevel, groupedSourceData ),
    HasFault( AVX3Types::DiagnosticCode::EnergyStorageSystemHasFault, groupedSourceData )
{
}
