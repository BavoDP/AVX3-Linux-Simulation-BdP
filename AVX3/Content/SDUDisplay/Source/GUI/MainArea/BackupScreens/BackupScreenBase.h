/// Class to manage the Common Methods of Remote Backup Screens MainScreen area
///
///

#pragma once

// Includes
#include <stdint.h>
#include "RemoteBackupButtonMonitor.h"
#include "HamRTime/Collections/Array.h"

namespace AVX3
{
    class BackupScreenBase
    {
    public:
        using ButtonFunctions = HamJet::RTE::Collections::FixedSizeArray<RemoteBackupButtonMonitor::RemoteBackupButton, 8>;
        using BackupFunction = RemoteBackupButtonMonitor::RemoteBackupInputFunction;

        /// Construct the BackupScreenBase
        ///
        BackupScreenBase();

        virtual DisplayButtonManager::Function ButtonFunction( DisplayButtonManager::Button button );
        static void ResetButtonFunctions();

    protected:

        virtual DisplayButtonManager::Function ToDisplayButtonFunction( BackupFunction backupFunction ) = 0;
        static void UpdateButtonFunctions( const ButtonFunctions& buttonFunction );
    };
}
