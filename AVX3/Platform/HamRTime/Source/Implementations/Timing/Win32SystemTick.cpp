/// System tick using the Win32 multi-media timers.
///

// Includes
#include <stdint.h>
#include <windows.h>

#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/Debug.h"

using HamJet::RTE::Timing::SystemTick;
using namespace HamJet::RTE;


// Local data
Blocking::ISettable* SystemTick::_ptickEvent = nullptr;


// Class Implementation

namespace HamJet {
namespace RTE {
namespace Timing
{
    static uint32_t tickCount = 0;
    static MMRESULT timerID = NULL;

    extern "C" WINMMAPI MMRESULT WINAPI timeBeginPeriod( IN UINT uPeriod );

    static void CALLBACK TickCallback( UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2 )
    {
        SystemTick::Tick();
    }


    void SystemTick::Init( uint32_t period, HamJet::RTE::Blocking::ISettable* ptickEvent )
    {
        // Initialisation
        _ptickEvent = ptickEvent;
        timeBeginPeriod( 1 );

        // From Microsoft Win32 API document:
        // "By default in Windows 11 if a window owning process becomes fully occluded, minimized, or otherwise
        // non-visible to the end user, and non-audible, Windows may automatically ignore the timer resolution
        // request and thus does not guarantee a higher resolution than the default system resolution."
        //
        // We have just requested a specific timer resolution above and need to maintain it at that level at all times!
        // Disable Windows timer resolution control. #10208
        PROCESS_POWER_THROTTLING_STATE state = { 0 };
        state.Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
        // PENDING: This should be PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION which is defined in Windows 11.
        // We are using Windows Kit 10. Use the defined macro when available.
        state.ControlMask = 0x4;
        state.StateMask = 0;
        SetProcessInformation( GetCurrentProcess(), ProcessPowerThrottling, &state, sizeof( state ) );

        timerID = timeSetEvent( period, 1, &TickCallback, (DWORD_PTR)nullptr, TIME_PERIODIC | TIME_CALLBACK_FUNCTION | TIME_KILL_SYNCHRONOUS );
        _DEBUG_ASSERT_( timerID != NULL );
    }

    void SystemTick::Kill()
    {
        if ( timerID != NULL )
        {
            timeKillEvent( timerID );
        }
        _ptickEvent = nullptr;
    }

    void SystemTick::Tick()
    {
        tickCount++;
        if (_ptickEvent != nullptr)
        {
            _ptickEvent->Set();
        }
        else
        {
            // No tick event
        }
    }

    void SystemTick::Wait( uint32_t delay )
    {
        Sleep( delay );
    }

    uint32_t SystemTick::GetTickCount()
    {
        return tickCount;
    }

    void SystemTick::Spin( uint32_t ms )
    {
        tickCount += ms;
    }

}
}
}
// namespace HamJet::RTE::Timing
