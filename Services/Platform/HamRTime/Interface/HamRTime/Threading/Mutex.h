/// Cross platform Mutex, for use with AutoLock.h
///

#pragma once

// Includes

namespace HamJet::RTE::Threading
{
    // Constants

    /// MutexCapacity is the number of Mutexs in the Mutex pool
    /// Attempting to use more than this will result in a Trace Assert on STM32 and a Debug Assert on Win32
    const int MutexCapacity = 16;

    // Types

    /// The Mutex is cross platform and is used to serialise access to objects shared across threads.
    /// It cannot be used from an interrupt context.
    /// The Mutex may be locked multiple times by the same thread, but the
    /// call to Lock() and Unlock() _must_ match. It is recommended to use AutoLock to manage
    /// Lock() and Unlock() calls.
    class Mutex
    {
        // This class has no constructor as, because of the calling order of C++ constructors
        // on statically declared objects, it won't typically be called until _after_ the first
        // call to Lock(). So we perform our initialisation in Lock() instead.

    public:
        /// Takes a lock on the Mutex.
        /// This method will block the current thread until the Mutex is available
        void Lock();

        /// Releases the Mutex.
        /// May unblock another thread waiting on this Mutex.
        void Unlock();

        /// Returns a pointer to the Global Mutex
        /// the Global Mutex is a convenience to serialise access to many items
        /// By convention we don't hold the Global Mutex for long - if you need to
        /// hold a Mutex for a long-running operation, use your own local Mutex so
        /// as not to block other, shorter-running operations
        static Mutex& Global();

    private:
        // pointer to the OS specific Mutex
        void* _handle;
    };

    // Global data

    // Macros

    // Functions

}

