/// Controls the operator jet setup measurement process
///

#include "JetSetupController.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Utilities.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HJNetworkComms/NetworkService.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "AVX3SystemModel/Caster.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::Data::Utilities::Convert;
using namespace HamJet::RTE::Diagnostics;

float JetSetupController::_positionFeedback0( NAN );
float JetSetupController::_positionFeedback1( NAN );

Commander JetSetupController::_commander;
AVX3Protocol::JetSetupParameterPairs JetSetupController::_jetSetupFields;

AVX3Protocol::JetSetupShaftEngagementOutputParameterPairs JetSetupController::_jetSetupShaftEngagementFields;

Requestor JetSetupController::_requestorA;
Requestor JetSetupController::_requestorB;
AVX3Protocol::JetSetupAxisMeasurementsParameterPairs JetSetupController::_jetSetupAxisMeasurementsFields;

JetSetupController::PositionMeasurement JetSetupController::_node0Position[JetSetupController::AxisCount];
JetSetupController::PositionMeasurement JetSetupController::_node1Position[JetSetupController::AxisCount];
JetSetupController::DeadbandMeasurement JetSetupController::_node0Deadband[JetSetupController::AxisCount];

PropulsionLineLocation JetSetupController::_stageLocation;
JetAxis JetSetupController::_stageAxis;
JetSetupController::JetSetupStageState JetSetupController::_state( JetSetupController::JetSetupStageState::Finish );
JetSetupResult JetSetupController::_result;

void JetSetupController::PositionMeasurement::AssignFrom( const AVX3Protocol::JetSetupAxisMeasurements& message )
{
    High = ToFloat( message.HighPoint ) * 100.0f;
    Mid = ToFloat( message.Centre ) * 100.0f;
    Low = ToFloat( message.LowPoint ) * 100.0f;
}

void JetSetupController::DeadbandMeasurement::AssignFrom( const AVX3Protocol::JetSetupAxisMeasurements& message )
{
    Plus = ToFloat( message.PlusIdeadband );
    Minus = ToFloat( message.MinusIdeadband );
}

void JetSetupController::Tick()
{
    // Clear the position feedback when not measuring.
    if ( ( _state != JetSetupStageState::MeasuringEndStops ) &&
         ( _state != JetSetupStageState::MeasuringIDeadband ) )
    {
        _positionFeedback0 = NAN;
        _positionFeedback1 = NAN;
    }
}

void JetSetupController::SetStage( PropulsionLineLocation location, JetAxis axis )
{
    _stageLocation = location;
    _stageAxis = axis;

    // Reset the retrieved measurement values when setting the stage.
    for ( PositionMeasurement& measurement : _node0Position )
    {
        measurement = PositionMeasurement();
    }
    for ( PositionMeasurement& measurement : _node1Position )
    {
        measurement = PositionMeasurement();
    }
    for ( DeadbandMeasurement& measurement : _node0Deadband )
    {
        measurement = DeadbandMeasurement();
    }
}

void JetSetupController::SetStateReady()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );

    _state = JetSetupStageState::Ready;
}

void JetSetupController::SetStateEnteringSetup()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );

    _state = JetSetupStageState::EnteringSetup;
}


void JetSetupController::StartJetSetup()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );

    auto* ppropulsionLine = GetPropulsionLine( _stageLocation );

    // Only start jet setup when ready...
    if ( ppropulsionLine != nullptr &&
         _state == JetSetupStageState::Ready )
    {
        if ( ppropulsionLine->ShaftEngagementControlIsFitted() )
        {
            // We have *shaft engagement control* if we have either a gearbox or an electric machine. These cases need to be
            // commanded to engage the shaft.
            CommandToDrive();
        }
        else
        {
            // Otherwise the shaft is always engaged, so go to the next step immediately.
            HandleJetShaftEngaged();
        }
    }
}

void JetSetupController::CancelJetSetup()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );

    _state = JetSetupStageState::Ready;
    CommandJetSetup( JetSetupMeasurement::Cancel );
}

void JetSetupController::Abort()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );

    _state = JetSetupStageState::Finish;
    _result = JetSetupResult::FailedCommanding;
}

void JetSetupController::HandleGroupFunctionSuccess( GroupFunction* pfunction )
{
    if ( pfunction->PGN() == AVX3Protocol::PGNJetSetupShaftEngagementOutput )
    {
        Trace::WriteLineIf( _Trace, __FUNCTION__ );
        HandleJetShaftEngaged();
    }
}

void JetSetupController::HandleGroupFunctionError( GroupFunction * pfunction )
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );

    // Measurement request failed, simply cancel the request and move on.
    if ( pfunction == &_requestorA )
    {
        Trace::WriteLineIf( _Trace, "requestorA: %s", ToString( _requestorA.LastError() ) );
        _requestorA.Cancel();
    }
    else if ( pfunction == &_requestorB )
    {
        Trace::WriteLineIf( _Trace, "requestorB: %s", ToString( _requestorB.LastError() ) );
        _requestorB.Cancel();
    }
    else if ( pfunction == &_commander )
    {
        // Command failed, fail the measurement stage.
        Trace::WriteLineIf( _Trace, "commander: %s", ToString( _commander.LastError() ) );
        _state = JetSetupStageState::Finish;
        _result = JetSetupResult::FailedCommanding;
    }
    else
    {
        // Ignore. Not for us.
    }

    if ( ( ( pfunction == &_requestorA ) || ( pfunction == &_requestorB ) ) &&
         ( _requestorA.State() != GroupFunction::StateType::Running ) &&
         ( _requestorB.State() != GroupFunction::StateType::Running ) )
    {
        // If it is the steering measurements request that has failed
        // then kick-off the request for reverse measurements
        if ( _jetSetupAxisMeasurementsFields.Axis.GetValue() == JetAxis::Steering )
        {
            RequestJetAxisMeasurements( JetAxis::Reverse );
        }
    }
}


void JetSetupController::HandleJetSetupMessage( const AVX3Protocol::JetSetup & message,
                                                NetworkPortReference sourceNetwork,
                                                ISO11783Protocol::Address sourceAddress )
{
    if ( ( _state <= JetSetupStageState::RequestDrive ) || ( _state >= JetSetupStageState::Finish ) )
    {
        // Do nothing!
        return;
    }

    auto* pnode = NodeTracker::Find( sourceAddress, sourceNetwork );
    auto* ppropulsionLine = GetPropulsionLine( _stageLocation );
    if ( (pnode != nullptr) && (ppropulsionLine != nullptr) )
    {
        SystemFunction* pjetFunction = _stageAxis == JetAxis::Reverse ? (SystemFunction*)ppropulsionLine->JetReverse()
                                                                      : (SystemFunction*)ppropulsionLine->JetSteering();
        // Find the source Unit.
        if ( (pjetFunction != nullptr) && (pjetFunction->BoundUnit() != nullptr) && (&(pnode->BaseUnit()) == pjetFunction->BoundUnit()) )
        {
            // From the expected JCU / CCU
            // Get position feedback.
            if ( pnode->NodeNumber() == NodeNumber( 0 ) )
            {
                _positionFeedback0 = ToFloat( message.SensorPosition ) * 100;
            }
            else if ( pnode->NodeNumber() == NodeNumber( 1 ) )
            {
                _positionFeedback1 = ToFloat( message.SensorPosition ) * 100;
            }
            else
            {
                _DEBUG_ASSERT_(false);
            }

            if ( pnode->HasMux() && ( message.Step == JetSetupStep::Finish ) )
            {
                _result = message.Result;
                if ( _result == JetSetupResult::Succeed )
                {
                    if ( ( message.Measurement == JetSetupMeasurement::IDeadband ) && ( _state == JetSetupStageState::MeasuringIDeadband ) )
                    {
                        // Start measuring end stops after Ideadband.
                        _state = JetSetupStageState::MeasuringEndStops;
                        CommandJetSetup( JetSetupMeasurement::EndStops );
                    }
                    else if ( message.Measurement == JetSetupMeasurement::EndStops && ( _state == JetSetupStageState::MeasuringEndStops ) )
                    {
                        // Done both measurements.
                        _state = JetSetupStageState::Finish;
                        CommandJetSetup( JetSetupMeasurement::Cancel );
                    }
                    else
                    {
                        // Ignore the message if you are in the wrong state for the measurement
                    }
                }
                else
                {
                    // Failed.
                    _state = JetSetupStageState::Finish;
                    CommandJetSetup( JetSetupMeasurement::Cancel );
                }
            }
        }
    }
}

void JetSetupController::CommandToDrive()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );

    _state = JetSetupStageState::RequestDrive;

    // PENDING: We give-up trying to engage the shaft after this fixed timeout. We might need this to be
    // configurable in the future.
    const auto engagementTimeout = HJTypes::TimeInterval::FromConstant( 30 );

    _jetSetupShaftEngagementFields.Clear();
    _jetSetupShaftEngagementFields.ShaftEngagement.SetValue( GearboxState::Drive );
    _jetSetupShaftEngagementFields.EngagementFailureTimeout.SetValue( engagementTimeout );

    CommandMuxOwningPropulsionControllerNode( &_jetSetupShaftEngagementFields, AVX3Protocol::PGNJetSetupShaftEngagementOutput );
}

void JetSetupController::CommandJetSetup( JetSetupMeasurement measurement )
{
    Trace::WriteLineIf( _Trace, "%s: Axis=%s, Measurement=%s", __FUNCTION__, ToString(_stageAxis), ToString(measurement) );

    _jetSetupFields.Clear();
    _jetSetupFields.Axis.SetValue( _stageAxis );
    _jetSetupFields.Measurement.SetValue( measurement );

    CommandMuxOwningPropulsionControllerNode( &_jetSetupFields, AVX3Protocol::PGNJetSetup );
}

bool JetSetupController::RequestJetAxisMeasurements( JetAxis axis )
{
    Trace::WriteLineIf( _Trace, "%s(%s)", __FUNCTION__, ToString(axis) );

    bool jetAxisMeasurementsRequested = false;

    _jetSetupAxisMeasurementsFields.Clear();
    _jetSetupAxisMeasurementsFields.Axis.SetValue( axis );

    PropulsionLine* ppropulsionLine = GetPropulsionLine( _stageLocation );

    if ( ppropulsionLine != nullptr )
    {
        // Only try to start the retrieval if the P-Line actually has that Axis - otherwise bang out early and return false...
        SystemFunction* pjetAxisFunction = ( axis == JetAxis::Reverse ) ? HJTypes::Utilities::RoleHasReverse( ppropulsionLine->Role() ) ? (SystemFunction*)ppropulsionLine->JetReverse()
                                                                                                                                        : nullptr
                                                                        : HJTypes::Utilities::RoleHasSteering( ppropulsionLine->Role() ) ? (SystemFunction*)ppropulsionLine->JetSteering()
                                                                                                                                         : nullptr;
        if ( ( pjetAxisFunction != nullptr ) &&
             ( pjetAxisFunction->BoundUnit() != nullptr ) )
        {
            const NodeNetworkInfo* pnetworkInfoA = nullptr;
            const NodeNetworkInfo* pnetworkInfoB = nullptr;
            const JetControlUnit* pjcu = Caster::Cast<JetControlUnit>( pjetAxisFunction->BoundUnit() );
            const CombinedControlUnit* pccu = Caster::Cast<CombinedControlUnit>( pjetAxisFunction->BoundUnit() );

            if ( pjcu != nullptr )
            {
                pnetworkInfoA = pjcu->ControlNodeA().FirstPresentNetworkInfo();
                pnetworkInfoB = pjcu->ControlNodeB().FirstPresentNetworkInfo();
            }
            else if ( pccu != nullptr )
            {
                pnetworkInfoA = pccu->ControlNodeA().FirstPresentNetworkInfo();
                pnetworkInfoB = pccu->ControlNodeB().FirstPresentNetworkInfo();
            }
            else
            {
                // Unknown Unit Type providing the Jet Axis Function
            }

            if ( pnetworkInfoA != nullptr )
            {
                // Kill any previously running start/cancel requests
                _requestorA.Cancel();

                NetworkPort* pport = NetworkService::Port( pnetworkInfoA->NetworkID );

                _requestorA.Start( AVX3Protocol::PGNJetSetupAxisMeasurements, *pport,
                                   pnetworkInfoA->NetworkID, pnetworkInfoA->Address, &_jetSetupAxisMeasurementsFields );

                jetAxisMeasurementsRequested = true;
            }
            if ( pnetworkInfoB != nullptr )
            {
                // Kill any previously running start/cancel requests
                _requestorB.Cancel();

                NetworkPort* pport = NetworkService::Port( pnetworkInfoB->NetworkID );

                _requestorB.Start( AVX3Protocol::PGNJetSetupAxisMeasurements, *pport,
                                   pnetworkInfoB->NetworkID, pnetworkInfoB->Address, &_jetSetupAxisMeasurementsFields );

                jetAxisMeasurementsRequested = true;
            }
        }
    }

    return jetAxisMeasurementsRequested;
}

JetSetupController::PositionMeasurement JetSetupController::Node0Position( HamJet::Types::HJTypes::JetAxis axis )
{
    PositionMeasurement defaultMeasurement;
    return ( ( uint32_t )axis < AxisCount ? _node0Position[ (uint32_t) axis ] : defaultMeasurement );
}

JetSetupController::PositionMeasurement JetSetupController::Node1Position( HamJet::Types::HJTypes::JetAxis axis )
{
    PositionMeasurement defaultMeasurement;
    return ( ( uint32_t )axis < AxisCount ? _node1Position[( uint32_t )axis] : defaultMeasurement );
}

JetSetupController::DeadbandMeasurement JetSetupController::Node0Deadband( HamJet::Types::HJTypes::JetAxis axis )
{
    DeadbandMeasurement defaultMeasurement;
    return ( ( uint32_t )axis < AxisCount ? _node0Deadband[( uint32_t )axis] : defaultMeasurement );
}

void JetSetupController::HandleJetSetupAxisMeasurements( const AVX3Protocol::JetSetupAxisMeasurements & message,
                                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         ISO11783Protocol::Address sourceAddress )
{
    // Is this a response to a running Request A?
    if ( _requestorA.State() == GroupFunction::StateType::Running &&
         _requestorA.NetworkPortReference() == sourceNetwork &&
         _requestorA.Address() == sourceAddress )
    {
        _requestorA.Done();

        _node0Position[( uint32_t )message.Axis].AssignFrom( message );
        _node0Deadband[( uint32_t )message.Axis].AssignFrom( message );
    }
    // Is this a response to a running Request B?
    else if ( _requestorB.State() == GroupFunction::StateType::Running &&
              _requestorB.NetworkPortReference() == sourceNetwork &&
              _requestorB.Address() == sourceAddress )
    {
        _requestorB.Done();

        _node1Position[( uint32_t )message.Axis].AssignFrom( message );
        // Deadband values are from requestor A.
    }
    else
    {
        // Not expecting to receive any measurement messages if both requestors are not running.
        _DEBUG_ASSERT_( false );
    }

    if ( ( _requestorA.State() != GroupFunction::StateType::Running ) &&
         ( _requestorB.State() != GroupFunction::StateType::Running ) )
    {
        // Done the steering measurements request.
        if ( message.Axis == JetAxis::Steering )
        {
            RequestJetAxisMeasurements( JetAxis::Reverse );
        }
    }
}

void JetSetupController::CommandMuxOwningPropulsionControllerNode( BaseProtocol::BaseParameterPairs * pparameterPairs,
                                                                   AVX3Protocol::PGNumber pgNumber )
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );

    bool success = false;

    // Command the MUX owning PCU/CCU
    PropulsionLine* ppropulsionLine = GetPropulsionLine( _stageLocation );

    Trace::WriteLineIf( _Trace && (ppropulsionLine == nullptr), "PropulsionLine not bound!" );

    if ( const auto* pboundUnit = ( ppropulsionLine != nullptr ) ? ppropulsionLine->BoundUnit() : nullptr;
         pboundUnit != nullptr )
    {
        if ( const auto* pmuxOwningNode = pboundUnit->MuxOwningNode();
             pmuxOwningNode != nullptr )
        {
            if ( const auto* pnetworkInfo = pmuxOwningNode->FirstPresentNetworkInfo();
                 pnetworkInfo != nullptr )
            {
                // Kill any previously running start/cancel requests
                _commander.Cancel();

                NetworkPort* pport = NetworkService::Port( pnetworkInfo->NetworkID );
                _commander.Start( pgNumber, *pport,
                                  pnetworkInfo->NetworkID,
                                  pnetworkInfo->Address, pparameterPairs );

                success = true;
            }
        }
    }

    if ( !success )
    {
        _state = JetSetupStageState::Finish;
        _result = JetSetupResult::FailedCommanding;
    }
}

void JetSetupController::HandleJetShaftEngaged()
{
    _state = JetSetupStageState::MeasuringIDeadband;
    CommandJetSetup( JetSetupMeasurement::IDeadband );
}
