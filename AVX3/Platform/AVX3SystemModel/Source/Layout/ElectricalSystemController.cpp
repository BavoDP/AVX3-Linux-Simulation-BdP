/// Electrical System Control.
/// Owns Sources for an Electrical System Controller; and is linked to EITHER a Remote Controller OR a Propulsion-Line.
///

// Includes
#include "AVX3SystemModel/Layout/ElectricalSystemController.h"
#include "AVX3SystemModel/Caster.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    ElectricalSystemDemandSources::ElectricalSystemDemandSources( AVX3PotentialSourceData& groupedSourceData ) :
        ShoreChargingInletLockIsAllowed( AVX3Types::DiagnosticCode::ShoreChargingInletLockIsAllowed, groupedSourceData ),
        BatteryDischargeIsAllowed( AVX3Types::DiagnosticCode::BatteryDischargeIsAllowed, groupedSourceData ),
        GensetContribution( AVX3Types::DiagnosticCode::GensetContributionDemand, groupedSourceData )
    {}

    ElectricalSystemOperationSources::ElectricalSystemOperationSources( AVX3PotentialSourceData& groupedSourceData ) :
        Operation( AVX3Types::DiagnosticCode::ElectricalSystemOperation, groupedSourceData ),
        Component( AVX3Types::DiagnosticCode::ElectricalSystemOperationComponent, groupedSourceData ),
        Scope( AVX3Types::DiagnosticCode::ElectricalSystemOperationScope, groupedSourceData ),
        Instance( AVX3Types::DiagnosticCode::ElectricalSystemOperationInstance, groupedSourceData ),
        SystemInstance( AVX3Types::DiagnosticCode::ElectricalSystemOperationSystemInstance, groupedSourceData ),
        SubSystemInstance( AVX3Types::DiagnosticCode::ElectricalSystemOperationSubSystemInstance, groupedSourceData )
    {}

    ElectricalSystemController::ElectricalSystemController() :
        _electricalSystemDemandGroupData( SystemConstraints::SlowRateExpiryTime, SystemConstraints::SlowRateOvertime ),
        _electricalSystemDemandSources( _electricalSystemDemandGroupData ),
        _electricalSystemOperationGroupData( SystemConstraints::SlowRateExpiryTime, SystemConstraints::SlowRateOvertime ),
        _electricalSystemOperationSources( _electricalSystemOperationGroupData ),
        _pparentRemoteController( nullptr ),
        _pparentPropulsionLine( nullptr )
    { }

    const Unit* ElectricalSystemController::BoundUnit() const
    {
        if ( _pparentRemoteController != nullptr )
        {
            return _pparentRemoteController->BoundUnit();
        }
        else if ( _pparentPropulsionLine != nullptr )
        {
            return _pparentPropulsionLine->BoundUnit();
        }
        else
        {
            return nullptr;
        }
    }

    const Source<bool>& ElectricalSystemController::ShoreChargingInletLockIsAllowed() const
    {
        return _electricalSystemDemandSources.ShoreChargingInletLockIsAllowed;
    }

    const Source<Discrete>& ElectricalSystemController::BatteryDischargeIsAllowed() const
    {
        return _electricalSystemDemandSources.BatteryDischargeIsAllowed;
    }

    const Source<GensetContributionStrategy>& ElectricalSystemController::GensetContributionDemand() const
    {
        return _electricalSystemDemandSources.GensetContribution;
    }

    const Source<AVX3Types::ElectricalSystemOperation>& ElectricalSystemController::Operation() const
    {
        return _electricalSystemOperationSources.Operation;
    }

    const Source<ElectricalSystemComponent>& ElectricalSystemController::OperationComponent() const
    {
        return _electricalSystemOperationSources.Component;
    }

    const Source<ElectricalSystemScope>& ElectricalSystemController::OperationScope() const
    {
        return _electricalSystemOperationSources.Scope;
    }

    const Source<InstanceLonger>& ElectricalSystemController::OperationInstance() const
    {
        return _electricalSystemOperationSources.Instance;
    }

    const Source<SystemInstance>& ElectricalSystemController::OperationSystemInstance() const
    {
        return _electricalSystemOperationSources.SystemInstance;
    }

    const Source<SubSystemInstance>& ElectricalSystemController::OperationSubSystemInstance() const
    {
        return _electricalSystemOperationSources.SubSystemInstance;
    }

    void ElectricalSystemController::Tick()
    {
        // Tick ElectricalSystemController sources
        {
            SourceEvents eventFlags;
            _electricalSystemDemandSources.ShoreChargingInletLockIsAllowed.Tick( eventFlags );
            _electricalSystemDemandSources.BatteryDischargeIsAllowed.Tick( eventFlags );
            _electricalSystemDemandSources.GensetContribution.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<ElectricalSystemController>( ElectricalSystemDemandUpdated, *this, eventFlags );
        }
        // Always Tick the PotentialSourceData LAST!
        _electricalSystemDemandGroupData.Tick();

        // Tick ElectricalSystemReset sources
        {
            SourceEvents eventFlags;
            _electricalSystemOperationSources.Operation.Tick( eventFlags );
            _electricalSystemOperationSources.Component.Tick( eventFlags );
            _electricalSystemOperationSources.Scope.Tick( eventFlags );
            _electricalSystemOperationSources.Instance.Tick( eventFlags );
            _electricalSystemOperationSources.SystemInstance.Tick( eventFlags );
            _electricalSystemOperationSources.SubSystemInstance.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<ElectricalSystemController>( ElectricalSystemOperationUpdated, *this, eventFlags );
        }
        // Always Tick the PotentialSourceData LAST!
        _electricalSystemOperationGroupData.Tick();
    }

    bool ElectricalSystemController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit ElectricalSystemController sources
        bool keepHosting =
                visitor.Visit( _electricalSystemDemandSources.ShoreChargingInletLockIsAllowed ) ||
                visitor.Visit( _electricalSystemDemandSources.BatteryDischargeIsAllowed ) ||
                visitor.Visit( _electricalSystemDemandSources.GensetContribution ) ||
                visitor.Visit( _electricalSystemOperationSources.Operation ) ||
                visitor.Visit( _electricalSystemOperationSources.Component ) ||
                visitor.Visit( _electricalSystemOperationSources.Scope ) ||
                visitor.Visit( _electricalSystemOperationSources.Instance ) ||
                visitor.Visit( _electricalSystemOperationSources.SystemInstance ) ||
                visitor.Visit( _electricalSystemOperationSources.SubSystemInstance );

        return keepHosting;
    }

    // Source Updaters - Update Sources by processing incoming messages

    void ElectricalSystemController::UpdateElectricalSystemDemandSources( const RemoteElectricalSystemDemand& message,
                                                                          AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        // This could belong to either a Remote Controller, or a PropulsionLine, but never both.
        auto* premoteController = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController() :
                                  nullptr;
        auto* ppropulsionLine = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine() :
                                nullptr;
        auto* psourceOwner = ( premoteController != nullptr ) ? premoteController->ElectricalSystemController() :
                             ( ppropulsionLine != nullptr ) ? ppropulsionLine->ElectricalSystemController() :
                             nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            {
                SourceEvents eventFlags;
                auto& sources = psourceOwner->_electricalSystemDemandSources;

                sources.ShoreChargingInletLockIsAllowed.Update( message.ShoreChargingLockAndChargingIsAllowed, sourceNetwork, eventFlags );
                sources.BatteryDischargeIsAllowed.Update( message.BatteryDischargeIsAllowed, sourceNetwork, eventFlags );
                sources.GensetContribution.Update( message.GensetContribution, sourceNetwork, eventFlags );
                // Notify users of changes (if triggered)
                PullUpdatedTriggerIfRelevant<ElectricalSystemController>( ElectricalSystemDemandUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
        }
    }

    void ElectricalSystemController::UpdateElectricalSystemOperationSources( const AVX3Protocol::ElectricalSystemOperation& message,
                                                                             AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        // This could belong to either a Remote Controller, or a PropulsionLine, but never both.
        auto* premoteController = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController() :
                                  nullptr;
        auto* ppropulsionLine = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine() :
                                nullptr;
        auto* psourceOwner = ( premoteController != nullptr ) ? premoteController->ElectricalSystemController() :
                             ( ppropulsionLine != nullptr ) ? ppropulsionLine->ElectricalSystemController() :
                             nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            {
                SourceEvents eventFlags;
                auto& sources = psourceOwner->_electricalSystemOperationSources;

                sources.Operation.Update( message.Operation, sourceNetwork, eventFlags );
                sources.Component.Update( message.Component, sourceNetwork, eventFlags );
                sources.Scope.Update( message.Scope, sourceNetwork, eventFlags );
                sources.Instance.Update( message.Instance, sourceNetwork, eventFlags );
                sources.SystemInstance.Update( message.SystemInstance, sourceNetwork, eventFlags );
                sources.SubSystemInstance.Update( message.SubSystemInstance, sourceNetwork, eventFlags );
                // Notify users of changes (if triggered)
                PullUpdatedTriggerIfRelevant<ElectricalSystemController>( ElectricalSystemOperationUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
        }
    }
}
