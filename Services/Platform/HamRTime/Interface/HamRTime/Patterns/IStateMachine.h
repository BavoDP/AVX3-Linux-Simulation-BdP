///
/// A pure virtual interface to a state machine.
/// Generated state machines should call these functions and
/// they should be implemented in the classes that inherit from them.
///
#pragma once

namespace HamJet::RTE::Patterns
{
    template<typename StateType, typename SignalType>
    class IStateMachine
    {
    public:
        virtual StateType GetState() const = 0;

        virtual void Changed(StateType previous, StateType current) const = 0;
        virtual void Emit(SignalType signal) const =0;

    protected:
        virtual void SetState(StateType state) = 0;
        virtual void ExitTo(StateType next) = 0;
        virtual void EnterFrom(StateType previous) = 0;
        virtual void StartMachine() =0;
    };

}

