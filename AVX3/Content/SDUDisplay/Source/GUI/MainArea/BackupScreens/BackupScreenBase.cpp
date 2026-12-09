/// Class to manage the Common Methods of Remote Backup Screens MainScreen area
///
///

// Includes
#include "BackupScreenBase.h"

// Defines & Macros
using namespace AVX3;

// Class Implementation
BackupScreenBase::BackupScreenBase()
{
}

DisplayButtonManager::Function BackupScreenBase::ButtonFunction( DisplayButtonManager::Button button )
{
    if ( RemoteBackupButtonMonitor::RemoteBackupControlButtons() == nullptr )
    {
        return DisplayButtonManager::Function::None;
    }

    return ToDisplayButtonFunction( RemoteBackupButtonMonitor::RemoteBackupControlButtons()->Item( static_cast<uint32_t>(button) ).Function );
}

void BackupScreenBase::ResetButtonFunctions()
{
    RemoteBackupButtonMonitor::SetBackupButton( nullptr );
}

void BackupScreenBase::UpdateButtonFunctions( const ButtonFunctions& buttonFunction )
{
    RemoteBackupButtonMonitor::SetBackupButton( &buttonFunction );
}
