#include "AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"
#include "AVX3SystemModel/Caster.h"

using namespace HamJet::Models::System;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

ElectricMachineSources::ElectricMachineSources( AVX3PotentialSourceData& groupedSourceData ) :
    ModeFeedback( AVX3Types::DiagnosticCode::ElectricMachineModeFeedback, groupedSourceData ),
    RPMFeedback( AVX3Types::DiagnosticCode::ElectricMachineRPMFeedback, groupedSourceData ),
    PowerFeedback( AVX3Types::DiagnosticCode::ElectricMachinePowerFeedback, groupedSourceData ),
    TorqueFeedback( AVX3Types::DiagnosticCode::ElectricMachineTorqueFeedback, groupedSourceData ),
    OffModeIsAvailable( AVX3Types::DiagnosticCode::ElectricMachineOffModeIsAvailable, groupedSourceData ),
    RPMModeIsAvailable( AVX3Types::DiagnosticCode::ElectricMachineRPMModeIsAvailable, groupedSourceData ),
    PowerModeIsAvailable( AVX3Types::DiagnosticCode::ElectricMachinePowerModeIsAvailable, groupedSourceData ),
    TorqueModeIsAvailable( AVX3Types::DiagnosticCode::ElectricMachineTorqueModeIsAvailable, groupedSourceData ),
    GearboxInterlock( AVX3Types::DiagnosticCode::ElectricMachineGearboxInterlock, groupedSourceData ),
    InLocal( AVX3Types::DiagnosticCode::ElectricMachineInLocal, groupedSourceData ),
    PowerLimitIsActive( AVX3Types::DiagnosticCode::ElectricMachinePowerLimitIsActive, groupedSourceData )
{ }

ElectricMachineInterface::ElectricMachineInterface() :
    _inverterCount{ CountShorter::Error },
    _feedbackData( SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime ),
    _pelectricMachineSources( nullptr )
{
}

void ElectricMachineInterface::Tick()
{
    // Tick Electric Machine Feedback sources
    {
        SourceEvents eventFlags;
        if ( _pelectricMachineSources != nullptr )
        {
            _pelectricMachineSources->ModeFeedback.Tick( eventFlags );
            _pelectricMachineSources->RPMFeedback.Tick( eventFlags );
            _pelectricMachineSources->PowerFeedback.Tick( eventFlags );
            _pelectricMachineSources->TorqueFeedback.Tick( eventFlags );
            _pelectricMachineSources->OffModeIsAvailable.Tick( eventFlags );
            _pelectricMachineSources->RPMModeIsAvailable.Tick( eventFlags );
            _pelectricMachineSources->PowerModeIsAvailable.Tick( eventFlags );
            _pelectricMachineSources->TorqueModeIsAvailable.Tick( eventFlags );
            _pelectricMachineSources->GearboxInterlock.Tick( eventFlags );
            _pelectricMachineSources->InLocal.Tick( eventFlags );
            _pelectricMachineSources->PowerLimitIsActive.Tick( eventFlags );
        }

        // Always Tick the GroupedSourceData LAST!
        _feedbackData.Tick();
        PullUpdatedTriggerIfRelevant<ElectricMachineInterface>( ElectricMachineFeedbackUpdated, *this, eventFlags );
    }
}

bool ElectricMachineInterface::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;
    if ( _pelectricMachineSources != nullptr )
    {
        keepHosting = keepHosting &&
            ( visitor.Visit( _pelectricMachineSources->ModeFeedback ) ) &&
            ( visitor.Visit( _pelectricMachineSources->RPMFeedback ) ) &&
            ( visitor.Visit( _pelectricMachineSources->TorqueFeedback ) ) &&
            ( visitor.Visit( _pelectricMachineSources->PowerFeedback ) ) &&
            ( visitor.Visit( _pelectricMachineSources->OffModeIsAvailable ) ) &&
            ( visitor.Visit( _pelectricMachineSources->RPMModeIsAvailable ) ) &&
            ( visitor.Visit( _pelectricMachineSources->PowerModeIsAvailable ) ) &&
            ( visitor.Visit( _pelectricMachineSources->TorqueModeIsAvailable ) ) &&
            ( visitor.Visit( _pelectricMachineSources->GearboxInterlock ) ) &&
            ( visitor.Visit( _pelectricMachineSources->InLocal ) ) &&
            ( visitor.Visit( _pelectricMachineSources->PowerLimitIsActive ) );
    }

    return keepHosting;
}

const Source<HJTypes::ElectricMachineMode>& ElectricMachineInterface::ModeFeedback() const
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->ModeFeedback;
}

Source<HJTypes::RPMBipolar>& ElectricMachineInterface::RPMFeedback()
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->RPMFeedback;
}

const Source<HJTypes::RPMBipolar>& ElectricMachineInterface::RPMFeedback() const
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->RPMFeedback;
}

const Source<HJTypes::PowerUltraHighBipolar>& ElectricMachineInterface::PowerFeedback() const
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->PowerFeedback;
}

const Source<HJTypes::TorqueBipolar>& ElectricMachineInterface::TorqueFeedback() const
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->TorqueFeedback;
}

const Source<bool>& ElectricMachineInterface::OffModeIsAvailable() const
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->OffModeIsAvailable;
}

const Source<bool>& ElectricMachineInterface::RPMModeIsAvailable() const
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->RPMModeIsAvailable;
}

const Source<bool>& ElectricMachineInterface::PowerModeIsAvailable() const
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->PowerModeIsAvailable;
}

const Source<bool>& ElectricMachineInterface::TorqueModeIsAvailable() const
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->TorqueModeIsAvailable;
}

const Source<bool>& ElectricMachineInterface::GearboxInterlock() const
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->GearboxInterlock;
}

const Source<bool>& ElectricMachineInterface::InLocal() const
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->InLocal;
}

const Source<bool>& ElectricMachineInterface::PowerLimitIsActive() const
{
    _TRACE_ASSERT_( _pelectricMachineSources != nullptr );
    return _pelectricMachineSources->PowerLimitIsActive;
}

void ElectricMachineInterface::AddElectricMachineSources( HamJet::RTE::Memory::Heap& sourceHeap )
{
    _pelectricMachineSources = new(sourceHeap) ElectricMachineSources( _feedbackData );
}


void ElectricMachineInterface::UpdateElectricMachineFeedbackSources( const ElectricMachineFeedback& message,
                                                                           Node* psourceNode, uint8_t sourceNetwork )
{
    // If psourceNode is nullptr, Caster::Cast() will simply return nullptr - so no need to check for it here
    auto* pnode = Caster::Cast<ElectricalSystemInterfaceUnit::ESIUControlInterfaceNode>( psourceNode );
    ElectricMachineInterface* psourceOwner = pnode != nullptr ? pnode->Unit().ElectricMachineInterface( message.Location ) : nullptr;
    if ( psourceOwner != nullptr )
    {
        // Update Sources (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        if ( psourceOwner->_pelectricMachineSources != nullptr )
        {
            auto& emSources = *(psourceOwner->_pelectricMachineSources);
            emSources.ModeFeedback.Update( message.Mode, sourceNetwork, eventFlags );
            emSources.TorqueFeedback.Update( message.Torque, sourceNetwork, eventFlags );
            emSources.RPMFeedback.Update( message.RPM, sourceNetwork, eventFlags );
            emSources.PowerFeedback.Update( message.Power, sourceNetwork, eventFlags );
            emSources.OffModeIsAvailable.Update( message.OffModeIsAvailable, sourceNetwork, eventFlags );
            emSources.RPMModeIsAvailable.Update( message.RPMModeIsAvailable, sourceNetwork, eventFlags );
            emSources.PowerModeIsAvailable.Update( message.PowerModeIsAvailable, sourceNetwork, eventFlags );
            emSources.TorqueModeIsAvailable.Update( message.TorqueModeIsAvailable, sourceNetwork, eventFlags );
            emSources.GearboxInterlock.Update( message.GearboxInterlock, sourceNetwork, eventFlags );
            emSources.InLocal.Update( message.InLocal, sourceNetwork, eventFlags );
            emSources.PowerLimitIsActive.Update( message.PowerLimitIsActive, sourceNetwork, eventFlags );
        }

        // PENDING - FBA2 - Dual-Redundant ESIU support. Should only pull trigger for the leader ESIU.
        // So while we only have one, always Notify users of potential changes
        PullUpdatedTriggerIfRelevant<ElectricMachineInterface>( ElectricMachineFeedbackUpdated, *psourceOwner, eventFlags, true );
    }
}
