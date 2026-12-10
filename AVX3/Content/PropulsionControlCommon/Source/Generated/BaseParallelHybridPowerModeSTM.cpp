/// ParallelHybridPowerModeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m ParallelHybridPowerModeSTM -Dpower_2_states=1 -o Source/Generated/BaseParallelHybridPowerModeSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/ParallelHybridPowerModeSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseParallelHybridPowerModeSTM.h"
// Defines


namespace AVX3 {
    // Types


    // External data


    // Local data


    // Constant data


    // Global data


    // Macros


    // External Functions


    // Local Functions


    void BaseParallelHybridPowerModeSTM::Reset()

    {
        if (InRunning())

        {
            if (DieselIsAvailable())
            {
                SetState(State::EngagingDiesel);
            }
            else
            {
                SetState(State::EngagingFailsafe);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridPowerModeSTM::EngagementComplete()

    {
        if (_state == State::EngagingFailsafe)

        {
            SetState(State::Failsafe);
        }
        else if (_state == State::EngagingElectric)

        {
            SetState(State::Electric);
        }
        else if (_state == State::EngagingBoost)

        {
            SetState(State::Boost);
        }
        else if (_state == State::EngagingGeneration)

        {
            SetState(State::Generation);
        }
        else if (_state == State::EngagingDiesel)

        {
            SetState(State::Diesel);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridPowerModeSTM::WantDiesel()

    {
        if (_state == State::Failsafe && (DieselIsAvailable()))

        {
            SetState(State::EngagingDiesel);
        }
        else if (_state == State::Boost && (DieselIsAvailable()))

        {
            SetState(State::EngagingDiesel);
        }
        else if (_state == State::Generation && (DieselIsAvailable()))

        {
            SetState(State::EngagingDiesel);
        }
        else if (_state == State::Electric && (DieselIsAvailable()))

        {
            SetState(State::EngagingDiesel);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridPowerModeSTM::WantElectric()

    {
        if (_state == State::Boost && (ElectricIsAvailable()))

        {
            SetState(State::EngagingElectric);
        }
        else if (_state == State::Generation && (ElectricIsAvailable()))

        {
            SetState(State::EngagingElectric);
        }
        else if (_state == State::Diesel && (ElectricIsAvailable()))

        {
            SetState(State::EngagingElectric);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridPowerModeSTM::WantGeneration()

    {
        if (_state == State::Boost && (GenerationIsAvailable()))

        {
            SetState(State::EngagingGeneration);
        }
        else if (_state == State::Electric && (GenerationIsAvailable()))

        {
            SetState(State::EngagingGeneration);
        }
        else if (_state == State::Diesel && (GenerationIsAvailable()))

        {
            SetState(State::EngagingGeneration);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridPowerModeSTM::WantBoost()

    {
        if (_state == State::Generation && (BoostIsAvailable()))

        {
            SetState(State::EngagingBoost);
        }
        else if (_state == State::Electric && (BoostIsAvailable()))

        {
            SetState(State::EngagingBoost);
        }
        else if (_state == State::Diesel && (BoostIsAvailable()))

        {
            SetState(State::EngagingBoost);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridPowerModeSTM::EngagementFailed()

    {
        if (InTransitioning())

        {
            if (_lastEngagedState == State::Invalid)
            {
                SetState(State::Failsafe);
            }
            else
            {
                SetState(_lastEngagedState);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridPowerModeSTM::ForceFailsafe()

    {
        if (InRunning())

        {
            SetState(State::EngagingFailsafe);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridPowerModeSTM::ForceDiesel()

    {
        if (InRunning())

        {
            SetState(State::Diesel);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridPowerModeSTM::ForceElectric()

    {
        if (InRunning())

        {
            SetState(State::Electric);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridPowerModeSTM::ForceGeneration()

    {
        if (InRunning())

        {
            SetState(State::Generation);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridPowerModeSTM::ForceBoost()

    {
        if (InRunning())

        {
            SetState(State::Boost);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the Running region


    bool BaseParallelHybridPowerModeSTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Electric)
        | static_cast<uint32_t>(State::Diesel)
        | static_cast<uint32_t>(State::Generation)
        | static_cast<uint32_t>(State::Boost)
        | static_cast<uint32_t>(State::Failsafe)
        | static_cast<uint32_t>(State::EngagingDiesel)
        | static_cast<uint32_t>(State::EngagingElectric)
        | static_cast<uint32_t>(State::EngagingGeneration)
        | static_cast<uint32_t>(State::EngagingBoost)
        | static_cast<uint32_t>(State::EngagingFailsafe)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseParallelHybridPowerModeSTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Returns true if the given state is a substate of the Engaged region


    bool BaseParallelHybridPowerModeSTM::SubstateOfEngaged(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Electric)
        | static_cast<uint32_t>(State::Diesel)
        | static_cast<uint32_t>(State::Generation)
        | static_cast<uint32_t>(State::Boost)
        | static_cast<uint32_t>(State::Failsafe)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Engaged region


    bool BaseParallelHybridPowerModeSTM::InEngaged() const
    {
        return SubstateOfEngaged(_state);
    }
    /// Returns true if the given state is a substate of the Transitioning region


    bool BaseParallelHybridPowerModeSTM::SubstateOfTransitioning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::EngagingDiesel)
        | static_cast<uint32_t>(State::EngagingElectric)
        | static_cast<uint32_t>(State::EngagingGeneration)
        | static_cast<uint32_t>(State::EngagingBoost)
        | static_cast<uint32_t>(State::EngagingFailsafe)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Transitioning region


    bool BaseParallelHybridPowerModeSTM::InTransitioning() const
    {
        return SubstateOfTransitioning(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseParallelHybridPowerModeSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        if (SubstateOfEngaged(state))
        {
            _lastEngagedState = state;
        }
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseParallelHybridPowerModeSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Electric:
            break;
        case State::Diesel:
            break;
        case State::Generation:
            break;
        case State::Boost:
            break;
        case State::Failsafe:
            break;
        case State::EngagingDiesel:
            break;
        case State::EngagingElectric:
            break;
        case State::EngagingGeneration:
            break;
        case State::EngagingBoost:
            break;
        case State::EngagingFailsafe:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseParallelHybridPowerModeSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Electric:
            break;
        case State::Diesel:
            break;
        case State::Generation:
            break;
        case State::Boost:
            break;
        case State::Failsafe:
            break;
        case State::EngagingDiesel:
            break;
        case State::EngagingElectric:
            break;
        case State::EngagingGeneration:
            break;
        case State::EngagingBoost:
            break;
        case State::EngagingFailsafe:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseParallelHybridPowerModeSTM::StartMachine()
    {
        _state = State::Invalid;
        _lastEngagedState = State::Invalid;
        if (DieselIsAvailable())
        {
            SetState(State::EngagingDiesel);
        }
        else
        {
            SetState(State::EngagingFailsafe);
        }
    }
}
