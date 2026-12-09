///
/// A class to provide a working configuration a System Fault Tracker for the Local Control Unit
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
    class LocalSystemFaultTrackerConfiguration
    {
    public:
        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNewNodeRecordLoaded();

        static HamJet::RTE::Memory::Heap& FaultyNodeHeap();

        // Tracking the local Propulsion-Line, Local and Backup units only ( including the PCU and the LCU itself )
        static constexpr uint_fast8_t MaximumUnitsToTrack = 2 +
                                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumUnitsPerPropulsionLineBus +
                                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumUnitsPerBackupBus;

        static constexpr bool FaultCountTrackingIsRequired = true;

    private:
        // Tracking the nodes from local Propulsion-Line, Local and Backup units only ( including the PCU and the LCU itself )
        static constexpr uint_fast8_t _MaximumFaultyNodes = 1 * HamJet::Models::SystemModels::AVX3::SystemConstraints::LCUNodesPerUnit +
                                                            1 * HamJet::Models::SystemModels::AVX3::SystemConstraints::PCUNodesPerUnit +
                                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerPropulsionLineBus +
                                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerBackupBus;

        static uint8_t _heapStorage[];
        static HamJet::RTE::Memory::Heap _faultyNodeHeap;
    };
}