/// Jet Steering.
/// Owns Sources for the Jet Steering interface (as well as the Bearing Sensors and RPM Sensor),
/// and is linked to a PropulsionLine ( which is bound to a Propulsion Control Unit or Combined Control Unit ) and may be bound to its own JCU
/// or CCU if present.
///

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/JetSteering.h"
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

    LinearJetSteeringFeedbackSources::LinearJetSteeringFeedbackSources( uint16_t timeout ) :
        OpenLoopSteeringFeedback( AVX3Types::DiagnosticCode::OpenLoopSteeringFeedback, timeout),
        SteeringFeedback( AVX3Types::DiagnosticCode::LinearJetSteeringFeedback, timeout ),
        ShaftSpeed( AVX3Types::DiagnosticCode::JetShaftSpeed, timeout ),
        ClosedLoopControlIsOK( AVX3Types::DiagnosticCode::SteeringClosedLoopControlIsOK, timeout )
    { }

    BearingOilSensorSources::BearingOilSensorSources( AVX3PotentialSourceData& groupedSourceData ) :
        OilLevel( AVX3Types::DiagnosticCode::BearingOilLevel, groupedSourceData ),
        OilPressure( AVX3Types::DiagnosticCode::BearingOilPressure, groupedSourceData ),
        OilTemperature( AVX3Types::DiagnosticCode::BearingOilTemperature, groupedSourceData ),
        OilLevelOK( AVX3Types::DiagnosticCode::BearingOilLevelOK, groupedSourceData ),
        OilPressureOK( AVX3Types::DiagnosticCode::BearingOilPressureOK, groupedSourceData ),
        OilTemperatureOK( AVX3Types::DiagnosticCode::BearingOilTemperatureOK, groupedSourceData )
    { }


    JetSteering::JetSteering() :
        _plinearJetFeedbackSources( nullptr ),
        _JetOilStatusGroupData(),
        _pbearingOilSensorSources( nullptr ),
        _pparent( nullptr )
    { }


    Source<IncDec>& JetSteering::OpenLoopSteeringFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->OpenLoopSteeringFeedback;
    }

    Source<Signal>& JetSteering::LinearSteeringFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->SteeringFeedback;
    }

    Source<RPM>& JetSteering::ShaftSpeed()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->ShaftSpeed;
    }

    Source<bool>& JetSteering::ClosedLoopControlIsOK()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->ClosedLoopControlIsOK;
    }

    Source<PercentageShort>& JetSteering::BearingOilLevel()
    {
        _TRACE_ASSERT_( _pbearingOilSensorSources != nullptr );
        return _pbearingOilSensorSources->OilLevel;
    }

    Source<PressureShort>& JetSteering::BearingOilPressure()
    {
        _TRACE_ASSERT_( _pbearingOilSensorSources != nullptr );
        return _pbearingOilSensorSources->OilPressure;
    }

    Source<TemperatureBipolarShortish>& JetSteering::BearingOilTemperature()
    {
        _TRACE_ASSERT_( _pbearingOilSensorSources != nullptr );
        return _pbearingOilSensorSources->OilTemperature;
    }

    Source<bool>& JetSteering::BearingOilLevelOK()
    {
        _TRACE_ASSERT_( _pbearingOilSensorSources != nullptr );
        return _pbearingOilSensorSources->OilLevelOK;
    }

    Source<bool>& JetSteering::BearingOilPressureOK()
    {
        _TRACE_ASSERT_( _pbearingOilSensorSources != nullptr );
        return _pbearingOilSensorSources->OilPressureOK;
    }

    Source<bool>& JetSteering::BearingOilTemperatureOK()
    {
        _TRACE_ASSERT_( _pbearingOilSensorSources != nullptr );
        return _pbearingOilSensorSources->OilTemperatureOK;
    }


    void JetSteering::AddLinearJetFeedbackSources( Heap& sourceHeap )
    {
        _plinearJetFeedbackSources = new(sourceHeap) LinearJetSteeringFeedbackSources( _FeedbackExpiryTime );
    }

    void JetSteering::AddBearingOilSources( Heap& sourceHeap )
    {
        _pbearingOilSensorSources = new(sourceHeap) BearingOilSensorSources( _JetOilStatusGroupData );
    }

    void JetSteering::AddAllOptionalSources( Heap& sourceHeap )
    {
        AddLinearJetFeedbackSources( sourceHeap );
        AddBearingOilSources( sourceHeap );
    }


    void JetSteering::Tick()
    {
        // Tick Jet sources
        if ( _plinearJetFeedbackSources != nullptr )
        {
            SourceEvents eventFlags;
            _plinearJetFeedbackSources->OpenLoopSteeringFeedback.Tick( eventFlags );
            _plinearJetFeedbackSources->SteeringFeedback.Tick( eventFlags );
            _plinearJetFeedbackSources->ShaftSpeed.Tick( eventFlags );
            _plinearJetFeedbackSources->ClosedLoopControlIsOK.Tick( eventFlags );

            // NOTE: Check this HERE as it is relied on in code further down the chain...
            // This code should mimic the "PullUpdatedTriggerIfRelevant<>()" function, which filters out anything NOT bound to a Unit, and
            // we're only ever interested in changes to the Latched Source...
            if ( this->BoundUnit() != nullptr )
            {
                // 'Latched' Source is the CONTROL Feedback
                if ( eventFlags.LatchedSourceExpired )
                {
                    JetControlSteeringFeedbackUpdated( *this, eventFlags );
                }
                // 'Deputy' Source is the INDICATION Feedback
                if ( eventFlags.DeputySourceExpired )
                {
                    SourceEvents eventsSubstitute;
                    eventsSubstitute.LatchedSourceExpired = eventFlags.DeputySourceExpired;
                    JetIndicationSteeringFeedbackUpdated( *this, eventsSubstitute );
                }
            }
        }
        if ( _pbearingOilSensorSources != nullptr )
        {
            SourceEvents eventFlags;

            _pbearingOilSensorSources->OilLevel.Tick( eventFlags );
            _pbearingOilSensorSources->OilPressure.Tick( eventFlags );
            _pbearingOilSensorSources->OilTemperature.Tick( eventFlags );
            _pbearingOilSensorSources->OilLevelOK.Tick( eventFlags );
            _pbearingOilSensorSources->OilPressureOK.Tick( eventFlags );
            _pbearingOilSensorSources->OilTemperatureOK.Tick( eventFlags );

            // Always Tick the PotentialSourceData LAST!
            _JetOilStatusGroupData.Tick();

            PullUpdatedTriggerIfRelevant<JetSteering>( JetBearingOilSensorsUpdated, *this, eventFlags );
        }
    }

    bool JetSteering::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit Jet sources
        return (
            ( _plinearJetFeedbackSources == nullptr ||
                ( visitor.Visit( _plinearJetFeedbackSources->OpenLoopSteeringFeedback ) &&
                  visitor.Visit( _plinearJetFeedbackSources->SteeringFeedback ) &&
                  visitor.Visit( _plinearJetFeedbackSources->ShaftSpeed ) &&
                  visitor.Visit( _plinearJetFeedbackSources->ClosedLoopControlIsOK ) )
            ) &&
            ( _pbearingOilSensorSources == nullptr ||
                ( visitor.Visit( _pbearingOilSensorSources->OilLevel ) &&
                  visitor.Visit( _pbearingOilSensorSources->OilPressure ) &&
                  visitor.Visit( _pbearingOilSensorSources->OilTemperature ) &&
                  visitor.Visit( _pbearingOilSensorSources->OilLevelOK ) &&
                  visitor.Visit( _pbearingOilSensorSources->OilPressureOK ) &&
                  visitor.Visit( _pbearingOilSensorSources->OilTemperatureOK ) )
            ) );
    }

    IncDec JetSteering::ControlOpenLoopSteeringFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->OpenLoopSteeringFeedback.Value( IncDec::Invalid );
    }

    Signal JetSteering::LinearControlSteeringFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->SteeringFeedback.Value( Signal::Error );
    }

    RPM JetSteering::ControlShaftSpeed()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->ShaftSpeed.Value( RPM::Error );
    }

    bool JetSteering::ControlClosedLoopControlIsOK()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->ClosedLoopControlIsOK.Value( false );
    }

    IncDec JetSteering::IndicationOpenLoopSteeringFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->OpenLoopSteeringFeedback.Deputy().value_or( ControlOpenLoopSteeringFeedback() );
    }

    Signal JetSteering::LinearIndicationSteeringFeedback()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->SteeringFeedback.Deputy().value_or( LinearControlSteeringFeedback() );
    }

    RPM JetSteering::IndicationShaftSpeed()
    {
        _TRACE_ASSERT_( _plinearJetFeedbackSources != nullptr );
        return _plinearJetFeedbackSources->ShaftSpeed.Deputy().value_or( ControlShaftSpeed() );
    }


    // Source Updaters - Update Sources by processing incoming messages

    void JetSteering::UpdateJetFeedbackSources( const LinearJetFeedback& message,
                                                AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().JetSteering()
                                                        : nullptr;
        if ( (psourceOwner != nullptr) && (psourceOwner->_plinearJetFeedbackSources != nullptr) )
        {
            SourceEvents eventFlags;
            psourceOwner->_plinearJetFeedbackSources->OpenLoopSteeringFeedback.Update( message.OpenLoopSteering, sourceNetwork, message.InControl, eventFlags );
            psourceOwner->_plinearJetFeedbackSources->SteeringFeedback.Update( message.Steering, sourceNetwork, message.InControl, eventFlags );

            psourceOwner->_plinearJetFeedbackSources->ShaftSpeed.Update( message.ShaftSpeed, sourceNetwork, message.InControl, eventFlags );
            psourceOwner->_plinearJetFeedbackSources->ClosedLoopControlIsOK.Update( message.SteeringClosedLoopControlIsOK, sourceNetwork, message.InControl, eventFlags );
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
                    JetControlSteeringFeedbackUpdated( *psourceOwner, eventFlags );
                }
                // 'Deputy' Source is the INDICATION Feedback
                if ( eventFlags.DeputySourceUpdated )
                {
                    SourceEvents eventsSubstitute;
                    eventsSubstitute.LatchedSourceUpdated = eventFlags.DeputySourceUpdated;
                    eventsSubstitute.LatchedSourceInvalidated = eventFlags.DeputySourceInvalidated;
                    JetIndicationSteeringFeedbackUpdated( *psourceOwner, eventsSubstitute );
                }
            }
        }
    }

    void JetSteering::UpdateJetOilSensors( const JetOilStatus& message,
                                           AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().JetSteering()
                                                        : nullptr;
        if ( (psourceOwner != nullptr) && (psourceOwner->_pbearingOilSensorSources != nullptr) )
        {
            SourceEvents eventFlags;
            psourceOwner->_pbearingOilSensorSources->OilLevel.Update( message.BearingOilLevel, sourceNetwork, eventFlags );
            psourceOwner->_pbearingOilSensorSources->OilPressure.Update( message.BearingOilPressure, sourceNetwork, eventFlags );
            psourceOwner->_pbearingOilSensorSources->OilTemperature.Update( message.BearingOilTemperature, sourceNetwork, eventFlags );
            psourceOwner->_pbearingOilSensorSources->OilLevelOK.Update( message.BearingOilLevelOK, sourceNetwork, eventFlags );
            psourceOwner->_pbearingOilSensorSources->OilPressureOK.Update( message.BearingOilPressureOK, sourceNetwork, eventFlags );
            psourceOwner->_pbearingOilSensorSources->OilTemperatureOK.Update( message.BearingOilTemperatureOK, sourceNetwork, eventFlags );

            // Notify users of potential changes
            PullUpdatedTriggerIfRelevant<JetSteering>( JetBearingOilSensorsUpdated, *psourceOwner, eventFlags );
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
