/// Win32 implementation of an IdleThread
///
/// @file   Win32IdleThread.cpp
/// @date   27/11/2015
///

// Includes
#include "Win32IdleThread.h"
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
    /// Create a new IdleThread. 
    ///
    IdleThread* IdleThread::Create(HamJet::RTE::Patterns::IFunctor0<void>& toRun)
    {
        IdleThread* pWin32Thread = new Win32IdleThread(toRun);
        _DEBUG_ASSERT_(pWin32Thread != nullptr);
        
        return pWin32Thread;
    } // Create


    /// Constructor for a Win32IdleThread, used in Create().
    ///
    Win32IdleThread::Win32IdleThread(HamJet::RTE::Patterns::IFunctor0<void>& toRun)
        : IdleThread(toRun)
    {
    } // Win32IdleThread


    /// @see IdleThread::Run
    ///
    void Win32IdleThread::Run()
    {
        // Idle threads dont start in a new thread, they consume the current one
        // (hence why they are called Idle threads).
        _toRun();
    } // Run


    /// @see IdleThread::SetPriority
    ///
    void Win32IdleThread::SetPriority(HamJet::RTE::Threading::ThreadPriority priority)
    {
        // No priorities in Win32 threads.
        (void*)priority;
    } // SetPriority

} // namespace Threading
} // namespace RTE
} // namespace HamJet
