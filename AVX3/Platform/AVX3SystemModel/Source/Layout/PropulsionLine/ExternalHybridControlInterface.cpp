/// External Hybrid Control Interface
/// Owns Sources for External Hybrid Control Interface; and is linked to a PropulsionLine and bound to XCIU
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/Layout/PropulsionLine/ExternalHybridControlInterface.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"


using namespace HamJet::Models::System;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


namespace HamJet::Models::SystemModels::AVX3
{
    ExternalHybridControlInterface::ExternalHybridControlInterface( HJTypes::PropulsionLineLocation location ) :
        _location( location ),
        _externalHybridControlGroupData(),
        _powerMode( DiagnosticCode::ExternalHybridPowerModeFeedback, _externalHybridControlGroupData ),
        _dieselModeAvailable( DiagnosticCode::ExternalHybridDieselModeAvailable, _externalHybridControlGroupData ),
        _electricModeAvailable( DiagnosticCode::ExternalHybridElectricModeAvailable, _externalHybridControlGroupData ),
        _boostModeAvailable( DiagnosticCode::ExternalHybridBoostModeAvailable, _externalHybridControlGroupData ),
        _generationModeAvailable( DiagnosticCode::ExternalHybridGenerationModeAvailable, _externalHybridControlGroupData ),
        _throttleLimit( DiagnosticCode::ExternalHybridThrottleLimit, _externalHybridControlGroupData ),
        _throttleAttenuation( DiagnosticCode::ExternalHybridThrottleAttenuation, _externalHybridControlGroupData ),
        _propulsionLineRPM( DiagnosticCode::ExternalHybridPropulsionLineRPMFeedback, _externalHybridControlGroupData ),
        _pparent( nullptr )
    {}

    bool ExternalHybridControlInterface::Host( IVisitor<IModelItem&>& visitor )
    {
        return ( visitor.Visit( _powerMode ) &&
                 visitor.Visit( _dieselModeAvailable ) &&
                 visitor.Visit( _electricModeAvailable ) &&
                 visitor.Visit( _boostModeAvailable ) &&
                 visitor.Visit( _generationModeAvailable ) &&
                 visitor.Visit( _propulsionLineRPM ) &&
                 visitor.Visit( _throttleLimit ) &&
                 visitor.Visit( _throttleAttenuation ) );
    }

    void ExternalHybridControlInterface::Tick()
    {
        SourceEvents eventFlags;
        _powerMode.Tick( eventFlags );
        _dieselModeAvailable.Tick( eventFlags );
        _electricModeAvailable.Tick( eventFlags );
        _boostModeAvailable.Tick( eventFlags );
        _generationModeAvailable.Tick( eventFlags );
        _propulsionLineRPM.Tick( eventFlags );
        _throttleLimit.Tick( eventFlags );
        _throttleAttenuation.Tick( eventFlags );

        PullUpdatedTriggerIfRelevant<ExternalHybridControlInterface>(ExternalHybridFeedbackUpdated, *this, eventFlags );

        // Always Tick the PotentialSourceData LAST!
        _externalHybridControlGroupData.Tick();
    }


    // Source Updaters - Update Sources by processing incoming messages

    void ExternalHybridControlInterface::Update( const ExternalHybridFeedback& message, Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* pnode = Caster::Cast<ExternalControlInterfaceUnit::XCIUControlInterfaceNode>( psourceNode );
        if ( auto* psourceOwner = pnode != nullptr ? pnode->Unit().ExternalHybridControlInterface( message.Location ) : nullptr;
             psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents status;

            psourceOwner->_powerMode.Update( message.PowerMode, sourceNetwork, status );
            psourceOwner->_dieselModeAvailable.Update( message.DieselModeAvailable, sourceNetwork, status );
            psourceOwner->_electricModeAvailable.Update( message.ElectricModeAvailable, sourceNetwork, status );
            psourceOwner->_boostModeAvailable.Update( message.BoostModeAvailable, sourceNetwork, status );
            psourceOwner->_generationModeAvailable.Update( message.GenerationModeAvailable, sourceNetwork, status );

            psourceOwner->_propulsionLineRPM.Update( message.PropulsionLineRPM, sourceNetwork, status );
            psourceOwner->_throttleLimit.Update( message.ThrottleLimit, sourceNetwork, status );
            psourceOwner->_throttleAttenuation.Update( message.ThrottleAttenuation, sourceNetwork, status );

            PullUpdatedTriggerIfRelevant<ExternalHybridControlInterface>( ExternalHybridFeedbackUpdated, *psourceOwner, status );
        }
    }

    bool ExternalHybridControlInterface::DriveModeIsAvailable( PropulsionLinePowerMode powerMode )
    {
        switch ( powerMode )
        {
        case PropulsionLinePowerMode::Diesel:
        case PropulsionLinePowerMode::EngagingDiesel:
            return DieselModeAvailable().Value( false );
        case PropulsionLinePowerMode::Electric:
        case PropulsionLinePowerMode::EngagingElectric:
            return ElectricModeAvailable().Value( false );
        case PropulsionLinePowerMode::Generation:
        case PropulsionLinePowerMode::EngagingGeneration:
            return GenerationModeAvailable().Value( false );
        case PropulsionLinePowerMode::Boost:
        case PropulsionLinePowerMode::EngagingBoost:
            return BoostModeAvailable().Value( false );
        case PropulsionLinePowerMode::EngagingFailsafe:
        case PropulsionLinePowerMode::Failsafe:
            //PENDING: not sure if we have this in TF.
            return false;
        case PropulsionLinePowerMode::Invalid:
        default:
            return false;
            break;
        }
    }
}
// namespace HamJet::Models::SystemModels::AVX3