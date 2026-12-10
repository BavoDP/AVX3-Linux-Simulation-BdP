/// TerminatorSetupSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m TerminatorSetupSTM -Dpower_2_states=1 -o Source/Generated/BaseTerminatorSetupSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/TerminatorSetupSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseTerminatorSetupSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _TerminatorSetupSTMState
    {
        /** For internal use */
        Invalid,
        CoolDown = 0x2,
        WaitingForThirdButtonPress = 0x4,
        WaitingForTwoButtonsPressed = 0x8,
        TerminatorOn = 0x10,
        TerminatorOff = 0x20,
        NotInSetup = 0x40,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseTerminatorSetupSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _TerminatorSetupSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseTerminatorSetupSTM : protected HamJet::RTE::Patterns::IStateMachine<_TerminatorSetupSTMState, _TerminatorSetupSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _TerminatorSetupSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _TerminatorSetupSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfInSetup(State state) const;
        bool InInSetup() const;
        bool SubstateOfSettingTerminator(State state) const;
        bool InSettingTerminator() const;
        // Events


        void NotOperational(    );
        void Operational(    );
        void TwoButtonsPressed(    );
        void ThirdButtonPress(    );
        void CoolDownTimeout(    );
        void TerminatorChanged(    );
        void ThirdButtonPressTimeout(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool TerminatorIsOn() = 0;
        // Actions


        virtual void StartCoolDownTimer() = 0;
        virtual void StartThirdButtonTimer() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
