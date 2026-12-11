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
    //for simulation nothing is required, according to AI
    return true;
}

bool LinuxRTCDriver::TimeIsSet() const
{
    return true;
}

}
}
