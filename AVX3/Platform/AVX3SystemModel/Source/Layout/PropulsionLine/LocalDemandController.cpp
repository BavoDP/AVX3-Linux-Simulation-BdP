/// LocalDemandController.
/// Owns Sources for Local Demand Control; and is linked to a PropulsionLine (which is bound to a
/// PCU) BUT is bound to its own LCU.
///

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/LocalDemandController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    LocalDemandController::LocalDemandController() :
        _localPropulsionDemandGroupData( SystemConstraints::SlowRateExpiryTime ),
        _localSteeringIncDecDemand( DiagnosticCode::LocalSteeringIncDecDemand, _localPropulsionDemandGroupData ),
        _localReverseIncDecDemand( DiagnosticCode::LocalReverseIncDecDemand, _localPropulsionDemandGroupData ),
        _localThrottleIncDecDemand( DiagnosticCode::LocalThrottleIncDecDemand, _localPropulsionDemandGroupData ),
        _localThrottleIncrementDemand( DiagnosticCode::LocalThrottleIncrementDemand, _localPropulsionDemandGroupData ),
        _localThrottleDecrementDemand( DiagnosticCode::LocalThrottleDecrementDemand, _localPropulsionDemandGroupData ),
        _requestingLocal( DiagnosticCode::RequestingLocal, _localPropulsionDemandGroupData ),
        _localGearboxDemand( DiagnosticCode::LocalGearboxDemand, _localPropulsionDemandGroupData ),
        _pparent( nullptr )
    {
    }

    void LocalDemandController::Tick()
    {
        // Tick LocalDemandController sources
        {
            SourceEvents eventFlags;
            _localSteeringIncDecDemand.Tick( eventFlags );
            _localReverseIncDecDemand.Tick( eventFlags );
            _localThrottleIncDecDemand.Tick( eventFlags );
            _localThrottleIncrementDemand.Tick( eventFlags );
            _localThrottleDecrementDemand.Tick( eventFlags );
            _localGearboxDemand.Tick( eventFlags );
            _requestingLocal.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<LocalDemandController>( LocalPropulsionDemandUpdated, *this, eventFlags );
            // Always Tick the PotentialSourceData LAST!
            _localPropulsionDemandGroupData.Tick();
        }
    }

    bool LocalDemandController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit LocalDemandController sources
        return ( visitor.Visit( _localSteeringIncDecDemand ) &&
                 visitor.Visit( _localReverseIncDecDemand ) &&
                 visitor.Visit( _localThrottleIncDecDemand ) &&
                 visitor.Visit( _localThrottleIncrementDemand ) &&
                 visitor.Visit( _localThrottleDecrementDemand ) &&
                 visitor.Visit( _localGearboxDemand ) &&
                 visitor.Visit( _requestingLocal ) );
    }

    void LocalDemandController::SetIsInControl( bool inControl )
    {
        _localPropulsionDemandGroupData.SetTimeout( inControl ? SystemConstraints::FastRateExpiryTime
                                                              : SystemConstraints::SlowRateExpiryTime );
    }

    // Source Updaters - Update Sources by processing incoming messages

    void LocalDemandController::UpdateLocalPropulsionDemand( const LocalPropulsionDemand& message,
                                                             AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().LocalDemandController()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // No Leaders for Local - process ALL Updates...
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;
            psourceOwner->_localSteeringIncDecDemand.Update( message.SteeringIncDec, sourceNetwork, eventFlags );
            psourceOwner->_localReverseIncDecDemand.Update( message.ReverseIncDec, sourceNetwork, eventFlags );
            psourceOwner->_localThrottleIncDecDemand.Update( message.ThrottleIncDec, sourceNetwork, eventFlags );
            psourceOwner->_localThrottleIncrementDemand.Update( message.ThrottleIncrement, sourceNetwork, eventFlags );
            psourceOwner->_localThrottleDecrementDemand.Update( message.ThrottleDecrement, sourceNetwork, eventFlags );
            psourceOwner->_localGearboxDemand.Update( message.Gearbox, sourceNetwork, eventFlags );
            psourceOwner->_requestingLocal.Update( message.RequestingLocal, sourceNetwork, eventFlags );

            // Notify users of potential changes
            PullUpdatedTriggerIfRelevant<LocalDemandController>( LocalPropulsionDemandUpdated, *psourceOwner, eventFlags );
        }
    }

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
