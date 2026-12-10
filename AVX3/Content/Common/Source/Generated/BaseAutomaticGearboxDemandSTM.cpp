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


///     -m AutomaticGearboxDemandSTM -Dpower_2_states=1 -o Source/Generated/BaseAutomaticGearboxDemandSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/AutomaticGearboxDemandSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseAutomaticGearboxDemandSTM.h"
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


    void BaseAutomaticGearboxDemandSTM::GearboxButtonPressed()

    {
        if (_state == State::Unknown)

        {
            SetState(State::RequestingNeutral);
        }
        else if (InDemandNeutralAuto())

        {
            if (GearboxButtonIsAvailable())
            {
                SetState(State::RequestingNeutral);
            }
            else
            {
                Emit(Signal::GearboxButtonUnavailable);
                if (_lastDemandneutralautoState == State::Invalid)
                {
                    SetState(State::RequestingNeutralAuto);
                }
                else
                {
                    SetState(_lastDemandneutralautoState);
                }
            }
        }
        else if (InDemandDriveAuto())

        {
            if (GearboxButtonIsAvailable())
            {
                SetState(State::RequestingNeutral);
            }
            else
            {
                Emit(Signal::GearboxButtonUnavailable);
                if (_lastDemanddriveautoState == State::Invalid)
                {
                    SetState(State::RequestingDriveAuto);
                }
                else
                {
                    SetState(_lastDemanddriveautoState);
                }
            }
        }
        else if (InDemandNeutral())

        {
            if (GearboxButtonIsAvailable())
            {
                SetState(State::RequestingNeutralAuto);
            }
            else
            {
                Emit(Signal::GearboxButtonUnavailable);
                if (_lastDemandneutralState == State::Invalid)
                {
                    SetState(State::RequestingNeutral);
                }
                else
                {
                    SetState(_lastDemandneutralState);
                }
            }
        }
        else if (InDemandDrive())

        {
            if (GearboxButtonIsAvailable())
            {
                SetState(State::RequestingNeutral);
            }
            else
            {
                Emit(Signal::GearboxButtonUnavailable);
                if (_lastDemanddriveState == State::Invalid)
                {
                    SetState(State::RequestingDrive);
                }
                else
                {
                    SetState(_lastDemanddriveState);
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::WaitForGearChangeTimerExpired()

    {
        if (_state == State::RequestingNeutralAutoFromDriveAuto)

        {
            SetState(State::RequestingDriveAuto);
        }
        else if (_state == State::RequestingBackflush)

        {
            SetState(State::RequestingNeutral);
        }
        else if (_state == State::RequestingDrive)

        {
            SetState(State::RequestingNeutral);
        }
        else if (_state == State::RequestingNeutralAuto)

        {
            SetState(State::RequestingNeutral);
        }
        else if (_state == State::RequestingDriveAuto)

        {
            SetState(State::RequestingNeutral);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::ForceNeutral()

    {
        if (InRunning())

        {
            SetState(State::RequestingNeutral);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::FeedbackIsDrive()

    {
        if (_state == State::RequestingDrive)

        {
            SetState(State::AchievedDrive);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::FeedbackIsNeutral()

    {
        if (_state == State::RequestingNeutral)

        {
            SetState(State::AchievedNeutral);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::ForceUnknown()

    {
        if (InRunning())

        {
            SetState(State::Unknown);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::ForceNotFitted()

    {
        if (InRunning())

        {
            SetState(State::NotFitted);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::GearboxFitted()

    {
        if (InStopped())

        {
            SetState(State::RequestingNeutral);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::DisengageDriveAuto()

    {
        if (InDemandDriveAuto())

        {
            SetState(State::RequestingNeutralAutoFromDriveAuto);
        }
        else if (InDemandDrive() && (IsStoppedOrNotOverridden()))

        {
            SetState(State::RequestingNeutral);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::EngageDriveAuto()

    {
        if (_state == State::RequestingNeutralAutoFromDriveAuto)

        {
            SetState(State::RequestingDriveAuto);
        }
        else if (_state == State::AchievedNeutralAuto)

        {
            SetState(State::RequestingDriveAuto);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::ForceDrive()

    {
        if (InRunning())

        {
            SetState(State::RequestingDrive);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::FeedbackIsDriveAuto()

    {
        if (_state == State::RequestingDriveAuto)

        {
            SetState(State::AchievedDriveAuto);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::FeedbackIsNeutralAuto()

    {
        if (InWaitingForNeutralAuto())

        {
            SetState(State::AchievedNeutralAuto);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::ForceDriveAuto()

    {
        if (InRunning())

        {
            SetState(State::RequestingDriveAuto);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::ForceNeutralAuto()

    {
        if (InRunning())

        {
            SetState(State::RequestingNeutralAuto);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::ForceBackflush()

    {
        if (InRunning())

        {
            SetState(State::RequestingBackflush);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::FeedbackIsBackflush()

    {
        if (_state == State::RequestingBackflush)

        {
            SetState(State::AchievedBackflush);
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::GearboxButtonHeld()

    {
        if (_state == State::AchievedNeutral)

        {
            if (GearboxButtonIsAvailable())
            {
                if (BackflushIsAvailable())
                {
                    SetState(State::RequestingBackflush);
                }
                else
                {
                    Emit(Signal::BackflushUnavailable);
                    SetState(State::AchievedNeutral);
                }
            }
            else
            {
                Emit(Signal::GearboxButtonUnavailable);
                SetState(State::AchievedNeutral);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseAutomaticGearboxDemandSTM::GearboxButtonReleased()

    {
        if (InDemandBackflush())

        {
            if (GearboxButtonIsAvailable())
            {
                SetState(State::RequestingNeutral);
            }
            else
            {
                Emit(Signal::GearboxButtonUnavailable);
                if (_lastDemandbackflushState == State::Invalid)
                {
                    SetState(State::RequestingBackflush);
                }
                else
                {
                    SetState(_lastDemandbackflushState);
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the Running region


    bool BaseAutomaticGearboxDemandSTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::AchievedNeutralAuto)
        | static_cast<uint32_t>(State::RequestingNeutralAuto)
        | static_cast<uint32_t>(State::RequestingNeutralAutoFromDriveAuto)
        | static_cast<uint32_t>(State::RequestingDriveAuto)
        | static_cast<uint32_t>(State::AchievedDriveAuto)
        | static_cast<uint32_t>(State::AchievedNeutral)
        | static_cast<uint32_t>(State::RequestingNeutral)
        | static_cast<uint32_t>(State::Unknown)
        | static_cast<uint32_t>(State::RequestingDrive)
        | static_cast<uint32_t>(State::AchievedDrive)
        | static_cast<uint32_t>(State::RequestingBackflush)
        | static_cast<uint32_t>(State::AchievedBackflush)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseAutomaticGearboxDemandSTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Returns true if the given state is a substate of the Demand Neutral Auto region


    bool BaseAutomaticGearboxDemandSTM::SubstateOfDemandNeutralAuto(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::AchievedNeutralAuto)
        | static_cast<uint32_t>(State::RequestingNeutralAuto)
        | static_cast<uint32_t>(State::RequestingNeutralAutoFromDriveAuto)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Demand Neutral Auto region


    bool BaseAutomaticGearboxDemandSTM::InDemandNeutralAuto() const
    {
        return SubstateOfDemandNeutralAuto(_state);
    }
    /// Returns true if the given state is a substate of the Waiting For Neutral Auto region


    bool BaseAutomaticGearboxDemandSTM::SubstateOfWaitingForNeutralAuto(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::RequestingNeutralAuto)
        | static_cast<uint32_t>(State::RequestingNeutralAutoFromDriveAuto)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Waiting For Neutral Auto region


    bool BaseAutomaticGearboxDemandSTM::InWaitingForNeutralAuto() const
    {
        return SubstateOfWaitingForNeutralAuto(_state);
    }
    /// Returns true if the given state is a substate of the Demand Drive Auto region


    bool BaseAutomaticGearboxDemandSTM::SubstateOfDemandDriveAuto(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::RequestingDriveAuto)
        | static_cast<uint32_t>(State::AchievedDriveAuto)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Demand Drive Auto region


    bool BaseAutomaticGearboxDemandSTM::InDemandDriveAuto() const
    {
        return SubstateOfDemandDriveAuto(_state);
    }
    /// Returns true if the given state is a substate of the Demand Neutral region


    bool BaseAutomaticGearboxDemandSTM::SubstateOfDemandNeutral(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::AchievedNeutral)
        | static_cast<uint32_t>(State::RequestingNeutral)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Demand Neutral region


    bool BaseAutomaticGearboxDemandSTM::InDemandNeutral() const
    {
        return SubstateOfDemandNeutral(_state);
    }
    /// Returns true if the given state is a substate of the Demand Drive region


    bool BaseAutomaticGearboxDemandSTM::SubstateOfDemandDrive(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::RequestingDrive)
        | static_cast<uint32_t>(State::AchievedDrive)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Demand Drive region


    bool BaseAutomaticGearboxDemandSTM::InDemandDrive() const
    {
        return SubstateOfDemandDrive(_state);
    }
    /// Returns true if the given state is a substate of the Demand Backflush region


    bool BaseAutomaticGearboxDemandSTM::SubstateOfDemandBackflush(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::RequestingBackflush)
        | static_cast<uint32_t>(State::AchievedBackflush)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Demand Backflush region


    bool BaseAutomaticGearboxDemandSTM::InDemandBackflush() const
    {
        return SubstateOfDemandBackflush(_state);
    }
    /// Returns true if the given state is a substate of the Stopped region


    bool BaseAutomaticGearboxDemandSTM::SubstateOfStopped(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::NotFitted)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Stopped region


    bool BaseAutomaticGearboxDemandSTM::InStopped() const
    {
        return SubstateOfStopped(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseAutomaticGearboxDemandSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        if (SubstateOfDemandNeutralAuto(state))
        {
            _lastDemandneutralautoState = state;
        }
        if (SubstateOfDemandDriveAuto(state))
        {
            _lastDemanddriveautoState = state;
        }
        if (SubstateOfDemandNeutral(state))
        {
            _lastDemandneutralState = state;
        }
        if (SubstateOfDemandDrive(state))
        {
            _lastDemanddriveState = state;
        }
        if (SubstateOfDemandBackflush(state))
        {
            _lastDemandbackflushState = state;
        }
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseAutomaticGearboxDemandSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::AchievedNeutralAuto:
            break;
        case State::RequestingNeutralAuto:
            break;
        case State::RequestingNeutralAutoFromDriveAuto:
            break;
        case State::RequestingDriveAuto:
            break;
        case State::AchievedDriveAuto:
            break;
        case State::AchievedNeutral:
            break;
        case State::RequestingNeutral:
            break;
        case State::Unknown:
            break;
        case State::RequestingDrive:
            break;
        case State::AchievedDrive:
            break;
        case State::RequestingBackflush:
            break;
        case State::AchievedBackflush:
            break;
        case State::NotFitted:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseAutomaticGearboxDemandSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        if (InDemandNeutralAuto() && !SubstateOfDemandNeutralAuto(previous))
        {
            Emit(Signal::StartDemandingNeutralAuto);
        }
        if (InDemandDriveAuto() && !SubstateOfDemandDriveAuto(previous))
        {
            Emit(Signal::StartDemandingDriveAuto);
        }
        if (InDemandNeutral() && !SubstateOfDemandNeutral(previous))
        {
            Emit(Signal::StartDemandingNeutral);
        }
        if (InDemandDrive() && !SubstateOfDemandDrive(previous))
        {
            Emit(Signal::StartDemandingDrive);
        }
        if (InDemandBackflush() && !SubstateOfDemandBackflush(previous))
        {
            Emit(Signal::StartDemandingBackflush);
        }
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::AchievedNeutralAuto:
            StopWaitForGearChangeTimer();
            break;
        case State::RequestingNeutralAuto:
            StartWaitForGearChangeTimer();
            break;
        case State::RequestingNeutralAutoFromDriveAuto:
            StartWaitForGearChangeTimer();
            break;
        case State::RequestingDriveAuto:
            StartWaitForGearChangeTimer();
            break;
        case State::AchievedDriveAuto:
            StopWaitForGearChangeTimer();
            break;
        case State::AchievedNeutral:
            break;
        case State::RequestingNeutral:
            break;
        case State::Unknown:
            break;
        case State::RequestingDrive:
            StartWaitForGearChangeTimer();
            break;
        case State::AchievedDrive:
            StopWaitForGearChangeTimer();
            break;
        case State::RequestingBackflush:
            StartWaitForGearChangeTimer();
            break;
        case State::AchievedBackflush:
            StopWaitForGearChangeTimer();
            break;
        case State::NotFitted:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseAutomaticGearboxDemandSTM::StartMachine()
    {
        _state = State::Invalid;
        _lastDemandneutralautoState = State::Invalid;
        _lastDemanddriveautoState = State::Invalid;
        _lastDemandneutralState = State::Invalid;
        _lastDemanddriveState = State::Invalid;
        _lastDemandbackflushState = State::Invalid;
        SetState(State::RequestingNeutral);
    }
}
