/// Generic restartable variable period timer.
///

// Includes
#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Timing/TimerManager.h"
#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Timing;


// Local Functions

Timer::Timer( const Callback& callback ) :
    _Callback( callback )
{
    Stop();
    TimerManager::Add( *this );
}

Timer::~Timer()
{
    TimerManager::Remove( *this );
}


void Timer::StartOneShot( uint32_t dueTime )
{
    SetPeriod( Infinite );
    if ( dueTime == 0 )
    {
        // We could be in an interrupt context, or not on the command thread, so we don't want to call _callback()
        // We'll just set the expiry time to 1ms, and the timer will expire on the next Tick() ... this means that
        // a StartOneShot(0) call, will actually be a StartOneShot(1), but no other timing is affected
        _remain = 1;
    }
    else
    {
        _remain = dueTime;
    }
}

void Timer::StartPeriodic( uint32_t period )
{
    SetPeriod( period );
    StartPeriod();
}

void Timer::Start( uint32_t dueTime, uint32_t period /*= Infinite*/ )
{
    StartOneShot( dueTime );
    if ( period != Infinite )
    {
        SetPeriod( period );
    }
}

void Timer::ContinuePeriodic( uint32_t period )
{
    SetPeriod( period );
    ContinuePeriod();
}

void Timer::Stop()
{
    _remain = Infinite;
}

bool Timer::IsRunning() const
{
    // A disabled timer will have a _remain value of Infinite _or_ Infinite-1 (see Tick())
    return _remain < (Infinite - 1);
}


void Timer::Tick()
{
    if ( IsRunning() )
    {
        // When Stop() is called from an interrupt context, it is possible that the call occurs between the above IsRunning() and
        // the below AtomicDecrement() ... the resulting _remain value will be Infinite-1 ... so, a disabled timer will have a
        // _remain value of Infinite _or_ Infinite-1 (see IsRunning())
        OSAL::AtomicDecrement( &_remain );

        if ( _remain == 0 )
        {
            _remain = _period;
            _Callback();
        }
    }
}


void Timer::StartPeriod()
{
    _remain = _period;
}

void Timer::ContinuePeriod()
{
    if ( !IsRunning() )
    {
        StartPeriod();
    }
}

void Timer::SetPeriod( uint32_t period )
{
    _DEBUG_ASSERT_( period != 0 );
    if ( period == 0 )
    {
        _period = Infinite;
    }
    else
    {
        _period = period;
    }
}
