
#include "JetSetupShaftEngagementManager.h"
#include "GearboxManager.h"
#include "PropulsionControlParameters.h"
#include "Utilities.h"
#include "HJNetworkComms/NetworkService.h"
#include "SystemModelManager.h"
#include "Context.h"
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/Physical/Units/ElectricalSystemInterfaceUnit.h"
#include "LeadershipManager.h"
#include "HJDataUtilities/Convert.h"
#include "MuxManager.h"
#include "OperatingConditionManager.h"
#include "GearboxMechanics.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Comms;
using namespace HamJet::Models;
using namespace HamJet::Data::Utilities;

JetSetupShaftEngagementManager::JetSetupShaftEngagementManager() :
    _targetState( HJTypes::GearboxState::Neutral ),
    _electricMachineCommander(),
    _emOutputParameters(),
    _rpmDemand(),
    _rpmFeedback(),
    _gearChangeTimerCallback( this, &JetSetupShaftEngagementManager::GearChangeTimerExpired ),
    _gearChangeTimer( _gearChangeTimerCallback ),
    _gearChangeTimeout(),
    _lastError( AVX3Types::JetSetupShaftEngagementError::OK )
{
}

void JetSetupShaftEngagementManager::OnGroupFunctionSuccess( NMEA2000::GroupFunction* pfunction )
{
    if ( pfunction == &_electricMachineCommander )
    {
        Trace::WriteLineIf( _Trace, "%s: Command EM Success", __FUNCTION__ );
    }
}

void JetSetupShaftEngagementManager::OnGroupFunctionError( NMEA2000::GroupFunction * pfunction )
{
    if ( pfunction == &_electricMachineCommander )
    {
        Trace::WriteLineIf( _Trace, "%s: Command EM Error %d ", __FUNCTION__, pfunction->LastError() );
        HandleError( AVX3Types::JetSetupShaftEngagementError::ErrorElectricMachine );
    }
}

void JetSetupShaftEngagementManager::UpdateElectricMachineFeedback( HJTypes::RPMBipolar rpm )
{
    _rpmFeedback = rpm;
}

bool JetSetupShaftEngagementManager::TrySetEngagementTimeout( HJTypes::TimeInterval timeout )
{
    if ( IsInRange( timeout ) )
    {
        _gearChangeTimeout = timeout;
        return true;
    }
    return false;
}

void JetSetupShaftEngagementManager::HandleGroupFunctionSuccess( NMEA2000::GroupFunction* pfunction )
{
    Instance().OnGroupFunctionSuccess( pfunction );
}

void JetSetupShaftEngagementManager::HandleGroupFunctionError( NMEA2000::GroupFunction* pfunction )
{
    Instance().OnGroupFunctionError( pfunction );
}

void JetSetupShaftEngagementManager::TickJetSetupShaftEngagement()
{
    if ( Exists() )
    {
        Instance().Tick();
    }
}

void JetSetupShaftEngagementManager::HandleElectricMachineFeedbackUpdated(
    SystemModels::AVX3::ElectricMachineInterface& owner,
    const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( eventFlags.LatchedSourceUpdated )
    {
        Instance().UpdateElectricMachineFeedback( owner.RPMFeedback().Value( HJTypes::RPMBipolar::Error ) );
    }
}

bool JetSetupShaftEngagementManager::HandleJetSetupShaftEngagementOutputCommand(
    const AVX3Protocol::JetSetupShaftEngagementOutputParameterPairs& fields,
    NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    // FieldSupport should only be commanding the leading propulsion controller, and only when Stopped.
    _DEBUG_ASSERT_( Instance().IsActive() );

    if ( !Instance().IsActive() ||
         !( Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) ||
            PropulsionControlParameters::GearboxInterfaceIsFitted() ) )
    {
        // We defensively check that the vessel needs ShaftEngagement. FieldSupport shouldn't be engaging the shaft
        // if the vessel is a directly connected Diesel.
        // FieldSupport should only be commanding the leading propulsion controller to engage the shaft.

        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( fields.Number() < fields.MaxNumber() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else
    {
        bool paramsValid = Instance().TrySetEngagementTimeout( fields.EngagementFailureTimeout.GetValue() );

        if ( paramsValid &&
             ( fields.ShaftEngagement.GetValue() == HJTypes::GearboxState::Neutral ||
               fields.ShaftEngagement.GetValue() == HJTypes::GearboxState::Drive ) )
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
            Instance().SetTargetState( fields.ShaftEngagement.GetValue() );
        }
        else
        {
            // Invalid timeout, or attempting to engage some other gear, not supported in setup.
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
    }

    // Always Ack the command
    return true;
}

void JetSetupShaftEngagementManager::Tick()
{
    if ( IsActive() )
    {
        if ( _targetState == HJTypes::GearboxState::Drive )
        {
            if ( !JetShaftIsEngaged() )
            {
                CommandShaftEngagementDrive();
            }
            else
            {
                CommandShaftEngagementIdle();
                StopGearChangeTimer();
            }
        }
        else if ( _targetState == HJTypes::GearboxState::Neutral )
        {
            if ( !JetShaftIsDisengaged() )
            {
                CommandShaftEngagementNeutral();
            }
            else
            {
                StopGearChangeTimer();
            }
        }
        else
        {
            _DEBUG_ASSERT_( false );
        }
    }
}

void JetSetupShaftEngagementManager::SetTargetState( HJTypes::GearboxState state )
{
    _targetState = state;
    _lastError = AVX3Types::JetSetupShaftEngagementError::OK;
    Trace::WriteLineIf( _Trace, "%s: %s", __FUNCTION__, ToString( state ) );
    StartGearChangeTimer();
}

bool JetSetupShaftEngagementManager::IsActive()
{
    return ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) &&
           LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine );
}

AVX3Types::JetSetupShaftEngagementState JetSetupShaftEngagementManager::GetShaftEngagementState()
{
    using State = AVX3Types::JetSetupShaftEngagementState;

    if ( IsActive() )
    {
        if ( _targetState == HJTypes::GearboxState::Drive )
        {
            return JetShaftIsEngaged() ? State::Drive : State::Engaging;
        }
        else if ( _targetState == HJTypes::GearboxState::Neutral )
        {
            return JetShaftIsDisengaged() ? State::Neutral : State::Engaging;
        }
    }

    return State::Unknown;
}

void JetSetupShaftEngagementManager::HandleError( AVX3Types::JetSetupShaftEngagementError error )
{
    Trace::WriteLineIf( _Trace, "%s: %s", __FUNCTION__, ToString(error) );

    if ( _lastError == AVX3Types::JetSetupShaftEngagementError::OK )
    {
        // Only store the first error reported. This is the least surprising approach when debugging.
        _lastError = error;

        if ( PropulsionControlParameters::GearboxInterfaceIsFitted() &&
             ( _targetState == HJTypes::GearboxState::Neutral ) &&
             ( GearboxManager::Gear() == HJTypes::GearboxState::Neutral ) )
        {
            // This is a specific case for vessels with a gearbox that were able to disengage, but didn't reach the
            // target state, e.g., if the electric machine did not spin down. We don't want to try to go back to Drive,
            // as that might fail also, so we leave the target state at Neutral.
        }
        else
        {
            // Set the target state back to the previous state if an error occurred.
            _targetState = _targetState == HJTypes::GearboxState::Drive ? HJTypes::GearboxState::Neutral
                                                                        : HJTypes::GearboxState::Drive;
        }
    }
}

void JetSetupShaftEngagementManager::HandleOperatingConditionSTMStateChanged(
    const OperatingConditionSTM* psignallingSTM,
    OperatingConditionSTM::State previous,
    OperatingConditionSTM::State current )
{
    if ( previous == OperatingConditionSTM::State::Stopped )
    {
        // Just *left* Stopped.
        // Put the gearbox back to neutral, as it may have been changed by a command during the Stop.
        // Note that as WantNeutral() may be shift inhibited, this implementation relies on the
        // (currently valid) assumption that throttle is not commanded during the Stopped state to
        // a value > DisengageLimit.
        GearboxManager::SetJetSetupGearState( HJTypes::GearboxState::Neutral );

        // Also set our internal state to neutral, so that we don't enter drive the next time
        // we enter setup
        // We don't call SetTargetState() here, because we don't want to StartGearChangeTimer()
        Instance()._targetState = HJTypes::GearboxState::Neutral;
        Instance()._lastError = AVX3Types::JetSetupShaftEngagementError::OK;
    }
}

AVX3Types::JetSetupShaftEngagementState JetSetupShaftEngagementManager::ShaftEngagementState()
{
    return Instance().GetShaftEngagementState();
}

bool JetSetupShaftEngagementManager::JetShaftIsEngaged()
{
    // We assume for Diesel and Parallel hybrid vessels that engine is already running and at idle.
    bool atIdle = Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) ?
                    ElectricMachineFeedbackIsIdle() :
                    true;

    return PropulsionControlParameters::GearboxInterfaceIsFitted() ?
            ( atIdle && ( GearboxManager::Gear() == HJTypes::GearboxState::Drive ) ) :
            atIdle;
}

bool JetSetupShaftEngagementManager::JetShaftIsDisengaged()
{
    if ( Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) )
    {
        // Electric machine with or without a gearbox, wait for machine to spin down before shaft is considered disengaged.
        // This is done so that we can detect a failure to spin the machine down.
        return ElectricMachineFeedbackIsStopped();
    }
    else if ( PropulsionControlParameters::GearboxInterfaceIsFitted() )
    {
        // Diesel or Hybrid vessel with a gearbox, once out of gear is considered disengaged.
        return ( ( GearboxManager::Gear() == HJTypes::GearboxState::Neutral ) ||
                 ( GearboxManager::Gear() == HJTypes::GearboxState::AutoNeutral ) );
    }
    else
    {
        // Diesel without a gearbox, nothing to do.
        return true;
    }
}

void JetSetupShaftEngagementManager::CommandShaftEngagementIdle()
{
    // For vessels that aren't Electric-Only/Series Hybrid (Diesel, Parallel Hybrids) we assume that the engine is already
    // running and at idle, as required for engaging the gearbox.
    if ( Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) )
    {
        CommandElectricMachineToIdle();
    }
}

void JetSetupShaftEngagementManager::CommandShaftEngagementDrive()
{
    if ( Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) )
    {
        // Continue command EM to idle, regardless of gear state
        CommandElectricMachineToIdle();
    }

    if ( PropulsionControlParameters::GearboxInterfaceIsFitted() )
    {
        if ( !Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) ||
             ElectricMachineFeedbackIsIdle() )
        {
            SetGearboxDemand( HJTypes::GearboxState::Drive );
        }
    }
}

void JetSetupShaftEngagementManager::CommandShaftEngagementNeutral()
{
    if ( PropulsionControlParameters::GearboxInterfaceIsFitted() )
    {
        if ( Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) )
        {
            if ( GearboxManager::Gear() != HJTypes::GearboxState::Neutral )
            {
                // We stop commanding the EM as soon as it's in Neutral because the input shaft has to spin down before
                // we condider it disengaged.
                CommandElectricMachineToIdle();

                if ( ElectricMachineFeedbackIsIdle() )
                {
                    SetGearboxDemand( HJTypes::GearboxState::Neutral );
                }
            }
        }
        else
        {
            SetGearboxDemand( HJTypes::GearboxState::Neutral );
        }
    }
    // else - we don't have a gearbox, let the machine spin down
}

AVX3Types::JetSetupShaftEngagementError JetSetupShaftEngagementManager::GetLastError()
{
    return Instance()._lastError;
}

void JetSetupShaftEngagementManager::StartGearChangeTimer()
{
    // We always specify a timeout because we need to fall back to the previous state should we fail to engage the
    // target state.
    // Convert::ToInteger returns 0 if the passed TimeInterval is not in range, which will time out immediately.
    auto timeoutMillis = Convert::ToInteger<uint32_t>( _gearChangeTimeout, 1000 );
    _gearChangeTimer.StartOneShot( timeoutMillis );
}

void JetSetupShaftEngagementManager::StopGearChangeTimer()
{
    _gearChangeTimer.Stop();
}

void JetSetupShaftEngagementManager::GearChangeTimerExpired()
{
    HandleError( AVX3Types::JetSetupShaftEngagementError::ErrorGearChangeTimeout );
}

void JetSetupShaftEngagementManager::SetGearboxDemand( HJTypes::GearboxState state )
{
    bool gearIsValid = ( state == HJTypes::GearboxState::Drive ) ||
                       ( state == HJTypes::GearboxState::Neutral );
    _DEBUG_ASSERT_( gearIsValid );

    if ( GearShiftIsInhibited() )
    {
        HandleError( AVX3Types::JetSetupShaftEngagementError::ErrorShiftInhibited );
    }
    else if ( gearIsValid && !GearboxManager::SetJetSetupGearState( state ) )
    {
        HandleError( AVX3Types::JetSetupShaftEngagementError::ErrorGearCommand );
    }
}

void JetSetupShaftEngagementManager::CommandElectricMachineToIdle()
{
    _DEBUG_ASSERT_( Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) );
    // Only the leading propulsion controle node sends RPM commands
    bool success = false;
    if ( LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) )
    {
        const auto* pnetworkInfo = FindESIUNetworkInfo();

        if ( pnetworkInfo != nullptr )
        {
            auto idleJetShaftRPM = PropulsionControlParameters::IdleRPM();
            if ( idleJetShaftRPM.IsInRange() )
            {
                InputShaftRPM inputShaftDemand;
                if ( PropulsionControlParameters::GearboxInterfaceIsFitted() )
                {
                    inputShaftDemand = GearboxMechanics::InputShaftFromJetShaftRPM( idleJetShaftRPM,
                                                                                    HJTypes::GearboxState::Drive );
                }
                else
                {
                    inputShaftDemand = GearboxMechanics::DirectlyCoupledInputShaftFromJetShaftRPM( idleJetShaftRPM );
                }

                _rpmDemand = Convert::TypeTo<HJTypes::RPMBipolar, HJTypes::RPM>( inputShaftDemand.Value );
                _emOutputParameters.Clear();
                _emOutputParameters.Location.SetValue( Context::PropulsionLineLocation() );
                _emOutputParameters.Mode.SetValue( HJTypes::ElectricMachineMode::RPM );
                _emOutputParameters.RPM.SetValue( _rpmDemand );
                // Currently the ESIU enforces that all parameters on the command have been set.
                _emOutputParameters.Power.SetValue( { } );
                _emOutputParameters.Torque.SetValue( { } );

                Network::NetworkPort* pport = Network::NetworkService::Port( pnetworkInfo->NetworkID );
                if ( pport != nullptr )
                {
                    Trace::WriteLineIf( _Trace, "%s: Command EM to %d rpm", __FUNCTION__, _rpmDemand );
                    _electricMachineCommander.Start( AVX3Protocol::ElectricMachineOutput::ParameterGroupNumber,
                                                     *pport,
                                                     pnetworkInfo->NetworkID,
                                                     pnetworkInfo->Address,
                                                     &_emOutputParameters );
                    success = true;
                }
            }
        }
    }

    if ( !success )
    {
        HandleError( AVX3Types::JetSetupShaftEngagementError::ErrorElectricMachine );
    }
}

bool JetSetupShaftEngagementManager::ElectricMachineFeedbackIsIdle() const
{
    _DEBUG_ASSERT_( Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) );
    return IsWithinTolerance( _rpmFeedback, _rpmDemand, _rpmFeedbackTolerance );
}

bool JetSetupShaftEngagementManager::ElectricMachineFeedbackIsStopped() const
{
    _DEBUG_ASSERT_( Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) );
    return IsWithinTolerance( _rpmFeedback, HJTypes::RPMBipolar::FromConstant( 0 ), _rpmFeedbackTolerance );
}

const SystemModels::AVX3::NodeNetworkInfo* JetSetupShaftEngagementManager::FindESIUNetworkInfo() const
{
    // Find the propulsion-line's ESIU node

    auto& systemModel = SystemModelManager::Instance().SystemModel();
    auto* pline = systemModel.FindPropulsionLine( Context::PropulsionLineLocation() );

    if ( pline != nullptr )
    {
        // PENDING: currently only support 1 ESIU per propulsion-line. If there are redundant ESIUs connected to the same ECS,
        // then the ESIU for our Propulsion-Line may not be able to enable the Powerplant, if it doesn't have the Mux.
        // There is nothing we can do about that here, as we are unable to Command the other ESIU. We depend on the ESIU
        // with the Mux listening to our ESIU and taking care of it on our behalf.
        static_assert( SystemModels::AVX3::SystemConstraints::MaximumElectricMachineInterfacesPerPropulsionLine == 1 );
        auto* emInterface = pline->ElectricMachineInterfaces().ItemIfExists( 0 );

        if ( emInterface != nullptr )
        {
            const auto* unit = emInterface->BoundUnit();
            const auto* esiuUnit = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::ElectricalSystemInterfaceUnit>( unit );

            if ( esiuUnit != nullptr )
            {
                const auto& esiuControlInterfaceNode = esiuUnit->ControlInterfaceNode();
                return esiuControlInterfaceNode.FirstPresentNetworkInfo();
            }
        }
    }
    return nullptr;
}

bool JetSetupShaftEngagementManager::GearShiftIsInhibited() const
{
    _DEBUG_ASSERT_( PropulsionControlParameters::GearboxInterfaceIsFitted() );

    // This condition was copied from GearboxManager::ShiftInhibited(), which wasn't used directly because it calls
    // into the OutputController, which is not fully functional while stopped.
    return !( GearboxManager::CheckExternalShiftInhibitsOk() &&
              GearboxManager::CheckThrottleShiftInhibitOk() );
}

