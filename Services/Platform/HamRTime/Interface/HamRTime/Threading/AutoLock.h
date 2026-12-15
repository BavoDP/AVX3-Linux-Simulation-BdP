/// A global lock that gets automatically released.
///
/// @file   AutoLock.h
/// @author MLH
/// @date   15/10/2008
///

#ifndef __AUTOLOCK_H__
#define __AUTOLOCK_H__

// Includes
#include "HamRTime/Threading/Mutex.h"

// Defines

namespace HamJet {
namespace RTE {
namespace Threading
{
    // Types

    /// An auto-lock that gets automatically released, when it goes out-of-scope
    ///
    /// Uses the RAII (Resource Acquisition Is Initialisation) idiom,
    /// where the destructor frees the lock automagically. BEH thinks
    /// RAII is an unhelpful name -- this should really be called
    /// AC/DC (Allocate in Constructor, Destructor does Cleanup :-).
    ///
    class AutoLock
    {
    public:
        /// Takes a lock on the Global Mutex
        AutoLock() :
            _mutex(Mutex::Global())
        {
            _mutex.Lock();
        }

        /// Takes a lock on the passed in (local Mutex)
        AutoLock(Mutex&  mutex) :
            _mutex(mutex)
        {
            _mutex.Lock();
        }

        ~AutoLock()
        {
            _mutex.Unlock();
        }

    private:
        Mutex&  _mutex;
    };

    // Global data

    // Macros

    // Functions

} // namespace Threading
} // namespace RTE
} // namespace HamJet

#endif // __AUTOLOCK_H__
