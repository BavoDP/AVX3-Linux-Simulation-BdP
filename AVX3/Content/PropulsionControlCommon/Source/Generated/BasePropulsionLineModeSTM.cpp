/// PropulsionLineModeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m PropulsionLineModeSTM -Dpower_2_states=1 -o Source/Generated/BasePropulsionLineModeSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/PropulsionLineModeSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BasePropulsionLineModeSTM.h"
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


    void BasePropulsionLineModeSTM::RequestingBackup()

    {
        if (InRemote())

        {
            SetState(State::Backup);
        }
        else if (InThrottleShutdown() && (!IsStopped()))

        {
            SetState(State::Backup);
        }
        else if (InDirect())

        {
            SetState(State::Backup);
        }
        else
        {
            // In some other state


        }
    }
    void BasePropulsionLineModeSTM::NotRequestingBackup()

    {
        if (_state == State::Backup)

        {
            if (Direct1IsRequesting() && Direct1IsAllowed())
            {
                SetState(State::Direct1);
            }
            else
            {
                if (Direct2IsRequesting() && Direct2IsAllowed())
                {
                    SetState(State::Direct2);
                }
                else
                {
                    if (Direct3IsRequesting() && Direct3IsAllowed())
                    {
                        SetState(State::Direct3);
                    }
                    else
                    {
                        if (ComingFromDP())
                        {
                            SetState(State::ThrottleShutdownForceZeroThrust);
                        }
                        else
                        {
                            SetState(State::ThrottleShutdownForceIdle);
                        }
                    }
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BasePropulsionLineModeSTM::RemoteThrottleAtIdle()

    {
        if (InThrottleShutdown() && (!IsStopped() &&
            !HybridOutputIsFailsafe() &&
            !IsEmergencyDisengageLatched()))

    {
        if (PropulsionOutputsAreValid())
        {
            SetState(State::RemoteWaitForDemandsChange);
        }
        else
        {
            SetState(State::RemoteFollowingDemands);
        }
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::Start()

{
    if (_state == State::Initial)

    {
        SetState(State::ThrottleShutdownForceIdle);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::BackupExpired()

{
    if (_state == State::Backup)

    {
        if (Direct1IsRequesting() && Direct1IsAllowed())
        {
            SetState(State::Direct1);
        }
        else
        {
            if (Direct2IsRequesting() && Direct2IsAllowed())
            {
                SetState(State::Direct2);
            }
            else
            {
                if (Direct3IsRequesting() && Direct3IsAllowed())
                {
                    SetState(State::Direct3);
                }
                else
                {
                    if (ComingFromDP())
                    {
                        SetState(State::ThrottleShutdownForceZeroThrust);
                    }
                    else
                    {
                        SetState(State::ThrottleShutdownForceIdle);
                    }
                }
            }
        }
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::RemoteExpired()

{
    if (InRemote())

    {
        SetState(State::ThrottleShutdownForceIdle);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::GearDisengagedAtSpeed()

{
    if (_state == State::Local)

    {
        Emit(Signal::ForceIdleThrottle);
        SetState(State::Local);
    }
    else if (_state == State::Backup)

    {
        Emit(Signal::ForceIdleThrottle);
        SetState(State::Backup);
    }
    else if (InRemote())

    {
        DisableThrottleShutdownRamp();
        SetState(State::ThrottleShutdownForceIdle);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::Stopped()

{
    if (InRemote())

    {
        SetState(State::ThrottleShutdownForceIdle);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::EmergencyDisengage()

{
    if (_state == State::Backup)

    {
        Emit(Signal::ForceIdleThrottle);
        Emit(Signal::StartEDisengageNeutralTimer);
        SetState(State::Backup);
    }
    else if (_state == State::Local)

    {
        Emit(Signal::ForceIdleThrottle);
        Emit(Signal::StartEDisengageNeutralTimer);
        SetState(State::Local);
    }
    else if (InRemote())

    {
        DisableThrottleShutdownRamp();
        Emit(Signal::StartEDisengageNeutralTimer);
        SetState(State::ThrottleShutdownForceIdle);
    }
    else if (InDirect())

    {
        DisableThrottleShutdownRamp();
        Emit(Signal::StartEDisengageNeutralTimer);
        SetState(State::ThrottleShutdownForceZeroThrust);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::PeerInThrottleShutdown()

{
    if (InRunning())

    {
        SetState(State::ThrottleShutdownForceIdle);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::PeerInRemote()

{
    if (InRunning())

    {
        SetState(State::RemoteFollowingDemands);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::PeerInBackup()

{
    if (InRunning())

    {
        SetState(State::Backup);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::RequestingLocal()

{
    if (_state == State::Backup)

    {
        SetState(State::Local);
    }
    else if (InRemote())

    {
        SetState(State::Local);
    }
    else if (InThrottleShutdown() && (!IsStopped()))

    {
        SetState(State::Local);
    }
    else if (InDirect())

    {
        SetState(State::Local);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::PeerInLocal()

{
    if (InRunning())

    {
        SetState(State::Local);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::NotRequestingLocal()

{
    if (_state == State::Local)

    {
        if (BackupIsRequesting())
        {
            SetState(State::Backup);
        }
        else
        {
            if (Direct1IsRequesting() && Direct1IsAllowed())
            {
                SetState(State::Direct1);
            }
            else
            {
                if (Direct2IsRequesting() && Direct2IsAllowed())
                {
                    SetState(State::Direct2);
                }
                else
                {
                    if (Direct3IsRequesting() && Direct3IsAllowed())
                    {
                        SetState(State::Direct3);
                    }
                    else
                    {
                        if (ComingFromDP())
                        {
                            SetState(State::ThrottleShutdownForceZeroThrust);
                        }
                        else
                        {
                            SetState(State::ThrottleShutdownForceIdle);
                        }
                    }
                }
            }
        }
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::LocalExpired()

{
    if (_state == State::Local)

    {
        if (BackupIsRequesting())
        {
            SetState(State::Backup);
        }
        else
        {
            if (Direct1IsRequesting() && Direct1IsAllowed())
            {
                SetState(State::Direct1);
            }
            else
            {
                if (Direct2IsRequesting() && Direct2IsAllowed())
                {
                    SetState(State::Direct2);
                }
                else
                {
                    if (Direct3IsRequesting() && Direct3IsAllowed())
                    {
                        SetState(State::Direct3);
                    }
                    else
                    {
                        if (ComingFromDP())
                        {
                            SetState(State::ThrottleShutdownForceZeroThrust);
                        }
                        else
                        {
                            SetState(State::ThrottleShutdownForceIdle);
                        }
                    }
                }
            }
        }
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::LostJetControl()

{
    if (_state == State::Local && (IdleThrottleOnLossOfJetControl()))

    {
        Emit(Signal::ForceIdleThrottle);
        SetState(State::Local);
    }
    else if (_state == State::Backup && (IdleThrottleOnLossOfJetControl()))

    {
        Emit(Signal::ForceIdleThrottle);
        SetState(State::Backup);
    }
    else if (InRemote() && (IdleThrottleOnLossOfJetControl()))

    {
        SetState(State::ThrottleShutdownForceIdle);
    }
    else if (InDirect())

    {
        DisableThrottleShutdownRamp();
        Emit(Signal::StartDPNeutralTimer);
        SetState(State::ThrottleShutdownForceZeroThrust);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::ExitEngineLocal()

{
    if (_state == State::Backup)

    {
        Emit(Signal::ForceIdleThrottle);
        SetState(State::Backup);
    }
    else if (_state == State::Local)

    {
        Emit(Signal::ForceIdleThrottle);
        SetState(State::Local);
    }
    else if (InRemote())

    {
        SetState(State::ThrottleShutdownForceIdle);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::OutputControllerRequestingThrottleShutdown()

{
    if (_state == State::Backup)

    {
        Emit(Signal::ForceIdleThrottle);
        SetState(State::Backup);
    }
    else if (_state == State::Local)

    {
        Emit(Signal::ForceIdleThrottle);
        SetState(State::Local);
    }
    else if (InRemote())

    {
        SetState(State::ThrottleShutdownForceIdle);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::RemoteBackupControlDeactivated()

{
    if (InRemote())

    {
        SetState(State::ThrottleShutdownForceIdle);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::JETfighterDeactivated()

{
    if (InRemote())

    {
        SetState(State::ThrottleShutdownForceIdle);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::PeerInDirect1()

{
    if (InRunning())

    {
        SetState(State::Direct1);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::RequestingDirect1()

{
    if (_state == State::Direct3 && (Direct1IsAllowed()))

    {
        SetState(State::Direct1);
    }
    else if (_state == State::Direct2 && (Direct1IsAllowed()))

    {
        SetState(State::Direct1);
    }
    else if (InRemote() && (Direct1IsAllowed()))

    {
        SetState(State::Direct1);
    }
    else if (InThrottleShutdown() && (Direct1IsAllowed()))

    {
        SetState(State::Direct1);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::NotRequestingDirect1()

{
    if (_state == State::Direct1)

    {
        if (Direct2IsRequesting() && Direct2IsAllowed())
        {
            SetState(State::Direct2);
        }
        else
        {
            if (Direct3IsRequesting() && Direct3IsAllowed())
            {
                SetState(State::Direct3);
            }
            else
            {
                if (ComingFromDP())
                {
                    SetState(State::ThrottleShutdownForceZeroThrust);
                }
                else
                {
                    SetState(State::ThrottleShutdownForceIdle);
                }
            }
        }
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::RequestingDirect2()

{
    if (_state == State::Direct3 && (Direct2IsAllowed()))

    {
        SetState(State::Direct2);
    }
    else if (InRemote() && (Direct2IsAllowed()))

    {
        SetState(State::Direct2);
    }
    else if (InThrottleShutdown() && (Direct2IsAllowed()))

    {
        SetState(State::Direct2);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::NotRequestingDirect2()

{
    if (_state == State::Direct2)

    {
        if (Direct3IsRequesting() && Direct3IsAllowed())
        {
            SetState(State::Direct3);
        }
        else
        {
            if (ComingFromDP())
            {
                SetState(State::ThrottleShutdownForceZeroThrust);
            }
            else
            {
                SetState(State::ThrottleShutdownForceIdle);
            }
        }
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::RequestingDirect3()

{
    if (InRemote() && (Direct3IsAllowed()))

    {
        SetState(State::Direct3);
    }
    else if (InThrottleShutdown() && (Direct3IsAllowed()))

    {
        SetState(State::Direct3);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::NotRequestingDirect3()

{
    if (_state == State::Direct3)

    {
        SetState(State::ThrottleShutdownForceZeroThrust);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::PeerInDirect2()

{
    if (InRunning())

    {
        SetState(State::Direct2);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::PeerInDirect3()

{
    if (InRunning())

    {
        SetState(State::Direct3);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::LostOperationality()

{
    if (InRunning())

    {
        SetState(State::ThrottleShutdownForceIdle);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::EnterEngineLocal()

{
    if (InDirect())

    {
        SetState(State::ThrottleShutdownForceZeroThrust);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::Direct1ExpiredOrInvalid()

{
    if (_state == State::Direct1)

    {
        if (Direct2IsRequesting() && Direct2IsAllowed())
        {
            SetState(State::Direct2);
        }
        else
        {
            if (Direct3IsRequesting() && Direct3IsAllowed())
            {
                SetState(State::Direct3);
            }
            else
            {
                if (ComingFromDP())
                {
                    SetState(State::ThrottleShutdownForceZeroThrust);
                }
                else
                {
                    SetState(State::ThrottleShutdownForceIdle);
                }
            }
        }
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::Direct2ExpiredOrInvalid()

{
    if (_state == State::Direct2)

    {
        if (Direct3IsRequesting() && Direct3IsAllowed())
        {
            SetState(State::Direct3);
        }
        else
        {
            if (ComingFromDP())
            {
                SetState(State::ThrottleShutdownForceZeroThrust);
            }
            else
            {
                SetState(State::ThrottleShutdownForceIdle);
            }
        }
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::Direct3ExpiredOrInvalid()

{
    if (_state == State::Direct3)

    {
        SetState(State::ThrottleShutdownForceZeroThrust);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::RemoteIsOverridingDirect1()

{
    if (_state == State::Direct1)

    {
        SetState(State::RemoteFollowingDemands);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::RemoteIsOverridingDirect2()

{
    if (_state == State::Direct2)

    {
        SetState(State::RemoteFollowingDemands);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::RemoteIsOverridingDirect3()

{
    if (_state == State::Direct3)

    {
        SetState(State::RemoteFollowingDemands);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::LostThrottleControl()

{
    if (InDirect())

    {
        SetState(State::ThrottleShutdownForceZeroThrust);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::LostGearboxControl()

{
    if (InDirect())

    {
        SetState(State::ThrottleShutdownForceZeroThrust);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::RemoteDemandChanged()

{
    if (_state == State::RemoteWaitForDemandsChange)

    {
        SetState(State::RemoteFollowingDemands);
    }
    else
    {
        // In some other state


    }
}
void BasePropulsionLineModeSTM::ShaftBrakeRequestingThrottleShutdown()

{
    if (InRunning())

    {
        DisableThrottleShutdownRamp();
        if (ComingFromDP())
        {
            SetState(State::ThrottleShutdownForceZeroThrust);
        }
        else
        {
            SetState(State::ThrottleShutdownForceIdle);
        }
    }
    else
    {
        // In some other state


    }
}
/// Returns true if the given state is a substate of the Running region


bool BasePropulsionLineModeSTM::SubstateOfRunning(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::ThrottleShutdownForceZeroThrust)
    | static_cast<uint32_t>(State::ThrottleShutdownForceIdle)
    | static_cast<uint32_t>(State::Backup)
    | static_cast<uint32_t>(State::RemoteWaitForDemandsChange)
    | static_cast<uint32_t>(State::RemoteFollowingDemands)
    | static_cast<uint32_t>(State::Local)
    | static_cast<uint32_t>(State::Direct1)
    | static_cast<uint32_t>(State::Direct2)
    | static_cast<uint32_t>(State::Direct3)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Running region


bool BasePropulsionLineModeSTM::InRunning() const
{
    return SubstateOfRunning(_state);
}
/// Returns true if the given state is a substate of the Throttle Shutdown region


bool BasePropulsionLineModeSTM::SubstateOfThrottleShutdown(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::ThrottleShutdownForceZeroThrust)
    | static_cast<uint32_t>(State::ThrottleShutdownForceIdle)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Throttle Shutdown region


bool BasePropulsionLineModeSTM::InThrottleShutdown() const
{
    return SubstateOfThrottleShutdown(_state);
}
/// Returns true if the given state is a substate of the Remote region


bool BasePropulsionLineModeSTM::SubstateOfRemote(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::RemoteWaitForDemandsChange)
    | static_cast<uint32_t>(State::RemoteFollowingDemands)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Remote region


bool BasePropulsionLineModeSTM::InRemote() const
{
    return SubstateOfRemote(_state);
}
/// Returns true if the given state is a substate of the Direct region


bool BasePropulsionLineModeSTM::SubstateOfDirect(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::Direct1)
    | static_cast<uint32_t>(State::Direct2)
    | static_cast<uint32_t>(State::Direct3)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Direct region


bool BasePropulsionLineModeSTM::InDirect() const
{
    return SubstateOfDirect(_state);
}
/// Performs a state change by moving from the current state to the


/// new given state.


///


void BasePropulsionLineModeSTM::SetState(State state)
{
    State previous = _state;
    ExitTo(state);
    _state = state;
    EnterFrom(previous);
    Changed(previous, state);
}
/// Performs any actions on exiting a state.


void BasePropulsionLineModeSTM::ExitTo(State next)
{
    // remove compiler warning for potentially unused variable


    (void)next;
    // NOTE this switches on the CURRENT '_state'


    switch (_state)
    {
    case State::ThrottleShutdownForceZeroThrust:
        break;
    case State::ThrottleShutdownForceIdle:
        break;
    case State::Backup:
        break;
    case State::RemoteWaitForDemandsChange:
        break;
    case State::RemoteFollowingDemands:
        break;
    case State::Local:
        break;
    case State::Direct1:
        break;
    case State::Direct2:
        break;
    case State::Direct3:
        break;
    case State::Initial:
        break;
    case State::Invalid:
    default:
        break;
    }
    if (InThrottleShutdown() && !SubstateOfThrottleShutdown(next))
    {
        EnableShutdownThrottleRamp();
    }
}
/// Performs any actions on entering a state


void BasePropulsionLineModeSTM::EnterFrom(State previous)
{
    // remove compiler warning for potentially unused variable


    (void)previous;
    if (InThrottleShutdown() && !SubstateOfThrottleShutdown(previous))
    {
        Emit(Signal::EnteredThrottleShutdown);
    }
    if (InRemote() && !SubstateOfRemote(previous))
    {
        Emit(Signal::EnteredRemote);
    }
    if (InDirect() && !SubstateOfDirect(previous))
    {
        Emit(Signal::EnteredDirect);
    }
    // NOTE this switches on the CURRENT '_state'


    switch (_state)
    {
    case State::ThrottleShutdownForceZeroThrust:
        break;
    case State::ThrottleShutdownForceIdle:
        break;
    case State::Backup:
        Emit(Signal::EnteredBackup);
        break;
    case State::RemoteWaitForDemandsChange:
        break;
    case State::RemoteFollowingDemands:
        break;
    case State::Local:
        Emit(Signal::EnteredLocal);
        break;
    case State::Direct1:
        break;
    case State::Direct2:
        break;
    case State::Direct3:
        break;
    case State::Initial:
        break;
    case State::Invalid:
    default:
        break;
    }
}
/// Call to initialize the state machine including moving to the


/// initial state.


///


void BasePropulsionLineModeSTM::StartMachine()
{
    _state = State::Invalid;
    SetState(State::Initial);
}
}
