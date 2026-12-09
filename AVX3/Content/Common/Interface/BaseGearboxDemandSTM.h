/// GearboxDemandSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m GearboxDemandSTM -Dpower_2_states=1 -o Interface/BaseGearboxDemandSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/GearboxDemandSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseGearboxDemandSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _GearboxDemandSTMState
    {
        /** For internal use */
        Invalid,
        RequestingBackflush = 0x2,
        AchievedBackflush = 0x4,
        RequestingDrive = 0x8,
        AchievedDrive = 0x10,
        AchievedNeutral = 0x20,
        RequestingNeutralFromDrive = 0x40,
        RequestingNeutral = 0x80,
        Unknown = 0x100,
        NotFitted = 0x200,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseGearboxDemandSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _GearboxDemandSTMSignal
    {
        BackflushUnavailable,
        GearboxButtonUnavailable,
        StartDemandingBackflush,
        StartDemandingDrive,
        StartDemandingNeutral,
    };
    class BaseGearboxDemandSTM : protected HamJet::RTE::Patterns::IStateMachine<_GearboxDemandSTMState, _GearboxDemandSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _GearboxDemandSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _GearboxDemandSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        bool SubstateOfDemandBackflush(State state) const;
        bool InDemandBackflush() const;
        bool SubstateOfDemandDrive(State state) const;
        bool InDemandDrive() const;
        bool SubstateOfDemandNeutral(State state) const;
        bool InDemandNeutral() const;
        bool SubstateOfWaitingForNeutral(State state) const;
        bool InWaitingForNeutral() const;
        bool SubstateOfStopped(State state) const;
        bool InStopped() const;
        // Events


        void GearboxButtonPressed(    );
        void GearboxButtonHeld(    );
        void GearboxButtonReleased(    );
        void WaitForGearChangeTimerExpired(    );
        void ForceBackflush(    );
        void ForceNeutral(    );
        void ForceDrive(    );
        void FeedbackIsDrive(    );
        void FeedbackIsNeutral(    );
        void FeedbackIsBackflush(    );
        void ForceUnknown(    );
        void ForceNotFitted(    );
        void GearboxFitted(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool BackflushIsAvailable() = 0;
        virtual bool GearboxButtonIsAvailable() = 0;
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
        State _lastDemandbackflushState;
        State _lastDemanddriveState;
        State _lastDemandneutralState;
    };
}
