///
/// Provides a stubbed implementation of the OS Abstraction Layer (OSAL)
///
/// @file   StubOSAL.cpp
/// @date   14/04/2015
///

// Includes
#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

namespace HamJet {
namespace RTE
{
    // Local data

    // Constant data

    // Global data

    // Macros

    // External Functions

    // Local Functions

    void OSAL::EnterISR()
    {
        return;
    }
    
    void OSAL::ExitISR()
    {
        return;
    }

    bool OSAL::Lock()
    {
        return true;
    }

    void OSAL::Unlock( bool unlock )
    {
        (void)unlock;
    }

} // namespace RTE
} // namespace HamJet
