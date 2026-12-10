/// ParallelHybridVesselPowerModeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m ParallelHybridVesselPowerModeSTM -Dpower_2_states=1 -o Source/Generated/BaseParallelHybridVesselPowerModeSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/ParallelHybridVesselPowerModeSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseParallelHybridVesselPowerModeSTM.h"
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


    void BaseParallelHybridVesselPowerModeSTM::Reset()

    {
        if (InParallelHybridPowerModeSTM())

        {
            if (DieselAvailable())
            {
                SetState(State::ManualDiesel);
            }
            else
            {
                SetState(State::ManualFailsafe);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::ElectricButtonPressed()

    {
        if (InAutomatic() && (ElectricAvailable()))

        {
            SetState(State::ManualElectric);
        }
        else if (InManual() && (ElectricAvailable()))

        {
            SetState(State::ManualElectric);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::BatteryFull()

    {
        if (_state == State::AutomaticGeneration)

        {
            SetState(State::AutomaticElectricDieselBoost);
        }
        else if (_state == State::AutomaticElectricGenerationBoost)

        {
            SetState(State::AutomaticElectricDieselBoost);
        }
        else if (_state == State::ManualGeneration && (DieselAvailable()))

        {
            SetState(State::ManualDiesel);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::DieselButtonPressed()

    {
        if (InAutomatic() && (DieselAvailable()))

        {
            SetState(State::ManualDiesel);
        }
        else if (InManual() && (DieselAvailable()))

        {
            SetState(State::ManualDiesel);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::BatteryEmpty()

    {
        if (_state == State::AutomaticElectricDieselBoost)

        {
            SetState(State::AutomaticGeneration);
        }
        else if (_state == State::AutomaticElectricGenerationBoost)

        {
            SetState(State::AutomaticGeneration);
        }
        else if (InManual() && (BatteryIsEnabled()))

        {
            if (GenerationAvailableOnBatteryEmpty())
            {
                SetState(State::ManualGeneration);
            }
            else
            {
                if (DieselAvailable())
                {
                    SetState(State::ManualDiesel);
                }
                else
                {
                    SetState(State::ManualFailsafe);
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::AutomaticButtonPressed()

    {
        if (InManual() && (IsAutomaticHybrid()))

        {
            if (BatteryIsFullOrHigh())
            {
                SetState(State::AutomaticElectricDieselBoost);
            }
            else
            {
                if (BatteryIsMediumOrLow())
                {
                    SetState(State::AutomaticElectricGenerationBoost);
                }
                else
                {
                    SetState(State::AutomaticGeneration);
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::BatteryLow()

    {
        if (_state == State::AutomaticElectricDieselBoost)

        {
            SetState(State::AutomaticElectricGenerationBoost);
        }
        else if (_state == State::AutomaticGeneration)

        {
            SetState(State::AutomaticElectricGenerationBoost);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::BoostButtonPressed()

    {
        if (InAutomatic() && (BoostAvailable()))

        {
            SetState(State::ManualBoost);
        }
        else if (InManual() && (BoostAvailable()))

        {
            SetState(State::ManualBoost);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::GenerationButtonPressed()

    {
        if (InAutomatic() && (GenerationAvailable()))

        {
            SetState(State::ManualGeneration);
        }
        else if (InManual() && (GenerationAvailable()))

        {
            SetState(State::ManualGeneration);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::ForceFailsafe()

    {
        if (InParallelHybridPowerModeSTM())

        {
            SetState(State::ManualFailsafe);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::ForceElectric()

    {
        if (InParallelHybridPowerModeSTM())

        {
            SetState(State::ManualElectric);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::ForceBoost()

    {
        if (InParallelHybridPowerModeSTM())

        {
            SetState(State::ManualBoost);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::ForceDiesel()

    {
        if (InParallelHybridPowerModeSTM())

        {
            SetState(State::ManualDiesel);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::ForceGeneration()

    {
        if (InParallelHybridPowerModeSTM())

        {
            SetState(State::ManualGeneration);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::ForceAutomatic()

    {
        if (InParallelHybridPowerModeSTM())

        {
            if (BatteryIsFullOrHigh())
            {
                SetState(State::AutomaticElectricDieselBoost);
            }
            else
            {
                if (BatteryIsMediumOrLow())
                {
                    SetState(State::AutomaticElectricGenerationBoost);
                }
                else
                {
                    SetState(State::AutomaticGeneration);
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::BatteryHigh()

    {
        if (_state == State::AutomaticGeneration)

        {
            SetState(State::AutomaticElectricGenerationBoost);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::BatteryMedium()

    {
        if (_state == State::AutomaticGeneration)

        {
            SetState(State::AutomaticElectricGenerationBoost);
        }
        else
        {
            // In some other state


        }
    }
    void BaseParallelHybridVesselPowerModeSTM::BatteryUnknown()

    {
        if (InManual())

        {
            if (DieselAvailable())
            {
                SetState(State::ManualDiesel);
            }
            else
            {
                SetState(State::ManualFailsafe);
            }
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the ParallelHybridPowerModeSTM region


    bool BaseParallelHybridVesselPowerModeSTM::SubstateOfParallelHybridPowerModeSTM(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::ManualElectric)
        | static_cast<uint32_t>(State::ManualBoost)
        | static_cast<uint32_t>(State::ManualGeneration)
        | static_cast<uint32_t>(State::ManualDiesel)
        | static_cast<uint32_t>(State::ManualFailsafe)
        | static_cast<uint32_t>(State::AutomaticElectricDieselBoost)
        | static_cast<uint32_t>(State::AutomaticElectricGenerationBoost)
        | static_cast<uint32_t>(State::AutomaticGeneration)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the ParallelHybridPowerModeSTM region


    bool BaseParallelHybridVesselPowerModeSTM::InParallelHybridPowerModeSTM() const
    {
        return SubstateOfParallelHybridPowerModeSTM(_state);
    }
    /// Returns true if the given state is a substate of the Manual region


    bool BaseParallelHybridVesselPowerModeSTM::SubstateOfManual(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::ManualElectric)
        | static_cast<uint32_t>(State::ManualBoost)
        | static_cast<uint32_t>(State::ManualGeneration)
        | static_cast<uint32_t>(State::ManualDiesel)
        | static_cast<uint32_t>(State::ManualFailsafe)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Manual region


    bool BaseParallelHybridVesselPowerModeSTM::InManual() const
    {
        return SubstateOfManual(_state);
    }
    /// Returns true if the given state is a substate of the Automatic region


    bool BaseParallelHybridVesselPowerModeSTM::SubstateOfAutomatic(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::AutomaticElectricDieselBoost)
        | static_cast<uint32_t>(State::AutomaticElectricGenerationBoost)
        | static_cast<uint32_t>(State::AutomaticGeneration)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Automatic region


    bool BaseParallelHybridVesselPowerModeSTM::InAutomatic() const
    {
        return SubstateOfAutomatic(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseParallelHybridVesselPowerModeSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseParallelHybridVesselPowerModeSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::ManualElectric:
            break;
        case State::ManualBoost:
            break;
        case State::ManualGeneration:
            break;
        case State::ManualDiesel:
            break;
        case State::ManualFailsafe:
            break;
        case State::AutomaticElectricDieselBoost:
            break;
        case State::AutomaticElectricGenerationBoost:
            break;
        case State::AutomaticGeneration:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseParallelHybridVesselPowerModeSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::ManualElectric:
            break;
        case State::ManualBoost:
            break;
        case State::ManualGeneration:
            break;
        case State::ManualDiesel:
            break;
        case State::ManualFailsafe:
            break;
        case State::AutomaticElectricDieselBoost:
            break;
        case State::AutomaticElectricGenerationBoost:
            break;
        case State::AutomaticGeneration:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseParallelHybridVesselPowerModeSTM::StartMachine()
    {
        _state = State::Invalid;
        if (DieselAvailable())
        {
            SetState(State::ManualDiesel);
        }
        else
        {
            SetState(State::ManualFailsafe);
        }
    }
}
