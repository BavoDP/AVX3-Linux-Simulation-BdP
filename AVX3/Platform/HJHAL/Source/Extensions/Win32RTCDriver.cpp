/// Win32 implementation of RTC Driver.
///

// Includes
#include "HJHAL/Extensions/Win32RTCDriver.h"

#include "HamRTime/Diagnostics/Debug.h"

#include <timezoneapi.h>
#include <time.h>

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

namespace HamJet {
namespace Drivers
{

Win32RTCDriver::Win32RTCDriver()
: _offsetFileTimeInteger(0)
{
    SYSTEMTIME unixEpoch = { 1970, 1, 4, 1, 0, 0, 0, 0 };
    FILETIME unixEpochFileTime;
    _status = SystemTimeToFileTime(&unixEpoch, &unixEpochFileTime) ? ErrorOK : ErrorNotInitialised;
    ULARGE_INTEGER unixEpochFileTimeLargeInteger;
    unixEpochFileTimeLargeInteger.LowPart = unixEpochFileTime.dwLowDateTime;
    unixEpochFileTimeLargeInteger.HighPart = unixEpochFileTime.dwHighDateTime;
    _unixEpochFileTimeInteger = unixEpochFileTimeLargeInteger.QuadPart;

}

bool Win32RTCDriver::Time( UnixTime& currentTime, CentiSeconds& currentCentiSeconds ) const
{
    if (_status != ErrorOK)
    {
        return false;
    }

    Time( currentTime, currentCentiSeconds, _offsetFileTimeInteger );

    return true;
}

bool Win32RTCDriver::SetTime( UnixTime time, CentiSeconds centiSeconds )
{
    if (!IsValid(time) || !IsValid(centiSeconds))
    {
        return false;
    }
    // For obvious reasons, we don't want to actually change the Windows system time!
    // Instead we store an offset to the system time and add that when returning the time from Time

    // Get the current system time (without any offset)
    UnixTime currentTime;
    CentiSeconds currentCentiSeconds;
    Time( currentTime, currentCentiSeconds, 0 );

    // Calculate offset
    _offsetFileTimeInteger = (((LONGLONG)time) - currentTime) * _TicksPerSecond +
                             (((LONGLONG)centiSeconds) - currentCentiSeconds) * _TicksPerCentiSecond;

    return true;
}

void Win32RTCDriver::Time(HamJet::Types::HJTypes::UnixTime &currentTime, CentiSeconds& currentCentiSeconds,
                          const LONGLONG& offsetFileTimeInteger) const
{
    // Getting the time as a Unix timestamp in windows is a little convoluted.
    // This function follows the procedure outlined at
    // https://docs.microsoft.com/en-us/windows/win32/api/winternl/nf-winternl-rtltimetosecondssince1970#remarks
    // If we didn't care about the centi-seconds, could use std::time to do all of this in one line..

    // "FILETIME" is the number of 100-nanoseconds since January 1, 1601 (UTC)
    // This is the Win32 epoch, and was chosen because the Gregorian calendar
    // operates on a 400 year cycle, and 1601 is the first year of the cycle
    // that was active when Windows NT was develope.
    FILETIME currentFileTime;
    GetSystemTimeAsFileTime(&currentFileTime);
    ULARGE_INTEGER currentFileTimeInteger;
    currentFileTimeInteger.LowPart = currentFileTime.dwLowDateTime;
    currentFileTimeInteger.HighPart = currentFileTime.dwHighDateTime;

    ULONGLONG ticksSinceUnixEpoch = currentFileTimeInteger.QuadPart - _unixEpochFileTimeInteger;
    ticksSinceUnixEpoch += _offsetFileTimeInteger;

    // This will overflow after 07/02/2106 06:28:13
    currentTime = (uint32_t)(ticksSinceUnixEpoch / _TicksPerSecond);

    static_assert((_TicksPerSecond / _TicksPerCentiSecond) < UINT8_MAX, "Invalid assumption, the cast below will overflow!");
    currentCentiSeconds = (uint8_t) ( (ticksSinceUnixEpoch % _TicksPerSecond) / _TicksPerCentiSecond );
}

}
}
