/// Runs an animation for a client with optional global synchronisation.
///
/// Imported from bA2 Animator
///
/// @file   Animator.h
/// @date   01/12/16
///

#ifndef __ANIMATOR_H__
#define __ANIMATOR_H__

// Includes
#include "HamRTime/Patterns/Functor.h"
#include <stdint.h>

// Defines

// Types

namespace AVX3
{

    /// A single step in the animation
    struct AnimationStep
    {
        /// The client specific code for this step
        uint8_t Step;
        /// The delay in Animator ticks that this step should run for
        uint8_t Delay;
    };

    /// A complete animation
    struct Animation
    {
        /// The list of steps to run
        const AnimationStep* pSteps;
        /// The number of steps in the list
        uint_fast8_t nSteps;
        /// The step to restart from if this is a repeating animation
        /// Allows for 'entry' steps at the start of the animation
        uint_fast8_t RepeatStartStep;
        /// Whether or not to repeat the steps until Stop() is called
        bool Repeating;
    };

    class Animator;


    /// Runs an animation for a client with optional global synchronisation.
    ///
    class Animator
    {
    public:

        /// Definition of an animation 'Handler', which is called for all steps in the
        /// animation, and also state transitions
        typedef HamJet::RTE::Patterns::IFunctor2<void, Animator*, uint8_t> AnimatorEventHandler;

        /// The value passed to the handler for 'No Step-Value' states such
        /// as Started and Completed (and possibly 'Resumed')
        static const uint8_t StepNoValue = UINT8_MAX;
        static const uint8_t MaxDelay = UINT8_MAX;

        /// States of an animator.
        enum class State
        {
            Starting,
            Running,
            Suspended,
            Resuming,
            Completed
        };

        /// Create a new animator that calls the given handler on steps and state
        /// transitions
        ///
        Animator( AnimatorEventHandler* phandler = nullptr );

        /// Attach a handler with user-specific data after creation
        ///
        void Attach( AnimatorEventHandler* phandler, uint8_t data = 0 );

        /// Start the animator running the given animation steps. The handler gets
        /// called immediately with a 'Starting' state but no useful value. The
        /// first call with a useful value ('Running' state) will be on the next
        /// Tick().
        ///
        /// @param psteps         The Animation to run
        /// @param forceRestart   Whether or not to restart if the currently running
        ///                       animation is the same as the one passed in psteps.
        ///                       If this is false and the currently running animation
        ///                       is the same as the requested one, will have no effect unless the
        ///                       currently running animation is Completed
        ///
        void Run( const Animation* psteps, bool forceRestart=true );

        /// Immediately stop the animation running
        ///
        void Stop();

        /// Temporarily suspend the animation from running
        ///
        void Suspend();

        /// Resume a suspended animation
        ///
        void Resume();

        /// Return the current state of this animator.
        ///
        State GetState() const { return _state; }

        /// Returns true if an animation is currently active and the steps are
        /// marked as 'Repeat Forever'
        ///
        bool IsContinuous() const { return _psteps != nullptr && _psteps->Repeating; }

        /// Tick the Animator. The client is responsible for doing this.
        ///
        void Tick();

    private:

        void Step();
        void Refresh();

        AnimatorEventHandler* _phandler;
        const Animation* _psteps;
        uint8_t _step;
        uint8_t _remain;
        State _state;
    };
} // Namespace AVX3


// Global data

// Macros

// Functions

#endif // __ANIMATOR_H__
