/// Compatibility
///
/// Be sure to remember to include a copy of this file in any file that uses the TOOLCHAIN_ defines.
///
/// Contains defines, typedefs and macros for three reasons:
/// 1. To maintain backwards compatibility with code that uses stuff in Junk.h
/// 2. Ensure that exactly one of the toolchains supported by the library this has been included in has been specified
/// 3. To define the canonical name of functions and translating where required to the functions preferred
///    by the compiler
/// 4. To define platform specific macros
///
/// No new code should include this file for reason 1.
/// As old code is improved the parts present for reason 1 should be removed.
/// The sections are broken up into the order above and labeled by the reason they are here.
///

#pragma once

// Includes
/// ----- Code for reason 1:

// include junk.h to maintain compatibility until we remove it
#include "HamRTime/Junk.h"

/// ---- END Code for reason 1.


/// New code should only use code in the sections below:
/// *************************************************************************

// Defines
/// ----- Code for reason 2:

/// Ensure that exactly one of the toolchains supported by the library this is in has been specified
/// by the project that builds it.
///
/// If you're reading this because of a static assert here we've been expecting you...
///
/// If you just included this file in a new project, or this is the first time it has been included,
/// add the toolchain you're using to the projects preprocessor defines list:
/// CrossWorks: TOOLCHAIN_RCWARM_$(StudioMajorVersion)_$(StudioMinorVersion)
/// VisualStudio: _MSVC_LANG
///
/// If you just updated your version of CrossWorks or VisualStudio, or you're using a new toolchain,
/// add the new version to the list below and audit the usage of the defines for the earlier versions
/// to check whether the same conditional compilation is required with the new toolchain.
///
#define HAVE_TOOLCHAIN 0
// Check known toolchain
#if defined TOOLCHAIN_RCWARM_3_4
static_assert(HAVE_TOOLCHAIN == 0, "Must specify exactly one toolchain, not multiple");
#undef HAVE_TOOLCHAIN
#define HAVE_TOOLCHAIN 1
#define TOOLCHAIN_IS_RCWARM 1
#endif
#if defined TOOLCHAIN_RCWARM_4_0
static_assert(HAVE_TOOLCHAIN == 0, "Must specify exactly one toolchain, not multiple");
#undef HAVE_TOOLCHAIN
#define HAVE_TOOLCHAIN 1
#define TOOLCHAIN_IS_RCWARM 1
#endif
#if defined TOOLCHAIN_RCWARM_4_7
static_assert(HAVE_TOOLCHAIN == 0, "Must specify exactly one toolchain, not multiple");
#undef HAVE_TOOLCHAIN
#define HAVE_TOOLCHAIN 1
#define TOOLCHAIN_IS_RCWARM 1
#endif
#if defined TOOLCHAIN_RCWARM_4_8
static_assert(HAVE_TOOLCHAIN == 0, "Must specify exactly one toolchain, not multiple");
#undef HAVE_TOOLCHAIN
#define HAVE_TOOLCHAIN 1
#define TOOLCHAIN_IS_RCWARM 1
#endif
#if defined TOOLCHAIN_RCWARM_5_3
static_assert(HAVE_TOOLCHAIN == 0, "Must specify exactly one toolchain, not multiple");
#undef HAVE_TOOLCHAIN
#define HAVE_TOOLCHAIN 1
#define TOOLCHAIN_IS_RCWARM 1
#endif
#if defined TOOLCHAIN_LINUX_GCC
static_assert(HAVE_TOOLCHAIN == 0, "Must specify exactly one toolchain, not multiple");
#undef HAVE_TOOLCHAIN
#define HAVE_TOOLCHAIN 1
#endif
#if defined TOOLCHAIN_MSVS_v120
static_assert(HAVE_TOOLCHAIN == 0, "Must specify exactly one toolchain, not multiple");
#undef HAVE_TOOLCHAIN
#define HAVE_TOOLCHAIN 1
#define TOOLCHAIN_IS_MSVS 1
#endif
#if defined TOOLCHAIN_MSVS_v141
static_assert(HAVE_TOOLCHAIN == 0, "Must specify exactly one toolchain, not multiple");
#undef HAVE_TOOLCHAIN
#define HAVE_TOOLCHAIN 1
#define TOOLCHAIN_IS_MSVS 1
#endif
#if defined TOOLCHAIN_MSVS_v142
static_assert(HAVE_TOOLCHAIN == 0, "Must specify exactly one toolchain, not multiple");
#undef HAVE_TOOLCHAIN
#define HAVE_TOOLCHAIN 1
#define TOOLCHAIN_IS_MSVS 1
#endif
#if defined TOOLCHAIN_MSVS_v143
static_assert(HAVE_TOOLCHAIN == 0, "Must specify exactly one toolchain, not multiple");
#undef HAVE_TOOLCHAIN
#define HAVE_TOOLCHAIN 1
#define TOOLCHAIN_IS_MSVS 1
#endif
static_assert(HAVE_TOOLCHAIN != 0, "Must specify exactly one toolchain, not zero");

#ifdef _LIBCPP_VERSION
static_assert( _LIBCPP_VERSION >= 16000, "HamRTime requires libcxx version 16.0 or higher for full cpp20 support." );
#endif

/// ----- End Code for reason 2.


/// ----- Code for reason 3:

#if defined TOOLCHAIN_IS_RCWARM || defined TOOLCHAIN_LINUX_GCC
//we can just use the POSIX versions
#else //VisualStudio Build: use CRT provided safe versions
#define strcasecmp _stricmp
#define strncasecmp _strnicmp
#endif

/// ----- End code for reason 3


// Macros
/// Code for reason 4:

#if defined TOOLCHAIN_IS_RCWARM
//========== Rowley CrossWorks 3.4 Tool-chain Support ==========//
#define DECLARE_SECTION(sect, ...)      //---Not necessary - sections are declared in Placement XML---//
#define LOCATE_IN_SECTION(var, sect)    var __attribute__((section(#sect)))
// Change this when you need it
#define WEAK_LINK

/// Creates an alias - use this to match generic ISR names to the weak symbols
/// in 'STM32_Startup.s'
#define CREATE_ALIAS(fake, real)        void fake() __attribute__ ((alias (#real)));
#define CREATE_WEAK_ALIAS(fake, real)   void fake() __attribute__ ((weak, alias (#real)));

/// HLDM #988: Usage must be approved in HLDM. Can save code size, but is second-guessing the compiler.
/// Usage may need periodic re-evaluation, especially on compiler upgrade or configuration change.
/// Only applies to the RCWARM target.
#define RCWARM_NOINLINE [[gnu::noinline]]


#elif defined TOOLCHAIN_LINUX_GCC
//========== Linux GCC Tool-chain Support ==========//
#define DECLARE_SECTION(sect, ...)      // Not necessary - declared in Placement XML
#define LOCATE_IN_SECTION(var, sect)    var __attribute__((section(#sect)))
#define WEAK_LINK __attribute__((weak))
// strtok_s for LinuxGCC. Have to touch the third parameter to avoid unused variable warnings
#define strtok_s(strTok, strDelim, dummyContext) strtok(strTok, strDelim); (*dummyContext)=nullptr

/// HLDM #988: Usage must be approved in HLDM. Can save code size, but is second-guessing the compiler.
/// Usage may need periodic re-evaluation, especially on compiler upgrade or configuration change.
/// Only applies to the RCWARM target.
#define RCWARM_NOINLINE
// Left empty as the Linux target does not have an urgent need for us to direct code size optimisations.
// In any case, the correct decision for each usage will likely be different on different targets.
// If a Linux GCC version were to be implemented, it would be the same `[[gnu::noinline]]` as the RCWARM target.


#elif defined TOOLCHAIN_IS_MSVS
//========== Microsoft Visual Studio 2013 Tool-chain Support ==========//
#define DECLARE_SECTION(sect, ...)      __pragma(section(#sect, __VA_ARGS__))
#define LOCATE_IN_SECTION(var, sect)    __declspec(allocate(#sect)) var
// MSVCCL weakly links automatically based on .lib hierarchy
#define WEAK_LINK


/// HLDM #988: Usage must be approved in HLDM. Can save code size, but is second-guessing the compiler.
/// Usage may need periodic re-evaluation, especially on compiler upgrade or configuration change.
/// Only applies to the RCWARM target.
#define RCWARM_NOINLINE
// Left empty as the Linux target does not have an urgent need for us to direct code size optimisations.
// In any case, the correct decision for each usage will likely be different on different targets.
// If an MSVC version were to be implemented, it can be implemented as `__declspec(noinline)` or `[[msvc::noinline]]`.


#else
//#error "Unknown TOOLCHAIN - could not define Section Placement macros!"

#endif


// Types

/// ARM Rowley CTL 'unused' Types
#if defined TOOLCHAIN_IS_RCWARM
// This include is here because it is needed for the typedefs, but we don't
// want classes including Compatibility.h to rely on it to include <sdtint.h?>
// so only include it on the platforms we have to
#include <stdint.h>
typedef uint8_t  unused_uint8_t  __attribute__( (unused) );
typedef uint16_t unused_uint16_t __attribute__( (unused) );
typedef uint32_t unused_uint32_t __attribute__( (unused) );
#endif // TOOLCHAIN_IS_RCWARM

/// ----- End code for reason 4.


// Global data

// Functions
