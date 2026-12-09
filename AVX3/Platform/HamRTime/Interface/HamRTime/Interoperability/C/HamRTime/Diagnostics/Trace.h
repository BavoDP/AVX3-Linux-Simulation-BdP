/// Provide access to Trace functionality from C code
/// This file is intended to be included from C files needing access to Trace,
/// but may also end up included in C++ files
///
#pragma once

#include <assert.h>
#include <stdarg.h>
#include <stdint.h>

#include "HamRTime/Compatibility.h"

// Defines
#ifdef __cplusplus
extern "C" {
#endif

void HamJet_RTE_Diagnostics_Trace_WriteLine( const char* format, ... );

#if defined TOOLCHAIN_IS_RCWARM
/// We use PC register (i.e. executable address) for Assertion References.
/// Calling it a uint32_t* means we can look at the address pointed to decide
/// whether it points to a char (in which case print a string) or to print the
/// address directly.
void HamJet_RTE_Diagnostics_Trace_Assert( int condition,
                   const uint32_t* ref,
                   uint32_t line,
                   const char* message );
#endif


#if defined TOOLCHAIN_MSVS_v120 || defined TOOLCHAIN_MSVS_v141 || defined TOOLCHAIN_LINUX_GCC
/// Win32 & Linux use __FILE__ (i.e. a string) for Assertion references
void HamJet_RTE_Diagnostics_Trace_Assert( int condition,
                   const char* ref,
                   uint32_t line,
                   const char* message );
#endif

#ifdef __cplusplus
}
#endif

// Macros
#if defined TOOLCHAIN_IS_RCWARM
    // RCWARM Build
    #define _TRACE_ASSERT_C_(expr)              \
    {                                         \
        _TRACE_ASSERT_INFO_C_(expr, nullptr)    \
    }

    #define _TRACE_ASSERT_INFO_C_(expr, msg)    \
    {                                         \
        register const uint32_t* pc;          \
        __asm__("mov %0, pc" : "=r" (pc));        \
        HamJet_RTE_Diagnostics_Trace_Assert(expr, pc, __LINE__, msg); \
    }
#endif // TOOLCHAIN_RCWARM_X_X

#if defined TOOLCHAIN_MSVS_v120 || defined TOOLCHAIN_MSVS_v141
    #define _TRACE_ASSERT_C_(expr)   _TRACE_ASSERT_INFO_C_(expr, nullptr)
    #define _TRACE_ASSERT_INFO_C_(expr, msg)   HamJet_RTE_Diagnostics_Trace_Assert(expr, __FILE__, __LINE__, msg)
#endif // TOOLCHAIN_MSVS_v120 || TOOLCHAIN_MSVS_v141

#if defined TOOLCHAIN_LINUX_GCC
    // Linux Build
    #define _TRACE_ASSERT_C_(expr)   _TRACE_ASSERT_INFO_C_(expr, nullptr)
    #define _TRACE_ASSERT_INFO_C_(expr,msg)   HamJet_RTE_Diagnostics_Trace_Assert(expr, __FILE__, __LINE__, msg)
#endif // TOOLCHAIN_LINUX_GCC