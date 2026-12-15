/// System tick using the Linux multi-media timers.
///

// We're using pthread threads, mutexes and condition variable.
// Using signal timeouts could be problematic because the signal
// might happen while a required mutex is locked. That might deadlock
// or it might cause extra context switching etc.
// Just using a thread + delay is a good place to start and might
// be tweaked later.

// Includes
#include <atomic>
#include <stdint.h>
#include <pthread.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/Debug.h"

using HamJet::RTE::Timing::SystemTick;
using namespace HamJet::RTE;


// Local data
Blocking::ISettable* SystemTick::_ptickEvent = nullptr;

namespace
{
    static std::atomic<uint32_t> tickCount{ 0 };
    static pthread_t timer_thread;
    static uint64_t period_ns;
    static int delay_ok = 0;
    static pthread_cond_t delay_cond = PTHREAD_COND_INITIALIZER;
    static pthread_mutex_t delay_mutex = PTHREAD_MUTEX_INITIALIZER;
    static bool _initialised;


    // Local Functions

    static void* timer_thread_func( void* ptr )
    {
        struct timespec local_delay;
        uint64_t local_delay_ns;

        clock_gettime( CLOCK_MONOTONIC, &local_delay );

        local_delay_ns = 1000000000ULL * local_delay.tv_sec + local_delay.tv_nsec;

        // Detatching a thread gives better performance (lower overheads)
        pthread_detach( pthread_self() );

        // Stall the timer until the delay is valid.
        pthread_mutex_lock( &delay_mutex );
        while ( !delay_ok )
        {
            pthread_cond_wait( &delay_cond, &delay_mutex );
        }
        pthread_mutex_unlock( &delay_mutex );

        for (;;)
        {
            local_delay_ns += period_ns;

            local_delay.tv_sec =  local_delay_ns / 1000000000ULL;
            local_delay.tv_nsec = local_delay_ns % 1000000000ULL;

            // From the Linux man-pages...
            // If the call is interrupted by a signal handler, clock_nanosleep()
            // fails with the error EINTR.  In addition, if remain is not NULL, and
            // flags was not TIMER_ABSTIME, it returns the remaining unslept time in
            // remain.  This value can then be used to call clock_nanosleep() again
            // and complete a (relative) sleep.
            //
            // The remain argument is unused, and unnecessary, when flags is
            // TIMER_ABSTIME.  (An absolute sleep can be restarted using the same
            // request argument.)
            //
            while ( clock_nanosleep( CLOCK_MONOTONIC, TIMER_ABSTIME, &local_delay, nullptr ) == EINTR )
            {
                // Do nothing - go around again...
                ;
            }

            SystemTick::Tick();
        }

        return nullptr;
    }

    static void timer_set( uint32_t period_ms )
    {
        pthread_mutex_lock( &delay_mutex );
        period_ns = 1000000ULL * period_ms;
        delay_ok = ( period_ms > 0 );
        pthread_cond_signal( &delay_cond );
        pthread_mutex_unlock( &delay_mutex );
    }
}
// Anonymouse namespace


// Class Implementation

namespace HamJet {
namespace RTE {
namespace Timing
{
    void SystemTick::Init( uint32_t period, Blocking::ISettable* ptickEvent)
    {
        // Initialisation
        // Only 1 msec tick is supported.
        _DEBUG_ASSERT_( period == 1 );
        _DEBUG_ASSERT_( _initialised == false );

        _ptickEvent = ptickEvent;
        timer_set( period );
        
        int result = pthread_create(
                        /* thread_ptr */ &timer_thread,
                        /* attr */ NULL,
                        /* thread function */ &timer_thread_func,
                        /* args */ NULL );
        _DEBUG_ASSERT_( result == 0 );

        _initialised = true;

        // Sleep until the ticking begins.
        while ( tickCount.load( std::memory_order_relaxed ) == 0 )
        {
            usleep( 1000 );
        }
    }

    void SystemTick::Tick()
    {
        tickCount.fetch_add( 1, std::memory_order_relaxed );
        if ( _ptickEvent != nullptr )
        {
            _ptickEvent->Set();
        }
    }

    void SystemTick::Kill()
    {
        // Not used
        _ptickEvent = nullptr;
    }

    void SystemTick::Wait( uint32_t delay )
    {
        // Sleep for delay milliseconds.
        usleep( delay * 1000 );
    }

    uint32_t SystemTick::GetTickCount()
    {
        _DEBUG_ASSERT_( _initialised );

        return tickCount.load( std::memory_order_relaxed );
    }

    void SystemTick::Spin( uint32_t ms )
    {
        // Not implemented
        _TRACE_ASSERT_( false );
    }

}
}
}
// namespace HamJet::RTE::Timing
