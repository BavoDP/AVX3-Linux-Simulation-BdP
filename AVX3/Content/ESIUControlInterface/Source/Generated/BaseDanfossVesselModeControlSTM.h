/// DanfossVesselModeControlSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m DanfossVesselModeControlSTM -o Source/Generated/BaseDanfossVesselModeControlSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/DanfossVesselModeControlSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseDanfossVesselModeControlSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _DanfossVesselModeControlSTMState
    {
        /** For internal use */
        Invalid,
        CommandingReset,
        ResetInProgress,
        WaitingForFullyInModeFromReset,
        CommandingMode,
        TransitionInProgress,
        WaitingForFullyInModeFromTransition,
        InDesiredMode,
        NotFullyInMode,
        NotInDesiredMode,
        WaitForFeedbackUpdate,
        ECSOffline,
        StartupDelay,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseDanfossVesselModeControlSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _DanfossVesselModeControlSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseDanfossVesselModeControlSTM : protected HamJet::RTE::Patterns::IStateMachine<_DanfossVesselModeControlSTMState, _DanfossVesselModeControlSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _DanfossVesselModeControlSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _DanfossVesselModeControlSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        bool SubstateOfModeReset(State state) const;
        bool InModeReset() const;
        bool SubstateOfModeTransitioning(State state) const;
        bool InModeTransitioning() const;
        bool SubstateOfSteadyState(State state) const;
        bool InSteadyState() const;
        bool SubstateOfNotFullyFunctional(State state) const;
        bool InNotFullyFunctional() const;
        // Events


        void DesiredModeChanged(    );
        void ECSFeedbackChanged(    );
        void AttemptRecovery(    );
        void NotFullyInDesiredMode(    );
        void CommandCompleted(    );
        void TransitionStarted(    );
        void TimerExpired(    );
        void ResetStarted(    );
        void FullyInDesiredMode(    );
        void DanfossReportsTimeout(    );
        void FullyInCommandedMode(    );
        void ECSCommsOffline(    );
        void ECSCommsOnline(    );
        void CurrentVesselModeChanged(    );
        // Actions
protected:
        static const bool _Power2States = false;
        // Guards


        virtual bool DesiredModeIsAvailable() = 0;
        virtual bool ECSCommandingIsAllowed() = 0;
        virtual bool IsFullyInDesiredMode() = 0;
        virtual bool LastAcceptedCommandMatchesDesiredMode() = 0;
        virtual bool ResetIsAvailable() = 0;
        virtual bool RetryStandOffNotActive() = 0;
        // Actions


        virtual void CommandMode() = 0;
        virtual void CommandReset() = 0;
        virtual void CurrentVesselModeChangedUnexpectedly() = 0;
        virtual void FeedbackChangedUnexpectedly() = 0;
        virtual void FeedbackUpdated() = 0;
        virtual void ModeCommandFailed() = 0;
        virtual void ModeCommandNotActioned() = 0;
        virtual void ModeCommandSucceeded() = 0;
        virtual void ModeCommandTimedOut() = 0;
        virtual void ResetCommandFailed() = 0;
        virtual void ResetCommandNotActioned() = 0;
        virtual void ResetCommandSucceeded() = 0;
        virtual void ResetCommandTimedOut() = 0;
        virtual void StartCommandTimer() = 0;
        virtual void StartFullyInModeTimer() = 0;
        virtual void StartStableFeedbackTimer() = 0;
        virtual void SyncCommandToFeedback() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
