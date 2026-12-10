/// AutomaticGearboxDemandSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m AutomaticGearboxDemandSTM -Dpower_2_states=1 -o Interface/BaseAutomaticGearboxDemandSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/AutomaticGearboxDemandSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseAutomaticGearboxDemandSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _AutomaticGearboxDemandSTMState
    {
        /** For internal use */
        Invalid,
        AchievedNeutralAuto = 0x2,
        RequestingNeutralAuto = 0x4,
        RequestingNeutralAutoFromDriveAuto = 0x8,
        RequestingDriveAuto = 0x10,
        AchievedDriveAuto = 0x20,
        AchievedNeutral = 0x40,
        RequestingNeutral = 0x80,
        Unknown = 0x100,
        RequestingDrive = 0x200,
        AchievedDrive = 0x400,
        RequestingBackflush = 0x800,
        AchievedBackflush = 0x1000,
        NotFitted = 0x2000,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseAutomaticGearboxDemandSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _AutomaticGearboxDemandSTMSignal
    {
        BackflushUnavailable,
        GearboxButtonUnavailable,
        StartDemandingBackflush,
        StartDemandingDrive,
        StartDemandingDriveAuto,
        StartDemandingNeutral,
        StartDemandingNeutralAuto,
    };
    class BaseAutomaticGearboxDemandSTM : protected HamJet::RTE::Patterns::IStateMachine<_AutomaticGearboxDemandSTMState, _AutomaticGearboxDemandSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _AutomaticGearboxDemandSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _AutomaticGearboxDemandSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        bool SubstateOfDemandNeutralAuto(State state) const;
        bool InDemandNeutralAuto() const;
        bool SubstateOfWaitingForNeutralAuto(State state) const;
        bool InWaitingForNeutralAuto() const;
        bool SubstateOfDemandDriveAuto(State state) const;
        bool InDemandDriveAuto() const;
        bool SubstateOfDemandNeutral(State state) const;
        bool InDemandNeutral() const;
        bool SubstateOfDemandDrive(State state) const;
        bool InDemandDrive() const;
        bool SubstateOfDemandBackflush(State state) const;
        bool InDemandBackflush() const;
        bool SubstateOfStopped(State state) const;
        bool InStopped() const;
        // Events


        void GearboxButtonPressed(    );
        void WaitForGearChangeTimerExpired(    );
        void ForceNeutral(    );
        void FeedbackIsDrive(    );
        void FeedbackIsNeutral(    );
        void ForceUnknown(    );
        void ForceNotFitted(    );
        void GearboxFitted(    );
        void DisengageDriveAuto(    );
        void EngageDriveAuto(    );
        void ForceDrive(    );
        void FeedbackIsDriveAuto(    );
        void FeedbackIsNeutralAuto(    );
        void ForceDriveAuto(    );
        void ForceNeutralAuto(    );
        void ForceBackflush(    );
        void FeedbackIsBackflush(    );
        void GearboxButtonHeld(    );
        void GearboxButtonReleased(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool BackflushIsAvailable() = 0;
        virtual bool GearboxButtonIsAvailable() = 0;
        virtual bool IsStoppedOrNotOverridden() = 0;
        // Actions


        virtual void StartWaitForGearChangeTimer() = 0;
        virtual void StopWaitForGearChangeTimer() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
        State _lastDemandneutralautoState;
        State _lastDemanddriveautoState;
        State _lastDemandneutralState;
        State _lastDemanddriveState;
        State _lastDemandbackflushState;
    };
}
