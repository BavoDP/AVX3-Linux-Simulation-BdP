/// Tracks access to a function and ensures that the thread is only
/// called by one thread at a time.  Asserts on failure.
///
/// @file   ConcurrentTrap.h
/// @date   15/10/2008
///

#ifndef __CONCURRENTTRAP_H__
#define __CONCURRENTTRAP_H__

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Monitor
{
    /// Tracks access to a function and ensures that the thread is only
    /// called by one thread at a time.  Asserts on failure.
    ///
    class ConcurrentTrap
    {
    public:
        ConcurrentTrap(uint8_t & flag);
        ~ConcurrentTrap();

    private:
        uint8_t & _flag;
    };
}
}
}
// Global data

// Macros

// Functions

#endif // __CONCURRENTTRAP_H__
