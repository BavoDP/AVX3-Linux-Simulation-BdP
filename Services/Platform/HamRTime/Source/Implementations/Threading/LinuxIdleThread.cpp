/// Linux implementation of an IdleThread
///
/// @file   LinuxIdleThread.cpp
/// @date   27/11/2015
///

// Includes
#include "LinuxIdleThread.h"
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
        IdleThread* pLinuxThread = new LinuxIdleThread(toRun);
        _DEBUG_ASSERT_(pLinuxThread != nullptr);
        
        return pLinuxThread;
    } // Create


    /// Constructor for a LinuxIdleThread, used in Create().
    ///
    LinuxIdleThread::LinuxIdleThread(HamJet::RTE::Patterns::IFunctor0<void>& toRun)
        : IdleThread(toRun)
    {
    } // LinuxIdleThread


    /// @see IdleThread::Run
    ///
    void LinuxIdleThread::Run()
    {
        // Idle threads dont start in a new thread, they consume the current one
        // (hence why they are called Idle threads).
        _toRun();
    } // Run


    /// @see IdleThread::SetPriority
    ///
    void LinuxIdleThread::SetPriority(HamJet::RTE::Threading::ThreadPriority priority)
    {
        // No priorities in Linux threads.
        (void)priority;
    } // SetPriority

} // namespace Threading
} // namespace RTE
} // namespace HamJet
