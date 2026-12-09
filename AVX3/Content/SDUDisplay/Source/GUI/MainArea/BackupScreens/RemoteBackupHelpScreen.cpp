/// Class to manage the Remote Backup control Help in the MainScreen area
///
///

// Includes
#include "RemoteBackupHelpScreen.h"
#include "RemoteBackupButtonMonitor.h"

// Defines & Macros
using namespace AVX3;

const BackupScreenBase::ButtonFunctions RemoteBackupHelpScreen::_HelpButtonFunction
{
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton0, BackupFunction::ExitToHomeScreen ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton1, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton2, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton3, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton4, BackupFunction::BackToPreviousScreen ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavUpButton, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavSelectButton, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavDownButton, BackupFunction::None )
};

// Class Implementation

RemoteBackupHelpScreen::RemoteBackupHelpScreen( ExitHandler* pexitToMainScreen ) :
    _exitToMainScreen( *pexitToMainScreen )
{
}

void RemoteBackupHelpScreen::EnterFromTop()
{
    UpdateButtonFunctions( _HelpButtonFunction );
}

void RemoteBackupHelpScreen::HandleSoftkey0()
{
    _exitToMainScreen();
}

DisplayButtonManager::Function RemoteBackupHelpScreen::ToDisplayButtonFunction( BackupFunction backupFunction )
{
    switch ( backupFunction )
    {
    case BackupFunction::ExitToHomeScreen:
        return DisplayButtonManager::Function::RemoteBackupExitToHomeScreen;
    case BackupFunction::BackToPreviousScreen:
        return DisplayButtonManager::Function::Back;
    default:
        break;
    }

    return DisplayButtonManager::Function::None;
}