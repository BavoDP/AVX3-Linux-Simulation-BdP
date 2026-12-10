///
/// A class to provide a working configuration a System Fault Tracker for the Station Display Unit
///

#include "DisplaySystemFaultTrackerConfiguration.h"
#include "SystemFaultTracker.h"

using namespace AVX3;
using namespace HamJet::RTE::Memory;

// Local Data
uint8_t DisplaySystemFaultTrackerConfiguration::_heapStorage[sizeof( SystemFaultTracker::FaultyNode ) * _MaximumFaultyNodes];
Heap DisplaySystemFaultTrackerConfiguration::_faultyNodeHeap( _heapStorage, sizeof( _heapStorage ) );


// Class Implementation
HamJet::RTE::Memory::Heap& AVX3::DisplaySystemFaultTrackerConfiguration::FaultyNodeHeap()
{
    return _faultyNodeHeap;
}
