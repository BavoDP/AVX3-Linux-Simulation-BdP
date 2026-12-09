/// Autopilot Controller
///

// Includes
#include "AutopilotController.h"

#include "Transfer.h"
#include "RemoteActionMonitor.h"
#include "RemoteDemandController.h"
#include "VesselControlParameters.h"
#include "RemoteBackupController.h"

#include "LeadershipManager.h"
#include "OperatingConditionManager.h"
#include "SystemModelManager.h"
#include "Synchronisation.h"

#include "AVX3SystemModel/Caster.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HJTypes/Utilities.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Models;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Comms;
using namespace HamJet::RTE::Math;
using namespace HamJet::Data::Utilities;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;

using namespace HamJet::RTE::Diagnostics;


// Defines & Macros

// Types

// Constant data
// "If a constexpr static data member (since C++11) is odr-used,
//  a definition at namespace scope is still required, but it cannot have an initializer.
//  This definition is deprecated for constexpr data members (since C++17)."
constexpr SignalBipolar AutopilotController::_WarnEngagedLimit;
constexpr SignalBipolar AutopilotController::_WarnEngagedChangeLimit;


// Local data
// We only action on transitions to a different state, so keep a class member to keep track.
// Initialise as true so that if isActivated is true at startup we don't action it (they have to disengage then re-engage).
bool AutopilotController::_wasActivated = true;

AutopilotState AutopilotController::_state = AutopilotState::NoRequest;
SignalBipolar AutopilotController::_engageLimit = 1000;
SignalBipolar AutopilotController::_rudderPosition = 0;
RateLimitedSender AutopilotController::_autopilotFeedbackSender;
HamJet::RTE::Patterns::Function<void> AutopilotController::_stillDisengagedFunctor( &AutopilotController::StillDisengaged );
HamJet::RTE::Timing::Timer AutopilotController::_stillDisengagedTimer( _stillDisengagedFunctor );
SystemModels::AVX3::Autopilot* AutopilotController::_pautopilot = nullptr;

SteeringInputCollection AutopilotController::_steeringInputs{ SignalBipolar::FromConstant( 0 ) };
WarnEngagedChangeDetectorCollection AutopilotController::_warnEngagedChangeDetectors{ WarnEngagedChangeDetector( SignalBipolar::NominalMinimum,
                                                                                                                 _WarnEngagedChangeLimit,
                                                                                                                 IsInRange ) };


// Local Functions

// Class Implementation

namespace AVX3
{
    void AutopilotController::Init()
    {
        EnterNoRequest();
    }

    bool AutopilotController::IsSynchronised()
    {
        bool isSynchronised = true;
        if ( SystemModelManager::Exists() )
        {
            SystemModelManager* pmodelManager = SystemModelManager::GetInstance();
            SystemModels::AVX3::RemoteController* ppeer = pmodelManager->PeerRemoteController();
            if ( ( ppeer != nullptr ) &&
                 ( ppeer->AutopilotController() != nullptr ) )
            {
                isSynchronised &= (
                    // Autopilot State
                    Synchronisation::ValueIsAligned(
                        _state,
                        ppeer->AutopilotController()->AutopilotState().Latched() )
                    );
            }
            else
            {
                // We can't compare for Synchronisation
                // PENDING: What to do?
                // Currently returns 'true' as there is nothing to synchronise against, so we
                // should proceed as if all is well.
            }
        }
        return isSynchronised;
    }

    void AutopilotController::HandleAutopilotInputsUpdated( SystemModels::AVX3::Autopilot& autopilot,
                                                            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        if ( eventFlags.LatchedSourceExpired )
        {
            // Handle expiries whatever the Operating Condition.
            if ( _state == AutopilotState::Engaged )
            {
                RemoteActionMonitor::AutopilotDisengaged();
            }
            EnterError();
        }
        else if ( eventFlags.LatchedSourceUpdated )
        {
            // We assume that SourceManager checks the OperatingCondition is Operational before updating
            // Sources and triggering this Trigger.
            _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

            if ( _pautopilot == nullptr )
            {
                _pautopilot = &autopilot;
            }
            if ( _pautopilot != &autopilot )
            {
                _DEBUG_ASSERT_( false );
                // We're getting inputs from more than one Autopilot!
                // This shouldn't be allowed!!
                // PENDING - Should probably go into Error state now.
            }

            bool isActivated = autopilot.AutopilotActivated().Value( false );

            // Check if autopilot request has changed as we only action on transitions to a different state
            if ( isActivated != _wasActivated )
            {
                if ( isActivated )
                {
                    if ( _state == AutopilotState::NoRequest )
                    {
                        // PENDING: We may not want the Transfer::ControlSetInControl()->Type() checked here
                        //          if MBU is to be used during Autopilot.
                        if ( ( Transfer::ControlSetInControl() != nullptr ) &&
                             ( Transfer::ControlSetInControl()->ParentOperatingPosition() != nullptr ) &&
                             ( Transfer::ControlSetInControl()->ParentOperatingPosition()->ParentControlStation() != nullptr ) &&
                             ( Transfer::ControlSetInControl()->ParentOperatingPosition()->ParentControlStation()->AutopilotAllowed() ) &&
                             ( Transfer::ControlSetInControl()->Type() != ControlSetType::ThreeAxis ) &&
                             ( !ControlModeManager::InAdvancedControl() ) &&
                             SteeringAvailable() )
                        {
                            if ( _steeringInputs.Any( []( const SignalBipolar& steeringInput ) { return ( Abs( steeringInput ) > _engageLimit ); } ) )
                            {
                                // At least one of the steering inputs is outside of the engage limit - Disengage
                                RemoteActionMonitor::AutopilotEngagementDeniedAlignment();
                                Trace::WriteLineIf( _Trace, "%s: DENIED (Steering > Engage Limit)", __FUNCTION__ );
                                EnterDisengaged();
                            }
                            else
                            {
                                Trace::WriteLineIf( _Trace, "%s: ENGAGED!!!", __FUNCTION__ );
                                EnterEngaged();
                            }
                        }
                        else
                        {
                            RemoteActionMonitor::AutopilotEngagementDenied();
                            Trace::WriteLineIf( _Trace, "%s: DENIED (%d %d %d %d %d %d %d)", __FUNCTION__,
                                            (Transfer::ControlSetInControl() != nullptr),
                                            (Transfer::ControlSetInControl()->ParentOperatingPosition() != nullptr),
                                            (Transfer::ControlSetInControl()->ParentOperatingPosition()->ParentControlStation() != nullptr),
                                            (Transfer::ControlSetInControl()->ParentOperatingPosition()->ParentControlStation()->AutopilotAllowed()),
                                            (Transfer::ControlSetInControl()->Type() != ControlSetType::ThreeAxis),
                                            (!ControlModeManager::InAdvancedControl()),
                                            SteeringAvailable() );
                            EnterDisengaged();
                        }
                    }
                    else
                    {
                        // Should never get here
                    }
                }
                else
                {
                    EnterNoRequest();
                }
            }
            else
            {
                // Autopilot request has not changed, however if the request is true and the state is NoRequest, set to Disengaged
                // as we are ignoring the request (will happen if AP is requested on startup).
                if ( isActivated && _state == AutopilotState::NoRequest )
                {
                    EnterDisengaged();
                }

            }

            _wasActivated = isActivated;
        }
        else
        {
            // Unhandled 'status' Flag - do nothing
        }
    }

    void AutopilotController::HandleStandardControlSteeringInputUpdated( SystemModels::AVX3::StandardControlSet& controlSet,
                                                                         const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only act on Updates (ignore Expiries) and only if this Control Set is in-control
        if ( eventFlags.LatchedSourceUpdated && controlSet.IsInControl() )
        {
            // Note that this action sets ALL p-line specific steering inputs to the same value
            _steeringInputs.SetAll( controlSet.SteeringInput().Value( SignalBipolar::Error ) );
            UpdateSteeringDependentEngagement();
        }
    }

    void AutopilotController::HandleTargetedInputsUpdated( SystemModels::AVX3::TargetedControlSet& controlSet,
                                                           const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only act on Updates (ignore Expiries) and only if this Control Set is in-control
        if ( eventFlags.LatchedSourceUpdated && controlSet.IsInControl() )
        {
            // Zero the steering inputs first - they ALL could have previously been set by a Standard Control Set
            _steeringInputs.SetAll( SignalBipolar::FromConstant( 0 ) );

            for ( const auto& iterator : SystemModelManager::Instance().SystemModel().PropulsionLines() )
            {
                if ( auto* psteering = controlSet.SteeringInput( iterator.Item().BoundLocation() );
                     psteering != nullptr )
                {
                    _steeringInputs[iterator.Item().BoundLocation()] = psteering->Value( SignalBipolar::Error );
                }
            }

            UpdateSteeringDependentEngagement();
        }
    }

    void AutopilotController::HandleAutopilotFeedbackUpdated( SystemModels::AVX3::AutopilotController& autopilotController,
                                                                const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // We only care about Updates
        if ( eventFlags.LatchedSourceUpdated )
        {
            // Synchronise with the Active Leader if we're "Not Leading the Vessel" (i.e. Standby or Reserve).
            // This will trigger Actions, but they will only cause a Notification if we become Active before they expire.
            if ( !LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
            {
                if ( const auto peerState = autopilotController.AutopilotState().Latched();
                     peerState.has_value() )
                {
                    if ( _state != peerState.value() )
                    {
                        switch ( peerState.value() )
                        {
                        case AutopilotState::NoRequest:
                            EnterNoRequest();
                            break;
                        case AutopilotState::Error:
                            EnterError();
                            break;
                        case AutopilotState::Engaged:
                            EnterEngaged();
                            break;
                        case AutopilotState::Disengaged:
                            // We don't know which Action to trigger here, so don't fire any.
                            EnterDisengaged();
                            break;
                        default:
                            // Unhandled state
                            _DEBUG_ASSERT_( false );
                            break;
                        }
                    }
                }
            }
        }
    }


    void AutopilotController::HandleFeedbackSync( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController )
    {
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        if ( LeadershipManager::IsLeading( Group::Vessel ) &&
            ( &remoteController == SystemModelManager::Instance().LocalRemoteController() ) )
        {
            // We should only send this if we're the Vessel Leader and the ControlSync is from the Local RemoteController
            SendAutopilotFeedback( true );
        }
    }


    /// Called periodically on a Tick
    ///
    void AutopilotController::MonitorSteeringAvailable()
    {
        // Don't do anything if not operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }

        if ( _state == AutopilotState::Engaged )
        {
            // Check if steering available for at least one propulsion line
            if ( !SteeringAvailable() )
            {
                RemoteActionMonitor::AutopilotDisengaged();
                EnterDisengaged();
            }
            else
            {
                // Stay at engaged
            }
        }
    }

    /// Called periodically on a 100ms Tick and on receipt of a Feedback Sync
    ///
    void AutopilotController::SendAutopilotFeedback( bool immediately /*=false*/ )
    {
        // Don't do anything if not operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Calculate new rudder position and update _rudderPosition, and detect any changes
        bool changed = UpdateFeedback();

        // Only send rudder position if we are the active or stand down leader of the Vessel
        if ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
        {
            AVX3Protocol::AutopilotFeedback autopilotFeedback( _state, _rudderPosition,
                                                               RemoteDemandController::RemoteSteeringInput() );

            // Send Autopilot every 1 s or on change
            bool sent = immediately ? _autopilotFeedbackSender.SendImmediately( &autopilotFeedback )
                                    : _autopilotFeedbackSender.Send( &autopilotFeedback, changed );
            if ( sent )
            {
                // IF we sent it... Update the System Model in our node
                static_assert( Network::NetworkService::LoopbackIsSupported( AVX3Protocol::PGNAutopilotFeedback,
                                                                             AVX3Protocol::AutopilotFeedback::MaxEncodedSize ),
                               "Loop-back not supported for AutopilotFeedback!" );
                (void)Network::NetworkService::Loopback( autopilotFeedback );
            }
        }
    }

    /// Called periodically on a Tick
    ///
    void AutopilotController::PollAutopilotFaults()
    {
        if ( _pautopilot != nullptr )
        {
            // Check for faults. This is a reasonable place to check because we only care about checking
            // error flags if we can see the input from the Autopilot Controller. If we lose it, the AutopilotController
            // will be in an error state anyway so no need to check.
            bool autopilotFaults = CheckAutopilotFaults( *_pautopilot );

            if ( autopilotFaults )
            {
                // If there is a fault put us into the Error state, and notify the
                // RemoteActionMonitor if we disengaged as a result
                if ( _state != AutopilotState::Error )
                {
                    EnterError();
                }
            }
            else
            {
                if ( _state == AutopilotState::Error )
                {
                    if ( _wasActivated )
                    {
                        EnterDisengaged();
                    }
                    else
                    {
                        EnterNoRequest();
                    }
                }
            }

            if ( ( _state == AutopilotState::Engaged ) &&
                !Transfer::ControlSetInControl()->ParentOperatingPosition()->ParentControlStation()->AutopilotAllowed() )
            {
                // We are engaged, but the Station doesn't allow Autopilot (External Control Stations can change this dynamically)
                // Disengage...
                RemoteActionMonitor::AutopilotDisengaged();
                EnterDisengaged();
            }
        }
    }

    void AutopilotController::HandleControlTransferredOrReasserted()
    {
        // Check the OperatingCondition is Operational before handling this trigger.
        if ( OperatingConditionManager::IsOperational() )
        {
            if (_state == AutopilotState::Engaged)
            {
                RemoteActionMonitor::AutopilotDisengaged();
                EnterDisengaged();
            }
        }
    }


    void AutopilotController::HandleNewParametersLoaded()
    {
        // Any autopilot system model pointer we had before may now be invalid
        _pautopilot = nullptr;

        PercentageShort engageLimitPercentage = DEPRECATEDVesselControlParameters::APEngageLimit();
        // Anything >= Maximum (including 'NotFitted') is treated as "No Limit". Autopilot will
        // ALWAYS engage (regardless of Steering Input), and moving the Helm while Autopilot is
        // engaged will result in a Warning rather than disengaging Autopilot.
        if ( !IsInRange( engageLimitPercentage ) )
        {
            _engageLimit = SignalBipolar::Maximum;
        }
        else
        {
            // Yes, this works as intended even tho' we're going from unsigned Type to signed.
            // A "Percentage, Short" of '10' gives a "Signal, Bipolar" of '2000' (10%) as expected.
            _engageLimit = Convert::TypeTo<SignalBipolar>( engageLimitPercentage );
        }
    }

    void AutopilotController::HandleControlModeSTMStateChanged( AVX3::ControlModeSTM::State current )
    {
        // If we're in Autopilot and are changing to Thrust Vector Control, disable Autopilot
        if ( IsEngaged() && ControlModeManager::IsSubstateOfThrustVector( current ) )
        {
            RemoteActionMonitor::AutopilotDisengaged();
            EnterDisengaged();
        }
        else
        {
            // Do nothing
        }
    }

    std::optional<SignalBipolar> AutopilotController::SteeringInput()
    {
        return ( _pautopilot != nullptr ) ?
            _pautopilot->AutopilotSteeringInput().Latched() :
            std::nullopt;
    }

    bool AutopilotController::SteeringAvailable()
    {
        // Tracks whether one or more propulsion lines are in remote and not in remote backup,
        // therefore steering is available for autopilot
        bool atLeastOneIsGood = false;

        for ( const auto& iterator : SystemModelManager::Instance().SystemModel().PropulsionLines() )
        {
            auto& propulsionLine = iterator.Item();
            const auto mode = propulsionLine.Mode().Value( PropulsionLineMode::Unknown );

            if ( mode == PropulsionLineMode::Direct )
            {
                // CANNOT ENGAGE AUTOPILOT if *ANY* P-Lines are in "Direct Propulsion" Control!!!
                // See the DP PoO.
                return false;
            }
            if ( ( mode == PropulsionLineMode::Remote ) &&
                 !RemoteBackupController::IsActive( propulsionLine.BoundLocation() ) )
            {
                atLeastOneIsGood = true;
            }
        }
        return atLeastOneIsGood;
    }

    bool AutopilotController::UpdateFeedback()
    {
        // Local static variable of previous state so we can determine if the state has changed
        static AutopilotState previousState = AutopilotState::NoRequest;
        // Record the current position so we an detect change
        SignalBipolar oldPosition = _rudderPosition;
        // Check if state has changed
        bool changed = ( _state != previousState );
        previousState = _state;

        // Average the Indication Steering Feedback for each Propulsion Line
        // Default to 'Error' if we have no valid Steering Feedback for ANY of our bound Propulsion-Lines
        Average<PercentageBipolar, PercentageBipolar::BaseT, SystemConstraints::MaximumPropulsionLines, int32_t> averageSteering( PercentageBipolar::Error );

        if ( SystemModelManager::Instance().SystemModel().PropulsionLines().Count() == 0 )
        {
            // No Control Steering Feedback 'cos no PropulsionLines
            _rudderPosition = SignalBipolar::NotFitted;
            // Check for change (although this probably doesn't mean much)
            return changed || ( oldPosition != PercentageBipolar::NotFitted );
        }

        for ( const auto& iterator : SystemModelManager::Instance().SystemModel().PropulsionLines() )
        {
            auto& propulsionLine = iterator.Item();
            PercentageBipolar steeringFeedback = PercentageBipolar::Error;

            if ( !HJTypes::Utilities::RoleHasSteering( propulsionLine.Role() ) )
            {
                // Don't count Boost jets in the average - leave 'steeringFeedback' as Error so it won't be counted in the total
            }
            else if ( const auto controlFeedback = propulsionLine.ControlSteeringFeedback().Latched();
                      controlFeedback.has_value() )
            {
                // Use the Control Feedback if it's available, ...
                steeringFeedback = controlFeedback.value();
            }
            else if ( const auto indicationFeedback =  propulsionLine.IndicationSteeringFeedback().Latched();
                      indicationFeedback.has_value() )
            {
                // ... else try the Indication Feedback
                steeringFeedback = Convert::TypeTo<PercentageBipolar>( indicationFeedback.value() );
            }
            else
            {
                // Do nothing - leave 'steeringFeedback' as Error so it won't be counted in the total
            }

            if ( IsInRange( steeringFeedback ) )
            {
                averageSteering.Add( steeringFeedback );
            }
        }
        // Store the new rudder position from the average of the steering of the jets
        _rudderPosition = Convert::TypeTo<SignalBipolar>( averageSteering.Value() );

        // Check if there is a change by more than 1% OR we have just come into range or gone out of it...
        changed = changed || ( IsInRange( oldPosition ) != IsInRange( _rudderPosition ) ) ||
                        ( IsInRange( _rudderPosition ) && (uint32_t)Abs( _rudderPosition - oldPosition ) > ((SignalBipolar::Span) / 100) );
        return changed;
    }

    bool AutopilotController::CheckAutopilotFaults( SystemModels::AVX3::Autopilot& autopilot )
    {
        bool faults = false;
        auto* psdu = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::StationDisplayUnit>( autopilot.BoundUnit() );
        if ( ( psdu != nullptr ) &&
             ( psdu->APINode().FaultIsPresent( SDUAPIFaultFlagID::AutopilotFeedbackOutput ) ) )
        {
            faults = true;
        }
        return faults;
    }

    void AutopilotController::StillDisengaged()
    {
        RemoteActionMonitor::AutopilotStillDisengaged();
    }


    void AutopilotController::EnterError()
    {
        if ( _state == AutopilotState::Engaged )
        {
            RemoteActionMonitor::AutopilotDisengaged();
        }
        else if ( _state == AutopilotState::Disengaged )
        {
            _stillDisengagedTimer.Stop();
        }
        else
        {
            // Do nothing
        }
        _state = AutopilotState::Error;
    }

    void AutopilotController::EnterDisengaged()
    {
        _stillDisengagedTimer.StartPeriodic( _StillDisengagedInterval );
        _state = AutopilotState::Disengaged;
    }

    void AutopilotController::EnterEngaged()
    {
        RemoteActionMonitor::AutopilotEngaged();
        _state = AutopilotState::Engaged;
    }

    void AutopilotController::EnterNoRequest()
    {
        if ( _state == AutopilotState::Engaged )
        {
            RemoteActionMonitor::AutopilotDisengaged();
        }
        else if ( _state == AutopilotState::Disengaged )
        {
            _stillDisengagedTimer.Stop();
        }
        else
        {
            // Do nothing
        }
        _state = AutopilotState::NoRequest;
    }

    void AutopilotController::UpdateSteeringDependentEngagement()
    {
        if ( _state == AutopilotState::Engaged )
        {
            if ( _steeringInputs.Any( []( const SignalBipolar& steeringInput ) { return !IsInRange( steeringInput ); } ) )
            {
                // A Steering Input is Out of Range
                if ( ( SignalBipolar::NominalMinimum <= _engageLimit ) && ( _engageLimit <= SignalBipolar::NominalMaximum ) )
                {
                    // There IS an Engage Limit - treat this as exceeding it
                    RemoteActionMonitor::AutopilotDisengaged();
                    EnterDisengaged();
                }
                else
                {
                    // No Engage Limit so do nothing
                }
            }
            else
            {
                // All of the steering inputs are in range, update states
                bool warnEngagedChangeDetected = false;

                for ( const auto& iterator : SystemModelManager::Instance().SystemModel().PropulsionLines() )
                {
                    // Check if steering within engage limits OR the limit has been disabled
                    if ( ( _engageLimit <= SignalBipolar::NominalMinimum ) || ( SignalBipolar::NominalMaximum <= _engageLimit ) )
                    {
                        // No Engage Limit - see if we should Warn the Operator...
                        _warnEngagedChangeDetectors[iterator.Item().BoundLocation()].DetectChange( warnEngagedChangeDetected, _steeringInputs[iterator.Item().BoundLocation()] );
                    }
                }

                static const auto isBeyondWarnEngageLimit = []( const SignalBipolar& steeringInput ) { return IsValid( steeringInput ) && ( Abs( steeringInput ) > _WarnEngagedLimit ); };

                if ( warnEngagedChangeDetected && _steeringInputs.Any( isBeyondWarnEngageLimit ) )
                {
                    // If Any of the inputs are beyond the warn limit, trigger the warning
                    RemoteActionMonitor::AutopilotWarnEngaged();
                }
                else if ( IsInRange( _engageLimit ) && _steeringInputs.Any( []( const SignalBipolar& steeringInput ) { return ( Abs( steeringInput ) > _engageLimit ); } ) )
                {
                    // Engage Limit exceeded
                    RemoteActionMonitor::AutopilotDisengaged();
                    EnterDisengaged();
                }
                else
                {
                    // Stay at engaged as steering did not move past the engage limit
                }
            }
        }
    }
}
// namespace AVX3
