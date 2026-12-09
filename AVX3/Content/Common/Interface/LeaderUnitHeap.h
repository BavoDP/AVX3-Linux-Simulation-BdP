/// A UnitHeap class for nodes that don't have a system model, in order for them to keep track of
/// their leader.
/// Currently the nodes without a system model are:
/// - ACUBusGuardian
/// - ESIUBusGuardian
/// - NTUMonitor (which provides it's own 'NTUMonitorUnitHeap' and doesn't use this class)
/// - VCUGateKeeper
/// - VDRIUBusGuardian
/// - XCIUBusGuardian
/// - XIUBusGuardian
/// ALL of these have a VCU (*OR* CCU for the Bus Guardians) as their leader APART from the ESIUBusGuardian which may have a PCU as its leader
///
///

#pragma once

// Includes
#include "AVX3SystemModel/UnitHeap.h"
#include "AVX3SystemTracking/NodeTracker.h"


namespace AVX3
{

    /// Reset the Node Tracker when a new Node Record is loaded
    /// This is here as users of this header have no other mechanism to
    /// clear Node Tracker as they don't have a System Model Manager
    ///
    /// @attribute Handler(NewNodeRecordLoaded, Function)
    ///
    inline void ResetNodeTracker()
    {
        // Clear out the NodeTracker's Node Table ready for the new Units
        // This will also call our own UnitHeap::Clear()
        HamJet::SystemAccess::AVX3::NodeTracker::Clear();
    }

    class VesselLeaderUnitHeap : public HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
                                        HamJet::Models::SystemModels::AVX3::CombinedControlUnit,
                                        HamJet::Models::SystemModels::AVX3::VesselControlUnit>
    {
    public:
        VesselLeaderUnitHeap() :
            RestrictedUnitHeap( _unitMemory, _RequiredSizeOfUnitHeap )
        { }

    private:
        static const uint32_t _RequiredSizeOfUnitHeap = VesselLeaderUnitHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

    };

    class VesselAndPropulsionLineLeaderUnitHeap : public HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
                                                         HamJet::Models::SystemModels::AVX3::CombinedControlUnit,
                                                         HamJet::Models::SystemModels::AVX3::VesselControlUnit,
                                                         HamJet::Models::SystemModels::AVX3::PropulsionControlUnit>
    {
    public:
        VesselAndPropulsionLineLeaderUnitHeap() :
            RestrictedUnitHeap( _unitMemory, _RequiredSizeOfUnitHeap )
        { }


    private:
        static const uint32_t _RequiredSizeOfUnitHeap = VesselAndPropulsionLineLeaderUnitHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

    };

}
