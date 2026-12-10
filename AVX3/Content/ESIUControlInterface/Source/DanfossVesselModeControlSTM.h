/// State Machine for Danfoss Vessel Mode Control
///
/// The base state machine and most of this implementation is agnostic to what the modes actually are
/// and just tracks whether or not we're fully in the desired mode, or in a state of transitioning or resetting.
/// Currently assumes the mode type is the SeriesMode enum from DanfossECSTypes, but this could easily be
/// abstracted out in future by making this a template class on the mode type.
/// Refer to http://hamctl/svn/FutureProducts/Hybrid/Software%20Architecture/DanfossECSVesselModeControl.pdf for
/// documentation on how (we think) the Danfoss ECS works in terms of mode control, and the design philosophy
/// behind this state machine.
/// Users of this state machine should regularly call Update with updated feedback and demands, and should
/// then use the VesselModeCommand and ResetCommand methods to get the commands to be sent to the ECS.
/// If the owning node isn't currently in control of the ECS (e.g. doesn't have the virtual Mux) it should
/// continue to update the state machine, but should not act on the commands it generates.
///
#pragma once

#include "Generated/BaseDanfossVesselModeControlSTM.h"

#include "DanfossECSTypes/Types.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJDataUtilities/Discretionary.h"

namespace AVX3
{
    struct ECSFeedback
    {
        // Note - we use the Danfoss signal names here, which are a little confusing!

        // The mode the vessel is currently - we'd call this "Vessel Mode Feedback"
        HamJet::Data::Utilities::Discretionary<HamJet::Types::DanfossECSTypes::SeriesMode> CurrentVesselMode;
        // The last mode command that the ECS considered acting on - not really feedback at all!
        HamJet::Data::Utilities::Discretionary<HamJet::Types::DanfossECSTypes::SeriesMode> VesselModeFeedback;
        // The last reset command that the ECS considered acting on
        HamJet::Data::Utilities::Discretionary<HamJet::Types::DanfossECSTypes::ModeResetCommand> ModeResetFeedback;
        // True when a transition is in progress, otherwise false
        bool ModeChangeNotCompleted;
        // True when a timeout occurred VesselModeFeedback- reset when a new command is acted on
        bool ModeChangeTimeout;

        /// Update from new values
        /// Returns true if any of the three mode registers change:
        /// Current Vessel Mode, Vessel Mode Command, Vessel Mode Command Feedback
        /// Does not count a change in Mode Change Note Completed or Mode Change Timed Out as a change
        ///
        bool UpdateAndDetectModeChange( const ECSFeedback& newFeedback );

    };

    class DanfossVesselModeControlSTM : public BaseDanfossVesselModeControlSTM
    {
    public:

        enum class CommandResult
        {
            ResetCommandStarted,
            ResetCommandNotAccepted,
            ResetCommandTimedOut,
            ResetCommandSucceeded,
            ResetCommandFailed,
            ResetCommandCancelled,
            ModeCommandStarted,
            ModeCommandNotAccepted,
            ModeCommandTimedOut,
            ModeCommandSucceeded,
            ModeCommandFailed,
            ModeCommandCancelled
        };

        using CommandResultHandler = HamJet::RTE::Patterns::IFunctor<void, CommandResult>;
        using FullyInModeFunctor = HamJet::RTE::Patterns::IFunctor<bool, HamJet::Types::DanfossECSTypes::SeriesMode>;

        // This is a stand-off time to apply between subsequent mode commands and subsequent reset times
        // The rationale is that if a mode transition fails, but the ECS still indicates that that mode
        // is available, we don't immediately restart the transition before the ECS has seem us return the command
        // back to the current mode.
        static constexpr uint32_t CommandStandOffTime = 3'000;

        // A delay to apply after seeing the ECS feedback change, or to wait to be "fully in mode" after
        // a transition has completed, to ensure that we have had a chance to
        // read all relevant registers and prevent the STM acting on half update information
        static constexpr uint32_t StableFeedbackDelay = 3'000;

        DanfossVesselModeControlSTM( CommandResultHandler& resultHandler,
                                     FullyInModeFunctor& fullyInDesireMode  );

        /// Update the state machine and advance its state
        ///
        /// @param feedback                 The latest feedback from the ECS
        /// @param desiredMode              The mode that we would like to be in
        /// @param allowedModes             Flags containing the set of currently allowed modes.
        /// @param resetIsAvailable         True if the system is in a state where a Reset is likely to succeed
        /// @param ecsCommandingIsAllowed   True if the state machine is allowed to start a transition or a reset
        /// @param ecsIsOnline              True if the ECS is currently Online, i.e., we have comms with it.
        ///
        void Update( ECSFeedback feedback,
                     std::optional<HamJet::Types::DanfossECSTypes::SeriesMode> desiredMode,
                     HamJet::Models::System::DanfossECS::ModeStatusFlags allowedModes,
                     bool resetIsAvailable,
                     bool ecsCommandingIsAllowed,
                     bool ecsIsOnline );

        /// The mode we'd like to be in. This may not be the last commanded mode,
        /// or the current mode
        ///
        HamJet::Types::DanfossECSTypes::SeriesMode DesiredMode() const { return _desiredMode; }

        // State to output to the ECS:
        HamJet::Types::DanfossECSTypes::SeriesMode VesselModeCommand() const { return _modeCommand; }
        HamJet::Types::DanfossECSTypes::ModeResetCommand ModeResetCommand() const { return _resetCommand; }
        bool ModeChangeUnexpectedly() const { return _modeChangedUnexpectedly; }

        // Allow users to access the feedback state we hold:
        auto CurrentVesselMode() const { return _feedback.CurrentVesselMode; }

    protected:
        void ClearPendingOperation();

    private:
        static constexpr bool _Trace = false;

        void Changed( State previous, State current ) const override;

        // Signals not used in this STM
        void Emit( Signal signal ) const override {};

        // Guard Implementation:
        bool DesiredModeIsAvailable() override { return _desiredModeIsAvailable; }
        bool ResetIsAvailable() override { return _resetIsAvailable; }
        bool IsFullyInDesiredMode() override;
        bool ECSCommandingIsAllowed() override { return _ecsCommandingIsAllowed; }
        bool RetryStandOffNotActive() override;
        bool LastAcceptedCommandMatchesDesiredMode() override;

        // Activity Implementation:
        void SyncCommandToFeedback() override;

        void CommandReset() override;
        void ResetCommandNotActioned() override;
        void ResetCommandTimedOut() override;
        void ResetCommandFailed() override;
        void ResetCommandSucceeded() override;

        void CommandMode() override;
        void ModeCommandNotActioned() override;
        void ModeCommandTimedOut() override;
        void ModeCommandFailed() override;
        void ModeCommandSucceeded() override;

        void StartCommandTimer() override;
        void StartFullyInModeTimer() override;
        void StartStableFeedbackTimer() override;

        void FeedbackUpdated() override;
        void FeedbackChangedUnexpectedly() override;
        void CurrentVesselModeChangedUnexpectedly() override;

        CommandResultHandler& _commandResultHandler;
        FullyInModeFunctor& _fullyInMode;

        ECSFeedback _feedback;

        // We store this separately from the feedback to track the last functional value
        HamJet::Types::DanfossECSTypes::SeriesMode _lastFunctionalVesselModeFeedback;

        HamJet::RTE::Timing::ExpiryTimer _retryStandOffTimer;

        // General purpose timer used for command time outs, to wait for stable ECS feedback
        // and wait for feedback to follow up following a transition
        // It is started on entry to particular states, and on expiry the TimerExpired transition is called
        HamJet::RTE::Timing::ExpiryTimer _stateTimer;

        HamJet::Types::DanfossECSTypes::SeriesMode _desiredMode;

        // Commands to output to  the ECS
        HamJet::Types::DanfossECSTypes::SeriesMode _modeCommand;
        HamJet::Types::DanfossECSTypes::ModeResetCommand _resetCommand;

        bool _resetIsAvailable;
        bool _desiredModeIsAvailable;
        bool _ecsCommandingIsAllowed;
        bool _modeChangedUnexpectedly;
};
}
