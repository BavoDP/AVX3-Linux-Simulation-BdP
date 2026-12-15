///
/// Provides a Rowley Associates Crossworks Tasking Library (CTL) specific
/// implementation of the OS Abstraction Layer (OSAL)
///
/// @file   RACTLOSAL.cpp
/// @date   19/08/2015
///

// Includes
#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/StackChecker.h"

// See STM32F.xxuPDriver.h - "NVICPriorityGrouping".
// Due to the fact that we are disabling Nested Interrupts (i.e. NO Interrupt
// Pre-emption is allowed), we can disable this check and recover our full range
// of Interrupt Priority.
//
// NOTE that if we EVER DO enable Nested Interrupts (with the NVIC Priority
// Grouping in each of the STM32F.xxuPDriver implementations), then this check
// will have to be re-instated and all our Interrupt Priorities re-allocated.
//
// See the CrossWorks Tasking Library Package "Tasking Library User Guide"
// (available through CrossStudio Help) section on "Cortex-M Implementation
// Details" for more information.
//
#define CTL_TASKING_NO_ISR_PRIORITY_CHECK
#include <ctl_api.h>
#include <intrinsics.h>

// Defines

// Types

// External data
// Linker symbols for the C runtime stack and the C runtime process stack
extern const uint8_t __stack_start__;
extern const uint8_t __stack_end__;
extern const uint8_t __stack_process_start__;
extern const uint8_t __stack_process_end__;

// Local data
namespace
{
    bool OSALInitialised = false;
}

using namespace HamJet::RTE::Diagnostics;

namespace HamJet {
namespace RTE
{
    // Constant data

    // Global data

    // Macros

    // External Functions

    // Local Functions

    void OSAL::Init(void)
    {
        OSALInitialised = true;
    }

    bool OSAL::Initialised(void)
    {
        return OSALInitialised;
    }

    void OSAL::EnterISR()
    {
        ctl_enter_isr();
    }

    void OSAL::ExitISR()
    {
        ctl_exit_isr();
    }

    bool OSAL::DisableInterrupts()
    {
        return ctl_global_interrupts_set(0);
    }

    void OSAL::RestoreInterrupts(bool enable)
    {
        ctl_global_interrupts_set(enable);
    }

    uint16_t OSAL::IdleThreadStackFree()
    {
        return StackChecker::BytesFree( &__stack_start__, &__stack_end__ - &__stack_start__ );
    }

    uint16_t OSAL::ProcessStackFree()
    {
        return StackChecker::BytesFree( &__stack_process_start__, &__stack_process_end__ - &__stack_process_start__ );
    }

    void OSAL::AtomicDecrement(uint32_t* ptarget)
    {
        // This method uses the ARM load/store-register-exclusive instructions to ensure that no interrupt occurs
        // between the load and the store. If an interrupt does occur between the load and the store, the while loop
        // will retry. In the event that *ptarget has been written to in the interrupt, the decrement will occur on
        // the newly written value
        while ( __strex( __ldrex( ptarget ) - 1, ptarget ) )
        {
        }
    }
}
}


extern "C" void spin(void)
{
    volatile bool spin = true;
    while (spin)
    {
        // Spin until the watchdog triggers, or you can exit the
        // breakpoint by setting 'spin' to false or setting the
        // PC to the end of this function.
    }
}

extern "C" [[noreturn]] void abort(void)
{
    if ( Trace::ConfigurableFaultStatusRegister() != 0xFFFFFFFF )
    {
        // We've aborted from somewhere that's not a Trace::Assert. In this case we'll store the link register in the reference,
        // which will hopefully tell us how we got here.
        const uint32_t* lr;
        asm("mov %0, lr" : "=r" (lr));

        Trace::SetAssertionRecord( lr, 0, 0 );
    }
    // 32 is ResetProgramAbort in the ResetType enum
    __asm__("svc #32");

    __builtin_unreachable();
}


extern "C" void ctl_handle_error(CTL_ERROR_CODE_t e)
{
    (void)e;
    spin();
}


extern "C" void __assert(const char *__expression, const char *__filename, int __line)
{
    // No need to print anything - Trace::Assert() should already have done that for us
    (void)__expression;
    (void)__filename;
    (void)__line;
#ifdef DEBUG
    // Only spin on Assert if this is a Debug build - Testing and Release builds
    // just walk on by...
    spin();
#endif
}


extern "C" void __cxa_pure_virtual(void)
{
#ifdef DEBUG
    HamJet::RTE::Diagnostics::Trace::Print("cxa_pure_virtual()!\n");
#endif
    spin();
}

//void* __dso_handle = (void*)&__dso_handle;

extern "C" int __cxa_guard_acquire (char *g)
{
    return !*g;
}

extern "C" void __cxa_guard_release (char *g)
{
    *g = 1;
}

