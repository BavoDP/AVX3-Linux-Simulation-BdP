///
/// A class to provide a working configuration a System Fault Tracker for the VDRIU
///

#include "VoyageDataFaultTrackerConfiguration.h"

using namespace AVX3;
using namespace HamJet::RTE::Memory;

// Local Data
uint8_t VoyageDataFaultTrackerConfiguration::_heapStorage[sizeof( SystemFaultTracker::TimedFaultyNode ) * _MaximumFaultyNodes];
Heap VoyageDataFaultTrackerConfiguration::_faultyNodeHeap( _heapStorage, sizeof( _heapStorage ) );

// Class Implementation
void VoyageDataFaultTrackerConfiguration::HandleNewNodeRecordLoaded()
{
    // Reset required as VDRIU's FaultTracker tracks and can output faults for the entire system
    SystemFaultTracker::Reset();
}

Heap& VoyageDataFaultTrackerConfiguration::FaultyNodeHeap()
{
    return _faultyNodeHeap;
}

void VoyageDataFaultTrackerConfiguration::HandleSystemTimeUpdated()
{
    SystemFaultTracker::UpdateUnknownFaultyTime();
}
