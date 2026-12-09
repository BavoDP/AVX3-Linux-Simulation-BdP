/// Base class implementation for  Ring Driver.
///

// Includes
#include "HJHAL/RingDriver.h"
#include "HamRTime/Diagnostics/Trace.h"

using HamJet::RTE::Diagnostics::Trace;

// Defines

// Types

namespace HamJet {
namespace Drivers
{

void RingDriver::SetRingStatus(RingStatus status)
{
    if ( status == _ringStatus)
    {
        // No state change
    }
    else
    {
        Trace::WriteLine( "%s: => %s", __FUNCTION__, status == RingStatus::NotApplicable ? "N/A" :
                                                     status == RingStatus::Working ? "Working" :
                                                     status == RingStatus::Broken ? "Broken" :
                                                     status == RingStatus::ForcedBreak ? "Forced Break" : "--UNKNOWN--" );
        if ( status == RingStatus::Broken )
        {
            // Newly broken ring
            RingBrokenCount++;
        }
        else
        {
            // New status is either "Working" or "NotApplicable", neither of
            // which need counting
        }
        _ringStatus = status;
    }
}

}
}
