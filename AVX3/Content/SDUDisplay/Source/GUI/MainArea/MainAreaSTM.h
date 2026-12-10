/// MainArea state-machine
///
/// Based on various inputs this determines the state of the Main Area in the GUI
///

#pragma once

//Includes
#include "Generated/BaseMainAreaSTM.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include <stdint.h>

#include "SupportOperationsController.h"
#include "SDUDisplayParameters.h"
#include "SDUDisplay.h"
#include "Utilities.h"

namespace AVX3
{
class MainAreaSTM : public BaseMainAreaSTM
{
public:
    MainAreaSTM() :
        _inControl(false),
        _controlSetTypeIsStandard(false),
        _controlSetTypeIsThreeAxis(false),
        _anyNotInRemote(false),
        _participating(false),
        _externalProgrammingIsInProgress(false),
        _controlMethodIsDirectSurface(false),
        _isTrackingSetPoint(false),
        _controlModeIsVirtualAnchor(false),
        _controlModeIsHeadingAndVelocity(false),
        _controlActionIsHolding(false),
        _remoteBackupControllerIsActive(false)
    {
        // Start the timer for when we can start displaying normal home screens
        _outOfInitialWait = false;
        _initialWaitTimer.Start( _InitialWaitTime );

        StartMachine();
    };

    /// Find out whether the MainAreaSTM is in a screen that uses Navigation buttons
    ///
    bool MenuNavigationAvailable();

    /// Find out whether the MainAreaSTM is in a screen that allows for illumination control
    /// Mutually exclusive but not necessarily the inverse of MenuNavigationAvailable
    ///
    bool IlluminationControlAvailable();

    /// Find out whether the back button is available in the current state
    ///
    bool BackButtonAvailable();

    /// Get whether the currently displayed screen is part of an Adjustment Menu
    ///
    bool InAdjustmentMenu();

    /// Get whether the currently displayed screen is part of the Unit Replacement Menu
    ///
    bool InUnitReplacementMenu();

    /// Set whether the Node is Participating.
    /// After all variable changes of this kind have been done,
    /// a call to CheckHome should be done to force a re-evaluation.
    ///
    void SetParticipating( bool participating );

    /// Set whether external programming is happening.
    /// After all variable changes of this kind have been done,
    /// a call to CheckHome should be done to force a re-evaluation.
    ///
    void SetExternalProgrammingIsInProgress( bool inExternalProgramming );

    /// Set whether any propulsion lines are not in remote.
    /// After all variable changes of this kind have been done,
    /// a call to CheckHome should be done to force a re-evaluation.
    ///
    void SetAnyNotInRemote( bool anyNotInRemote );

    /// Set whether the Operating Position for this Node is In Control.
    /// After all variable changes of this kind have been done,
    /// a call to CheckHome should be done to force a re-evaluation.
    ///
    void SetInControl( bool inControl );

    /// Set whether Control Set Type is Standard
    ///
    void SetControlSetTypeIsStandard( bool isStandard );

    /// Set whether Control Set Type is Three-Axis
    ///
    void SetControlSetTypeIsThreeAxis( bool isThreeAxis );

    /// Set whether the control mode is station keeping
    ///
    void SetControlMethodIsDirectSurface( bool isDirect );

    /// Set whether we are tracking a Set Point
    ///
    void SetIsTrackingSetPoint( bool isTracking );

    /// Set whether the control mode is virtual anchor
    ///
    void SetControlModeIsVirtualAnchor( bool isVirtualAnchor );

    /// Set whether the control mode is Heading And Velocity
    ///
    void SetControlModeIsHeadingAndVelocity( bool isHeadingAndVelocity );

    /// Set whether the control action is holding
    ///
    void SetControlActionIsHolding( bool isHolding );

    /// Set whether its in Remote Backup Control
    ///
    void SetRemoteInBackup( bool remoteInBackup );

    /// Check the Initial Wait timer to see if it has expired.
    /// Will set the out of initial wait variable if it has
    /// After all variable changes of this kind have been done,
    /// a call to CheckHome should be done to force a re-evaluation.
    ///
    void CheckTimer();

    /// Manually expire the Initial Wait timer.
    /// Will set the out of initial wait variable if it has
    /// After all variable changes of this kind have been done,
    /// a call to CheckHome should be done to force a re-evaluation.
    ///
    void ExpireTimer();
    /// IStateMachine Changed() function implementation.
    /// Calls the StateChanged() Trigger function.
    ///
    void Changed( State previous, State current ) const override;

    /// IStateMachine Emit() function implementation.
    /// Calls the SignalEmitted() Trigger function.
    ///
    void Emit( Signal signal ) const override;

    /// Passes on state changes actioned by the MainAreaSTM to any handlers
    ///
    /// @attribute Trigger(MainAreaSTMStateChanged, Function)
    ///
    static void StateChanged( State previous, State current );

    /// Passes on signals emitted by the MainAreaSTM to any handlers.
    ///
    /// @attribute Trigger(MainAreaSTMSignal, Function)
    ///
    static void SignalEmitted( Signal signal );

    /// Find out whether any Control Set belonging to the same Operating Position as this Display is In Control
    ///
    bool InControl() override { return _inControl; }

    /// Find out whether the control set type is Standard.
    /// If not, it will be either Three-Axis or Targeted.
    ///
    bool ControlSetTypeIsStandard() { return _controlSetTypeIsStandard; }

    void SetUseWithBatteryFeedbackScreen( bool value ) { _useWithBatteryScreen = value;  }

    /// Find out whether the control set type is Three-axis.
    /// If not, it will be either Standard or Targeted.
    ///
    bool ControlSetTypeIsThreeAxis() { return _controlSetTypeIsThreeAxis; }

private:
    // Home Screen decision checks:
    // These checks are private so users of this class don't get the wrong idea about the direction of information flow.

    /// Find out whether the Node is Participating
    ///
    bool Participating() override { return _participating; }


    /// Find out whether the Node is Seeing external Programming messages
    ///
    bool InExternalProgramming() { return _externalProgrammingIsInProgress; }

    /// Find out whether any propulsion lines are not in remote
    ///
    bool AnyNotInRemote() override { return _anyNotInRemote; }

    /// Is this a hybrid vessel?
    ///
    bool UseWithBatteryScreen() override { return _useWithBatteryScreen; }

    /// Check whether we're out of the initial wait time.
    ///
    bool OutOfInitialWait() override { return _outOfInitialWait; }

    /// Check whether the control mode is station keeping
    ///
    bool ControlMethodIsDirectSurface() override { return _controlMethodIsDirectSurface; }

    /// Check whether we are tracking a Set Point
    ///
    bool IsTrackingSetPoint() override { return _isTrackingSetPoint; }

    /// Check whether the control mode is virtual anchor
    ///
    bool ControlModeIsVirtualAnchor() override { return _controlModeIsVirtualAnchor; }

    /// Check whether the control mode is Heading And Velocity
    ///
    bool ControlModeIsHeadingAndVelocity() override { return _controlModeIsHeadingAndVelocity; }

    /// Check whether the control action is holding
    ///
    bool ControlActionIsHolding() override { return _controlActionIsHolding; }

    /// End any running operation
    ///
    void FinishSupportOperation()
    {
        SupportOperationsController::Finish();
        SupportOperationsController::StopSupportNodeProcess();
    };

    /// Find out whether the adjustments menu is disabled
    ///
    bool AdjustmentsMenuIsDisabled() { return !SDUDisplayParameters::AdjustmentsMenuIsEnabled(); }


    /// Find out if vessel is in Backup Control. This feature is only for CCU which sets the _remoteBackupControllerIsActive.
    ///
    bool RemoteBackupControllerIsActive() override { return _remoteBackupControllerIsActive; }

    bool _inControl;
    bool _controlSetTypeIsStandard;
    bool _controlSetTypeIsThreeAxis;
    bool _anyNotInRemote;
    bool _participating;
    bool _externalProgrammingIsInProgress;
    bool _controlMethodIsDirectSurface;
    bool _isTrackingSetPoint;
    bool _controlModeIsVirtualAnchor;
    bool _controlModeIsHeadingAndVelocity;
    bool _controlActionIsHolding;
    bool _remoteBackupControllerIsActive;
    bool _useWithBatteryScreen;

    // We need to wait at least 3 seconds from startup before showing any home screen other than
    // the NotParticipating screen
    bool _outOfInitialWait;
    static const uint32_t _InitialWaitTime = 3000;
    HamJet::RTE::Timing::ExpiryTimer _initialWaitTimer;

};
}
