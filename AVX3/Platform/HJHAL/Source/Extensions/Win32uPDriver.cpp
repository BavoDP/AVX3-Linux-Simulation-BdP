/// Win32 implementation of uPDriver
///
///

// Includes
#include <stdint.h>
//#include <windows.h>
#include <time.h>


#include "HJHAL/Extensions/Win32uPDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Debugger.h"
#include "HamRTime/Math/Random.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HJDataUtilities/Convert.h"

using HamJet::Drivers::Win32uPDriver;
using HamJet::Drivers::uPDriver;
using HamJet::RTE::Diagnostics::Debug;
using HamJet::RTE::Diagnostics::Debugger;
using HamJet::RTE::Diagnostics::Trace;

using namespace HamJet::Types::HJTypes;


// Local data
static uint32_t _watchdogTimerId;


// Constant data
static const int32_t NormalResetReturnCode = 0;
static const int32_t AbnormalResetReturnCode = 1;
static const int32_t DontResetReturnCode = 111;

// NOTE - Different than the hardware because sometimes simulation can drop out for a while..
static const uint32_t WatchdogTimeout = 5000;

/// 'Unlock' key that must be in a 'Command Reset Processor' Boot Message for the Reset-To-Boot
/// to be actioned.
/// Note that in Win32, this key will allow Resets on SDUDisplay nodes, whereas on real hardware
/// it won't (the Linux SDUDisplay has a different unlock key than the rest of the system).
/// Key is 5 ASCII readable bytes.
const char* uPDriver::ResetUnlockKey = DoResetKey;


// Global data
ResetType uPDriver::LastReset = ResetType::Normal;


// Local Functions
static void CALLBACK WatchdogCallback( UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2 )
{
    // Only reset if we haven't got here because of a previous Assert
    if ( Debug::AssertionReference() == nullptr )
    {
        uPDriver* pdriver = uPDriver::GetInstance();
        if ( pdriver == nullptr )
        {
            // No uPDriver configured!
            _TRACE_ASSERT_( false );
        }
        else
        {
            // Only reset if there's no debugger attached
            if ( !Debugger::IsAttached() )
            {
                pdriver->Reset( ResetType::Watchdog );
            }
        }
    }
}


// Class Implementation

Win32uPDriver::Win32uPDriver()
{
    // Determine frequency of high resolution tick
    LARGE_INTEGER li;
    QueryPerformanceFrequency( &li );
    _pcFreq = (double)( li.QuadPart );

    QueryPerformanceCounter(&li);
    _initTime = li.QuadPart;

    // Determine a GUID for the "processor"
    time_t timer = time( nullptr );
    uint32_t seed = (uint32_t)timer;
    HamJet::RTE::Math::Random r( seed );
    _deviceGUID = r.Next();

    _watchdogTimerId = timeSetEvent( WatchdogTimeout, 1, &WatchdogCallback, 0,
        TIME_ONESHOT | TIME_CALLBACK_FUNCTION | TIME_KILL_SYNCHRONOUS );
    // MSDN says NULL but it's actually an integer
    _DEBUG_ASSERT_( _watchdogTimerId != 0 );

    // ALWAYS Clear the Assertion Record
    Trace::ClearAssertionRecord();
}

void Win32uPDriver::Reset( ResetType type )
{
    Trace::WriteLine( "Reset with ResetType: %s", ToString( type ) );
    if ( type == ResetType::Normal )
    {
        // This is a 'normal' reset. Will not increment the runner's crash counter.
        ExitProcess( NormalResetReturnCode );
    }
    else if ( type == ResetType::ToBoot )
    {
        // This reset is deliberate to kill the application
        ExitProcess( DontResetReturnCode );
    }
    else
    {
        // This is an abnormal reset. Will push us one step closer to the runner giving up.
        ExitProcess( AbnormalResetReturnCode );
    }
}

void Win32uPDriver::FeedWatchdog()
{
    // Simulate a hardware watchdog under Win32: Start a 1s timer whose
    // callback will call Reset

    if ( _watchdogTimerId != 0 )
    {
        // Stop the timer if it's already running
        MMRESULT result = timeKillEvent( _watchdogTimerId );

        // Sometimes result is 0x61 (undocumented error code) for some reason,
        // so next assert is commented out. Assume it killed the timer dead.
        // _DEBUG_ASSERT_(result == TIMERR_NOERROR);
        (void)result;

        _watchdogTimerId = 0;
    }

    _watchdogTimerId = timeSetEvent( WatchdogTimeout, 1, &WatchdogCallback, 0,
                                     TIME_ONESHOT | TIME_CALLBACK_FUNCTION | TIME_KILL_SYNCHRONOUS );
    // MSDN says NULL but it's actually an integer
    _DEBUG_ASSERT_( _watchdogTimerId != 0 );
}

void Win32uPDriver::Delay( uint16_t usec )
{
    double timeout = GetTickCountDouble();

    usec = HamJet::RTE::Math::Min( usec, MaximumDelay );
    // Don't need to handle wrapping as the tick count is not likely to exceed 1.7976931348623157E+308
    timeout += usec;

    while ( ( timeout - GetTickCountDouble() ) >= 0 )
        ;
}

uint16_t Win32uPDriver::GetTickCount()
{
    /// Emulate a 16-bit timer
    return static_cast<uint16_t>( GetTickCountDouble() );
}

uint32_t Win32uPDriver::GetFullTickCount()
{
    /// Emulate a 32-bit timer
    return static_cast<uint32_t>( GetTickCountDouble() );
}

/// Return the raw tick count in microseconds as a double.
double Win32uPDriver::GetTickCountDouble()
{
    LARGE_INTEGER li;
    QueryPerformanceCounter( &li );

    // Compute tick count in microseconds since the driver was initialised
    return ((double)(li.QuadPart - _initTime) * 1000000.0) / _pcFreq;
}

//
// ROUGH-ish APPROXIMATION ONLY!!! Just good enough to detect that the ADC Driver and the maths is OK...
// See the STM32F3 and F4 implementations for what this is trying to emulate...
//
TemperatureBipolar Win32uPDriver::CalibrateTemperature( int32_t adcReading )
{
    constexpr int32_t TemperatureHigh = ( 110 * 1000 );
    constexpr int32_t TemperatureLow = ( 30 * 1000 );
    // We want to emulate both STM32F3 and F4 in Win32. They have quite different temperature sensor characteristics
    // so we can make an educated guess of which this is by the reading supplied (F3s use readings a lot higher than F4s).
    // This cut-off was calculated as the mid-point between an F4 at 125°C (20058 counts @ 16-bit) and
    // an F3 at -25°C (24129 counts @ 16-bit).
    constexpr uint_fast16_t STM32F3F4CutOff = 22093;

    int32_t lowCalibration;
    int32_t highCalibration;

    if ( adcReading >= STM32F3F4CutOff )
    {
        // Assume an F3...
        // 25°C = 1.43 V nominal (28398.5 ADC Counts @ 16-bit); Slope = 4.3 mV / °C nominal (85.39 ADC Counts / °C @ 16-bit)
        lowCalibration = 28825u;
        highCalibration = 35657u;
    }
    else
    {
        // Assume an F4...
        // 25°C = 0.76 V nominal (15093 ADC Counts @ 16-bit); Slope = 2.5 mV / °C nominal (49.65 ADC Counts / °C @ 16-bit)
        lowCalibration = 15341u;
        highCalibration = 19313u;
    }
    int32_t temperature = ( ( TemperatureHigh - TemperatureLow ) /
                            ( highCalibration - lowCalibration ) * ( adcReading - lowCalibration ) + TemperatureLow );

    return HamJet::Data::Utilities::Convert::FractionTo<TemperatureBipolar>( temperature, 1000 );
}
