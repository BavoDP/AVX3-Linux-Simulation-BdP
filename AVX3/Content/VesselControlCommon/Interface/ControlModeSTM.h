/// ControlMode state-machine
///
/// Based on various inputs this determines the state of the Control Mode in the Vessel Controller
///

#pragma once

// Includes
#include "Generated/BaseControlModeSTM.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "LeadershipManager.h"

class TestControlModeSTM;

namespace AVX3
{
class ControlModeSTM : public BaseControlModeSTM
{
public:
    ControlModeSTM():
        _controlInputCriteriaIsMet( false ),
        _propulsionLineCriteriaIsMet( false ),
        _advancedControllerCriteriaIsMet( false ),
        // This is defaulted to true to keep align with the fault flag default value.
        _autoTuneHasCompleted( true ),
        _advancedControlFunctionsAreAvailable( false )
    {
        ClearVelocityHoldingExitMode();
        StartMachine();
    };

    /// Set whether the control set in-control meets criteria or not.
    ///
    void SetControlInputCriteriaIsMet( bool isMet );

    /// Set whether the propulsion-line criteria is met or not.
    ///
    void SetPropulsionLineCriteriaIsMet( bool isMet );

    /// Set whether the Advanced Controller criteria is met or not.
    ///
    void SetAdvancedControllerCriteriaIsMet( bool isMet );

    /// Find out whether the propulsion-line criteria is met or not.
    ///
    bool PropulsionLineCriteriaIsMet() { return _propulsionLineCriteriaIsMet; };

    /// Find out whether the entry to Advanced Control Navigation-based Modes is met or not.
    /// This is a super-set of propulsion-line criteria and advanced controller criteria (BUT excludes Control Input Criteria).
    ///
    bool NavigationControlCriteriaIsMet() { return _propulsionLineCriteriaIsMet && _advancedControllerCriteriaIsMet; };

    /// Find out whether the standard control system as a whole meets criteria or not.
    /// This is a super-set of control-set input criteria and propulsion-line criteria.
    ///
    bool StandardControlCriteriaIsMet() override { return _controlInputCriteriaIsMet && _propulsionLineCriteriaIsMet; };

    /// Find out whether the entry to Advanced Control Modes is met or not.
    /// This is a super-set of control-set input criteria AND propulsion-line criteria AND advanced controller criteria.
    ///
    bool AdvancedControlCriteriaIsMet() override { return _controlInputCriteriaIsMet && _propulsionLineCriteriaIsMet && _advancedControllerCriteriaIsMet; };

    /// Set whether the auto tune has completed or not.
    ///
    void SetAutoTuneHasCompleted( bool hasCompleted ) { _autoTuneHasCompleted = hasCompleted; };

    /// Find out whether the auto tune has completed or not.
    ///
    bool AutoTuneHasCompleted() override { return _autoTuneHasCompleted; };

    /// Set whether any Advanced Control functions are available or not.
    ///
    void SetAdvancedControlFunctionsAreAvailable( bool available ) { _advancedControlFunctionsAreAvailable = available; };

    /// Find out whether this Node is Leading the Vessel Group or not.
    ///
    bool IsLeading() override { return LeadershipManager::IsLeading( HamJet::Types::AVX3Types::Group::Vessel ); };

    /// This acts as a proxy to the base SetState method.
    /// This is intended to be used by the following (Standby) Vessel Leader to sync its state with the leading Node.
    ///
    void SetState( State state ) override;

    /// Check to see whether any timers have expired and do the relevant action
    ///
    void CheckExpiry();

    /// Stop the timer for going to the target mode.
    ///
    void StopTimer() override;

    /// Start the timer for going to the target mode.
    ///
    void StartTimer() override;

    /// Notify the user that the Control Mode change action is denied.
    ///
    void NotifyThreeAxisThrustHoldingDenied() override;
    void NotifyVirtualAnchorDenied() override;
    void NotifyStationKeepingDenied() override;
    void NotifyJETanchorAlarm() override;

    void ClearVelocityHoldingExitMode() override;
    void SetVelocityHoldingExitToStationKeeping() override;
    void SetVelocityHoldingExitToVirtualAnchor() override;
    bool VelocityHoldingExitToStationKeeping() override { return _velocityHoldingExitMode == HamJet::Types::HJTypes::ControlMode::StationKeeping; }
    bool VelocityHoldingExitToVirtualAnchor() override { return _velocityHoldingExitMode == HamJet::Types::HJTypes::ControlMode::VirtualAnchor; }

    ///
    /// @attribute Trigger(ControlModeChangeDenied, Function)
    ///
    void ControlModeChangeDenied( HamJet::Types::HJTypes::ControlMode deniedControlMode, HamJet::Types::HJTypes::ControlAction deniedControlAction );

    ///
    /// @attribute Trigger(JETanchorRefusedFunctionNotAvailable, Function)
    ///
    void JETanchorRefusedFunctionNotAvailable( HamJet::Types::HJTypes::ControlMode deniedControlMode,
                                               HamJet::Types::HJTypes::ControlAction deniedControlAction );

    /// Enable the JETanchor Alarm Notification
    /// @attribute Trigger(JETanchorAlarmNotificationEnabled, Function)
    ///
    void JETanchorAlarmNotificationEnabled( HamJet::Types::HJTypes::ControlMode controlMode, HamJet::Types::HJTypes::ControlAction controlAction );

    /// IStateMachine Changed() function implementation.
    /// Calls the StateChanged() Trigger function.
    ///
    void Changed( State previous, State current ) const override;

    /// IStateMachine Emit() function implementation.
    /// Calls the SignalEmitted() Trigger function.
    ///
    void Emit( Signal signal ) const override;

    /// Passes on state changes actioned by the ControlModeSTM to any handlers
    ///
    /// @attribute Trigger(ControlModeSTMStateChanged, Function)
    ///
    static void StateChanged( State previous, State current );

    /// Passes on signals emitted by the ControlModeSTM to any handlers.
    ///
    /// @attribute Trigger(ControlModeSTMSignal, Function)
    ///
    static void SignalEmitted( Signal signal );

private:
    bool _controlInputCriteriaIsMet;
    bool _propulsionLineCriteriaIsMet;
    bool _advancedControllerCriteriaIsMet;
    bool _autoTuneHasCompleted;
    bool _advancedControlFunctionsAreAvailable;

    HamJet::Types::HJTypes::ControlMode _velocityHoldingExitMode;

    HamJet::RTE::Timing::ExpiryTimer _advancedControlSettleTimer;

    friend class ::TestControlModeSTM;
};

}
// namespace AVX3
