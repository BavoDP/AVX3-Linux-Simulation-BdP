/// Implementation of Threads (separate execution contexts) for Linux platform.
///
/// @file   LinuxThread.h
/// @date   17/07/2007
///

#ifndef __LINUXTHREAD_H__
#define	__LINUXTHREAD_H__

// Includes
#include <stdint.h>
#include <pthread.h>

#include "HamRTime/Threading/Thread.h"

// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Threading
{
    /// A Linux-specific separate execution context with no arguments.
    ///
    class LinuxThread0 : public Thread0
    {
    public:
        /// LinuxThread0 constructor
        ///
        /// @param toRun    The method to run in the thread when it is started.
        ///
        LinuxThread0(HamJet::RTE::Patterns::IFunctor0<void>& toRun);

        /// Start the thread running. Returns immediately.
        ///
        /// @param name     Name to assign to the thread. Not used on Linux
        ///                 platform.
        /// @param priority Initial priority for the thread from 0 (lowest) to
        ///                 255 (highest). Not used on all platforms.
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
        /// Has same prototype as a pthread.
        ///
        /// @param arg  A pointer to the thread to be 'Run'.
        ///
        static void *Entry(void *arg);

        pthread_t *_thread;
    };
    
    /// A Linux-specific separate execution context with 1 argument.
    ///
    class LinuxThread1 : public Thread1
    {
    public:
        /// LinuxThread1 constructor
        ///
        /// @param toRun    The method to run in the thread when it is started.
        ///
        LinuxThread1(HamJet::RTE::Patterns::IFunctor1<void, void*>& toRun);

        /// Start the thread running. Returns immediately.
        ///
        /// @param arg      The argument to pass to the method.
        /// @param name     Name to assign to the thread. Not used on Linux
        ///                 platform.
        /// @param priority Initial priority for the thread from 0 (lowest) to
        ///                 255 (highest). Not used on all platforms.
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
        /// Calls application defined function to be executed in the thread.
        ///
        void Run() override;

    private:
        /// Entry point for all Thread1's. Calls 'Run()' on the specific thread.
        ///
        /// @param arg  A pointer to the thread to be 'Run'.
        ///
        static void *Entry(void *arg);

        pthread_t *_thread;
        void* _arg;
    };

} // namespace Threading
} // namespace RTE
} // namespace HamJet


// Functions

#endif // __LINUXTHREAD_H__
