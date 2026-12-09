/// Class to manage the Remote Backup Control Feedback Screen
///

#pragma once

// Includes
#include <stdint.h>
#include "GUI/MainArea/MenuScreens/MenuScreen.h"
#include "GUI/MainArea/BackupScreens/BackupScreenBase.h"
#include "RemoteBackupControlFeedbackViewModel.h"
#include "RemoteBackupButtonMonitor.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "HamRTime/Utilities/ChangeFilter.h"
#include "HamRTime/Collections/Array.h"

// Defines

// Types

namespace AVX3
{
    class RemoteBackupControlFeedbackScreen : public MenuScreen, public BackupScreenBase
    {
    public:

        /// Construct the RemoteBackupControlFeedbackScreen. There is no ExitHandler.
        ///
        RemoteBackupControlFeedbackScreen() {}

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Update the Feedback from the system model
        /// Done periodically
        ///
        /// @attribute Handler(CommandTick, 50)
        ///
        static void UpdateFeedback();

        /// @attribute Handler(InControlSetUpdated, Function)
        ///
        static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(IndicationFeedbackUpdated, Function)
        ///
        static void HandleIndicationFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(RemoteAvailabilityUpdated, Function)
        ///
        static void HandleRemoteAvailabilityUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        void HandleVesselOpenLoopControlUpdated( bool steeringInOpenLoop, bool reverseInOpenLoop );

        void HandleRemoteBackupIsActiveUpdated( bool portInBackup, bool stbdInBackup, bool centreInBackup );

        MenuScreen::ButtonPress GearboxControlSoftkey();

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

        /// Softkey0 is Exit from GearboxControl and back to either Backup Feedback Throttle or Reverse Control
        void HandleSoftkey0() override;

        /// Softkey1 is to enter to GearboxControl from BackupFeedback screen
        void HandleSoftkey1() override;

        /// Softkey3 is shortcut to Night Vision Menu
        void HandleSoftkey3() override;

        /// Softkey4 toggles the control Reverse -> Throttle or vise versa.
        void HandleSoftkey4() override;

        DisplayButtonManager::Function ToDisplayButtonFunction( BackupFunction backupFunction ) override;

        static bool _inBackupControlGearboxSelect;
        static bool _restoreBackupFunctions;

        // Controlling pulse animation when in OpenLoop backup control thru timer. Consider another alternative.
        static const uint32_t _PulseAnimationTime = 1000;
        static HamJet::RTE::Timing::ExpiryTimer _steeringFeedbackPulseAnimationTimer;
        static HamJet::RTE::Timing::ExpiryTimer _reverseFeedbackPulseAnimationTimer;

        // Variable to determine a change to Inc or Dec value from None of IndicationFeedback.
        static HamJet::Types::HJTypes::IncDec _indicationOpenLoopSteeringFeedback;
        static HamJet::Types::HJTypes::IncDec _indicationOpenLoopReverseFeedback;

        // keep track of the vessel control status
        static bool _steeringInOpenLoop;
        static bool _reverseInOpenLoop;

        // keep track of night vision mode availability
        static bool _nightVisionModeIsAvailable;

        static bool _inControl;
        static RemoteBackupControlFeedbackViewModel::ReverseThrustControlOption _reverseThrustControlOption;
        static RemoteBackupControlFeedbackViewModel::BackupLocation _backupLocation;
        static RemoteBackupControlFeedbackViewModel _remoteBackupControlFeedbackViewModel;

        // Only need to take the steering values as the reverse and throttle will be updated using the InControlFeedbackscreen
        static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::PercentageBipolar> _steeringPort;
        static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::PercentageBipolar> _steeringCentre;
        static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::PercentageBipolar> _steeringStbd;


        static const ButtonFunctions _ButtonsFunctionFeedbackRPMControl;
        static const ButtonFunctions _ButtonsFunctionFeedbackREVControl;
        static const ButtonFunctions _ButtonsFunctionFeedbackREVControlOpenLoop;
        static const ButtonFunctions _ButtonsFunctionFeedbackGearboxControl;
        static const ButtonFunctions _ButtonsFunctionFeedbackGearboxControlNVISAvailable;
    };

}
