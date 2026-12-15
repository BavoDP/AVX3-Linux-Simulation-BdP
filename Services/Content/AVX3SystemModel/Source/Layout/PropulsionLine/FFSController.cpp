/// FFSController.
/// Owns Sources for Fire Fighting System Controller; and is linked to a PropulsionLine.
///

// Includes
#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/Layout/PropulsionLine/FFSController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    FFSExternalInputSources::FFSExternalInputSources( AVX3PotentialSourceData& groupedSourceData ) :
        FFSClutchEngaged( AVX3Types::DiagnosticCode::FFSClutchEngaged, groupedSourceData ),
        RequestingPumpStationMode( AVX3Types::DiagnosticCode::RequestingPumpStationMode, groupedSourceData ),
        PumpStationThrottleDemand( AVX3Types::DiagnosticCode::PumpStationThrottleDemand, groupedSourceData )
    { }

    FFSController::FFSController() :
        _ffsStatusGroupData( SystemConstraints::SlowRateExpiryTime ),
        _state( DiagnosticCode::FiFiState, _ffsStatusGroupData ),
        _requestDeniedReason( DiagnosticCode::FiFiRequestDenied, _ffsStatusGroupData ),
        _fifiRequestInputIsActive( DiagnosticCode::ExternalFiFiRequestInput, _ffsStatusGroupData ),
        _pffsExternalInputSources( nullptr ),
        _pparent( nullptr )
    {
    }

    // Bound to the Unit of the Parent PropulsionLine
    const Unit* FFSController::BoundUnit() const
    {
        return ( _pparent == nullptr ) ? nullptr : _pparent->BoundUnit();
    }

    void FFSController::Tick()
    {
        // Tick FFSController sources
        {
            {
                SourceEvents eventFlags;
                _state.Tick( eventFlags );
                _fifiRequestInputIsActive.Tick( eventFlags );
                _requestDeniedReason.Tick( eventFlags );
                PullUpdatedTriggerIfRelevant<FFSController>( FFSStatusUpdated, *this, eventFlags );
            }
            if ( _pffsExternalInputSources != nullptr )
            {
                SourceEvents eventFlags;
                _pffsExternalInputSources->FFSClutchEngaged.Tick( eventFlags );
                _pffsExternalInputSources->RequestingPumpStationMode.Tick( eventFlags );
                _pffsExternalInputSources->PumpStationThrottleDemand.Tick( eventFlags );
                PullUpdatedTriggerIfRelevant<FFSController>( FFSExternalInputUpdated, *this, eventFlags );
            }
            // Always Tick the PotentialSourceData LAST!
            _ffsStatusGroupData.Tick();
        }
    }

    bool FFSController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit FFSController sources
        return ( ( visitor.Visit( _state ) &&
                   visitor.Visit( _fifiRequestInputIsActive ) &&
                   visitor.Visit( _requestDeniedReason ) ) &&
                 ( _pffsExternalInputSources == nullptr ||
                   ( visitor.Visit( _pffsExternalInputSources->FFSClutchEngaged ) &&
                     visitor.Visit( _pffsExternalInputSources->RequestingPumpStationMode ) &&
                     visitor.Visit( _pffsExternalInputSources->PumpStationThrottleDemand ) )
                 ));
    }

    const Source<bool>& FFSController::FFSClutchEngaged() const
    {
        _TRACE_ASSERT_( _pffsExternalInputSources != nullptr );
        return _pffsExternalInputSources->FFSClutchEngaged;
    }

    const Source<bool>& FFSController::RequestingPumpStationMode() const
    {
        _TRACE_ASSERT_( _pffsExternalInputSources != nullptr );
        return _pffsExternalInputSources->RequestingPumpStationMode;
    }

    const Source<HJTypes::Signal>& FFSController::PumpStationThrottleDemand() const
    {
        _TRACE_ASSERT_( _pffsExternalInputSources != nullptr );
        return _pffsExternalInputSources->PumpStationThrottleDemand;
    }

    void FFSController::AddFFSExternalInputSources( Heap& sourceHeap )
    {
        _pffsExternalInputSources = new( sourceHeap ) FFSExternalInputSources( _ffsStatusGroupData );
    }

    // Source Updaters - Update Sources by processing incoming messages

    void FFSController::Update( const FFSStatus& message, AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            if ( auto* psourceOwner = ppline->FFSController();
                 psourceOwner != nullptr )
            {
                {
                    // Update Sources (using the message Network Reference as Source 'Identifier')
                    SourceEvents eventFlags;
                    psourceOwner->_state.Update( message.FiFiState, sourceNetwork, eventFlags );
                    psourceOwner->_fifiRequestInputIsActive.Update( message.FiFiRequestInputIsActive, sourceNetwork, eventFlags );
                    psourceOwner->_requestDeniedReason.Update( message.RequestDeniedReason, sourceNetwork, eventFlags );

                    // Notify users of potential changes, ONLY if this Node is the Leader
                    PullUpdatedTriggerIfRelevant<FFSController>( FFSStatusUpdated, *psourceOwner, eventFlags, pullTrigger );
                    // Manually call this one so we're not explicitly reliant on the Triggers/Handlers infrastructure
                    if ( pullTrigger && eventFlags.LatchedSourceUpdated )
                    {
                        SystemModel::HandleFFSStatusUpdated( *psourceOwner, eventFlags );
                    }
                }

                if ( psourceOwner->_pffsExternalInputSources != nullptr )
                {
                    SourceEvents eventFlags;
                    psourceOwner->_pffsExternalInputSources->FFSClutchEngaged.Update( message.FFSClutchEngaged, sourceNetwork, eventFlags );
                    psourceOwner->_pffsExternalInputSources->RequestingPumpStationMode.Update( message.RequestingPumpStationMode, sourceNetwork, eventFlags );
                    psourceOwner->_pffsExternalInputSources->PumpStationThrottleDemand.Update( message.PumpStationThrottleDemand, sourceNetwork, eventFlags );

                    // Notify users of potential changes, ONLY if this Node is the Leader
                    PullUpdatedTriggerIfRelevant<FFSController>( FFSExternalInputUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
            }
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
