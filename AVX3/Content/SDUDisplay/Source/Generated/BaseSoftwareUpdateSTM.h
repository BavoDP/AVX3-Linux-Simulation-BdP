/// SoftwareUpdateSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m SoftwareUpdateSTM -o Source/Generated/BaseSoftwareUpdateSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/SoftwareUpdateSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseSoftwareUpdateSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _SoftwareUpdateSTMState
    {
        /** For internal use */
        Invalid,
        ResetEntireNetwork,
        ProgramLocalConsoleNode,
        ResetNetworkExceptLocalConsoleNode,
        ProgramNetworkNodes,
        WaitForLocalConsoleNodeExitBoot,
        WaitForNetworkExitBoot,
        ReportFailure,
        ReportSuccess,
        None,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseSoftwareUpdateSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _SoftwareUpdateSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseSoftwareUpdateSTM : protected HamJet::RTE::Patterns::IStateMachine<_SoftwareUpdateSTMState, _SoftwareUpdateSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _SoftwareUpdateSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _SoftwareUpdateSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfInProgress(State state) const;
        bool InInProgress() const;
        bool SubstateOfIdle(State state) const;
        bool InIdle() const;
        // Events


        void ProgressOK(    );
        void NoMoreNodesToProgram(    );
        void Start(    );
        void ReportFailure(    );
        void Retry(    );
        // Actions
protected:
        static const bool _Power2States = false;
        // Guards


        virtual bool AllNodesProgrammedOK() = 0;
        virtual bool NeedToSwitchNetwork() = 0;
        virtual bool UpdateLocalConsoleNodeRequired() = 0;
        // Actions


        virtual void AddProgress() = 0;
        virtual void AddSkippedLocalConsolePercentage() = 0;
        virtual void AddSkippedNetworkNodesPercentage() = 0;
        virtual void ClearNetworkProgress() = 0;
        virtual void SwitchToNetwork1() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
