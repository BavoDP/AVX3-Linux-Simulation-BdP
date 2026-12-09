/// RACTL implementation of an IdleThread
///
/// @file   RACTLIdleThread.cpp
/// @date   27/11/2015
///

// Includes
#include "RACTLIdleThread.h"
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
        IdleThread* pRACTLThread = new RACTLIdleThread(toRun);
        _DEBUG_ASSERT_(pRACTLThread != nullptr);

        return pRACTLThread;
    } // Create


    /// Constructor for a RACTLIdleThread, used in Create()
    ///
    RACTLIdleThread::RACTLIdleThread(HamJet::RTE::Patterns::IFunctor0<void>& toRun)
        : IdleThread(toRun)
    {
        ctl_task_init(&_task, (unsigned char)HamJet::RTE::Threading::ThreadPriority::Exclusive, "Idle");
    } // RACTLIdleThread


    /// @see IdleThread::Run
    ///
    void RACTLIdleThread::Run()
    {
        _toRun();
    } // Run


    /// @see IdleThread::SetPriority
    ///
    void RACTLIdleThread::SetPriority(HamJet::RTE::Threading::ThreadPriority priority)
    {
        ctl_task_set_priority(&_task, (unsigned char)priority);
    } // SetPriority

} // namespace Threading
} // namespace RTE
} // namespace HamJet