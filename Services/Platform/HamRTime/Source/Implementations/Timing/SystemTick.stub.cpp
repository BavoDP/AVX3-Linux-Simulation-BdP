/// Stub implementation of Win32 System Tick
///

// Includes
#include "HamRTime/Timing/SystemTick.h"


// Local data
HamJet::RTE::Blocking::ISettable* HamJet::RTE::Timing::SystemTick::_ptickEvent = nullptr;


// Class Implementation

namespace HamJet {
namespace RTE {
namespace Timing
{
    static uint32_t tickCount = 0;

    void SystemTick::Init( uint32_t period, HamJet::RTE::Blocking::ISettable* ptickEvent )
    {
        // Avoid unused-parameter warning.
        (void)period;
        _ptickEvent = ptickEvent;
    }

    void SystemTick::Kill()
    {
        // Not used
        _ptickEvent = nullptr;
    }

    void SystemTick::Tick()
    {
        tickCount++;
        if ( _ptickEvent != nullptr )
        {
            _ptickEvent->Set();
        }
        else
        {
            // No tick event to set
        }
    }

    void SystemTick::Wait( uint32_t delay )
    {
        tickCount += delay;
    }

    uint32_t SystemTick::GetTickCount()
    {
        return tickCount;
    }

    void SystemTick::Spin( uint32_t ms )
    {
        Wait( ms );
    }

}
}
}
// namespace HamJet::RTE::Timing
