/// ControlMode state-machine
///
/// Based on various inputs this determines the state of the Control Mode in the Vessel Controller
///

// Includes
#include "ControlModeSTM.h"
#include "ControlModeManager.h"
#include "VesselControlParameters.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;


namespace AVX3
{
    void ControlModeSTM::SetControlInputCriteriaIsMet( bool isMet )
    {
        if ( _controlInputCriteriaIsMet && !isMet )
        {
            BaseControlModeSTM::StandardControlCriteriaIsNoLongerMet();
            BaseControlModeSTM::AdvancedControlCriteriaIsNoLongerMet();
        }
        _controlInputCriteriaIsMet = isMet;
    }

    void ControlModeSTM::SetPropulsionLineCriteriaIsMet( bool isMet )
    {
        if ( _propulsionLineCriteriaIsMet && !isMet )
        {
            BaseControlModeSTM::StandardControlCriteriaIsNoLongerMet();
            BaseControlModeSTM::AdvancedControlCriteriaIsNoLongerMet();
        }
        _propulsionLineCriteriaIsMet = isMet;
    }

    void ControlModeSTM::SetAdvancedControllerCriteriaIsMet( bool isMet )
    {
        if ( _advancedControllerCriteriaIsMet && !isMet )
        {
            BaseControlModeSTM::AdvancedControlCriteriaIsNoLongerMet();
        }
        _advancedControllerCriteriaIsMet = isMet;
    }


    void ControlModeSTM::SetState( State state )
    {
        BaseControlModeSTM::SetState(state);
    }

    void ControlModeSTM::CheckExpiry()
    {
        if ( _advancedControlSettleTimer.IsExpired() )
        {
            _advancedControlSettleTimer.Stop();
            Timeout();
        }
    }

    void ControlModeSTM::StopTimer()
    {
        _advancedControlSettleTimer.Stop();
    }

    void ControlModeSTM::StartTimer()
    {
        TimeInterval timeout = DEPRECATEDVesselControlParameters::SettleTimeout();
        uint32_t ms = IsInRange( timeout ) ? ( ( timeout + TimeInterval::Offset ) * 1000 / TimeInterval::Scale ) : 5000;
        _advancedControlSettleTimer.Start( ms );
    }

    void ControlModeSTM::NotifyThreeAxisThrustHoldingDenied()
    {
        ControlModeChangeDenied( ControlMode::Thrust,
                                 ControlAction::Holding );
    }

    void ControlModeSTM::NotifyVirtualAnchorDenied()
    {
        if ( _advancedControlFunctionsAreAvailable && _autoTuneHasCompleted )
        {
            ControlModeChangeDenied( ControlMode::VirtualAnchor, ControlAction::Manoeuvring );

            // Also enable the JETanchor alarm notification to show the notification if
            // there is an active JETanchor relate error
            ControlModeSTM::JETanchorAlarmNotificationEnabled( ControlMode::VirtualAnchor, ControlAction::Manoeuvring );
        }
        else
        {
            JETanchorRefusedFunctionNotAvailable( ControlMode::VirtualAnchor, ControlAction::Manoeuvring );
        }

    }

    void ControlModeSTM::NotifyStationKeepingDenied()
    {
        if ( _advancedControlFunctionsAreAvailable && _autoTuneHasCompleted )
        {
            ControlModeChangeDenied( ControlMode::StationKeeping, ControlAction::Manoeuvring );

            // Also enable the JETanchor alarm notification to show the notification if
            // there is an active JETanchor relate error
            ControlModeSTM::JETanchorAlarmNotificationEnabled( ControlMode::StationKeeping, ControlAction::Manoeuvring );
        }
        else
        {
            JETanchorRefusedFunctionNotAvailable( ControlMode::StationKeeping, ControlAction::Manoeuvring );
        }
    }

    void ControlModeSTM::NotifyJETanchorAlarm()
    {
        // Action is called before the state machine changes it state.
        // Current Control Mode and Control Action are the ones we are exiting (see StateMachines.mdxml)
        ControlModeSTM::JETanchorAlarmNotificationEnabled( ControlModeManager::ControlMode(), ControlModeManager::ControlAction() );
    }

    void ControlModeSTM::ClearVelocityHoldingExitMode()
    {
        _velocityHoldingExitMode = ControlMode::Invalid;
    }

    void ControlModeSTM::SetVelocityHoldingExitToStationKeeping()
    {
        _velocityHoldingExitMode = ControlMode::StationKeeping;
    }

    void ControlModeSTM::SetVelocityHoldingExitToVirtualAnchor()
    {
        _velocityHoldingExitMode = ControlMode::VirtualAnchor;
    }

    /// IStateMachine Changed() function implementation.
    ///
    void ControlModeSTM::Changed( State previous, State current ) const
    {
        StateChanged( previous, current );
    }

    /// IStateMachine Emit() function implementation.
    ///
    void ControlModeSTM::Emit( Signal signal ) const
    {
        SignalEmitted( signal );
    }
}
