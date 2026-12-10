/// Manages the jet setup process
///

// Includes


#include "JetSetupSlave.h"
#include "JetAxesManager.h"

#include "Context.h"
#include "OperatingConditionManager.h"
#include "MuxManager.h"

#include "HJNetworkComms/NetworkService.h"

#include "AVX3Protocol/Protocol.h"

#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"

using HamJet::RTE::Diagnostics::Trace;

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Math;
using namespace HamJet::Protocols;
using namespace HamJet::Comms;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE::Patterns;


// Defines & Macros

namespace AVX3
{
    // Types

    // Local data

    JetAxis JetSetupSlave::_measuringAxis( JetAxis::Reverse );
    Ratio JetSetupSlave::_recordedSensorValue( Ratio::Error );

    JetSetupMeasurement JetSetupSlave::_activeProcedure( JetSetupMeasurement::Cancel );
    JetSetupStep JetSetupSlave::_activeStep( JetSetupStep::Cancel );

    Function<void, JetSetupResult> JetSetupSlave::_findMovementResultCallback( JetSetupSlave::StepResultCallback );
    Function<void, JetSetupResult> JetSetupSlave::_findEndStopResultCallback( JetSetupSlave::StepResultCallback );
    Function<void, JetSetupResult> JetSetupSlave::_captureEndStopResultCallback( JetSetupSlave::StepResultCallback );
    Function<void, JetSetupResult> JetSetupSlave::_goToPositionResultCallback( JetSetupSlave::StepResultCallback );

    // Jet Setup Slave Action State Machines
    FindMovementSTM JetSetupSlave::_findMovementSTM( _measuringAxis, _findMovementResultCallback);
    FindEndStopSTM JetSetupSlave::_findEndStopSTM( _measuringAxis, _findEndStopResultCallback );
    CaptureEndStopSTM JetSetupSlave::_captureEndStopSTM( _measuringAxis, _captureEndStopResultCallback );
    GoToPositionSTM JetSetupSlave::_goToPositionSTM( _measuringAxis, _goToPositionResultCallback );

    // Report JetSetup Status
    JetSetup JetSetupSlave::_jetSetup;
    RateLimitedSender JetSetupSlave::_jetSetupSender;

    bool JetSetupSlave::_jetSetupInProgress(false);
    JetSetupResult JetSetupSlave::_lastStepResult( JetSetupResult::Measuring );

    // Local Functions

    // Class Implementation

    void JetSetupSlave::HandlePropulsionLineModeUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags )
    {
        if ( propulsionLine.BoundLocation() != Context::PropulsionLineLocation() )
        {
            // Don't care what other propulsion line is doing.
            return;
        }

        _jetSetupInProgress = propulsionLine.JetSetupInProgress().Value( false );
        if ( !_jetSetupInProgress )
        {
            _activeProcedure = JetSetupMeasurement::Cancel;
            _activeStep = JetSetupStep::Cancel;
        }
    }

    void JetSetupSlave::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                   OperatingConditionSTM::State previous,
                                                                   OperatingConditionSTM::State current )
    {
        // System changed to not Stopped. Cancel all state machines!
        if ( current != OperatingConditionSTM::State::Stopped )
        {
            CancelAllStateMachines();
        }
    }

    bool JetSetupSlave::HandleJetSetupCommand( const AVX3Protocol::JetSetupParameterPairs& fields,
                                               NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        if ( (fields.Number() == 2) && fields.Axis.IsRelevant() && fields.Measurement.IsRelevant() )
        {
            Trace::WriteLineIf( _Trace, "%s: Ignoring Command for MASTER...", __FUNCTION__ );
            // This is a Command intended for the MASTER - DO ABSOLUTELY NOTHING!!!  Note that we may also be the Master ourselves...
            // Returning 'true' will allow an ACK to be sent, and the Error Code will be whatever it already is
            // Base code defaults it to 'Not Supported' so at the very worst we will be sending a 'Not Supported' ACK, which seems reasonable...
            return true;
        }
        if ( OperatingConditionManager::OperatingCondition() != OperatingCondition::NonParticipating )
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
        }
        else if ( fields.Number() < fields.MaxNumber() )
        {
            // Incomplete command - not all fields specified
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        else if ( ( fields.Axis.GetValue() != JetAxis::Steering ) &&
                  ( fields.Axis.GetValue() != JetAxis::Reverse ) )
        {
            // Not a valid Jet Axis
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            // Everything is awesome! Do that thang...
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
            _measuringAxis = fields.Axis.GetValue();
            _activeProcedure = fields.Measurement.GetValue();
            _activeStep = fields.Step.GetValue();
            auto& supervisor = MeasuringAxisSupervisor();
            bool supervisorHasHighAndLow = IsInRange( supervisor.High ) && IsInRange( supervisor.Low );

            switch ( fields.Step.GetValue() )
            {
            case JetSetupStep::Cancel:
            case JetSetupStep::Finish:
                Trace::WriteLineIf( _Trace, "%s: Command %s", __FUNCTION__, ToString( fields.Step.GetValue() ) );

                // Expire the current immediately!
                JetAxesManager::ApplyCurrentPulse( JetAxis::Reverse, CurrentBipolar( 0 ), TimeInterval( 0 ) );
                JetAxesManager::ApplyCurrentPulse( JetAxis::Steering, CurrentBipolar( 0 ), TimeInterval( 0 ) );

                CancelAllStateMachines();

                // Publish the result.
                _jetSetup.Result = fields.Result.GetValue();
                break;
            case JetSetupStep::FindEndStop:
                // FIRST - Check we have everything we need...
                if ( supervisorHasHighAndLow )
                {
                    Trace::WriteLineIf( _Trace, "%s: Command %s on %s -> %s", __FUNCTION__, ToString( fields.Step.GetValue() ),
                                                                                            ToString( _measuringAxis ),
                                                                                            MuxManager::HaveMux() ? "Start" : "NoMux" );
                    if ( MuxManager::HaveMux() )
                    {
                        _findEndStopSTM.StartStep( fields.Current.GetValue(), Convert::IntegerTo<TimeInterval>( _MeasureEndStopsPulseTime ) );
                    }
                    else
                    {
                        // We don't have the Mux! We pretend we've done it all just fine...
                    }
                }
                else
                {
                    // FAIL!
                    ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
                }
                break;
            case JetSetupStep::FindMovement:
                // FIRST - Check we have everything we need...
                if ( supervisorHasHighAndLow )
                {
                    Trace::WriteLineIf( _Trace, "%s: Command %s on %s @ %.3f => %s", __FUNCTION__, ToString( fields.Step.GetValue() ),
                                                                                               ToString( _measuringAxis ),
                                                                                               Convert::ToFloat( fields.Current.GetValue() ),
                                                                                               MuxManager::HaveMux() ? "Start" : "NoMux" );
                    if ( MuxManager::HaveMux() )
                    {
                        _findMovementSTM.StartStep( fields.Current.GetValue(), fields.CurrentStepSize.GetValue(),
                                                    _activeProcedure == JetSetupMeasurement::EndStops ? Convert::IntegerTo<TimeInterval>( _MeasureEndStopsPulseTime )
                                                                                                      :  Convert::IntegerTo<TimeInterval>( _MeasureIDeadbandPulseTime ) );
                    }
                    else
                    {
                        // We don't have the Mux! We pretend we've done it all just fine...
                    }
                }
                else
                {
                    // FAIL!
                    ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
                }
                break;
            case JetSetupStep::CaptureEndStop:
                Trace::WriteLineIf( _Trace, "%s: Command %s on %s", __FUNCTION__, ToString( fields.Step.GetValue() ),
                                                                                  ToString( _measuringAxis ) );
                _captureEndStopSTM.StartStep( fields.Current.GetValue() );
                break;
            case JetSetupStep::GoToPosition:
                Trace::WriteLineIf( _Trace, "%s: Command %s on %s => %u", __FUNCTION__, ToString( fields.Step.GetValue() ),
                                                                                        ToString( _measuringAxis ),
                                                                                        fields.SensorPosition.GetValue().BaseValue() );
                if ( MuxManager::HaveMux() )
                {
                    // Note that this comes in as a Ratio as it uses the same transport as the outgoing ratiometric Sensor Position.
                    // BUT THEY ARE NOT THE SAME THING!!! This is actually a Percentage Unipolar 'Output' value hiding in the same field!!!
                    auto target = Convert::TypeTo<Position>( fields.SensorPosition.GetValue() );
                    _goToPositionSTM.StartStep( target );
                }
                else
                {
                    // We don't have the Mux! We pretend we've done it all just fine...
                }
                break;
            case JetSetupStep::ReturnToMiddle:
                // Deprecated
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NotSupported;
                break;

            default:
                // Unknown step.
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
                break;
            }
        }
        Trace::WriteLineIf( _Trace && (ack.PGNErrorCode != NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK),
                            "%s: Error = %s", __FUNCTION__, ToString( ack.PGNErrorCode ) );

        // This is a Command - we ALWAYS send an Ack
        return true;
    }

    void JetSetupSlave::StepResultCallback( JetSetupResult result )
    {
        Trace::WriteLineIf( _Trace, "%s: result = %d", __FUNCTION__, (int32_t)result );
        // Capture the result.
        _lastStepResult = result;
    }

    JetAxisSupervisorSTM& JetSetupSlave::MeasuringAxisSupervisor()
    {
        return ( _measuringAxis == JetAxis::Steering ) ? JetAxesManager::Steering : JetAxesManager::Reverse;
    }

    void JetSetupSlave::ApplyCurrentPulse( CurrentBipolar current, TimeInterval time )
    {
        // Record position first.
        _recordedSensorValue = JetAxisSensorValue();
        Trace::WriteLineIf( _Trace, "Position Recorded at %.2f", Convert::ToFloat( _recordedSensorValue ) );

        Trace::WriteLineIf( _Trace, "Applying %s Current Pulse %.3f A for %.2f s", ToString( _measuringAxis ),
                            Convert::ToFloat( current ), Convert::ToFloat( time ) );
        JetAxesManager::ApplyCurrentPulse( _measuringAxis, current, time );
    }


    void JetSetupSlave::TickJetSetup( bool lastAppliedCurrentExpired )
    {
        // Figures out what's going on and triggers the appropriate event!
        JetAxisSupervisorSTM& supervisor = MeasuringAxisSupervisor();

        // Check jet axis movement.
        if ( MuxManager::HaveMux() && IsInRange( _recordedSensorValue ) && IsInRange( supervisor.SensorValue ) )
        {
            int32_t moveThreshold = ( supervisor.High - supervisor.Low ) / 100;
            int32_t movedDistance = ( int32_t )supervisor.SensorValue - ( int32_t )_recordedSensorValue;

            if ( Abs( movedDistance ) >= moveThreshold )
            {
                // Moved? check direction.
                if ( ( ( movedDistance > 0 ) && _jetSetup.Current > 0 ) ||
                     ( ( movedDistance < 0 ) && _jetSetup.Current < 0 ) )
                {
                    Trace::WriteLineIf( _Trace && _findMovementSTM.InRunning(), "%s: Moved! ( Abs( %d ) >= %d )", __FUNCTION__, movedDistance, moveThreshold );
                    _findMovementSTM.Moved();
                }
                else
                {
                    // Wrong direction!
                    _findMovementSTM.FailedWrongDirection();
                }

                // CheckTooFarFromMiddle only if we are measuring IDeadband.
                if ( _activeProcedure == JetSetupMeasurement::IDeadband )
                {
                    _findMovementSTM.CheckTooFarFromMiddle( supervisor.SensorValue, supervisor.Low, supervisor.High );
                }
            }
            else if ( lastAppliedCurrentExpired )
            {
                // Need to wait for current expired so we can say the last applied current did NOT move the jet.
                _findEndStopSTM.NotMoved();
            }
            else
            {
            }
        }

        // Handle current expired.
        if ( lastAppliedCurrentExpired )
        {
            _findMovementSTM.CurrentTimeout();
            _findEndStopSTM.CurrentTimeout();
            _captureEndStopSTM.CurrentTimeout();
            _goToPositionSTM.CurrentTimeout();
        }

        // Check position.
        // Need to translate the raw ratiometric Sensor Position to a PV (Linearise!)
        _goToPositionSTM.CheckAtPosition( supervisor.GetPositionFromSensorReading( supervisor.SensorValue ) );

        // Send JetSetup message
        if ( JetSetupSlave::JetSetupInProgress() )
        {
            _jetSetup.Measurement = _activeProcedure;
            _jetSetup.Axis = _measuringAxis;
            _jetSetup.SensorPosition = JetAxisSensorValue();
            _jetSetup.Step = _activeStep;

            _jetSetup.Result = _lastStepResult;

            if ( !MuxManager::HaveMux() )
            {
                _jetSetup.Current = CurrentBipolar::NotFitted;
            }

            if ( Running() )
            {
                JetAxisController& controller = supervisor.Controller;
                _jetSetup.Current = controller.DriveCurrent();
                _jetSetup.Result = JetSetupResult::Measuring;
            }
            else
            {
                // Leave the current if not running. This gives the master a chance to capture the step result.
            }

            // This field is not used here.
            _jetSetup.CurrentStepSize = CurrentBipolar::NotFitted;
            // Send as 'changed' when we are Running OR we are signalling 'Success' (this function is called by JetAxesManager when stepping
            // the axis supervisors IF a Jet Setup is in progress)
            if ( _jetSetupSender.Send( &_jetSetup, (Running() || (_jetSetup.Result == JetSetupResult::Succeed)) ) )
            {
                (void)Network::NetworkService::Loopback( _jetSetup );
            }
        }
    }

    Ratio JetSetupSlave::JetAxisSensorValue()
    {
        return MeasuringAxisSupervisor().SensorValue;
    }

    bool JetSetupSlave::Running()
    {
        return _findMovementSTM.InRunning() || _findEndStopSTM.InRunning() || _captureEndStopSTM.InRunning() || _goToPositionSTM.InRunning();
    }

    void JetSetupSlave::CancelAllStateMachines()
    {
        // Cancel all STMs!
        _findMovementSTM.Cancelled();
        _findEndStopSTM.Cancelled();
        _captureEndStopSTM.Cancelled();
        _goToPositionSTM.Cancelled();

        // NOTE: Capture End Stop STM remembers the last captured end stops. Make sure to clear these values on cleanup!
        _captureEndStopSTM.ResetMeasuredValues();
    }
}
