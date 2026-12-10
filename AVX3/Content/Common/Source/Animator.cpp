/// Runs an animation for a client with optional global synchronisation.
///
/// @file   Animator.cpp
/// @author MLH
/// @date   21/08/07
///

// Includes
#include "Animator.h"
#include "HamRTime/Diagnostics/Debug.h"


// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace AVX3;

Animator::Animator(AnimatorEventHandler* phandler)
    : _phandler(phandler), _psteps(nullptr), _remain(0), _state(State::Completed)
{
}

void Animator::Attach(AnimatorEventHandler* phandler, uint8_t data)
{
    _phandler = phandler;
}

void Animator::Run(const Animation* psteps, bool forceRestart)
{
    _DEBUG_ASSERT_(_phandler != nullptr);
    _DEBUG_ASSERT_(psteps != nullptr);

    // Don't start if the AnimationSteps passed in are
    // the same as the ones we're already running - UNLESS
    // forceRestart is true, or the previous animation is Completed
    if ((psteps != _psteps) || forceRestart)
    {
        _psteps = psteps;

        // Start from just before the first step
        _DEBUG_ASSERT_(sizeof(_step) == 1);
        _step = (uint8_t)-1;
        // Start on the next call to Tick().  Don't start straight
        // away as that may give a glitch where the first sequence is
        // up to one tick longer than expected
        _remain = 0;
        _state = State::Starting;
        (*_phandler)(this, StepNoValue);
        _state = State::Running;
    }
}

void Animator::Stop()
{
    // PENDING:(WLF:) Clear _psteps BEFORE or AFTER call to handler???
    //  - BEFORE means we won't erase a new animation started in the handler
    //  - AFTER means we can call IsContinuous() from the handler
    _state = State::Completed;
    (*_phandler)(this, StepNoValue);
    // Clear _psteps AFTER the call to the handler so that IsContinuous() will
    // still work - BUT only do it if we haven't started a new/same animation
    if (_state == State::Completed)
    {
        _psteps = nullptr;
    }
}

void Animator::Suspend()
{
    if (_state == State::Running)
    {
        _state = State::Suspended;
        Refresh();
    }
}

void Animator::Resume()
{
    if (_state == State::Suspended)
    {
        _state = State::Resuming;
        Refresh();
        _state = State::Running;
    }
}


void Animator::Tick()
{
    if (_state == State::Running)
    {
        if (_remain != 0)
        {
            _remain--;
        }

        if (_remain == 0)
        {
            Step();
        }
    }
}

/// Updates to the next step, if any. Called every time the timer expires.
///
void Animator::Step()
{
    _DEBUG_ASSERT_(_phandler != nullptr);
    _DEBUG_ASSERT_(_psteps != nullptr);
    if (_phandler == nullptr || _psteps == nullptr)
    {
        // No idea what to do or how to do it so do nothing
        return;
    }

    // Make multiple calls to the handler until we either have another delay
    // to do, or the state changes
    do
    {
        // Move on to the next step - That way calls to this and to
        // Refresh() are coherent
        _step++;

        if (_step == _psteps->nSteps && _psteps->Repeating)
        {
            _step = _psteps->RepeatStartStep;
        }
        if (_step < _psteps->nSteps)
        {
            const AnimationStep* pstep = _psteps->pSteps + _step;

            _DEBUG_ASSERT_(pstep != nullptr);

            if (pstep != nullptr)
            {
                _remain = _psteps->pSteps[_step].Delay;
                (*_phandler)(this, pstep->Step);
            }
        }
        else
        {
            Stop();
        }
    } while (_remain == 0 && _state == State::Running);
}

void Animator::Refresh()
{
    _DEBUG_ASSERT_(_phandler != nullptr);

    // There are 2 ways we could get _psteps != NULL and _step NOT < nSteps:
    //  1 - if this was called in a higher Context than Step() (which is
    //      called by Tick(), which is called in Command context)
    //  2 - if the animator was suspended immediately after running (before
    //      the first Step()) and then resumed
    if (_psteps != nullptr && _step < _psteps->nSteps)
    {
        const AnimationStep* pstep = _psteps->pSteps + _step;

        _DEBUG_ASSERT_(pstep != nullptr);
        (*_phandler)(this, pstep->Step);
    }
}
