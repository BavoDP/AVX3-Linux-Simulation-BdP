/// RACTL implementation of an IdleThread
///
/// @file   RACTLIdleThread.h
/// @date   27/11/2015
///

#ifndef __RACTLIDLETHREAD_H__
#define __RACTLIDLETHREAD_H__

// Includes
#include <ctl_api.h>

#include "HamRTime/Threading/IdleThread.h"


// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Threading
{
    class RACTLIdleThread : public IdleThread
    {
    public:
        /// RACTLIdleThread constructor
        ///
        /// @param toRun     Application defined function to be executed in the thread.
        ///
        RACTLIdleThread(HamJet::RTE::Patterns::IFunctor0<void>& toRun);

        /// Run the thread in the current context.
        ///
        void Run() override;

        /// Set the priority on the thread.
        ///
        /// @param priority    Priority to set from 0 (lowest) to 255 (highest).
        ///
        void SetPriority(HamJet::RTE::Threading::ThreadPriority priority) override;

    private:
        CTL_TASK_t _task;
    };

} // namespace Threading
} // namespace RTE
} // namespace HamJet


// Functions

#endif // __RACTLIDLETHREAD_H__
