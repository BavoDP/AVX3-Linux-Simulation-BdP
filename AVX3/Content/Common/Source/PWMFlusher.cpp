/// Static class to periodically flush all PWMs.
///
/// This ensures that the PWMs are flushed at just the right rate to be responsive to changes,
/// but not flushed unnecessarily rapidly.
/// Flush can be enabled & disabled by a 'gating' function if (for example) a Mux is used.
///
/// @file   PWMFlusher.cpp
/// @date   30/05/16
///

// Includes
#include "PWMFlusher.h"
#include "MuxManager.h"


// Defines

// Types

// External data

// Local data
bool (* AVX3::PWMFlusher::_pflushIsEnabled )() = nullptr;
bool AVX3::PWMFlusher::_flushRequested = false;


// Functions

void AVX3::PWMFlusher::RequestFlush(bool urgent)
{
    _flushRequested = true;
    if ( urgent )
    {
        Flush();
    }
}

void AVX3::PWMFlusher::Flush()
{
    if ( _flushRequested )
    {
        if ( _pflushIsEnabled == nullptr || _pflushIsEnabled() )
        {
            HamJet::Drivers::HAL::FlushAllPWMs();
        }
        _flushRequested = false;
    }
}
