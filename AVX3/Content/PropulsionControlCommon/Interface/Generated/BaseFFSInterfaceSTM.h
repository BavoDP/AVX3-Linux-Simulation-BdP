/// FFSInterfaceSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m FFSInterfaceSTM -Dpower_2_states=1 -o Interface/Generated/BaseFFSInterfaceSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/FFSInterfaceSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseFFSInterfaceSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _FFSInterfaceSTMState
    {
        /** For internal use */
        Invalid,
        Idle = 0x2,
        PumpDisengageDelay = 0x4,
        PumpInterlockDelay = 0x8,
        Unavailable = 0x10,
        Available = 0x20,
        Priming = 0x40,
        Pumping = 0x80,
        ThrottleFault = 0x100,
        SharedEngineMode = 0x200,
        NonSharedEngineMode = 0x400,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseFFSInterfaceSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _FFSInterfaceSTMSignal
    {
        EnteredNonSharedEngineMode,
        EnteredPumpStationMode,
        EnteredSharedEngineMode,
        EnteredThrottleShutdown,
        ExitedActive,
    };
    class BaseFFSInterfaceSTM : protected HamJet::RTE::Patterns::IStateMachine<_FFSInterfaceSTMState, _FFSInterfaceSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _FFSInterfaceSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _FFSInterfaceSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfThrottleShutdown(State state) const;
        bool InThrottleShutdown() const;
        bool SubstateOfPumpDisengage(State state) const;
        bool InPumpDisengage() const;
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        bool SubstateOfInactive(State state) const;
        bool InInactive() const;
        bool SubstateOfActivated(State state) const;
        bool InActivated() const;
        bool SubstateOfActive(State state) const;
        bool InActive() const;
        bool SubstateOfPumpStationMode(State state) const;
        bool InPumpStationMode() const;
        // Events


        void FiFiIsAvailable(    );
        void FiFiIsUnavailable(    );
        void FiFiActivated(    );
        void FiFiDeactivated(    );
        void NotInThrottleShutdown(    );
        void FFSIsReadyAndEngaged(    );
        void FFSIsNotReady(    );
        void PumpStationActivated(    );
        void PumpStationDeactivated(    );
        void PumpStationThrottleDemandIsValid(    );
        void PumpStationThrottleDemandIsInvalid(    );
        void FFSIsDisengaged(    );
        void TimerExpired(    );
        void GearboxIsNotInNeutral(    );
        void PeerInUnavailable(    );
        void PeerInAvailable(    );
        void PeerInPriming(    );
        void PeerInPumpStationMode(    );
        void PeerInActive(    );
        void PeerInThrottleShutdown(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool FiFiTypeIsShared() = 0;
        virtual bool IsLeading() = 0;
        // Actions


        virtual void DisablePumpClutchInterlock() = 0;
        virtual void EnablePumpClutchInterlock() = 0;
        virtual void Start1sDelay() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
