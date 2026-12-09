/// The UnitHeap class for the HRJUConsole node that doesn't have a system model, and basically lives in its own little world.
/// Uses the connected HRIURemoteInterface as a stand-in Leader.
///

#pragma once

// Includes
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/UnitHeap.h"

#include "HamRTime/Patterns/Highlander.h"


namespace AVX3
{
class HRJUConsoleUnitHeap : public HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
    HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit>
{
public:
    HRJUConsoleUnitHeap() :
        RestrictedUnitHeap( _unitMemory, _RequiredSizeOfUnitHeap )
    { }

    /// Reset the Unit Heap at the "new Node Record is loaded" Trigger
    ///
    /// @attribute Handler(NewNodeRecordLoaded, Function)
    ///
    static void Reset()
    {
        // Clear out the NodeTracker's Node Table ready for the new Units
        // This will also call our own UnitHeap::Clear()
        HamJet::SystemAccess::AVX3::NodeTracker::Clear();
    }

private:

    static const uint32_t _RequiredSizeOfUnitHeap =
        // HRJU only requires space for a single HRIU
        sizeof( HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit ) +
        (0);
    uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

};

}
// namespace AVX3
