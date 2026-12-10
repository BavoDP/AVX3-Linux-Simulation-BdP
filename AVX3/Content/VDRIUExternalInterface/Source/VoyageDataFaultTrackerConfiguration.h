///
/// A class to provide a working configuration a System Fault Tracker for the VDRIU
///

#pragma once

#include <stdint.h>
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Memory/Heap.h"
#include "SystemFaultTracker.h"
#include "AVX3SystemModel/SystemConstraints.h"

namespace AVX3
{
    class VoyageDataFaultTrackerConfiguration
    {
    public:
        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNewNodeRecordLoaded();

        static HamJet::RTE::Memory::Heap& FaultyNodeHeap();

        /// Handle a change in system time
        ///
        /// @attribute Handler(SystemTimeUpdated, Function)
        ///
        static void HandleSystemTimeUpdated();

        static constexpr bool LatchFaults = false;
        static constexpr bool FaultCountTrackingIsRequired = true;
        static constexpr bool TimeTrackingIsRequired = true;

    private:
        // ALL Nodes
        static constexpr uint32_t _MaximumFaultyNodes = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerSystem;

        static uint8_t _heapStorage[];
        static HamJet::RTE::Memory::Heap _faultyNodeHeap;
    };
}