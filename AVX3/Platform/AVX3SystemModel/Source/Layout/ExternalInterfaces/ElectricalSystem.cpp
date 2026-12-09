#include "AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystem.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystemInterface.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/EnergyStorageSystem.h"
#include "AVX3SystemModel/Layout/RemoteController.h"

using namespace HamJet::Models::System;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Protocols;

namespace
{
    ElectricalSystem* FindSourceOwner( Node* psourceNode, HJTypes::ElectricalSystemScope scope )
    {
        ElectricalSystem* psourceOwner = nullptr;

        if ( ElectricalSystemInterface* pelectricalSystemInterface = psourceNode->BaseUnit().ElectricalSystemInterface();
             pelectricalSystemInterface != nullptr )
        {
            psourceOwner = pelectricalSystemInterface->FindElectricalSystem( scope );
        }
        else if ( RemoteController* premoteController = psourceNode->BaseUnit().RemoteController();
                  premoteController != nullptr )
        {
            psourceOwner = premoteController->AggregatedElectricalSystem();
        }
        // else the sender doesn't have the appropriate system function bound

        return psourceOwner;
    }
}

ElectricalSystem::ElectricalSystemStatusSources::ElectricalSystemStatusSources( AVX3PotentialSourceData& groupedSourceData ) :

    ShoreChargingInletStatusFlags( AVX3Types::DiagnosticCode::InletStatusFlags, groupedSourceData ),
    ShoreChargingState( AVX3Types::DiagnosticCode::ShoreChargingState, groupedSourceData ),
    ShoreChargingChargePower( AVX3Types::DiagnosticCode::ShoreChargingChargePower, groupedSourceData ),
    DCLinkStatus( AVX3Types::DiagnosticCode::DCLinkStatus, groupedSourceData ),
    SwitchboardAvailability( AVX3Types::DiagnosticCode::SwitchboardAvailability, groupedSourceData ),
    GensetAvailability( AVX3Types::DiagnosticCode::GensetAvailability, groupedSourceData ),
    StartStopStatus( AVX3Types::DiagnosticCode::ElectricalSystemStartStopStatus, groupedSourceData ),
    PowerMode( AVX3Types::DiagnosticCode::ElectricalSystemPowerMode, groupedSourceData ),
    GensetWarmUpStatus( AVX3Types::DiagnosticCode::GensetWarmUpStatus, groupedSourceData )
{}

ElectricalSystem::ElectricalSystem( ElectricalSystemScope scope ) :
    _scope{ scope },
    _electricalSystemStatusGroupData(),
    _pelectricalSystemStatusSources( nullptr ),
    _pshoreChargingPlugLockCountSources( nullptr ),
    _pparentElectricalSystemInterface( nullptr ),
    _pparentRemoteController( nullptr ),
    _pess( nullptr )
{
}

void ElectricalSystem::Tick()
{
    if ( _pess != nullptr )
    {
        _pess->Tick();
    }
    if ( _pelectricalSystemStatusSources != nullptr )
    {
        SourceEvents eventFlags;
        _pelectricalSystemStatusSources->ShoreChargingInletStatusFlags.Tick( eventFlags );
        _pelectricalSystemStatusSources->ShoreChargingState.Tick( eventFlags );
        _pelectricalSystemStatusSources->ShoreChargingChargePower.Tick( eventFlags );
        _pelectricalSystemStatusSources->DCLinkStatus.Tick( eventFlags );
        _pelectricalSystemStatusSources->SwitchboardAvailability.Tick( eventFlags );
        _pelectricalSystemStatusSources->GensetAvailability.Tick( eventFlags );
        _pelectricalSystemStatusSources->StartStopStatus.Tick( eventFlags );
        _pelectricalSystemStatusSources->PowerMode.Tick( eventFlags );
        _pelectricalSystemStatusSources->GensetWarmUpStatus.Tick( eventFlags );

        // Always Tick the PotentialSourceData LAST!
        _electricalSystemStatusGroupData.Tick();

        PullUpdatedTriggerIfRelevant<ElectricalSystem>( ElectricalSystemStatusUpdated, *this, eventFlags );
    }
    if ( _pshoreChargingPlugLockCountSources != nullptr )
    {
        SourceEvents eventFlags;
        _pshoreChargingPlugLockCountSources->Tick( eventFlags );
        PullUpdatedTriggerIfRelevant<ElectricalSystem>( ShoreChargingLockCountUpdated, *this, eventFlags );
    }
}

const Unit* ElectricalSystem::BoundUnit() const
{
    if ( _pparentElectricalSystemInterface != nullptr )
    {
        return _pparentElectricalSystemInterface->BoundUnit();
    }
    if ( _pparentRemoteController != nullptr )
    {
        return _pparentRemoteController->BoundUnit();
    }
    return nullptr;
}

bool ElectricalSystem::Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;
    if ( _pess != nullptr )
    {
        _pess->Host( visitor );
    }
    if ( keepHosting && _pelectricalSystemStatusSources != nullptr )
    {
        keepHosting = ( visitor.Visit( _pelectricalSystemStatusSources->ShoreChargingInletStatusFlags ) &&
                        visitor.Visit( _pelectricalSystemStatusSources->ShoreChargingState ) &&
                        visitor.Visit( _pelectricalSystemStatusSources->ShoreChargingChargePower ) &&
                        visitor.Visit( _pelectricalSystemStatusSources->DCLinkStatus ) &&
                        visitor.Visit( _pelectricalSystemStatusSources->SwitchboardAvailability ) &&
                        visitor.Visit( _pelectricalSystemStatusSources->GensetAvailability ) &&
                        visitor.Visit( _pelectricalSystemStatusSources->StartStopStatus ) &&
                        visitor.Visit( _pelectricalSystemStatusSources->PowerMode ) &&
                        visitor.Visit( _pelectricalSystemStatusSources->GensetWarmUpStatus ) );
    }
    if ( keepHosting && _pshoreChargingPlugLockCountSources != nullptr )
    {
        keepHosting = visitor.Visit( *_pshoreChargingPlugLockCountSources );
    }
    return keepHosting;
}

const Source<uint16_t>& ElectricalSystem::ShoreChargingInletStatusFlags() const
{
    _TRACE_ASSERT_( _pelectricalSystemStatusSources != nullptr );
    return _pelectricalSystemStatusSources->ShoreChargingInletStatusFlags;
}

const Source<HamJet::Types::HJTypes::ShoreChargingChargeState>& HamJet::Models::SystemModels::AVX3::ElectricalSystem::ShoreChargingState() const
{
    _TRACE_ASSERT_( _pelectricalSystemStatusSources != nullptr );
    return _pelectricalSystemStatusSources->ShoreChargingState;
}

const Source<HJTypes::PowerUltraHighBipolar>& ElectricalSystem::ShoreChargingChargePower() const
{
    _TRACE_ASSERT_( _pelectricalSystemStatusSources != nullptr );
    return _pelectricalSystemStatusSources->ShoreChargingChargePower;
}

const Source<HJTypes::Discrete>& ElectricalSystem::DCLinkStatus() const
{
    _TRACE_ASSERT_( _pelectricalSystemStatusSources != nullptr );
    return _pelectricalSystemStatusSources->DCLinkStatus;
}

const Source<HJTypes::Discrete>& ElectricalSystem::SwitchboardAvailability() const
{
    _TRACE_ASSERT_( _pelectricalSystemStatusSources != nullptr );
    return _pelectricalSystemStatusSources->SwitchboardAvailability;
}

const Source<HJTypes::Discrete>& ElectricalSystem::GensetAvailability() const
{
    _TRACE_ASSERT_( _pelectricalSystemStatusSources != nullptr );
    return _pelectricalSystemStatusSources->GensetAvailability;
}

const Source<AVX3Types::ElectricalSystemStartStopStatus>& ElectricalSystem::StartStopStatus() const
{
    _TRACE_ASSERT_( _pelectricalSystemStatusSources != nullptr );
    return _pelectricalSystemStatusSources->StartStopStatus;
}

const Source<HJTypes::Discrete>& ElectricalSystem::GensetWarmUpStatus() const
{
    _TRACE_ASSERT_( _pelectricalSystemStatusSources != nullptr );
    return _pelectricalSystemStatusSources->GensetWarmUpStatus;
}

const Source<AVX3Types::ElectricalSystemPowerMode>& ElectricalSystem::PowerMode() const
{
    _TRACE_ASSERT_( _pelectricalSystemStatusSources != nullptr );
    return _pelectricalSystemStatusSources->PowerMode;
}

void ElectricalSystem::AddElectricalSystemStatusSources( HamJet::RTE::Memory::Heap& sourceHeap )
{
    _pelectricalSystemStatusSources = new( sourceHeap ) ElectricalSystemStatusSources( _electricalSystemStatusGroupData );
}

const Source<HJTypes::ValidatedUInt16>& ElectricalSystem::ShoreChargingPlugLockCount( uint32_t index ) const
{
    _TRACE_ASSERT_( _pshoreChargingPlugLockCountSources != nullptr );
    _TRACE_ASSERT_( index < SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem );
    return *_pshoreChargingPlugLockCountSources;
}

void ElectricalSystem::AddShoreChargingPlugLockCountSources( HamJet::RTE::Memory::Heap& sourceHeap )
{
    static_assert( HamJet::Protocols::AVX3Protocol::ElectricalSystemCounters::ShoreChargingPlugLockCountCapacity ==
                   SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem );

    _pshoreChargingPlugLockCountSources = new( sourceHeap ) ShoreChargingPlugLockCountSources{ AVX3Types::DiagnosticCode::ShoreChargingPlugLockCount };
}

void ElectricalSystem::SetParentElectricalSystemInterface( ElectricalSystemInterface& parentSystem )
{
    _pparentElectricalSystemInterface = &parentSystem;
}

void ElectricalSystem::SetParentRemoteController( RemoteController& parentSystem )
{
    _pparentRemoteController = &parentSystem;
}

void ElectricalSystem::LinkSourceOwner( AVX3::EnergyStorageSystem& sourceOwner )
{
    _pess = &sourceOwner;
    _pess->SetParent( *this );
}

void ElectricalSystem::Update( const AVX3Protocol::ElectricalSystemStatus& message,
                               Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
{
    if ( psourceNode == nullptr )
    {
        return;
    }

    ElectricalSystem* psourceOwner = FindSourceOwner( psourceNode, message.Scope );

    if ( psourceOwner != nullptr )
    {
        // Update Sources (using the message Network Reference as Source 'Identifier')
        SourceEvents status;

        if ( psourceOwner->_pelectricalSystemStatusSources != nullptr )
        {
            psourceOwner->_pelectricalSystemStatusSources->ShoreChargingInletStatusFlags.Update( message.InletStatusFlags, sourceNetwork, status );
            psourceOwner->_pelectricalSystemStatusSources->ShoreChargingState.Update( message.ShoreChargingState, sourceNetwork, status );
            psourceOwner->_pelectricalSystemStatusSources->ShoreChargingChargePower.Update( message.ChargePower, sourceNetwork, status );
            psourceOwner->_pelectricalSystemStatusSources->DCLinkStatus.Update( message.DCLinkStatus, sourceNetwork, status );
            psourceOwner->_pelectricalSystemStatusSources->SwitchboardAvailability.Update( message.SwitchboardAvailability, sourceNetwork, status );
            psourceOwner->_pelectricalSystemStatusSources->GensetAvailability.Update( message.GensetAvailability, sourceNetwork, status );
            psourceOwner->_pelectricalSystemStatusSources->StartStopStatus.Update( message.StartStopStatus, sourceNetwork, status );
            psourceOwner->_pelectricalSystemStatusSources->PowerMode.Update( message.PowerMode, sourceNetwork, status );
            psourceOwner->_pelectricalSystemStatusSources->GensetWarmUpStatus.Update( message.GensetWarmUpStatus, sourceNetwork, status );
        }

        // Notify users of potential changes, ONLY if this Node is the Leader
        PullUpdatedTriggerIfRelevant<ElectricalSystem>( ElectricalSystemStatusUpdated, *psourceOwner, status, pullTrigger );
    }
}

void ElectricalSystem::Update( const AVX3Protocol::ElectricalSystemCounters& message,
                               Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
{
    if ( psourceNode == nullptr )
    {
        return;
    }

    ElectricalSystem* psourceOwner = FindSourceOwner( psourceNode, message.Scope );

    if ( psourceOwner != nullptr )
    {
        // Update Sources (using the message Network Reference as Source 'Identifier')
        SourceEvents status;

        if ( psourceOwner->_pshoreChargingPlugLockCountSources != nullptr )
        {
            static_assert( HamJet::Protocols::AVX3Protocol::ElectricalSystemCounters::ShoreChargingPlugLockCountCapacity ==
                           SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem );
            for ( uint32_t i = 0; i < SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem; i++ )
            {
                psourceOwner->_pshoreChargingPlugLockCountSources->Update( message.ShoreChargingPlugLockCount[i], sourceNetwork, status );
            }
        }

        // Notify users of potential changes, ONLY if this Node is the Leader
        PullUpdatedTriggerIfRelevant<ElectricalSystem>( ShoreChargingLockCountUpdated, *psourceOwner, status, pullTrigger );
    }
}
