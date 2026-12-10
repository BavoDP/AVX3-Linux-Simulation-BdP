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


///     -m FFSInterfaceSTM -Dpower_2_states=1 -Dadditional_includes=PropulsionOutputController.h,GearboxManager.h,FFSController.h -o Source/Generated/BaseFFSInterfaceSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/FFSInterfaceSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseFFSInterfaceSTM.h"
#include "PropulsionOutputController.h"
#include "GearboxManager.h"
#include "FFSController.h"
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


    void BaseFFSInterfaceSTM::FiFiIsAvailable()

    {
        if (_state == State::Unavailable && (IsLeading() &&
            PropulsionOutputController::GearboxIsInNeutral()))

    {
        SetState(State::Available);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::FiFiIsUnavailable()

{
    if (_state == State::Priming && (IsLeading()))

    {
        EnablePumpClutchInterlock();
        SetState(State::Idle);
    }
    else if (_state == State::Available && (IsLeading()))

    {
        SetState(State::Unavailable);
    }
    else if (InActive() && (IsLeading()))

    {
        SetState(State::PumpInterlockDelay);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::FiFiActivated()

{
    if (_state == State::Available && (IsLeading()))

    {
        SetState(State::Priming);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::FiFiDeactivated()

{
    if (_state == State::Priming && (IsLeading()))

    {
        EnablePumpClutchInterlock();
        SetState(State::Idle);
    }
    else if (InActive() && (IsLeading()))

    {
        SetState(State::PumpInterlockDelay);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::NotInThrottleShutdown()

{
    if (_state == State::Idle && (IsLeading()))

    {
        SetState(State::Unavailable);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::FFSIsReadyAndEngaged()

{
    if (_state == State::Priming && (IsLeading()))

    {
        if (FiFiTypeIsShared())
        {
            SetState(State::SharedEngineMode);
        }
        else
        {
            SetState(State::NonSharedEngineMode);
        }
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::FFSIsNotReady()

{
    if (InActive() && (IsLeading()))

    {
        SetState(State::Priming);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::PumpStationActivated()

{
    if (_state == State::NonSharedEngineMode && (IsLeading() &&
        PropulsionOutputController::GearboxIsInNeutral() &&
        FFSController::PumpStationThrottleDemandIsValid()))

{
    SetState(State::Pumping);
}
else if (_state == State::SharedEngineMode && (IsLeading() &&
    PropulsionOutputController::GearboxIsInNeutral() &&
    FFSController::PumpStationThrottleDemandIsValid()))

{
    SetState(State::Pumping);
}
else
{
    // In some other state


}
}
void BaseFFSInterfaceSTM::PumpStationDeactivated()

{
    if (InPumpStationMode() && (IsLeading()))

    {
        if (FiFiTypeIsShared())
        {
            SetState(State::SharedEngineMode);
        }
        else
        {
            SetState(State::NonSharedEngineMode);
        }
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::PumpStationThrottleDemandIsValid()

{
    if (_state == State::ThrottleFault && (IsLeading()))

    {
        if (FiFiTypeIsShared())
        {
            SetState(State::SharedEngineMode);
        }
        else
        {
            SetState(State::NonSharedEngineMode);
        }
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::PumpStationThrottleDemandIsInvalid()

{
    if (_state == State::Pumping)

    {
        SetState(State::ThrottleFault);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::FFSIsDisengaged()

{
    if (_state == State::PumpDisengageDelay)

    {
        SetState(State::Idle);
    }
    else if (InActive() && (IsLeading()))

    {
        SetState(State::Priming);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::TimerExpired()

{
    if (_state == State::PumpDisengageDelay)

    {
        SetState(State::Idle);
    }
    else if (_state == State::PumpInterlockDelay)

    {
        SetState(State::PumpDisengageDelay);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::GearboxIsNotInNeutral()

{
    if (_state == State::Priming && (IsLeading()))

    {
        EnablePumpClutchInterlock();
        SetState(State::Idle);
    }
    else if (_state == State::Available && (IsLeading()))

    {
        SetState(State::Unavailable);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::PeerInUnavailable()

{
    if (InRunning())

    {
        EnablePumpClutchInterlock();
        SetState(State::Unavailable);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::PeerInAvailable()

{
    if (InRunning())

    {
        EnablePumpClutchInterlock();
        SetState(State::Available);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::PeerInPriming()

{
    if (InRunning())

    {
        SetState(State::Priming);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::PeerInPumpStationMode()

{
    if (InRunning())

    {
        SetState(State::Pumping);
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::PeerInActive()

{
    if (InRunning())

    {
        if (FiFiTypeIsShared())
        {
            SetState(State::SharedEngineMode);
        }
        else
        {
            SetState(State::NonSharedEngineMode);
        }
    }
    else
    {
        // In some other state


    }
}
void BaseFFSInterfaceSTM::PeerInThrottleShutdown()

{
    if (InRunning())

    {
        SetState(State::PumpInterlockDelay);
    }
    else
    {
        // In some other state


    }
}
/// Returns true if the given state is a substate of the Throttle Shutdown region


bool BaseFFSInterfaceSTM::SubstateOfThrottleShutdown(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::Idle)
    | static_cast<uint32_t>(State::PumpDisengageDelay)
    | static_cast<uint32_t>(State::PumpInterlockDelay)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Throttle Shutdown region


bool BaseFFSInterfaceSTM::InThrottleShutdown() const
{
    return SubstateOfThrottleShutdown(_state);
}
/// Returns true if the given state is a substate of the Pump Disengage region


bool BaseFFSInterfaceSTM::SubstateOfPumpDisengage(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::PumpDisengageDelay)
    | static_cast<uint32_t>(State::PumpInterlockDelay)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Pump Disengage region


bool BaseFFSInterfaceSTM::InPumpDisengage() const
{
    return SubstateOfPumpDisengage(_state);
}
/// Returns true if the given state is a substate of the Running region


bool BaseFFSInterfaceSTM::SubstateOfRunning(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::Unavailable)
    | static_cast<uint32_t>(State::Available)
    | static_cast<uint32_t>(State::Priming)
    | static_cast<uint32_t>(State::Pumping)
    | static_cast<uint32_t>(State::ThrottleFault)
    | static_cast<uint32_t>(State::SharedEngineMode)
    | static_cast<uint32_t>(State::NonSharedEngineMode)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Running region


bool BaseFFSInterfaceSTM::InRunning() const
{
    return SubstateOfRunning(_state);
}
/// Returns true if the given state is a substate of the Inactive region


bool BaseFFSInterfaceSTM::SubstateOfInactive(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::Unavailable)
    | static_cast<uint32_t>(State::Available)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Inactive region


bool BaseFFSInterfaceSTM::InInactive() const
{
    return SubstateOfInactive(_state);
}
/// Returns true if the given state is a substate of the Activated region


bool BaseFFSInterfaceSTM::SubstateOfActivated(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::Priming)
    | static_cast<uint32_t>(State::Pumping)
    | static_cast<uint32_t>(State::ThrottleFault)
    | static_cast<uint32_t>(State::SharedEngineMode)
    | static_cast<uint32_t>(State::NonSharedEngineMode)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Activated region


bool BaseFFSInterfaceSTM::InActivated() const
{
    return SubstateOfActivated(_state);
}
/// Returns true if the given state is a substate of the Active region


bool BaseFFSInterfaceSTM::SubstateOfActive(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::Pumping)
    | static_cast<uint32_t>(State::ThrottleFault)
    | static_cast<uint32_t>(State::SharedEngineMode)
    | static_cast<uint32_t>(State::NonSharedEngineMode)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Active region


bool BaseFFSInterfaceSTM::InActive() const
{
    return SubstateOfActive(_state);
}
/// Returns true if the given state is a substate of the Pump Station Mode region


bool BaseFFSInterfaceSTM::SubstateOfPumpStationMode(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::Pumping)
    | static_cast<uint32_t>(State::ThrottleFault)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Pump Station Mode region


bool BaseFFSInterfaceSTM::InPumpStationMode() const
{
    return SubstateOfPumpStationMode(_state);
}
/// Performs a state change by moving from the current state to the


/// new given state.


///


void BaseFFSInterfaceSTM::SetState(State state)
{
    State previous = _state;
    ExitTo(state);
    _state = state;
    EnterFrom(previous);
    Changed(previous, state);
}
/// Performs any actions on exiting a state.


void BaseFFSInterfaceSTM::ExitTo(State next)
{
    // remove compiler warning for potentially unused variable


    (void)next;
    // NOTE this switches on the CURRENT '_state'


    switch (_state)
    {
    case State::Idle:
        break;
    case State::PumpDisengageDelay:
        GearboxManager::SetHighRatioSelect( false );
        break;
    case State::PumpInterlockDelay:
        EnablePumpClutchInterlock();
        break;
    case State::Unavailable:
        break;
    case State::Available:
        break;
    case State::Priming:
        break;
    case State::Pumping:
        break;
    case State::ThrottleFault:
        break;
    case State::SharedEngineMode:
        break;
    case State::NonSharedEngineMode:
        break;
    case State::Invalid:
    default:
        break;
    }
    if (InActive() && !SubstateOfActive(next))
    {
        Emit(Signal::ExitedActive);
    }
}
/// Performs any actions on entering a state


void BaseFFSInterfaceSTM::EnterFrom(State previous)
{
    // remove compiler warning for potentially unused variable


    (void)previous;
    if (InActivated() && !SubstateOfActivated(previous))
    {
        DisablePumpClutchInterlock();
    }
    if (InPumpStationMode() && !SubstateOfPumpStationMode(previous))
    {
        Emit(Signal::EnteredPumpStationMode);
    }
    // NOTE this switches on the CURRENT '_state'


    switch (_state)
    {
    case State::Idle:
        Emit(Signal::EnteredThrottleShutdown);
        break;
    case State::PumpDisengageDelay:
        Start1sDelay();
        break;
    case State::PumpInterlockDelay:
        Start1sDelay();
        break;
    case State::Unavailable:
        break;
    case State::Available:
        break;
    case State::Priming:
        GearboxManager::SetHighRatioSelect( false );
        break;
    case State::Pumping:
        break;
    case State::ThrottleFault:
        break;
    case State::SharedEngineMode:
        GearboxManager::SetHighRatioSelect( true );
        Emit(Signal::EnteredSharedEngineMode);
        break;
    case State::NonSharedEngineMode:
        Emit(Signal::EnteredNonSharedEngineMode);
        break;
    case State::Invalid:
    default:
        break;
    }
}
/// Call to initialize the state machine including moving to the


/// initial state.


///


void BaseFFSInterfaceSTM::StartMachine()
{
    _state = State::Invalid;
    EnablePumpClutchInterlock();
    SetState(State::Unavailable);
}
}
