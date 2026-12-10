/// Linux implementation of RTC Driver.
///

// Includes
#include "HJHAL/Extensions/LinuxRTCDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Timing/DateTime.h"
#include "HamRTime/Timing/TimeConverters.h"

#include <sys/time.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>

using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Timing;

namespace HamJet {
namespace Drivers
{

LinuxRTCDriver::LinuxRTCDriver()
{
}

bool LinuxRTCDriver::Time( UnixTime& currentTime, CentiSeconds& currentCentiSeconds ) const
{
    struct timeval now;
    // gettimeofday returns 0 for success, -1 for failure
    if ( gettimeofday(&now, nullptr) != 0 )
    {
        return false;
    }

    currentTime = now.tv_sec;
    currentCentiSeconds = (uint8_t) ( now.tv_usec / _CentiSecondsPerMicroSecond );

    return true;
}

bool LinuxRTCDriver::SetTime( UnixTime time, CentiSeconds centiSeconds )
{
    DateTime dateTime;
    TimeConverters::UnixTimeToUTC( time, dateTime );

    char commandLine[50];
    sprintf(commandLine, "/root/set_time.sh %04u.%02u.%02u-%02u:%02u:%02u", dateTime.Year, dateTime.Month,
           dateTime.Day, dateTime.Hour, dateTime.Minute, dateTime.Second );

    Trace::WriteLine( commandLine );

    bool success = ( system(commandLine) == 0 );

    return success;
}

bool LinuxRTCDriver::TimeIsSet() const
{
    struct stat dummy;
    return ( stat("/mnt/small/time_set", &dummy) == 0 );
}

}
}
