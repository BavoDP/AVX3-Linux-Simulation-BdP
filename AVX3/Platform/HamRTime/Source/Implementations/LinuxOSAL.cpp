///
/// Provides a Linux-specific implementation of the OS Abstraction Layer (OSAL)
///
/// @file   LinuxOSAL.cpp
/// @date   14/04/2015
///

// Includes
#include <cstdlib>
#include <cstdio>
#include <pthread.h>
#include <csignal>

#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Trace.h"

// Defines

// Types

// External data

// Local data
namespace
{
    bool OSALInitialised = false;
}

namespace HamJet {
namespace RTE
{
    // Constant data

    // Global data

    // Macros

    // External Functions

    // Local Functions


static const char *signame(int num)
{
    switch (num)
    {
        case SIGSEGV : return "SIGSEGV";
        case SIGBUS : return "SIGBUS";
        case SIGABRT: return "SIGABRT";
        default: return "???";
    }
}

static void clear_signals()
{
    signal(SIGSEGV, SIG_DFL);
    signal(SIGBUS,  SIG_DFL);
    signal(SIGABRT, SIG_DFL);
}

static void crash_signal_handler(int sig)
{
    HamJet::RTE::Diagnostics::Trace::WriteLine("%s", "LinuxOSAL.cpp - crash_signal_handler");
    clear_signals();
    HamJet::RTE::Diagnostics::Trace::WriteLine("Signal %s",signame(sig));
    _TRACE_ASSERT_(false);
}

static void backtrace_init()
{
    signal(SIGSEGV, crash_signal_handler);
    signal(SIGBUS,  crash_signal_handler);
    signal(SIGABRT, crash_signal_handler);
}

    void OSAL::EnterISR()
    {
        return;
    }

    void OSAL::ExitISR()
    {
        return;
    }

    bool OSAL::DisableInterrupts()
    {
        return false;
    }

    void OSAL::RestoreInterrupts(bool enable)
    {
        (void)enable;
    }

    void OSAL::Init()
    {
        backtrace_init();

        OSALInitialised = true;
        return;
    }

    bool OSAL::Initialised()
    {
        return OSALInitialised;
    }

    uint16_t OSAL::IdleThreadStackFree()
    {
        // Not implemented on Linux
        return 0;
    }

    uint16_t OSAL::ProcessStackFree()
    {
        // Not implemented on Linux
        return 0;
    }

    void OSAL::AtomicDecrement( uint32_t* ptarget )
    {
        // Not implemented on Linux
        ( *ptarget )--;
    }
}
}
