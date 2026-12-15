/// Thread interface abstracting the target specific implementations.
///
/// @file   Thread.h
/// @date   14/05/2015
///

#ifndef __THREAD_H__
#define	__THREAD_H__

// Includes
#include <stdint.h>

#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Diagnostics/StackChecker.h"


// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Threading
{

    // NOTE that at present, Win32 does not use thread Priorities nor the Stack!!!

    /// Thread priorities for application threads.
    ///
    enum class ThreadPriority : uint8_t
    {
        Lowest = 0,
        BelowNormal,
        Normal,
        AboveNormal,
        Highest,
        Exclusive = 255
    };


    /// A separate execution context with 0 arguments.
    ///
    class Thread0
    {
    public:
        /// Creates a new thread. Call Start() to start it.
        ///
        /// @param toRun    The method to run in the thread when it is started.
        /// @param pstack   Pointer to the Stack for the Thread. Not applicable
        ///                 for all platforms.
        ///
        static Thread0* Create(HamJet::RTE::Patterns::IFunctor0<void>& toRun,
                    HamJet::RTE::Diagnostics::ICheckableStack* pstack = nullptr);

        /// Base Constructor for Thread0.
        ///
        Thread0(HamJet::RTE::Patterns::IFunctor0<void>& toRun,
                    HamJet::RTE::Diagnostics::ICheckableStack* pstack = nullptr)
            : _toRun(toRun), _pstack(pstack)
        { }

        /// Start the thread running. Returns immediately.
        ///
        /// @param name     Name to assign to the thread. Not used on all
        ///                 platforms.
        /// @param priority Initial priority for the thread from 0 (lowest) to
        ///                 255 (highest). Not used on all platforms.
        ///
        virtual void Start(const char* name = nullptr, 
                    ThreadPriority priority = ThreadPriority::Normal) = 0;

        /// Change the priority on the thread.
        ///
        /// @param priority Priority to set from 0 (lowest) to 255 (highest).
        ///
        virtual void SetPriority(HamJet::RTE::Threading::ThreadPriority priority) = 0;

        /// Blocks execution until the thread has exited on its own.
        ///
        /// @param milliseconds Number of milliseconds to wait for the thread
        ///                     to exit on its own accord (use 0 to wait
        ///                     indefinitely).
        ///
        virtual void WaitToFinish(uint32_t milliseconds = 0) = 0;

    protected:
        /// Calls application defined function to be executed in the thread.
        ///
        virtual void Run() = 0;

        HamJet::RTE::Patterns::IFunctor0<void>& _toRun;
        HamJet::RTE::Diagnostics::ICheckableStack* _pstack;
    };

    /// A separate execution context with 1 argument (always a 'void*').
    ///
    class Thread1
    {
    public:
        /// Creates a new thread. Call Start() to start it.
        ///
        /// @param toRun    The method to run in the thread when it is started.
        /// @param pstack   Pointer to the Stack for the Thread. Not applicable
        ///                 for all platforms.
        ///
        static Thread1* Create(HamJet::RTE::Patterns::IFunctor1<void, void*>& toRun,
                    HamJet::RTE::Diagnostics::ICheckableStack* pstack = nullptr);

        /// Base Constructor for Thread1.
        ///
        Thread1(HamJet::RTE::Patterns::IFunctor1<void, void*>& toRun,
                    HamJet::RTE::Diagnostics::ICheckableStack* pstack = nullptr)
            : _toRun(toRun), _pstack(pstack)
        { }

        /// Start the thread running. Returns immediately.
        ///
        /// @param arg      The argument to pass to the method.
        /// @param name     Name to assign to the thread. Not used on all
        ///                 platforms.
        /// @param priority Initial priority for the thread from 0 (lowest) to
        ///                 255 (highest). Not used on all platforms.
        ///
        virtual void Start(void* arg,
                    const char* name = nullptr,
                    ThreadPriority priority = ThreadPriority::Normal) = 0;

        /// Change the priority on the thread.
        ///
        /// @param priority Priority to set from 0 (lowest) to 255 (highest).
        ///
        virtual void SetPriority(HamJet::RTE::Threading::ThreadPriority priority) = 0;

        /// Blocks execution until the thread has exited on its own.
        ///
        /// @param milliseconds   Number of milliseconds to wait for the thread
        ///                       to exit on its own accord (use 0 to wait
        ///                       indefinitely).
        ///
        virtual void WaitToFinish(uint32_t milliseconds = 0) = 0;

    protected:
        /// Calls application defined function to be executed in the thread.
        ///
        virtual void Run() = 0;

        HamJet::RTE::Patterns::IFunctor1<void, void*>& _toRun;
        HamJet::RTE::Diagnostics::ICheckableStack* _pstack;

    };

}   // namespace Threading
}   // namespace RTE
}   // namespace HamJet


// Functions

#endif //__THREAD_H__
