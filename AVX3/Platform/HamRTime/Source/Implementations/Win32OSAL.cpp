///
/// Provides a Windows-specific implementation of the OS Abstraction Layer (OSAL)
///
/// @file   Win32OSAL.cpp
/// @date   14/04/2015
///

// Includes
#include "HamRTime/OSAL.h"
#include <windows.h>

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

    void OSAL::Init()
    {
        OSALInitialised = true;
    }

    bool OSAL::Initialised()
    {
        return OSALInitialised;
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
    }

    uint16_t OSAL::IdleThreadStackFree()
    {
        // Not implemented on Win32
        return 0;
    }

    uint16_t OSAL::ProcessStackFree()
    {
        // Not implemented on Win32
        return 0;
    }

    void OSAL::AtomicDecrement( uint32_t* ptarget )
    {
        InterlockedDecrement( ptarget );
    }
}
}
