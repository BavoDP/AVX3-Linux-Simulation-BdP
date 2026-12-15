/// Implementation of Threads (separate execution contexts) for Linux platform.
///
/// @file   LinuxThread.cpp
/// @date   17/07/2007
///

// Includes

#include "LinuxThread.h"
#include "HamRTime/Diagnostics/Debug.h"

#include <stdlib.h>

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Threading
{
    /// Create a new Thread0.
    ///
    Thread0* Thread0::Create(HamJet::RTE::Patterns::IFunctor0<void>& toRun,
                HamJet::RTE::Diagnostics::ICheckableStack* pstack /*=nullptr*/)
    {
        // 'pstack' not used in Linux
        (void)pstack;

        Thread0* pLinuxThread0 = new LinuxThread0(toRun);
        _DEBUG_ASSERT_(pLinuxThread0 != nullptr);

        return pLinuxThread0;
    } // Create


    /// Constructor for a LinuxThread0, used in Create()
    ///
    LinuxThread0::LinuxThread0(HamJet::RTE::Patterns::IFunctor0<void>& toRun)
        : Thread0(toRun), 
        _thread(NULL)
    { 
    } // LinuxThread0


    /// Entry point for all Thread0's. Calls 'Run()' on the specific thread.
    ///
    void * LinuxThread0::Entry(void *arg)
    {
        LinuxThread0* pthread = reinterpret_cast<LinuxThread0*>(arg);
        pthread->Run();

        return 0;
    } // Entry


    /// @see Thread0::Run
    ///
    void LinuxThread0::Run()
    {
        _toRun();
    } // Run


    /// @see Thread0::Start
    ///
    void LinuxThread0::Start(const char* name /*=nullptr*/,
                ThreadPriority priority /*=ThreadPriority::Normal*/)
    {
        _DEBUG_ASSERT_(_thread == NULL);

        // 'name' not used in Linux
        (void)name;
        // 'priority' not used in Linux
        (void)priority;

        if (_thread == NULL)
        {
            int result;
            
            _thread = (pthread_t *)malloc(sizeof(pthread_t));
            memset(_thread, 0, sizeof(*_thread));
            
            result = pthread_create(_thread, NULL, Entry, (void *)this);

            _DEBUG_ASSERT_(result == 0);
        }
    } // Start

    /// @see Thread0::SetPriority
    ///
    void LinuxThread0::SetPriority(HamJet::RTE::Threading::ThreadPriority priority)
    {
        // No priorities in Linux threads.
        (void)priority;
    } // SetPriority

    /// @see Thread0::WaitToFinish
    ///
    void LinuxThread0::WaitToFinish(uint32_t milliseconds /*=0*/)
    {
        // PENDING... what does this do?? WaitForSingleObject(_thread, milliseconds);
    }; // WaitToFinish


    /// Create a new Thread1.
    ///
    Thread1* Thread1::Create(HamJet::RTE::Patterns::IFunctor1<void, void*>& toRun,
                HamJet::RTE::Diagnostics::ICheckableStack* pstack /*=nullptr*/)
    {
        // 'pstack' not used in Linux
        (void)pstack;

        Thread1* pLinuxThread1 = new LinuxThread1(toRun);
        _DEBUG_ASSERT_(pLinuxThread1 != nullptr);

        return pLinuxThread1;
    }


    /// Constructor for a LinuxThread1, used in Create()
    ///
    LinuxThread1::LinuxThread1(HamJet::RTE::Patterns::IFunctor1<void, void*>& toRun)
        : Thread1(toRun),
        _thread(NULL)
    { }


    /// Entry point for all Thread1's. Calls 'Run()' on the specific thread.
    ///
    void * LinuxThread1::Entry(void * arg)
    {
        LinuxThread1* pthread = reinterpret_cast<LinuxThread1*>(arg);
        pthread->Run();
        return 0;
    }


    /// @see Thread1::Run
    ///
    void LinuxThread1::Run()
    {
        _toRun(_arg);
    }


    /// @see Thread1::Start
    ///
    void LinuxThread1::Start(void* arg, const char* name /*=nullptr*/,
                ThreadPriority priority /*=ThreadPriority::Normal*/)
    {
        int result;

        _DEBUG_ASSERT_(_thread == NULL);
        _arg = arg;

        // 'name' not used in Linux
        (void)name;
        // 'priority' not used in Linux
        (void)priority;

        if (_thread == NULL)
        {
            _thread = (pthread_t *)malloc(sizeof(pthread_t));
            memset(_thread, 0, sizeof(*_thread));
        
            result = pthread_create(_thread, NULL, Entry, (void *)this);

            _DEBUG_ASSERT_(result == 0);
        }
    }

    /// @see Thread1::SetPriority
    ///
    void LinuxThread1::SetPriority(HamJet::RTE::Threading::ThreadPriority priority)
    {
        // No priorities in Linux threads.
        (void)priority;
    }

    /// @see Thread1::WaitToFinish
    ///
    void LinuxThread1::WaitToFinish(uint32_t milliseconds /*=0*/)
    {
        // PENDING ??? WaitForSingleObject(_thread, milliseconds);
    }


}   // namespace Threading
}   // namespace RTE
}   // namespace HamJet
