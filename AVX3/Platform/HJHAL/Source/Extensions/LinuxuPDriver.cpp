/// A uPDriver for Linux
///
/// @file   LinuxuPDriver.cpp
/// @date   10/10/2016
///

// Includes
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <string.h>

#include "HJHAL/Extensions/LinuxuPDriver.h"

#include "HamRTime/Diagnostics/Debugger.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

using HamJet::Drivers::LinuxuPDriver;
using HamJet::Drivers::uPDriver;
using HamJet::RTE::Diagnostics::Debug;
using HamJet::RTE::Diagnostics::Debugger;
using HamJet::RTE::Diagnostics::Trace;

using namespace HamJet::Types;


// Defines

// Types

// External data

// Local data

// Constant data
static const int32_t NormalResetReturnCode = 0;
static const int32_t AbnormalResetReturnCode = 1;
static const int32_t ResetToServiceModeReturnCode = 111;

static const uint32_t WatchPeriodSeconds = 5;

/// 'Unlock' key that must be in a 'Command Reset Processor' Boot Message for the Reset-To-Boot
/// to be actioned.
/// The SDUDisplay needs a different unlock key than the rest of the system as it has to be able
/// to stay alive during rig reprogramming (and isn't reprogrammed through resetting to
/// Boot-loader like the rest of the system).
/// Why we have this at all is a last-ditch effort to avoid bricking an SDU: If the SDUDisplay
/// doesn't allow Wi-Fi enable through bad GUI state this can be used to recover, or if killed
/// enough timeswill let the Monitor put the SDU into service mode/
/// Key is 5 ASCII readable bytes.
/// "SUDO K(ill)"
const char* uPDriver::ResetUnlockKey = "SUDOK";


// Global data
HJTypes::ResetType uPDriver::LastReset = HJTypes::ResetType::Unknown;


// Macros

// External Functions

// Local Functions

void LinuxuPDriver::WatchdogNotFed(int32_t signal)
{
    (void)signal;
    // We haven't been fed! Bark!
    uPDriver* pdriver = GetInstance();
    if (pdriver == nullptr)
    {
        // No uPDriver to reset with... CRASH!
        _TRACE_ASSERT_(false);
    }
    else
    {
        // Only reset if there's no debugger attached
        if ( !Debugger::IsAttached() )
        {
            pdriver->Reset( HJTypes::ResetType::Watchdog );
        }
    }
}

// Class Implementation

LinuxuPDriver::LinuxuPDriver()
{
    // PENDING: Determine a GUID using my_guid.sh?
    // This will be the same as what the HJIdentity service reads so does this matter?

    // LinuxuPDriver initialisation:
    // Start an alarm. If we don't feed the watchdog before the alarm goes off, we'll reset.
    signal(SIGALRM, WatchdogNotFed);
    alarm(WatchPeriodSeconds);

    ReadResetType();

    Trace::ClearAssertionRecord();
}

void LinuxuPDriver::Reset( HJTypes::ResetType type )
{
    Trace::WriteLine( "Reset with ResetType: %s", HJTypes::ToString( type ) );
    if ( type == HJTypes::ResetType::Normal )
    {
        // This is a 'normal' reset. Will not increment the monitor's crash counter.
        fflush(nullptr);
        _exit( NormalResetReturnCode );
    }
    else if ( type == HJTypes::ResetType::ToBoot )
    {
        // This reset is deliberate to push us into service mode
        fflush(nullptr);
        _exit( ResetToServiceModeReturnCode );
    }
    else
    {
        // This is an abnormal reset. Will push us one step closer to service mode.
        fflush(nullptr);
        _exit( AbnormalResetReturnCode );
    }
}

void LinuxuPDriver::FeedWatchdog()
{
    // Feed our internal watchdog by resetting the alarm before it goes off
    alarm(WatchPeriodSeconds);
}

void LinuxuPDriver::Delay( uint16_t usec )
{
    (void)usec;
    // PENDING: Implement when required
    _DEBUG_ASSERT_( false );

    // Return immediately
}

uint16_t LinuxuPDriver::GetTickCount()
{
    /// Emulate a 16-bit timer
    return static_cast<uint16_t>( GetFullTickCount() );
}

uint32_t LinuxuPDriver::GetFullTickCount()
{
    /// Emulate a 32-bit timer
    struct timespec ticks;
    uint32_t ticksInMicroseconds;

    if (clock_gettime(CLOCK_MONOTONIC, &ticks) == 0)
    {
        ticksInMicroseconds = static_cast<uint32_t>(ticks.tv_nsec / 1000);
    }
    else
    {
        _DEBUG_ASSERT_(false);
        ticksInMicroseconds = 0;
    }

    return ticksInMicroseconds;
}

/// Return the raw tick count in microseconds as a double.
double LinuxuPDriver::GetTickCountDouble()
{
    struct timespec ticks;
    double ticksInMicroseconds;

    if (clock_gettime(CLOCK_MONOTONIC, &ticks) == 0)
    {
        ticksInMicroseconds = ticks.tv_nsec / 1000.0;
    }
    else
    {
        _DEBUG_ASSERT_(false);
        ticksInMicroseconds = 0;
    }

    return ticksInMicroseconds;
}

void LinuxuPDriver::ReadResetType()
{
    // The reset reason is read by u-boot in the get_reset_cause() function in arch/arm/imx-common/cpu.c
    // This is used to set the hj_reset_type=<value> argument on the kernel command line. Arguments that aren't
    // recognised by the kernel become part of the init processes environment, which is inherited by us.

    const char* resetType = getenv( "hj_reset_type" );
    if ( resetType != nullptr )
    {
        // PENDING: We wouldn't need this log message if the unmatched logs didn't truncate the line length in the kernel args.
        Trace::WriteLine( "Found ResetType: %s", resetType );

        if ( strcmp( resetType, "POR" ) == 0 )
        {
            LastReset = HJTypes::ResetType::Normal;
        }
        else if ( strcmp( resetType, "WDOG" ) == 0 )
        {
            LastReset = HJTypes::ResetType::Watchdog;
        }
        else if ( strcmp( resetType, "IPP USER" ) == 0 )
        {
            LastReset = HJTypes::ResetType::ResetPin;
        }
        else if ( strcmp( resetType, "TEMPSENSE" ) == 0 )
        {
            LastReset = HJTypes::ResetType::OverTemperature;
        }
        else
        {
            // Leave it at the default - ::Unknown
        }
    }
    // else - leave it at the default value - ::Unknown
}
