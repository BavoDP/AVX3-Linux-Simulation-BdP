/// Manages the Jet Setup process
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Caster.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJDataUtilities/Convert.h"

#include "Context.h"
#include "OperatingConditionManager.h"
#include "MuxManager.h"

#include "PropulsionControlParameters.h"
#include "PropulsionControlMeasurements.h"
#include "JetSetupMaster.h"

using HamJet::RTE::Diagnostics::Trace;

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::Comms;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Characteristics::Identity;


// Defines & Macros

namespace AVX3
{
    // Types

    // Local data
    SystemModel* JetSetupMaster::_psystemModel = nullptr;

    JetAxis JetSetupMaster::_measuringAxis( JetAxis::Reverse );
    CurrentBipolar JetSetupMaster::_reverseEndStopsStartingCurrentMinus( CurrentBipolar::Error );
    CurrentBipolar JetSetupMaster::_reverseEndStopsStartingCurrentPlus( CurrentBipolar::Error );
    CurrentBipolar JetSetupMaster::_reverseIDeadbandStartingCurrentMinus( CurrentBipolar::Error );
    CurrentBipolar JetSetupMaster::_reverseIDeadbandStartingCurrentPlus( CurrentBipolar::Error );
    CurrentBipolar JetSetupMaster::_steeringEndStopsStartingCurrentMinus( CurrentBipolar::Error );
    CurrentBipolar JetSetupMaster::_steeringEndStopsStartingCurrentPlus( CurrentBipolar::Error );
    CurrentBipolar JetSetupMaster::_steeringIDeadbandStartingCurrentMinus( CurrentBipolar::Error );
    CurrentBipolar JetSetupMaster::_steeringIDeadbandStartingCurrentPlus( CurrentBipolar::Error );

    // Procedure Result Callbacks
    JetSetupMaster::ProcedureResultCallback JetSetupMaster::_measureIDeadbandResultCallback( JetSetupMaster::MeasureIDeadbandResultCallback );
    JetSetupMaster::ProcedureResultCallback JetSetupMaster::_measureEndStopsResultCallback( JetSetupMaster::MeasureEndStopsResultCallback );

    // Commands & Commanders for the Slave Nodes
    AVX3Protocol::JetSetupParameterPairs JetSetupMaster::_jetSetupCommand;
    AVX3Protocol::JetSetupAxisMeasurementsParameterPairs JetSetupMaster::_jetAxisMeasurementCommand;
    NMEA2000::Commander JetSetupMaster::_slaveACommander;
    NMEA2000::Commander JetSetupMaster::_slaveBCommander;

    // Tracking the step status from the Slave (JCU or CCU)
    HamJet::RTE::Utilities::ChangeDetector<JetSetupResult> JetSetupMaster::_stepResult;

    // Jet Setup State Machines
    MeasureEndStopsSTM JetSetupMaster::_measureEndStopsSTM( _measuringAxis, _measureEndStopsResultCallback );
    MeasureIDeadbandSTM JetSetupMaster::_measureIDeadbandSTM( _measuringAxis, _measureIDeadbandResultCallback );
    JetSetupResult JetSetupMaster::_procedureResult( JetSetupResult::Measuring );


    // Local Functions

    // Class Implementation

    void JetSetupMaster::Init( SystemModel& systemModel )
    {
        _psystemModel = &systemModel;
    }

    void JetSetupMaster::HandleNewParametersLoaded()
    {
        // Reset the starting currents
        ReloadStartingCurrents();
    }

    void JetSetupMaster::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                  OperatingConditionSTM::State previous,
                                                                  OperatingConditionSTM::State current )
    {
        if ( current == OperatingConditionSTM::State::Stopped )
        {
            _measureEndStopsSTM.Stopped();
            _measureIDeadbandSTM.Stopped();
        }
        else
        {
            _measureEndStopsSTM.NotStopped();
            _measureIDeadbandSTM.NotStopped();

            // Reset the starting currents
            ReloadStartingCurrents();
        }
    }

    void JetSetupMaster::ReloadStartingCurrents()
    {
        {
            auto start = IsInRange( PropulsionControlParameters::JetSetupDefaultSteeringCurrent() ) ? Convert::TypeTo<CurrentBipolar>( PropulsionControlParameters::JetSetupDefaultSteeringCurrent() )
                                                                                                    : Convert::TypeTo<CurrentBipolar>( _DefaultStartingCurrent );
            _steeringEndStopsStartingCurrentMinus = _steeringIDeadbandStartingCurrentMinus = ( -1 * start );
            _steeringEndStopsStartingCurrentPlus = _steeringIDeadbandStartingCurrentPlus = ( start );
        }
        {
            auto start = IsInRange( PropulsionControlParameters::JetSetupDefaultReverseCurrent() ) ? Convert::TypeTo<CurrentBipolar>( PropulsionControlParameters::JetSetupDefaultReverseCurrent() )
                                                                                                   : Convert::TypeTo<CurrentBipolar>( _DefaultStartingCurrent );
            _reverseEndStopsStartingCurrentMinus = _reverseIDeadbandStartingCurrentMinus = ( -1 * start );
            _reverseEndStopsStartingCurrentPlus = _reverseIDeadbandStartingCurrentPlus = ( start );
        }
    }

    bool JetSetupMaster::HandleJetSetupCommand( const AVX3Protocol::JetSetupParameterPairs& fields,
                                                NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        if ( fields.Number() > 2 )
        {
            Trace::WriteLineIf( _Trace, "%s: Ignoring Command for SLAVE...", __FUNCTION__ );
            // This is a Command intended for the SLAVE - DO ABSOLUTELY NOTHING!!! Note that we may also be the Slave ourselves...
            // Returning 'true' will allow an ACK to be sent, and the Error Code will be whatever it already is
            // Base code defaults it to 'Not Supported' so at the very worst we will be sending a 'Not Supported' ACK, which seems reasonable...
            return true;
        }
        if ( OperatingConditionManager::OperatingCondition() != OperatingCondition::NonParticipating )
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
        }
        // We could also check for !HydraulicPowerManager::HydraulicPowerIsPresent() here, however the HydraulicPowerManager is currently
        // incapable of working correctly while non-Operational (as the Sources it depends on go NonFunctional). So just hope for the best.
        // See http://hamctl/trac/ticket/7027
        else if ( !( fields.Axis.IsRelevant() && fields.Measurement.IsRelevant() ) )
        {
            // Need both Axis and Measurement parameter pairs.
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        else if ( fields.Measurement.GetValue() == JetSetupMeasurement::Cancel )
        {
            Trace::WriteLineIf( _Trace, "%s: Command %s on %s", __FUNCTION__, ToString( fields.Measurement.GetValue() ),
                                                                              ToString( _measuringAxis ) );
            // Can be canceled at any time!
            _measureIDeadbandSTM.Cancelled();
            _measureEndStopsSTM.Cancelled();

            // Tell the slave to stop NOW!
            CommandJetSetup( JetSetupStep::Cancel );

            // Ack OK
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
        }
        else if ( ( fields.Axis.GetValue() != JetAxis::Steering ) &&
                  ( fields.Axis.GetValue() != JetAxis::Reverse ) )
        {
            // Not a valid Jet Axis
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else if ( _measureIDeadbandSTM.IsActiveRunning() || _measureEndStopsSTM.IsActiveRunning() )
        {
            // In Progress. Cannot start another one!
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
        }
        else
        {
            // Everything is awesome! Do that thang...
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

            _measuringAxis = fields.Axis.GetValue();

            switch ( fields.Measurement.GetValue() )
            {
            case JetSetupMeasurement::Cancel:
                // Should have been handled above.
                _DEBUG_ASSERT_( false );
                break;
            case JetSetupMeasurement::EndStops:
                _measureIDeadbandSTM.Cancelled();

                Trace::WriteLineIf( _Trace, "%s: Command %s on %s", __FUNCTION__, ToString( fields.Measurement.GetValue() ),
                                                                                  ToString( _measuringAxis ) );
                _measureEndStopsSTM.StartMeasurement( ( _measuringAxis == HJTypes::JetAxis::Reverse ) ? _reverseEndStopsStartingCurrentMinus
                                                                                                      : _steeringEndStopsStartingCurrentMinus,
                                                      ( _measuringAxis == HJTypes::JetAxis::Reverse ) ? _reverseEndStopsStartingCurrentPlus
                                                                                                      : _steeringEndStopsStartingCurrentPlus,
                // Note that this goes out as a Ratio as it uses the same transport as the incoming ratiometric Sensor Position.
                // BUT THEY ARE NOT THE SAME THING!!! This is actually a Percentage Unipolar 'Output' value hiding in the same field!!!
                                                      // Converting Percent (0.0 - 100.0) to a Ratio (0.0 - 1.0)
                                                      Convert::FractionTo<HJTypes::Ratio>( ( _measuringAxis == HJTypes::JetAxis::Reverse )
                                                                                                ? PropulsionControlMeasurements::ReverseMidPosition()
                                                                                                : PropulsionControlMeasurements::SteeringMidPosition(),
                                                                                            PercentageUnipolar::NominalMaximum) );
                JetSetupStarted();

                break;
            case JetSetupMeasurement::IDeadband:
                _measureEndStopsSTM.Cancelled();

                Trace::WriteLineIf( _Trace, "%s: Command %s on %s", __FUNCTION__, ToString( fields.Measurement.GetValue() ),
                                                                                  ToString( _measuringAxis ) );
                _measureIDeadbandSTM.StartMeasurement( ( _measuringAxis == HJTypes::JetAxis::Reverse ) ? _reverseIDeadbandStartingCurrentMinus
                                                                                                       : _steeringIDeadbandStartingCurrentMinus,
                                                       ( _measuringAxis == HJTypes::JetAxis::Reverse ) ? _reverseIDeadbandStartingCurrentPlus
                                                                                                       : _steeringIDeadbandStartingCurrentPlus,
                // Note that this goes out as a Ratio as it uses the same transport as the incoming ratiometric Sensor Position.
                // BUT THEY ARE NOT THE SAME THING!!! This is actually a Percentage Unipolar 'Output' value hiding in the same field!!!
                                                       // Converting Percent (0.0 - 100.0) to a Ratio (0.0 - 1.0)
                                                       Convert::FractionTo<HJTypes::Ratio>( ( _measuringAxis == HJTypes::JetAxis::Reverse )
                                                                                                ? PropulsionControlMeasurements::ReverseMidPosition()
                                                                                                : PropulsionControlMeasurements::SteeringMidPosition(),
                                                                                            PercentageUnipolar::NominalMaximum) );
                JetSetupStarted();

                break;
            default:
                // Unknown measurement.
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
                break;
            }

        }

        Trace::WriteLineIf( _Trace && (ack.PGNErrorCode != NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK),
                            "%s: Error = %s", __FUNCTION__, ToString( ack.PGNErrorCode ) );

        // This is a Command - we ALWAYS send an Ack
        return true;
    }

    void JetSetupMaster::HandleJetSetup( const AVX3Protocol::JetSetup& message,
                                         NetworkPortReference sourceNetwork,
                                         ISO11783Protocol::Address sourceAddress )
    {
        Node* psender = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( psender == nullptr )
        {
            // No matching "Trusted" node found.
            return;
        }

        PropulsionLine* ppropulsionline = _psystemModel->FindPropulsionLine( Context::PropulsionLineLocation() );

        if ( ppropulsionline != nullptr )
        {
            SystemFunction* pjetFunction = _measuringAxis == JetAxis::Reverse ? (SystemFunction*) ppropulsionline->JetReverse()
                                                                                : (SystemFunction*) ppropulsionline->JetSteering();
            // Check the Sender Unit...
            if ( pjetFunction != nullptr && ( &( psender->BaseUnit() ) != pjetFunction->BoundUnit() ) )
            {
                // Not from the expected JCU / CCU.
                return;
            }

            if ( psender->HasMux() )
            {
                bool resultChanged = false;
                _stepResult.DetectChange( resultChanged, message.Result );

                // Not interested in the result if STM is not running or our slave is working on it.
                if ( _measureEndStopsSTM.InRunning() && ( message.Result != JetSetupResult::Measuring) )
                {
                    if ( resultChanged && ( message.Step == JetSetupStep::FindMovement ) )
                    {
                        // Only handle FindMovementResult once on change.
                        _measureEndStopsSTM.HandleFindMovementResult( message.Result, message.Current );
                    }
                    else if ( message.Step == JetSetupStep::FindEndStop )
                    {
                        _measureEndStopsSTM.HandleFindEndStopResult( message.Result );
                    }
                    else if ( message.Step == JetSetupStep::CaptureEndStop )
                    {
                        _measureEndStopsSTM.HandleCaptureEndStopResult( message.Result, psender->NodeNumber() );
                    }
                    else if ( message.Step == JetSetupStep::GoToPosition )
                    {
                        _measureEndStopsSTM.HandleGoToPositionResult( message.Result );
                    }
                    else if ( message.Step == JetSetupStep::ReturnToMiddle )
                    {
                        // Deprecated
                    }
                    else
                    {
                        // Not handling other steps.
                    }
                }
                else if ( _measureIDeadbandSTM.InRunning() && ( message.Result != JetSetupResult::Measuring ) )
                {
                    // Only handle FindMovementResult once on change.
                    if ( resultChanged && ( message.Step == JetSetupStep::FindMovement ) )
                    {
                        _measureIDeadbandSTM.HandleFindMovementResult( message.Result, message.Current );
                    }
                    else if ( message.Step == JetSetupStep::GoToPosition )
                    {
                        _measureIDeadbandSTM.HandleGoToPositionResult( message.Result );
                    }
                    else if ( message.Step == JetSetupStep::ReturnToMiddle )
                    {
                        // Deprecated
                    }
                    else
                    {
                        // Not handling other steps.
                    }
                }
            }
            else
            {
                // Only handle the result from the non MUX owning node for CaptureEndStop step.
                if ( ( message.Step == JetSetupStep::CaptureEndStop ) && ( message.Result != JetSetupResult::Measuring ) )
                {
                    _measureEndStopsSTM.HandleCaptureEndStopResult( message.Result, psender->NodeNumber() );
                }
            }
        }
    }


    void JetSetupMaster::HandleGroupFunctionSuccess( NMEA2000::GroupFunction* pfunction )
    {
        if ( (pfunction == &_slaveACommander) || (pfunction == &_slaveBCommander) )
        {
            HandleCommandResult( pfunction->PGN(), true, (pfunction == &_slaveACommander) );
        }
    }

    void JetSetupMaster::HandleGroupFunctionError( NMEA2000::GroupFunction* pfunction )
    {
        if ( (pfunction == &_slaveACommander) || (pfunction == &_slaveBCommander) )
        {
            HandleCommandResult( pfunction->PGN(), false, (pfunction == &_slaveACommander) );
        }
    }

    void JetSetupMaster::HandleCommandResult( uint32_t pgn, bool success, bool isSlaveA )
    {
        Trace::WriteLineIf( _Trace, "%s: %s (%s)", __FUNCTION__, success ? "Success!" : "Failure :(", isSlaveA ? "From A" : "From B" );
        if ( success )
        {
            if ( pgn == AVX3Protocol::PGNJetSetupAxisMeasurements )
            {
                if ( isSlaveA )
                {
                    _measureIDeadbandSTM.NodeAApplySucceed();
                }
                else
                {
                    _measureIDeadbandSTM.NodeBApplySucceed();
                }
            }
        }
        else
        {
            if ( (pgn == AVX3Protocol::PGNJetSetupAxisMeasurements) || (pgn == AVX3Protocol::PGNJetSetup) )
            {
                _measureIDeadbandSTM.FailCommanding();
                _measureEndStopsSTM.FailCommanding();

                // Cancel both commanders.
                _slaveACommander.Cancel();
                _slaveBCommander.Cancel();
            }
        }
    }


    void JetSetupMaster::MeasureIDeadbandResultCallback( JetSetupResult result )
    {
        Trace::WriteLineIf( _Trace, "%s: result = %s", __FUNCTION__, ToString( result ) );
        _procedureResult = result;

        if ( result == JetSetupResult::Succeed )
        {
            // Update the EndStops starting current with the successfully measured IDeadband
            switch ( _measuringAxis )
            {
            case HJTypes::JetAxis::Reverse:
                _reverseEndStopsStartingCurrentMinus = _measureIDeadbandSTM.IDeadbandMinus();
                _reverseEndStopsStartingCurrentPlus = _measureIDeadbandSTM.IDeadbandPlus();
                break;
            case HJTypes::JetAxis::Steering:
                _steeringEndStopsStartingCurrentMinus = _measureIDeadbandSTM.IDeadbandMinus();
                _steeringEndStopsStartingCurrentPlus = _measureIDeadbandSTM.IDeadbandPlus();
                break;
            default:
                // Should not reach here
                _DEBUG_ASSERT_( false );
            }
        }

        CommandJetSetup( JetSetupStep::Finish );
    }

    void JetSetupMaster::MeasureEndStopsResultCallback( JetSetupResult result )
    {
        _procedureResult = result;
        CommandJetSetup( JetSetupStep::Finish );
    }


    bool JetSetupMaster::JetSetupInProgress()
    {
        return ( _measureEndStopsSTM.InRunning() || _measureIDeadbandSTM.InRunning() );
    }

    bool JetSetupMaster::CommandSlave( BaseProtocol::BaseParameterPairs& parameterPairs,
                                       AVX3Protocol::PGNumber pgNumber )
    {
        bool success = true;

        PropulsionLine* ppropulsionline = _psystemModel->FindPropulsionLine( Context::PropulsionLineLocation() );

        if ( ppropulsionline != nullptr )
        {
            SystemFunction* pjetFunction = _measuringAxis == JetAxis::Reverse ? (SystemFunction*) ppropulsionline->JetReverse()
                                                                                : (SystemFunction*) ppropulsionline->JetSteering();
            if ( pjetFunction != nullptr )
            {
                const JetControlUnit* pjcu = Caster::Cast<JetControlUnit>( pjetFunction->BoundUnit() );
                const CombinedControlUnit* pccu = Caster::Cast<CombinedControlUnit>( pjetFunction->BoundUnit() );
                const Node* pcontrolNodes[] = { nullptr, nullptr };
                if ( pjcu != nullptr )
                {
                    pcontrolNodes[0] = &( pjcu->ControlNodeA() );
                    pcontrolNodes[1] = &( pjcu->ControlNodeB() );
                }
                else if ( pccu != nullptr )
                {
                    pcontrolNodes[0] = &( pccu->ControlNodeA() );
                    pcontrolNodes[1] = &( pccu->ControlNodeB() );
                }
                else
                {
                    // Bugger...
                }
                for ( const Node* pcontrolNode : pcontrolNodes )
                {
                    if ( pcontrolNode == nullptr )
                    {
                        // Abort!
                        success = false;
                        break;
                    }
                    NMEA2000::Commander& commander = pcontrolNode->NodeNumber() == 0 ? _slaveACommander : _slaveBCommander;
                    // Kill any previously running start/cancel requests
                    commander.Cancel();
                    if ( (pcontrolNode->BaseUnit().UnitGUID() == NodeIdentity::UnitGUID()) &&
                         (pcontrolNode->NodeNumber() == NodeIdentity::NodeNumber()) )
                    {
                        // This is ME! I'm commanding myself!
                        NMEA2000Protocol::AcknowledgeGroupFunction ack;
                        ack.CommandedPGN = pgNumber;
                        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;

                        // 'Pack' the Parameters purely so the 'Number' gets set correctly..
                        (void)parameterPairs.Pack();
                        JetSetupCommandThyself( pgNumber, parameterPairs, ack );
                        HandleCommandResult( pgNumber,
                                             ( ack.PGNErrorCode == NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK ),
                                             ( &commander == &_slaveACommander ) );
                    }
                    else
                    {
                        if ( pcontrolNode->FirstPresentNetworkInfo() == nullptr )
                        {
                            // Abort!
                            success = false;
                            break;
                        }
                        commander.Start( pgNumber, *(NetworkService::Port( pcontrolNode->FirstPresentNetworkInfo()->NetworkID )),
                                         pcontrolNode->FirstPresentNetworkInfo()->NetworkID,
                                         pcontrolNode->FirstPresentNetworkInfo()->Address,
                                         &parameterPairs );
                    }
                }
            }
            else
            {
                // Fail!
                success = false;
            }
        }
        else
        {
            // Fail! Can't find local propulsion line from system model?!
            success = false;
        }
        Trace::WriteLineIf( _Trace, "%s: %u - %s", __FUNCTION__, (uint32_t)pgNumber, success ? "Success!" : "Failure :(" );
        return success;
    }

    bool JetSetupMaster::CommandJetSetup( JetSetupStep step,
                                          CurrentBipolar startingCurrent /* = HamJet::Types::CurrentBipolar::NotFitted */,
                                          CurrentBipolar stepSize /* = HamJet::Types::CurrentBipolar::NotFitted */ )
    {
        _jetSetupCommand.Clear();
        _jetSetupCommand.Measurement.SetValue( _measureEndStopsSTM.InRunning() ? JetSetupMeasurement::EndStops
                                                                               : JetSetupMeasurement::IDeadband );
        _jetSetupCommand.Step.SetValue( step );
        _jetSetupCommand.Axis.SetValue( _measuringAxis );
        _jetSetupCommand.Current.SetValue( startingCurrent );
        _jetSetupCommand.CurrentStepSize.SetValue( stepSize );
        _jetSetupCommand.SensorPosition.SetValue( Ratio::NotFitted );
        _jetSetupCommand.Result.SetValue( _procedureResult );

        return CommandSlave( _jetSetupCommand, AVX3Protocol::PGNJetSetup );
    }

    bool JetSetupMaster::CommandJetSetup( Ratio position )
    {
        _jetSetupCommand.Clear();
        _jetSetupCommand.Measurement.SetValue( _measureEndStopsSTM.InRunning() ? JetSetupMeasurement::EndStops
                                                                               : JetSetupMeasurement::IDeadband );
        _jetSetupCommand.Step.SetValue( JetSetupStep::GoToPosition );
        _jetSetupCommand.Axis.SetValue( _measuringAxis );
        _jetSetupCommand.Current.SetValue( CurrentBipolar::NotFitted );
        _jetSetupCommand.CurrentStepSize.SetValue( CurrentBipolar::NotFitted );
        _jetSetupCommand.SensorPosition.SetValue( position );
        _jetSetupCommand.Result.SetValue( _procedureResult );

        return CommandSlave( _jetSetupCommand, AVX3Protocol::PGNJetSetup );
    }
    bool JetSetupMaster::CommandJetAxisMeasurements( Current deadbandMinus, Current deadbandPlus )
    {
        _jetAxisMeasurementCommand.Clear();
        _jetAxisMeasurementCommand.Axis.SetValue( _measuringAxis );
        _jetAxisMeasurementCommand.MinusIdeadband.SetValue( deadbandMinus );
        _jetAxisMeasurementCommand.PlusIdeadband.SetValue( deadbandPlus );

        return CommandSlave( _jetAxisMeasurementCommand, AVX3Protocol::PGNJetSetupAxisMeasurements );
    }
}
