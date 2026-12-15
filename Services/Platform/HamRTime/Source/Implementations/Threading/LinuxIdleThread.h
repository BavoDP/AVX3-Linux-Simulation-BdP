/// Linux implementation of an IdleThread
///
/// @file   LinuxIdleThread.h
/// @date   27/11/2015
///

#ifndef __LINUXIDLETHREAD_H__
#define __LINUXIDLETHREAD_H__

// Includes
#include "HamRTime/Threading/IdleThread.h"


// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Threading
{
    class LinuxIdleThread : public IdleThread
    {
    public:
        /// LinuxIdleThread constructor
        ///
        /// @param toRun    Application defined function to be executed in the thread.
        ///
        LinuxIdleThread(HamJet::RTE::Patterns::IFunctor0<void>& toRun);

        /// Run the thread in the current context.
        ///
        void Run() override;

        /// Set the priority on the thread.
        ///
        /// @param priority Priority to set from 0 (lowest) to 255 (highest).
        ///
        void SetPriority(HamJet::RTE::Threading::ThreadPriority priority) override;
    };

} // namespace Threading
} // namespace RTE
} // namespace HamJet


// Functions

#endif // __LINUXIDLETHREAD_H__
