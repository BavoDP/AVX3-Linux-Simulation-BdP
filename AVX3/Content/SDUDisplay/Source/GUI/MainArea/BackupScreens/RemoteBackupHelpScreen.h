/// Class to manage the Remote Backup control Help in the MainScreen area
///
///

#pragma once

// Includes
#include "RemoteBackupButtonMonitor.h"
#include "BackupScreenBase.h"
#include "GUI/MainArea/MenuScreens/MenuScreen.h"
#include "HamRTime/Collections/Array.h"

namespace AVX3
{
    class RemoteBackupHelpScreen : public MenuScreen, public BackupScreenBase
    {
    public:
        /// Construct the RemoteBackupHelpScreen.
        explicit RemoteBackupHelpScreen( ExitHandler* pexitToMainScreen );

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override {}

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

    private:
        /// @see MenuScreen::HandleNavUp()
        ///
        void HandleNavUp() override {}

        /// @see MenuScreen::HandleNavSelect()
        ///
        void HandleNavSelect() override {}

        /// @see MenuScreen::HandleNavDown()
        ///
        void HandleNavDown() override {}

        void HandleSoftkey0() override;

        DisplayButtonManager::Function ToDisplayButtonFunction( BackupFunction backupFunction ) override;

        static const ButtonFunctions _HelpButtonFunction;

        ExitHandler& _exitToMainScreen;
    };
}
