/// Implementation of Threads (separate execution contexts) for Win32 platform.
///
/// @file   Win32Thread.cpp
/// @date   17/07/2007
///

// Includes
#include <assert.h>

#include "Win32Thread.h"
#include "HamRTime/Diagnostics/Debug.h"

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
        // 'pstack' not used in Win32
        (void*)pstack;

        Thread0* pWin32Thread0 = new Win32Thread0(toRun);
        _DEBUG_ASSERT_(pWin32Thread0 != nullptr);

        return pWin32Thread0;
    } // Create


    /// Constructor for a Win32Thread0, used in Create()
    ///
    Win32Thread0::Win32Thread0(HamJet::RTE::Patterns::IFunctor0<void>& toRun)
        : Thread0(toRun), 
        _thread(INVALID_HANDLE_VALUE)
    { 
    } // Win32Thread0


    /// Entry point for all Thread0's. Calls 'Run()' on the specific thread.
    ///
    DWORD WINAPI Win32Thread0::Entry(LPVOID arg)
    {
        Win32Thread0* pthread = reinterpret_cast<Win32Thread0*>(arg);
        pthread->Run();

        return 0;
    } // Entry


    /// @see Thread0::Run
    ///
    void Win32Thread0::Run()
    {
        _toRun();
    } // Run


    /// @see Thread0::Start
    ///
    void Win32Thread0::Start(const char* name /*=nullptr*/,
                ThreadPriority priority /*=ThreadPriority::Normal*/)
    {
        assert(_thread == INVALID_HANDLE_VALUE);

        // 'name' not used in Win32
        (void*)name;
        // 'priority' not used in Win32
        (void*)priority;

        if (_thread == INVALID_HANDLE_VALUE)
        {
            DWORD threadId;

            _thread = CreateThread(NULL, 0, Entry, (Win32Thread0*)this, 0, &threadId);

            assert(_thread != INVALID_HANDLE_VALUE);
        }
    } // Start

    /// @see Thread0::SetPriority
    ///
    void Win32Thread0::SetPriority(HamJet::RTE::Threading::ThreadPriority priority)
    {
        // No priorities in Win32 threads.
        (void*)priority;
    } // SetPriority

    /// @see Thread0::WaitToFinish
    ///
    void Win32Thread0::WaitToFinish(uint32_t milliseconds /*=0*/)
    {
        WaitForSingleObject(_thread, milliseconds);
    }; // WaitToFinish


    /// Create a new Thread1.
    ///
    Thread1* Thread1::Create(HamJet::RTE::Patterns::IFunctor1<void, void*>& toRun,
                HamJet::RTE::Diagnostics::ICheckableStack* pstack /*=nullptr*/)
    {
        // 'pstack' not used in Win32
        (void*)pstack;

        Thread1* pWin32Thread1 = new Win32Thread1(toRun);
        _DEBUG_ASSERT_(pWin32Thread1 != nullptr);

        return pWin32Thread1;
    }


    /// Constructor for a Win32Thread1, used in Create()
    ///
    Win32Thread1::Win32Thread1(HamJet::RTE::Patterns::IFunctor1<void, void*>& toRun)
        : Thread1(toRun),
        _thread(INVALID_HANDLE_VALUE)
    { }


    /// Entry point for all Thread1's. Calls 'Run()' on the specific thread.
    ///
    DWORD WINAPI Win32Thread1::Entry(LPVOID arg)
    {
        Win32Thread1* pthread = reinterpret_cast<Win32Thread1*>(arg);
        pthread->Run();
        return 0;
    }


    /// @see Thread1::Run
    ///
    void Win32Thread1::Run()
    {
        _toRun(_arg);
    }


    /// @see Thread1::Start
    ///
    void Win32Thread1::Start(void* arg, const char* name /*=nullptr*/,
                ThreadPriority priority /*=ThreadPriority::Normal*/)
    {
        assert(_thread == INVALID_HANDLE_VALUE);
        _arg = arg;

        // 'name' not used in Win32
        (void*)name;
        // 'priority' not used in Win32
        (void*)priority;

        if (_thread == INVALID_HANDLE_VALUE)
        {
            DWORD threadId;

            _thread = CreateThread(NULL, 0, Entry, this, 0, &threadId);

            assert(_thread != INVALID_HANDLE_VALUE);
        }
    }

    /// @see Thread1::SetPriority
    ///
    void Win32Thread1::SetPriority(HamJet::RTE::Threading::ThreadPriority priority)
    {
        // No priorities in Win32 threads.
        (void*)priority;
    }

    /// @see Thread1::WaitToFinish
    ///
    void Win32Thread1::WaitToFinish(uint32_t milliseconds /*=0*/)
    {
        WaitForSingleObject(_thread, milliseconds);
    }


}   // namespace Threading
}   // namespace RTE
}   // namespace HamJet
