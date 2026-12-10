/// Class to manage the Remote Backup Warning Screen before entering Backup Control
///

// Includes
#include "RemoteBackupConfirmationScreen.h"
#include "RemoteBackupButtonMonitor.h"
#include "DisplayModelManager.h"
#include "GUI/MainArea/HomeScreens/InControlFeedbackScreen.h"

// Defines & Macros
using namespace AVX3;
using HamJet::Models::SystemModels::AVX3::SystemModel;

const BackupScreenBase::ButtonFunctions RemoteBackupConfirmationScreen::_ConfirmationScreenButtonFunction
{
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton0, BackupFunction::ExitToHomeScreen ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton1, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton2, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton3, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton4, BackupFunction::ToHelpScreen ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavUpButton, BackupFunction::OnOffPortOnly ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavSelectButton, BackupFunction::OnOffBackup ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavDownButton, BackupFunction::OnOffStbdOnly )
};

const BackupScreenBase::ButtonFunctions RemoteBackupConfirmationScreen::_SingleJetConfirmationScreenButtonFunction
{
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton0, BackupFunction::ExitToHomeScreen ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton1, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton2, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton3, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton4, BackupFunction::ToHelpScreen ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavUpButton, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavSelectButton, BackupFunction::OnOffBackup ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavDownButton, BackupFunction::None )
};

bool RemoteBackupConfirmationScreen::_isSingleJetSystem = false;

// Class Implementation
RemoteBackupConfirmationScreen::RemoteBackupConfirmationScreen( ExitHandler* phelpScreen, ExitHandler* pconfirm, ExitHandler* pexitToHomeScreen ) :
    _confirm( *pconfirm ),
    _exitToHomeScreen( *pexitToHomeScreen ),
    _helpScreen( *phelpScreen )
{
}


void RemoteBackupConfirmationScreen::HandleSystemModelUpdated()
{
    // Set System is SingleJet
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    _isSingleJetSystem = ( systemModel.PropulsionLines().Count() == 1 );
}

void RemoteBackupConfirmationScreen::Refresh()
{
    // Keep this screen up to date with the InControlFeedback as this affect the Navigation button displays. Specifically it needs
    // the latest value of `showCentre`, `showLeft` and `showRight`
    InControlFeedbackScreen::Refresh();

    if ( _warningScreenTimer.IsExpired() )
    {
        // exits to HomeScreen after timeout.
        _exitToHomeScreen();
    }
}

void RemoteBackupConfirmationScreen::EnterFromTop()
{
    UpdateButtonFunctions( _isSingleJetSystem ? _SingleJetConfirmationScreenButtonFunction : _ConfirmationScreenButtonFunction );

    // Re-Start expiry timer
    _warningScreenTimer.Start( _WarningScreenIdleTime );
}


void RemoteBackupConfirmationScreen::HandleRemoteBackupIsActiveUpdated( bool remoteInBackup )
{
    if ( remoteInBackup )
    {
        _confirm();
    }

    // No need to handle remoteInBackup = false. Let it timeout
}

void RemoteBackupConfirmationScreen::HandleSoftkey0()
{
    _exitToHomeScreen();
}

void RemoteBackupConfirmationScreen::HandleSoftkey4()
{
    _helpScreen();
}

DisplayButtonManager::Function RemoteBackupConfirmationScreen::ToDisplayButtonFunction( BackupFunction backupFunction )
{
    switch ( backupFunction )
    {
    case BackupFunction::ExitToHomeScreen:
        return DisplayButtonManager::Function::RemoteBackupExitToHomeScreen;

    case BackupFunction::ToHelpScreen:
        return DisplayButtonManager::Function::RemoteBackupToHelpScreen;

    case BackupFunction::OnOffBackup:
        return DisplayButtonManager::Function::RemoteBackupToFeedbackScreen;

    case BackupFunction::OnOffStbdOnly:
        return DisplayButtonManager::Function::RemoteBackupNavDownButton;

    case BackupFunction::OnOffPortOnly:
        return DisplayButtonManager::Function::RemoteBackupNavUpButton;
    default:
        break;
    }

    return DisplayButtonManager::Function::None;
}