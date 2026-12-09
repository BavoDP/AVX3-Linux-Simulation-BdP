/// Class to manage the Remote Backup Warning Screen before entering Backup Control
///

#pragma once

#include <stdint.h>
#include "RemoteBackupButtonMonitor.h"
#include "BackupScreenBase.h"
#include "GUI/MainArea/MenuScreens/MenuScreen.h"
#include "HamRTime/Collections/Array.h"

namespace AVX3
{
    class RemoteBackupConfirmationScreen : public MenuScreen, public BackupScreenBase
    {
    public:
        /// Construct the RemoteBackupConfirmationScreen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        ///
        RemoteBackupConfirmationScreen( ExitHandler* phelpScreen, ExitHandler* pconfirm, ExitHandler* pexitToHomeScreen );

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Handle the System Model being updated
        ///
        /// @attribute Handler(SystemModelUpdated, Function )
        ///
        static void HandleSystemModelUpdated();

        void HandleRemoteBackupIsActiveUpdated( bool remoteInBackup );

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

        void HandleSoftkey4() override;

        DisplayButtonManager::Function ToDisplayButtonFunction( BackupFunction backupFunction ) override;

        ExitHandler& _confirm;
        ExitHandler& _exitToHomeScreen;
        ExitHandler& _helpScreen;

        static bool _isSingleJetSystem;

        static const uint32_t _WarningScreenIdleTime = 5000;
        HamJet::RTE::Timing::ExpiryTimer _warningScreenTimer;

        static const ButtonFunctions _ConfirmationScreenButtonFunction;
        static const ButtonFunctions _SingleJetConfirmationScreenButtonFunction;
    };
}
