///
/// Provides an empty implementation of the Mutex class
/// Warning - locking is not supported by this implementation
///
/// @file   Mutex.mock.cpp
/// @date   8/8/2018
///

// Includes
#include "HamRTime/Threading/Mutex.h"

// Defines

// Types

// External data

// Local data
namespace
{
    HamJet::RTE::Threading::Mutex GlobalMutex;
}

namespace HamJet {
namespace RTE {
namespace Threading
{

    // Constant data

    // Global data

    // Macros

    // External Functions

    // Local Functions

    void Mutex::Lock()
    {
    }

    void Mutex::Unlock()
    {
    }

    Mutex& Mutex::Global()
    {
        return GlobalMutex;
    }

} // namespace Threading
} // namespace RTE
} // namespace HamJet
