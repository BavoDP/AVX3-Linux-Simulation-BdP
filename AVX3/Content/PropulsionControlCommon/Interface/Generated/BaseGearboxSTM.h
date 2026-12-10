/// GearboxSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m GearboxSTM -Dpower_2_states=1 -o Interface/Generated/BaseGearboxSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/GearboxSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseGearboxSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _GearboxSTMState
    {
        /** For internal use */
        Invalid,
        Neutral = 0x2,
        EngagingBackflush = 0x4,
        EngagingDrive = 0x8,
        CancellingDriveEngagement = 0x10,
        CancellingBackflushEngagement = 0x20,
        Drive = 0x40,
        DisengagingDrive = 0x80,
        Backflush = 0x100,
        DisengagingBackflush = 0x200,
        Unknown = 0x400,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseGearboxSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _GearboxSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseGearboxSTM : protected HamJet::RTE::Patterns::IStateMachine<_GearboxSTMState, _GearboxSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _GearboxSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _GearboxSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        bool SubstateOfInNeutral(State state) const;
        bool InInNeutral() const;
        bool SubstateOfInDrive(State state) const;
        bool InInDrive() const;
        bool SubstateOfInBackflush(State state) const;
        bool InInBackflush() const;
        // Events


        void WantDrive(    );
        void WantNeutral(    );
        void WantBackflush(    );
        void ForceDrive(    );
        void ForceNeutral(    );
        void ForceBackflush(    );
        void ForceUnknown(    );
        void FeedbackNeutral(    );
        void FeedbackBackflush(    );
        void FeedbackDrive(    );
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool BackflushIsFitted() = 0;
        virtual bool FeedbackIsNeutral() = 0;
        virtual bool ShiftInhibitedToBackflush() = 0;
        virtual bool ShiftInhibitedToDrive() = 0;
        virtual bool ShiftInhibitedToNeutral() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
