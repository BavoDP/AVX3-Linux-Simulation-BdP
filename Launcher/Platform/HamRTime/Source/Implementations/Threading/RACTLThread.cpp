/// Implementation of Threads (separate execution contexts) for Rowley Associates Crossworks Tasking Library.
///

// Includes
#include <stdint.h>

#include "RACTLThread.h"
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
        Thread0* pRACTLThread = new RACTLThread0(toRun, pstack);
        _DEBUG_ASSERT_(pRACTLThread != nullptr);

        return pRACTLThread;
    }


    /// Constructor for a RACTLThread0, used in Create()
    ///
    RACTLThread0::RACTLThread0(HamJet::RTE::Patterns::IFunctor0<void>& toRun,
                HamJet::RTE::Diagnostics::ICheckableStack* pstack /*=nullptr*/) :
        Thread0(toRun, pstack)
    {
    }


    /// Entry point for all Thread0's. Calls 'Run()' on the specific thread.
    ///
    void RACTLThread0::Entry(void* arg)
    {
        RACTLThread0* pthread = reinterpret_cast<RACTLThread0*>(arg);
        pthread->Run();
    }


    /// @see Thread0::Run
    ///
    void RACTLThread0::Run()
    {
        _toRun();
    }

    /// @see Thread0::Start
    ///
    void RACTLThread0::Start(const char* name /*=nullptr*/,
                ThreadPriority priority /*=ThreadPriority::Normal*/)
    {
        // Store a pointer to the RACTLThread for use later.
        // Rowley CTL doesn't use the CTL_TASK_t.data member for anything - it appears to be
        // there for application use. But we should check this is still true whenever we
        // update the CTL...
        _task.data = (RACTLThread0*)this;

        // This will leave global interrupts ENABLED
        ctl_task_run(&_task, (unsigned char)priority, Entry, this, name,
                    _pstack->Size() / sizeof(uint32_t), (uint32_t*)_pstack->Bottom(), 0);
    }

    /// @see Thread0::SetPriority
    ///
    void RACTLThread0::SetPriority(HamJet::RTE::Threading::ThreadPriority priority)
    {
        ctl_task_set_priority(&_task, (unsigned char)priority);
    }

    /// @see Thread0::WaitToFinish
    ///
    void RACTLThread0::WaitToFinish(uint32_t milliseconds /*=0*/)
    {
        (void*)milliseconds;
        // Not implemented in RACTL.
        _DEBUG_ASSERT_(false);
    }


    /// Create a new Thread1.
    ///
    Thread1* Thread1::Create(HamJet::RTE::Patterns::IFunctor1<void, void*>& toRun,
                HamJet::RTE::Diagnostics::ICheckableStack* pstack /*=nullptr*/)
    {
        Thread1* pRACTLThread1 = new RACTLThread1(toRun, pstack);
        _DEBUG_ASSERT_(pRACTLThread1 != nullptr);

        return pRACTLThread1;
    }


    /// Constructor for a RACTLThread1, used in Create()
    ///
    RACTLThread1::RACTLThread1(HamJet::RTE::Patterns::IFunctor1<void, void*>& toRun,
                HamJet::RTE::Diagnostics::ICheckableStack* pstack /*=nullptr*/)
        : Thread1(toRun, pstack)
    { }


    /// Entry point for all Thread1's. Calls 'Run()' on the specific thread.
    ///
    void RACTLThread1::Entry(void* arg)
    {
        RACTLThread1* pthread = reinterpret_cast<RACTLThread1*>(arg);
        pthread->Run();
    }


    /// @see Thread1::Run
    ///
    void RACTLThread1::Run()
    {
        _toRun(_arg);
    }


    /// @see Thread1::Start
    ///
    void RACTLThread1::Start(void* arg, const char* name /*=nullptr*/,
                ThreadPriority priority /*=ThreadPriority::Normal*/)
    {
        // Store a pointer to the RACTLThread1 for use later.
        // Rowley CTL doesn't use the CTL_TASK_t.data member for anything - it appears to be
        // there for application use. But we should check this is still true whenever we
        // update the CTL...
        _task.data = this;
        _arg = arg;

        // This will leave global interrupts ENABLED
        ctl_task_run(&_task, (unsigned char)priority, Entry, this, name,
                    _pstack->Size() / sizeof(uint32_t), (uint32_t*)_pstack->Bottom(), 0);
    }

    /// @see Thread1::SetPriority
    ///
    void RACTLThread1::SetPriority(HamJet::RTE::Threading::ThreadPriority priority)
    {
        ctl_task_set_priority(&_task, (unsigned char)priority);
    }

    /// @see Thread1::WaitToFinish
    ///
    void RACTLThread1::WaitToFinish(uint32_t milliseconds /*=0*/)
    {
        // Not implemented in RACTL.
        _DEBUG_ASSERT_(false);
        (void*)milliseconds;
    }


}
}
}