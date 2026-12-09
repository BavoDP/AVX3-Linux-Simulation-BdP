///
/// A class to provide a working configuration a System Fault Tracker for the Station Display Unit
///

#pragma once

#include <stdint.h>
#include "HJTypes/Types.h"
#include "HamRTime/Memory/Heap.h"
#include "AVX3SystemModel/SystemConstraints.h"

namespace AVX3
{
    class DisplaySystemFaultTrackerConfiguration
    {

    public:
        static HamJet::RTE::Memory::Heap& FaultyNodeHeap();

    private:
        // Track ALL the nodes!
        static const uint32_t _MaximumFaultyNodes = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerSystem;

        static uint8_t _heapStorage[];
        static HamJet::RTE::Memory::Heap _faultyNodeHeap;
    };

}