/// SDUSupport specific Fault Monitor

// Includes
#include "FaultMonitor.h"

using namespace AVX3;

namespace AVX3
{
    // No Faults on the SDUSupport
    const uint8_t FaultMonitor::_TotalNumberOfFaults = 0;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        // No Critical Faults
        return false;
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // No Faults, this is just to keep the machinery going
        return false;
    }

}
