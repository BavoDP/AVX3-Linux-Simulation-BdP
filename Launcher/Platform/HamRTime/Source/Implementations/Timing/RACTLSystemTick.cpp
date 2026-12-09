/// System tick for ARMv7EM using the Rowley Associates CTL.
///

// Includes
#include <stdint.h>
#include <ctl_api.h>

#include "HamRTime/Timing/SystemTick.h"

using HamJet::RTE::Timing::SystemTick;
using namespace HamJet::RTE;

// Local data
uint32_t SystemTick::_period;
uint32_t _periodCount;
Blocking::ISettable* SystemTick::_ptickEvent;


// Class Implementation

void SystemTick::Init( uint32_t period, Blocking::ISettable* ptickEvent )
{
    _ptickEvent = ptickEvent;
    _period = period;
    _periodCount = 0;

    // Start the timer
    ctl_start_timer( Tick );
}

void SystemTick::Kill()
{
    // Not used
    _ptickEvent = nullptr;
}

void SystemTick::Tick()
{
    _periodCount++;
    if ( _periodCount == _period )
    {
        _periodCount = 0;
        if ( _ptickEvent != nullptr )
        {
            _ptickEvent->Set();
        }
    }
    ctl_increment_tick_from_isr();
}

void SystemTick::Wait( uint32_t delay )
{
    ctl_timeout_wait( ctl_get_current_time() + delay );
}

uint32_t SystemTick::GetTickCount()
{
    return (uint32_t)ctl_get_current_time();
}

void SystemTick::Spin( uint32_t ms )
{
    void NeverImplementSpinForHardware();
    NeverImplementSpinForHardware();
}
