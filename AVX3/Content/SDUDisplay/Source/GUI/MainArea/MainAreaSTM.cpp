/// MainArea state-machine
///
/// Based on various inputs this determines the state of the Main Area in the GUI
///

//Includes
#include "MainAreaSTM.h"

namespace AVX3
{

bool MainAreaSTM::MenuNavigationAvailable()
{
    switch ( _state )
    {
        // No menu navigation on home screens or Alarm Details screen
        case State::HomeNotParticipating:
        case State::HomeWifiSettings:
        case State::HomeNotInRemote:
        case State::HomeInControlFeedback:
        case State::HomeInControlFeedbackWithBattery:
        case State::HomeNotInControl:
        case State::ThreeAxisHomeInControlFeedback:
        case State::ThreeAxisHomeNotInControl:
        case State::HomeVirtualAnchor:
        case State::HomeSetPointTracking:
        case State::HomeHeadingAndVelocity:
        case State::HomeNotTracking:
        case State::AlarmDetails:
        case State::Invalid:

        // When in BackupControl ( including Help and Confirmation ) screen, MenuNavigation is not available.
        case State::BackupControlConfirmation:
        case State::BackupControlHelp:
        case State::RemoteBackupInControlFeedback:
        case State::RemoteBackupNotInControlFeedback:
            return false;
        // All other menu screens have navigation available
        default:
            return true;
    }
}

bool MainAreaSTM::IlluminationControlAvailable()
{
    switch ( _state )
    {
        // All home screens and the Alarm Details screen allow illumination control
        case State::HomeNotParticipating:
        case State::HomeWifiSettings:
        case State::HomeNotInRemote:
        case State::HomeInControlFeedback:
        case State::HomeInControlFeedbackWithBattery:
        case State::HomeNotInControl:
        case State::ThreeAxisHomeInControlFeedback:
        case State::ThreeAxisHomeNotInControl:
        case State::HomeVirtualAnchor:
        case State::HomeSetPointTracking:
        case State::HomeHeadingAndVelocity:
        case State::HomeNotTracking:
        case State::RemoteBackupNotInControlFeedback:
        case State::AlarmDetails:
        case State::Invalid:
            return true;
        // All other menu screens don't
        default:
            return false;
    }
}

bool MainAreaSTM::BackButtonAvailable()
{
    switch ( _state )
    {
        // No back button on home screens
        case State::HomeNotParticipating:
        case State::HomeWifiSettings:
        case State::HomeNotInRemote:
        case State::HomeInControlFeedback:
        case State::HomeInControlFeedbackWithBattery:
        case State::HomeNotInControl:
        case State::ThreeAxisHomeInControlFeedback:
        case State::ThreeAxisHomeNotInControl:
        case State::HomeVirtualAnchor:
        case State::HomeSetPointTracking:
        case State::HomeHeadingAndVelocity:
        case State::HomeNotTracking:
        // No back button on Software Update Screens. Software Update cannot be canceled!
        case State::AutomaticSoftwareUpdateProgress:
        case State::FullSystemUpgradeProgress:

        // No back button on SDU Backup. Except for State::BackupControlHelp:
        case State::RemoteBackupInControlFeedback:
        case State::RemoteBackupNotInControlFeedback:
        case State::BackupControlConfirmation:
            return false;
        // All other screens have a back button
        default:
            return true;
    }
}

bool MainAreaSTM::InAdjustmentMenu()
{
    switch ( _state )
    {
        // These are all the Adjustment Menu screens:
        case MainAreaSTM::State::MenuAdjustments:
        case MainAreaSTM::State::AdjustmentList:
        case MainAreaSTM::State::Adjustment:
        case MainAreaSTM::State::PropulsionAdjustment:
        case MainAreaSTM::State::MenuPropulsionSettings:
        case MainAreaSTM::State::PropulsionAdjustmentList:
        case MainAreaSTM::State::PropulsionSettingCategoryList:
        case MainAreaSTM::State::JetSetupProcedureList:
        case MainAreaSTM::State::JetSetupSummary:
        case MainAreaSTM::State::JetSetupWarning:
        case MainAreaSTM::State::JetSetup:
        case MainAreaSTM::State::ShoreCharging:
            return true;
        default:
            // And all the others aren't
            return false;
    }
}

bool MainAreaSTM::InUnitReplacementMenu()
{
    switch ( _state )
    {
        // These are all the Unit Replacement Menu screens:
        case MainAreaSTM::State::UnitReplacement:
        case MainAreaSTM::State::MissingUnitList:
        case MainAreaSTM::State::UnexpectedUnitList:
        case MainAreaSTM::State::MovedUnitList:
        case MainAreaSTM::State::ReplacementConfirmationList:
        case MainAreaSTM::State::RegistrationStatus:
            return true;
        default:
            // And all the others aren't
            return false;
    }
}

void MainAreaSTM::SetParticipating( bool participating )
{
    _participating = participating;
}

void MainAreaSTM::SetExternalProgrammingIsInProgress( bool inExternalProgramming )
{
    _externalProgrammingIsInProgress = inExternalProgramming;
}


void MainAreaSTM::SetAnyNotInRemote( bool anyNotInRemote )
{
    _anyNotInRemote = anyNotInRemote;
}

void MainAreaSTM::SetInControl( bool inControl )
{
    _inControl = inControl;
}

void MainAreaSTM::SetControlSetTypeIsStandard(bool isStandard)
{
    _controlSetTypeIsStandard = isStandard;
    if ( isStandard )
    {
        _controlSetTypeIsThreeAxis = false;
    }
}

void MainAreaSTM::SetControlSetTypeIsThreeAxis( bool isThreeAxis )
{
    _controlSetTypeIsThreeAxis = isThreeAxis;
    if ( isThreeAxis )
    {
        _controlSetTypeIsStandard = false;
    }
}

void MainAreaSTM::SetControlMethodIsDirectSurface( bool isDirect )
{
    _controlMethodIsDirectSurface = isDirect;
}

void MainAreaSTM::SetIsTrackingSetPoint( bool isTracking )
{
    _isTrackingSetPoint = isTracking;
}

void MainAreaSTM::SetControlModeIsVirtualAnchor( bool isVirtualAnchor )
{
    _controlModeIsVirtualAnchor = isVirtualAnchor;
}

void MainAreaSTM::SetControlModeIsHeadingAndVelocity( bool isHeadingAndVelocity )
{
    _controlModeIsHeadingAndVelocity = isHeadingAndVelocity;
}

void MainAreaSTM::SetControlActionIsHolding( bool isHolding )
{
    _controlActionIsHolding = isHolding;
}

void MainAreaSTM::SetRemoteInBackup( bool remoteInBackup )
{
    _remoteBackupControllerIsActive = remoteInBackup;
}

void MainAreaSTM::CheckTimer()
{
    if ( _initialWaitTimer.IsExpired() )
    {
        _outOfInitialWait = true;
        _initialWaitTimer.Stop();
    }
}

void MainAreaSTM::ExpireTimer()
{
    _initialWaitTimer.Stop();
    _outOfInitialWait = true;
}

/// IStateMachine Changed() function implementation.
///
void MainAreaSTM::Changed( State previous, State current ) const
{
    StateChanged( previous, current );
}

/// IStateMachine Emit() function implementation.
///
void MainAreaSTM::Emit( Signal signal ) const
{
    SignalEmitted( signal );
}

}
