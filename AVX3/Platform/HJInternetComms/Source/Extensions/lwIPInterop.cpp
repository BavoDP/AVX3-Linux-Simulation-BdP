/// lwIP Interop - provide lwIP access to system functions
/// provided by AVX3 Platform. This is here and not in the lwIP
/// component to minimise the dependencies of lwIP
///

#include "HamRTime/Timing/SystemTick.h"

extern "C" {
    uint32_t sys_now()
    {
        // The lWIP documentation for sys_now says:
        // "Returns the current time in milliseconds..
        //  Don't care for wraparound, this is only used for time diffs"
        // SystemTick::TickCount satisfies that, assuming they really mean "don't care about"
        // rather than "don't care for" (which is subtly different).
        return HamJet::RTE::Timing::SystemTick::GetTickCount();
    }
}