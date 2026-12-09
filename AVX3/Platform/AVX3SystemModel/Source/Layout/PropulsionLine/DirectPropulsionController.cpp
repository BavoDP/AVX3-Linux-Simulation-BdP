/// Propulsion-Line Direct Propulsion Controller Interface.
/// Owns Sources for the DP interface, and is linked to a PropulsionLine ( which is bound to a Propulsion Control Unit
/// or Combined Control Unit ) and will be bound to its own DPIU.
///


// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/DirectPropulsionController.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Models::System;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    DirectPropulsionController::DirectPropulsionController( DirectPropulsionControlPriority controlPriority ) :
        ControlPriority( controlPriority ),
        // Start with the Default (slow-rate) Timeouts
        _demandGroupData(),
        _enableDP{ AVX3Types::DiagnosticCode::DPControlEnableInput, _demandGroupData },
        _azDemand{ AVX3Types::DiagnosticCode::DPControlAzimuthDemand, _demandGroupData },
        _magDemand{ AVX3Types::DiagnosticCode::DPControlMagnitudeDemand, _demandGroupData },
        _availableOutputIsOn{ AVX3Types::DiagnosticCode::DPControlAvailableOutputIsOn },
        _readyOutputIsOn{ AVX3Types::DiagnosticCode::DPControlReadyOutputIsOn },
        _allowedOutputIsOn{ AVX3Types::DiagnosticCode::DPControlAllowedOutputIsOn },
        _pparent( nullptr )
    { }


    void DirectPropulsionController::Tick()
    {
        // Tick sources and pull Triggers...
        {
            SourceEvents eventFlags;
            _enableDP.Tick( eventFlags );
            _azDemand.Tick( eventFlags );
            _magDemand.Tick( eventFlags );
            // Always Tick the PotentialSourceData LAST!
            _demandGroupData.Tick();

            PullUpdatedTriggerIfRelevant<DirectPropulsionController>( DirectPropulsionControlDemandUpdated, *this, eventFlags );
        }
        {
            SourceEvents eventFlags;
            _availableOutputIsOn.Tick( eventFlags );
            _readyOutputIsOn.Tick( eventFlags );
            _allowedOutputIsOn.Tick( eventFlags );

            PullUpdatedTriggerIfRelevant<DirectPropulsionController>( DirectPropulsionControlOutputStateUpdated, *this, eventFlags );
        }
    }

    bool DirectPropulsionController::Host( IVisitor<IModelItem&>& visitor )
    {
        bool keepHosting = visitor.Visit( _enableDP ) &&
                           visitor.Visit( _azDemand ) &&
                           visitor.Visit( _magDemand ) &&
                           visitor.Visit( _availableOutputIsOn ) &&
                           visitor.Visit( _readyOutputIsOn ) &&
                           visitor.Visit( _allowedOutputIsOn );
        return keepHosting;
    }


    // Source Updaters - Update Sources by processing incoming messages

    void DirectPropulsionController::Update( const DirectPropulsionControlDemand& message, AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().DirectPropulsionController()
                                                        : nullptr;
        if ( ( psourceOwner != nullptr ) && ( psourceOwner->ControlPriority == message.RequestPriority ) )
        {
            // Update Demand Sources (using the message Network Reference as Source 'Identifier')
            {
                SourceEvents eventFlags;

                psourceOwner->_enableDP.Update( message.EnableDP, sourceNetwork, eventFlags );
                psourceOwner->_azDemand.Update( message.Azimuth, sourceNetwork, eventFlags );
                psourceOwner->_magDemand.Update( message.Magnitude, sourceNetwork, eventFlags );
                // Notify users of changes
                PullUpdatedTriggerIfRelevant<DirectPropulsionController>( DirectPropulsionControlDemandUpdated, *psourceOwner, eventFlags );
            }
            // Update Output State Sources (using the Mux aware Update())
            {
                SourceEvents eventFlags;
                psourceOwner->_availableOutputIsOn.Update( message.AvailableOutputIsOn, sourceNetwork, message.HasOutputControl, eventFlags );
                psourceOwner->_readyOutputIsOn.Update( message.ReadyOutputIsOn, sourceNetwork, message.HasOutputControl, eventFlags );
                psourceOwner->_allowedOutputIsOn.Update( message.AllowedOutputIsOn, sourceNetwork, message.HasOutputControl, eventFlags );
                // Notify users of changes
                PullUpdatedTriggerIfRelevant<DirectPropulsionController>( DirectPropulsionControlOutputStateUpdated, *psourceOwner, eventFlags );
            }
        }
    }

    void DirectPropulsionController::UpdateTimeouts( bool isInControl )
    {
        _demandGroupData.SetTimeout( isInControl ? SystemConstraints::FastRateExpiryTime
                                                 : SystemConstraints::SlowRateExpiryTime );
        _demandGroupData.Overtime = isInControl ? SystemConstraints::FastRateOvertime
                                                : SystemConstraints::SlowRateOvertime;
        for ( auto* psource : { &_availableOutputIsOn, &_readyOutputIsOn, &_allowedOutputIsOn } )
        {
            psource->SetTimeout( isInControl ? SystemConstraints::FastRateExpiryTime
                                             : SystemConstraints::SlowRateExpiryTime );
            psource->SetOvertime( isInControl ? SystemConstraints::FastRateOvertime
                                              : SystemConstraints::SlowRateOvertime );
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
