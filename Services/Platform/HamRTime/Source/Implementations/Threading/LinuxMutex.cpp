///
/// Provides a Linux-specific implementation of the Mutex class
///
/// @file   LinuxMutex.cpp
/// @date   8/8/2018
///

// Includes
#include <cstdlib>
#include <cstdio>
#include <pthread.h>
#include <csignal>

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
    // Local data

    // Constant data

    // Global data

    // Macros

    // External Functions

    // Local Functions

    void Mutex::Lock()
    {
        if ( _handle == nullptr )
        {
            _handle = new pthread_mutex_t;
            pthread_mutexattr_t   mta;

            pthread_mutexattr_init( &mta);
            pthread_mutexattr_settype( &mta, PTHREAD_MUTEX_RECURSIVE_NP );
            pthread_mutex_init( (pthread_mutex_t*)_handle, &mta );
        }
        pthread_mutex_lock( (pthread_mutex_t*)_handle );
    }

    void Mutex::Unlock()
    {
        pthread_mutex_unlock( (pthread_mutex_t*)_handle );
    }

    Mutex& Mutex::Global()
    {
        return GlobalMutex;
    }

} // namespace Threading
} // namespace RTE
} // namespace HamJet
