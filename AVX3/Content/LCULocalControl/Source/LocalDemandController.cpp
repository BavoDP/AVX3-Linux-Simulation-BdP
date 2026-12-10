/// Local Demand Controller
///
/// Static class to handle Button presses on the Local Control Panel,
/// PropulsionFeedback messages from the PCUPropulsionLine
/// and generate LocalPropulsionDemand messages
///
/// Periodically sends LocalPropulsionDemand messages.
///

// Includes
#include "LocalDemandController.h"
#include "Context.h"
#include "LCULocalControlParameters.h"
#include "LCULocalControlModelManager.h"
#include "LocalAvailabilityManager.h"
#include "OperatingConditionManager.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "AVX3SystemTracking/NodeTracker.h"

using HamJet::SystemAccess::AVX3::NodeTracker;

using namespace HamJet::Comms;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::RTE::Diagnostics;

namespace AVX3
{
    Network::NetworkPortReference LocalDemandController::_systemNetwork0Reference( Network::NoNetwork );
    Network::NetworkPortReference LocalDemandController::_systemNetwork1Reference( Network::NoNetwork );

    GearboxDemandSTM LocalDemandController::_gearboxDemandStateMachine{};
    ControlPanel LocalDemandController::_controlPanel( &_gearboxDemandStateMachine );
    AVX3Types::PropulsionLineMode LocalDemandController::_propulsionLineMode = AVX3Types::PropulsionLineMode::Initial;

    bool LocalDemandController::_localDemandPending = false;


    void LocalDemandController::HandleSystemNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference )
    {
        _systemNetwork0Reference = networkReference;
    }

    void LocalDemandController::HandleSystemNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference )
    {
        _systemNetwork1Reference = networkReference;
    }

    void LocalDemandController::HandleSystemModelUpdated()
    {
        // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
        _DEBUG_ASSERT_( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
            ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
                        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) );

        // Set everything back to initial conditions
        _propulsionLineMode = AVX3Types::PropulsionLineMode::Initial;
        // PENDING: Force Gearbox demand state machine to a state?
        // For now check if a Gearbox is fitted for our Propulsion-Line
        bool shaftEngagementControlIsFitted = false;
        bool backflushIsAvailable = false;
        SystemModels::AVX3::SystemModel& systemModel = LCULocalControlModelManager::Instance().SystemModel();
        if ( systemModel.PropulsionLines().Count() == 1 )
        {
            shaftEngagementControlIsFitted = systemModel.PropulsionLines().Item( 0 ).ShaftEngagementControlIsFitted();
            backflushIsAvailable = systemModel.PropulsionLines().Item( 0 ).BackflushControlIsAvailableNow( LCULocalControlParameters::PropulsionType() );
        }
        // PENDING: even if we set the GearboxIsFitted to false, if we receive a non-NotFitted gearbox state
        // feedback message, it we effectively set the GearboxIsFitted to true, so determining if it is fitted here
        // is a little redundant
        _controlPanel.SetShaftEngagementControlIsFitted( shaftEngagementControlIsFitted );
        _controlPanel.SetBackflushIsAvailable( backflushIsAvailable );
    }

    void LocalDemandController::HandleNewParametersLoaded()
    {
        _controlPanel.SetGearChangeWaitTime( LCULocalControlParameters::GearChangeWaitTime() );
    }

    void LocalDemandController::HandleControlPanelIncDecButtonEvent( HamJet::Types::HJTypes::ButtonEvent steeringIncrementButtonEvent,
                                                                     HamJet::Types::HJTypes::ButtonEvent steeringDecrementButtonEvent,
                                                                     HamJet::Types::HJTypes::ButtonEvent reverseIncrementButtonEvent,
                                                                     HamJet::Types::HJTypes::ButtonEvent reverseDecrementButtonEvent,
                                                                     HamJet::Types::HJTypes::ButtonEvent rpmIncrementButtonEvent,
                                                                     HamJet::Types::HJTypes::ButtonState rpmIncrementButtonState,
                                                                     HamJet::Types::HJTypes::ButtonEvent rpmDecrementButtonEvent,
                                                                     HamJet::Types::HJTypes::ButtonState rpmDecrementButtonState )
    {
        bool throttleChanged = _controlPanel.HandleRPMButtonEvent( rpmIncrementButtonEvent, rpmIncrementButtonState,
                                                                   rpmDecrementButtonEvent, rpmDecrementButtonState );
        bool steeringChanged = _controlPanel.HandleSteeringButtonEvent( steeringIncrementButtonEvent, steeringDecrementButtonEvent );
        bool reverseChanged = _controlPanel.HandleReverseButtonEvent( reverseIncrementButtonEvent, reverseDecrementButtonEvent );

        if ( throttleChanged || steeringChanged || reverseChanged )
        {
            Trace::WriteLineIf( _Trace, "LocalPropulsionDemand queued from HandleControlPanelIncDecButtonEvent, (SRT) Changed = (%d,%d,%d)",
                                steeringChanged, reverseChanged, throttleChanged );
            _localDemandPending = true;
        }
    }

    void LocalDemandController::HandleControlPanelGearboxButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
    {
        SystemModels::AVX3::PropulsionLine& propulsionLine = LCULocalControlModelManager::Instance().SystemModel().PropulsionLines().Item( 0 );
        // Gearbox button is only available if we're in Local and local gearbox control is available.
        bool localGearboxInputAvailable = ( _propulsionLineMode == HamJet::Types::AVX3Types::PropulsionLineMode::Local &&
                                           ( propulsionLine.LocalGearboxControlAvailable().Value( false ) ) );
        _controlPanel.SetGearboxButtonIsAvailable( localGearboxInputAvailable );
        // No latching buttons on the LCU as there's only one button to choose from
        _controlPanel.HandleGearboxButtonEvent( buttonEvent, false );
    }

    void LocalDemandController::HandleRequestingLocalChanged()
    {
        // Make sure we send the message to request local ASAP
        Trace::WriteLineIf( _Trace, "LocalPropulsionDemand queued from HandleRequestingLocalChanged" );
        _localDemandPending = true;
    }

    void LocalDemandController::HandlePropulsionLineModeUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                  const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }

        // Ignore if not operational.
        if ( !OperatingConditionManager::IsOperational() )
        {
            // Note: We can reach here because the LCUJetSetupController needs to know the PropulsionLine mode when Stopped.
            //       LocalDemandController is not interested in this source update when not operational.
            return;
        }

        AVX3Types::PropulsionLineMode lastMode = _propulsionLineMode;
        _propulsionLineMode = propulsionLine.Mode().Value( AVX3Types::PropulsionLineMode::Unknown );

        if ( lastMode != _propulsionLineMode )
        {
            GearboxDemandChanged();

            bool backflushIsAvailable = false;
            const auto& systemModel = LCULocalControlModelManager::Instance().SystemModel();
            if ( systemModel.PropulsionLines().Count() == 1 )
            {
                backflushIsAvailable = systemModel.PropulsionLines().Item( 0 ).BackflushControlIsAvailableNow( LCULocalControlParameters::PropulsionType() );
            }

            _controlPanel.SetBackflushIsAvailable( backflushIsAvailable );
        }

        // Also update this on every update to 'Mode'
        _controlPanel.HandleShaftEngagementOutput( propulsionLine.PropulsionOutputController()->ShaftEngagementOutput().Value( HJTypes::GearboxState::Unknown ),
                                                   propulsionLine.Mode().Value( AVX3Types::PropulsionLineMode::Unknown ),
                                                   AVX3Types::PropulsionLineMode::Local );
    }

    void LocalDemandController::HandleControlShaftEngagementFeedbackUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                             const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        const auto shaftEngagementFeedback = propulsionLine.ControlShaftEngagementFeedback().Value( HJTypes::GearboxState::Unknown );
        const bool forcedNeutral = propulsionLine.ControlForcedNeutral().Value( false );

        AVX3Types::PropulsionLineMode propulsionLineMode = propulsionLine.Mode().Value( AVX3Types::PropulsionLineMode::Unknown );

        // If the Mode is Unknown, assume we're in control so that we don't accidentally force our Gearbox STM
        bool propulsionLineIsUnderLocalControl = ( ( propulsionLineMode == AVX3Types::PropulsionLineMode::Local ) ||
                                                   ( propulsionLineMode == AVX3Types::PropulsionLineMode::Unknown ) );

        _controlPanel.HandleShaftEngagementFeedback( shaftEngagementFeedback, forcedNeutral, propulsionLineIsUnderLocalControl );
    }

    void LocalDemandController::HandlePowertrainOutputUpdated( const SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                                 const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only THIS Propulsion-Line is bound so this MUST be for us...

        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // sources and calling this trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        _controlPanel.HandleShaftEngagementOutput( propulsionOutputController.ShaftEngagementOutput().Value( HJTypes::GearboxState::Unknown ),
                                                   propulsionOutputController.Parent()->Mode().Value( AVX3Types::PropulsionLineMode::Unknown ),
                                                   AVX3Types::PropulsionLineMode::Local );
    }

    void LocalDemandController::HandleGearboxDemandStateSignal( HJTypes::PropulsionLineLocation ocation,
                                                                AVX3::GearboxDemandSTM::Signal signal )
    {
        // We shouldn't have done anything that triggers a demand other than Neutral if we're not Operational
        _DEBUG_ASSERT_( ( OperatingConditionManager::IsOperational() ) || ( signal == GearboxDemandSTM::Signal::StartDemandingNeutral ) );

        // The state of the Gearbox Demand machine just changed
        Trace::WriteLineIf( _Trace, "LocalPropulsionDemand queued from HandleGearboxDemandStateSignal" );
        _localDemandPending = true;
    }

    void LocalDemandController::Tick()
    {
        _controlPanel.Tick();

        SendLocalDemand();
    }

    HJTypes::GearboxState LocalDemandController::GearboxDemand()
    {
        return _controlPanel.GearboxDemand();
    }

    void LocalDemandController::SendLocalDemand()
    {
        static RateLimitedSender localDemandSender;

        bool inLocal = ( _propulsionLineMode == AVX3Types::PropulsionLineMode::Local );

        // Don't send anything if not Operational, unless we're in local (which could be the
        // case during a LCU Jetsetup, where we are in local, overriden and stopped)
        if ( !OperatingConditionManager::IsOperational() && !inLocal )
        {
            return;
        }

        Network::NetworkPortReference targetNetworks = ( _systemNetwork0Reference | _systemNetwork1Reference );
        HJTypes::PropulsionLineLocation location = Context::PropulsionLineLocation();

        if ( location != HJTypes::PropulsionLineLocation::Unknown )
        {
            LocalPropulsionDemand localPropulsionDemandMessage( location,
                                                                LocalAvailabilityManager::RequestingLocal(),
                                                                _controlPanel.SteeringDemand(),
                                                                _controlPanel.ReverseDemand(),
                                                                _controlPanel.ThrottleDemand(),
                                                                _controlPanel.GearboxDemand(),
                                                                _controlPanel.ThrottleIncrement(),
                                                                _controlPanel.ThrottleDecrement() );

            // Send immediately if the Control Panel wants to,
            // and at the 'changed' rate if there was a change or if we are in local
            bool immediately = _controlPanel.DemandsShouldBeSentImmediately();
            bool fastRate = ( inLocal || _localDemandPending );

            if ( localDemandSender.SendAsRequired( &localPropulsionDemandMessage, immediately, fastRate, targetNetworks ) )
            {
                Trace::WriteLineIf( _Trace, "LocalPropulsionDemand Sent, immediately=%d, inLocal=%d, _localDemandPending=%d",
                                    immediately, inLocal, _localDemandPending );
                // PENDING: Count success
                _controlPanel.RegisterDemandsSent();
                _localDemandPending = false;

                NodeTracker::HandleLocalPropulsionDemand( localPropulsionDemandMessage, Network::LocalNetwork,
                                                          HamJet::Protocols::ISO11783Protocol::Address::AddressNull );
            }
            else
            {
                // PENDING: Count failure
            }
        }
        if ( inLocal )
        {
            GearboxDemandChanged();
        }
    }

}