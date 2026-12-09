///
/// A class to provide a working configuration a System Fault Tracker for the Local Control Unit
///

#include "LocalSystemFaultTrackerConfiguration.h"

using namespace AVX3;
using namespace HamJet::RTE::Memory;

// Local Data
uint8_t LocalSystemFaultTrackerConfiguration::_heapStorage[sizeof( SystemFaultTracker::FaultyNode ) * _MaximumFaultyNodes];
Heap LocalSystemFaultTrackerConfiguration::_faultyNodeHeap( _heapStorage, sizeof( _heapStorage ) );

// Class Implementation
void LocalSystemFaultTrackerConfiguration::HandleNewNodeRecordLoaded()
{
    // Reset required as LCU's FaultTracker tracks and can display faults for both P-Lines immediately after binding
    SystemFaultTracker::Reset();
}

Heap& LocalSystemFaultTrackerConfiguration::FaultyNodeHeap()
{
    return _faultyNodeHeap;
}
