/// The way we mock the System Tick for unit tests is to stub out winmm.lib,
/// which then leaves us free to manually tick it when required.
/// Note that to test a class that call SystemTick::Wait, you'll need to call
/// MockSystemTick::Wait() in a separate thread.
///

#include "HamRTime/Dummies/Timing/MockSystemTick.h"

/// If you get an error about IUnknown from combaseapi.h, turn off Conformance Mode for your project (no -permissive)
/// This is a bug in the Windows 8.1 SDK
#include <windows.h>

/// The compiler and linker will throw warnings that the dllimport is being satisfied by something in this library,
/// rather than an external dll.
/// These are:
/// C4273: inconsistent dll linkage
/// LNK4217: locally defined symbol ... imported in function ...
/// We could create a winmm.stub.lib but that's a lot of work for these three functions.
/// So, the Project-UnitTest.props Property Sheet contains instructions to ignore these two warnings
/// for all -UnitTest projects that inherit from it.

__declspec( dllexport ) MMRESULT WINAPI timeBeginPeriod( IN UINT uPeriod )
{
    // Do nothing
    return 0;
}

__declspec( dllexport ) MMRESULT WINAPI timeSetEvent(
    _In_ UINT uDelay,
    _In_ UINT uResolution,
    _In_ LPTIMECALLBACK fptc,
    _In_ DWORD_PTR dwUser,
    _In_ UINT fuEvent )
{
    // Do nothing
    // Note the implementation of Win32SystemTick is expecting something that's not NULL here
    return 1;
}

__declspec( dllexport ) MMRESULT WINAPI timeKillEvent(
    _In_ UINT uTimerID )
{
    // Do nothing
    return TIMERR_NOERROR;
}


HamJet::RTE::Blocking::EventGroup* HamJet::RTE::Timing::MockSystemTick::_pEventGroup = nullptr;


void HamJet::RTE::Timing::MockSystemTick::Tick()
{
    // Initialise SystemTick with our event the first time we tick
    if ( _pEventGroup == nullptr )
    {
        _pEventGroup = HamJet::RTE::Blocking::EventGroup::Create();
        static HamJet::RTE::Blocking::Event tickEvent = _pEventGroup->MakeEvent();
        HamJet::RTE::Timing::SystemTick::Init( 1, &tickEvent );
    }
    HamJet::RTE::Timing::SystemTick::Tick();
}

void HamJet::RTE::Timing::MockSystemTick::Wait( uint32_t ms )
{
    for ( uint32_t i = 0; i < ms; i++ )
    {
        Tick();
    }
}

void HamJet::RTE::Timing::MockSystemTick::Spin( uint32_t ms )
{
    HamJet::RTE::Timing::SystemTick::Spin( ms );
}