/// ExternalHybridPowerModeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m ExternalHybridPowerModeSTM -Dpower_2_states=1 -o Source/Generated/BaseExternalHybridPowerModeSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/ExternalHybridPowerModeSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseExternalHybridPowerModeSTM.h"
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


    void BaseExternalHybridPowerModeSTM::InFailsafe()

    {
        if (InRunning())

        {
            SetState(State::Failsafe);
        }
        else
        {
            // In some other state


        }
    }
    void BaseExternalHybridPowerModeSTM::InDiesel()

    {
        if (_state == State::EngagingDiesel)

        {
            SetState(State::Diesel);
        }
        else if (InEngaged())

        {
            SetState(State::Diesel);
        }
        else
        {
            // In some other state


        }
    }
    void BaseExternalHybridPowerModeSTM::InElectric()

    {
        if (_state == State::EngagingElectric)

        {
            SetState(State::Electric);
        }
        else if (InEngaged())

        {
            SetState(State::Electric);
        }
        else
        {
            // In some other state


        }
    }
    void BaseExternalHybridPowerModeSTM::InBoost()

    {
        if (_state == State::EngagingBoost)

        {
            SetState(State::Boost);
        }
        else if (InEngaged())

        {
            SetState(State::Boost);
        }
        else
        {
            // In some other state


        }
    }
    void BaseExternalHybridPowerModeSTM::InGeneration()

    {
        if (_state == State::EngagingGeneration)

        {
            SetState(State::Generation);
        }
        else if (InEngaged())

        {
            SetState(State::Generation);
        }
        else
        {
            // In some other state


        }
    }
    void BaseExternalHybridPowerModeSTM::WantDiesel()

    {
        if (_state == State::EngagingGeneration && (DieselIsAvailable()))

        {
            SetState(State::EngagingDiesel);
        }
        else if (_state == State::EngagingBoost && (DieselIsAvailable()))

        {
            SetState(State::EngagingDiesel);
        }
        else if (_state == State::EngagingElectric && (DieselIsAvailable()))

        {
            SetState(State::EngagingDiesel);
        }
        else if (InEngaged() && (DieselIsDisengaged() && DieselIsAvailable()))

        {
            SetState(State::EngagingDiesel);
        }
        else
        {
            // In some other state


        }
    }
    void BaseExternalHybridPowerModeSTM::WantElectric()

    {
        if (_state == State::EngagingDiesel && (ElectricIsAvailable()))

        {
            SetState(State::EngagingElectric);
        }
        else if (InEngaged() && (ElectricIsDisengaged() && ElectricIsAvailable()))

        {
            SetState(State::EngagingElectric);
        }
        else
        {
            // In some other state


        }
    }
    void BaseExternalHybridPowerModeSTM::WantBoost()

    {
        if (InEngaged() && (BoostIsDisengagedAndAvailable()))

        {
            SetState(State::EngagingBoost);
        }
        else
        {
            // In some other state


        }
    }
    void BaseExternalHybridPowerModeSTM::WantGeneration()

    {
        if (InEngaged() && (GenerationIsDisengagedAndAvailable()))

        {
            SetState(State::EngagingGeneration);
        }
        else
        {
            // In some other state


        }
    }
    void BaseExternalHybridPowerModeSTM::EngagementFailed()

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
    void BaseExternalHybridPowerModeSTM::ForceDiesel()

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
    void BaseExternalHybridPowerModeSTM::ForceElectric()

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
    /// Returns true if the given state is a substate of the Running region


    bool BaseExternalHybridPowerModeSTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Failsafe)
        | static_cast<uint32_t>(State::Diesel)
        | static_cast<uint32_t>(State::Electric)
        | static_cast<uint32_t>(State::Boost)
        | static_cast<uint32_t>(State::Generation)
        | static_cast<uint32_t>(State::EngagingDiesel)
        | static_cast<uint32_t>(State::EngagingElectric)
        | static_cast<uint32_t>(State::EngagingBoost)
        | static_cast<uint32_t>(State::EngagingGeneration)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseExternalHybridPowerModeSTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Returns true if the given state is a substate of the Engaged region


    bool BaseExternalHybridPowerModeSTM::SubstateOfEngaged(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Failsafe)
        | static_cast<uint32_t>(State::Diesel)
        | static_cast<uint32_t>(State::Electric)
        | static_cast<uint32_t>(State::Boost)
        | static_cast<uint32_t>(State::Generation)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Engaged region


    bool BaseExternalHybridPowerModeSTM::InEngaged() const
    {
        return SubstateOfEngaged(_state);
    }
    /// Returns true if the given state is a substate of the Transitioning region


    bool BaseExternalHybridPowerModeSTM::SubstateOfTransitioning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::EngagingDiesel)
        | static_cast<uint32_t>(State::EngagingElectric)
        | static_cast<uint32_t>(State::EngagingBoost)
        | static_cast<uint32_t>(State::EngagingGeneration)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Transitioning region


    bool BaseExternalHybridPowerModeSTM::InTransitioning() const
    {
        return SubstateOfTransitioning(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseExternalHybridPowerModeSTM::SetState(State state)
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


    void BaseExternalHybridPowerModeSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Failsafe:
            break;
        case State::Diesel:
            break;
        case State::Electric:
            break;
        case State::Boost:
            break;
        case State::Generation:
            break;
        case State::EngagingDiesel:
            break;
        case State::EngagingElectric:
            break;
        case State::EngagingBoost:
            break;
        case State::EngagingGeneration:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseExternalHybridPowerModeSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        if (InTransitioning() && !SubstateOfTransitioning(previous))
        {
            StartGiveUpTimer();
        }
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Failsafe:
            break;
        case State::Diesel:
            break;
        case State::Electric:
            break;
        case State::Boost:
            break;
        case State::Generation:
            break;
        case State::EngagingDiesel:
            break;
        case State::EngagingElectric:
            break;
        case State::EngagingBoost:
            break;
        case State::EngagingGeneration:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseExternalHybridPowerModeSTM::StartMachine()
    {
        _state = State::Invalid;
        _lastEngagedState = State::Invalid;
        SetState(State::Failsafe);
    }
}
