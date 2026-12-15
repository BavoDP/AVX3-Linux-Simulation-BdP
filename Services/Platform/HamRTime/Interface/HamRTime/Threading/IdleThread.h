/// IdleThread interface abstracting away OS specific implementations.
///
/// @file   IdleThread.h
/// @date   27/11/2015
///

#ifndef __IDLETHREAD_H__
#define __IDLETHREAD_H__

// Includes
#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Threading/Thread.h"


// Defines

// Types

// Global data

// Macros

// Functions

namespace HamJet {
namespace RTE {
namespace Threading 
{
    class IdleThread : public HamJet::RTE::Patterns::Highlander<IdleThread>
    {
    public:
        /// Create a new IdleThread. Implementation is OS dependent.
        /// If priority is applicable in the OS, the IdleThread is created as
        /// 'ThreadPriority::Exclusive'.
        ///
        static IdleThread* Create(HamJet::RTE::Patterns::IFunctor0<void>& toRun);

        /// Base IdleThread constructor.
        ///
        IdleThread(HamJet::RTE::Patterns::IFunctor0<void>& toRun)
            : _toRun(toRun)
        { };

        /// Run the thread in the current context.
        ///
        virtual void Run() = 0;

        /// Set the priority on the thread.
        ///
        /// @param priority Priority to set from 0 (lowest) to 255 (highest).
        ///
        virtual void SetPriority(HamJet::RTE::Threading::ThreadPriority priority) = 0;

    protected:
        HamJet::RTE::Patterns::IFunctor0<void>& _toRun;
    };
}
}
}

#endif // __IDLETHREAD_H__
