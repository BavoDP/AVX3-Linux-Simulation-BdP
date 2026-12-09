/// Jet Reverse.
/// Owns Sources for the Jet Reverse interface (as well as the Hydraulic Oil Sensors),
/// and is linked to a PropulsionLine ( which is bound to a Propulsion Control Unit or Combined Control Unit ) and may be bound to its own JCU
/// or CCU if present.
///


// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/JetReverse.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    LinearJetReverseFeedbackSources::LinearJetReverseFeedbackSources( uint16_t timeout ) :
        OpenLoopReverseFeedback( AVX3Types::DiagnosticCode::OpenLoopReverseFeedback, timeout ),
        ReverseFeedback( AVX3Types::DiagnosticCode::LinearJetReverseFeedback, timeout ),
        ClosedLoopControlIsOK( AVX3Types::DiagnosticCode::ReverseClosedLoopControlIsOK, timeout )
    { }

    HydraulicOilSensorSources::HydraulicOilSensorSources( AVX3PotentialSourceData& groupedSourceData ) :
        OilLevel( AVX3Types::DiagnosticCode::HydraulicOilLevel, groupedSourceData ),
        OilPressure( AVX3Types::DiagnosticCode::HydraulicOilPressure, groupedSourceData ),
        OilTemperature( AVX3Types::DiagnosticCode::HydraulicOilTemperature, groupedSourceData ),
        OilLevelOK( AVX3Types::DiagnosticCode::HydraulicOilLevelOK, groupedSourceData ),
        OilPressureOK( AVX3Types::DiagnosticCode::HydraulicOilPressureOK, groupedSourceData ),
        OilTemperatureOK( AVX3Types::DiagnosticCode::HydraulicOilTemperatureOK, groupedSourceData )
    { }


    JetReverse::JetReverse() :
        _plinearJetFeedbackSources( nullptr ),
        _JetOilStatusGroupData(),
        _phydraulicOilSensorSources( nullptr ),
        _pparent( nullptr )
    { }


    Source<IncDec>& JetReverse::OpenLoopReverseFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->OpenLoopReverseFeedback;
    }

    Source<Signal>& JetReverse::LinearReverseFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->ReverseFeedback;
    }

    Source<bool>& JetReverse::ClosedLoopControlIsOK()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->ClosedLoopControlIsOK;
    }

    Source<PercentageShort>& JetReverse::HydraulicOilLevel()
    {
        _TRACE_ASSERT_( _phydraulicOilSensorSources != nullptr );
        return _phydraulicOilSensorSources->OilLevel;
    }

    Source<PressureShort>& JetReverse::HydraulicOilPressure()
    {
        _TRACE_ASSERT_( _phydraulicOilSensorSources != nullptr );
        return _phydraulicOilSensorSources->OilPressure;
    }

    Source<TemperatureBipolarShortish>& JetReverse::HydraulicOilTemperature()
    {
        _TRACE_ASSERT_( _phydraulicOilSensorSources != nullptr );
        return _phydraulicOilSensorSources->OilTemperature;
    }

    Source<bool>& JetReverse::HydraulicOilLevelOK()
    {
        _TRACE_ASSERT_( _phydraulicOilSensorSources != nullptr );
        return _phydraulicOilSensorSources->OilLevelOK;
    }

    Source<bool>& JetReverse::HydraulicOilPressureOK()
    {
        _TRACE_ASSERT_( _phydraulicOilSensorSources != nullptr );
        return _phydraulicOilSensorSources->OilPressureOK;
    }

    Source<bool>& JetReverse::HydraulicOilTemperatureOK()
    {
        _TRACE_ASSERT_( _phydraulicOilSensorSources != nullptr );
        return _phydraulicOilSensorSources->OilTemperatureOK;
    }


    void JetReverse::AddLinearJetFeedbackSources( Heap& sourceHeap )
    {
        _plinearJetFeedbackSources = new(sourceHeap) LinearJetReverseFeedbackSources( _FeedbackExpiryTime );
    }

    void JetReverse::AddHydraulicOilSources( Heap& sourceHeap )
    {
        _phydraulicOilSensorSources = new(sourceHeap) HydraulicOilSensorSources( _JetOilStatusGroupData );
    }

    void JetReverse::AddAllOptionalSources( Heap& sourceHeap )
    {
        AddLinearJetFeedbackSources( sourceHeap );
        AddHydraulicOilSources( sourceHeap );
    }


    void JetReverse::Tick()
    {
        // Tick Jet sources
        if ( _plinearJetFeedbackSources != nullptr )
        {
            SourceEvents eventFlags;
            _plinearJetFeedbackSources->OpenLoopReverseFeedback.Tick( eventFlags );
            _plinearJetFeedbackSources->ReverseFeedback.Tick( eventFlags );
            _plinearJetFeedbackSources->ClosedLoopControlIsOK.Tick( eventFlags );

            // NOTE: Check this HERE as it is relied on in code further down the chain...
            // This code should mimic the "PullUpdatedTriggerIfRelevant<>()" function, which filters out anything NOT bound to a Unit, and
            // we're only ever interested in changes to the Latched Source...
            if ( this->BoundUnit() != nullptr )
            {
                // 'Latched' Source is the CONTROL Feedback
                if ( eventFlags.LatchedSourceExpired )
                {
                    JetControlReverseFeedbackUpdated( *this, eventFlags );
                }
                // 'Deputy' Source is the INDICATION Feedback
                if ( eventFlags.DeputySourceExpired )
                {
                    SourceEvents eventsSubstitute;
                    eventsSubstitute.LatchedSourceExpired = eventFlags.DeputySourceExpired;
                    JetIndicationReverseFeedbackUpdated( *this, eventsSubstitute );
                }
            }
        }
        if ( _phydraulicOilSensorSources != nullptr )
        {
            SourceEvents eventFlags;

            _phydraulicOilSensorSources->OilLevel.Tick( eventFlags );
            _phydraulicOilSensorSources->OilPressure.Tick( eventFlags );
            _phydraulicOilSensorSources->OilTemperature.Tick( eventFlags );
            _phydraulicOilSensorSources->OilLevelOK.Tick( eventFlags );
            _phydraulicOilSensorSources->OilPressureOK.Tick( eventFlags );
            _phydraulicOilSensorSources->OilTemperatureOK.Tick( eventFlags );

            // Always Tick the PotentialSourceData LAST!
            _JetOilStatusGroupData.Tick();

            PullUpdatedTriggerIfRelevant<JetReverse>( JetHydraulicOilSensorsUpdated, *this, eventFlags );
        }
    }

    bool JetReverse::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit Jet sources
        return (
            ( _plinearJetFeedbackSources == nullptr ||
                ( visitor.Visit( _plinearJetFeedbackSources->OpenLoopReverseFeedback ) &&
                  visitor.Visit( _plinearJetFeedbackSources->ReverseFeedback ) &&
                  visitor.Visit( _plinearJetFeedbackSources->ClosedLoopControlIsOK ) )
                ) &&
            ( _phydraulicOilSensorSources == nullptr ||
                ( visitor.Visit( _phydraulicOilSensorSources->OilLevel ) &&
                  visitor.Visit( _phydraulicOilSensorSources->OilPressure ) &&
                  visitor.Visit( _phydraulicOilSensorSources->OilTemperature ) &&
                  visitor.Visit( _phydraulicOilSensorSources->OilLevelOK ) &&
                  visitor.Visit( _phydraulicOilSensorSources->OilPressureOK ) &&
                  visitor.Visit( _phydraulicOilSensorSources->OilTemperatureOK ) )
            ) );
    }

    IncDec JetReverse::ControlOpenLoopReverseFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->OpenLoopReverseFeedback.Value( IncDec::Invalid );
    }

    Signal JetReverse::LinearControlReverseFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->ReverseFeedback.Value( Signal::Error );
    }

    bool JetReverse::ControlClosedLoopControlIsOK()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->ClosedLoopControlIsOK.Value( false );
    }

    IncDec JetReverse::IndicationOpenLoopReverseFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->OpenLoopReverseFeedback.Deputy().value_or( ControlOpenLoopReverseFeedback() );
    }

    Signal JetReverse::LinearIndicationReverseFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->ReverseFeedback.Deputy().value_or( LinearControlReverseFeedback() );
    }


    // Source Updaters - Update Sources by processing incoming messages

    void JetReverse::UpdateJetFeedbackSources( const LinearJetFeedback& message,
                                               AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().JetReverse()
                                                        : nullptr;
        if ( (psourceOwner != nullptr) && (psourceOwner->_plinearJetFeedbackSources != nullptr) )
        {
            SourceEvents eventFlags;
            psourceOwner->_plinearJetFeedbackSources->OpenLoopReverseFeedback.Update( message.OpenLoopReverse, sourceNetwork, message.InControl, eventFlags );
            psourceOwner->_plinearJetFeedbackSources->ReverseFeedback.Update( message.Reverse, sourceNetwork, message.InControl, eventFlags );

            psourceOwner->_plinearJetFeedbackSources->ClosedLoopControlIsOK.Update( message.ReverseClosedLoopControlIsOK, sourceNetwork, message.InControl, eventFlags );
            // NOTE that 'OpenLoopControlIsOK' is currently unused, unexposed, and un-updated...

            // Notify users of potential changes
            // NOTE: Check this HERE as it is relied on in code further down the chain...
            // This code should mimic the "PullUpdatedTriggerIfRelevant<>()" function, which filters out anything NOT bound to a Unit, and
            // we're only ever interested in changes to the Latched Source...
            if ( psourceOwner->BoundUnit() != nullptr )
            {
                // 'Latched' Source is the CONTROL Feedback
                if ( eventFlags.LatchedSourceUpdated )
                {
                    JetControlReverseFeedbackUpdated( *psourceOwner, eventFlags );
                }
                // 'Deputy' Source is the INDICATION Feedback
                if ( eventFlags.DeputySourceUpdated )
                {
                    SourceEvents eventsSubstitute;
                    eventsSubstitute.LatchedSourceUpdated = eventFlags.DeputySourceUpdated;
                    eventsSubstitute.LatchedSourceInvalidated = eventFlags.DeputySourceInvalidated;
                    JetIndicationReverseFeedbackUpdated( *psourceOwner, eventsSubstitute );
                }
            }
        }
    }

    void JetReverse::UpdateJetOilSensors( const JetOilStatus& message,
                                          AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().JetReverse()
                                                        : nullptr;
        if ( (psourceOwner != nullptr) && (psourceOwner->_phydraulicOilSensorSources != nullptr) )
        {
            SourceEvents eventFlags;

            psourceOwner->_phydraulicOilSensorSources->OilLevel.Update( message.HydraulicOilLevel, sourceNetwork, eventFlags );
            psourceOwner->_phydraulicOilSensorSources->OilPressure.Update( message.HydraulicOilPressure, sourceNetwork, eventFlags );
            psourceOwner->_phydraulicOilSensorSources->OilTemperature.Update( message.HydraulicOilTemperature, sourceNetwork, eventFlags );
            psourceOwner->_phydraulicOilSensorSources->OilLevelOK.Update( message.HydraulicOilLevelOK, sourceNetwork, eventFlags );
            psourceOwner->_phydraulicOilSensorSources->OilPressureOK.Update( message.HydraulicOilPressureOK, sourceNetwork, eventFlags );
            psourceOwner->_phydraulicOilSensorSources->OilTemperatureOK.Update( message.HydraulicOilTemperatureOK, sourceNetwork, eventFlags );

            // Notify users of potential changes
            PullUpdatedTriggerIfRelevant<JetReverse>( JetHydraulicOilSensorsUpdated, *psourceOwner, eventFlags );
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
