/// Implementation of Threads (separate execution contexts) for Rowley Associates Crossworks Tasking Library.
///

#pragma once

// Includes
#include <stdint.h>
#include <cstring>
#include <ctl_api.h>

#include "HamRTime/Threading/Thread.h"

// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Threading
{
    /// A Rowley Associates CTL-specific separate execution context with no arguments.
    ///
    class RACTLThread0 : public Thread0
    {
    public:
        /// RACTLThread0 constructor
        ///
        /// @param toRun    The method to run in the thread when it is started.
        /// @param pstack   Pointer to the Stack for the Thread.
        ///
        RACTLThread0(HamJet::RTE::Patterns::IFunctor0<void>& toRun,
                    HamJet::RTE::Diagnostics::ICheckableStack* pstack = nullptr);

        /// Start the thread running. Returns immediately.
        ///
        /// @param name     Name to assign to the thread.
        /// @param priority Initial priority for the thread from 0 (lowest) to
        ///                 255 (highest).
        ///
        void Start(const char* name = nullptr,
                    ThreadPriority priority = ThreadPriority::Normal) override;

        /// Change the priority on the thread.
        ///
        /// @param priority Priority to set from 0 (lowest) to 255 (highest).
        ///
        void SetPriority(HamJet::RTE::Threading::ThreadPriority priority) override;

        /// Blocks execution until the thread has exited on its own.
        ///
        /// @param milliseconds Number of milliseconds to wait for the thread
        ///                     to exit on its own accord (use 0 to wait
        ///                     indefinitely).
        ///
        void WaitToFinish(uint32_t milliseconds = 0) override;

    protected:
        /// Calls application defined function to be executed in the thread.
        ///
        void Run() override;

    private:
        /// Entry point for all Thread0's. Calls 'Run()' on the specific thread.
        ///
        /// @param arg  A pointer to the thread to be 'Run'.
        ///
        static void Entry(void* arg);

        CTL_TASK_t _task;
    }; // RACTLThread0


    /// A Rowley Associates CTL-specific separate execution context with 1 argument.
    ///
    class RACTLThread1 : public Thread1
    {
    public:
        /// RACTLThread1 constructor
        ///
        /// @param toRun    The method to run in the thread when it is started.
        /// @param pstack   Pointer to the Stack for the Thread.
        ///
        RACTLThread1(HamJet::RTE::Patterns::IFunctor1<void, void*>& toRun,
                    HamJet::RTE::Diagnostics::ICheckableStack* pstack = nullptr);

        /// Start the thread running. Returns immediately.
        ///
        /// @param arg      The argument to pass to the method.
        /// @param name     Name to assign to the thread.
        /// @param priority Initial priority for the thread from 0 (lowest) to
        ///                 255 (highest).
        ///
        void Start(void* arg, const char* name = nullptr,
                    ThreadPriority priority = ThreadPriority::Normal) override;

        /// Change the priority on the thread.
        ///
        /// @param priority Priority to set from 0 (lowest) to 255 (highest).
        ///
        void SetPriority(HamJet::RTE::Threading::ThreadPriority priority) override;

        /// Blocks execution until the thread has exited on its own.
        ///
        /// @param milliseconds Number of milliseconds to wait for the thread
        ///                     to exit on its own accord (use 0 to wait
        ///                     indefinitely).
        ///
        void WaitToFinish(uint32_t milliseconds = 0) override;

    protected:
        /// Calls application defined function to be executed in the thread
        ///
        void Run();

    private:
        /// Entry point for all Thread1's. Calls 'Run()' on the specific thread.
        ///
        /// @param arg  A pointer to the thread to be 'Run'.
        ///
        static void Entry(void* arg);

        CTL_TASK_t _task;
        void* _arg;
    };

}
}
}
