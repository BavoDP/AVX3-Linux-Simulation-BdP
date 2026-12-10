/// NTUMonitor Unit Heap
///
/// Manages the Heap of Unit objects needed by NodeTracker for the NTU (which doesn't have a
/// Model Manager)
///

#pragma once

// Includes
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/UnitHeap.h"


namespace AVX3
{
    class NTUMonitorUnitHeap : public HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
        HamJet::Models::SystemModels::AVX3::AdvancedControlUnit,
        HamJet::Models::SystemModels::AVX3::DualLeverUnit,
        HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit,
        HamJet::Models::SystemModels::AVX3::FireFightingControlUnit,
        HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit,
        HamJet::Models::SystemModels::AVX3::HelmJoystickUnit,
        HamJet::Models::SystemModels::AVX3::HelmTillerUnit,
        HamJet::Models::SystemModels::AVX3::HelmWheelUnit,
        HamJet::Models::SystemModels::AVX3::MouseBoatUnit,
        HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit,
        HamJet::Models::SystemModels::AVX3::StationDisplayUnit,
        HamJet::Models::SystemModels::AVX3::SteeringJoystickUnit,
        HamJet::Models::SystemModels::AVX3::VesselControlUnit,
        HamJet::Models::SystemModels::AVX3::VoyageDataRecorderInterfaceUnit,
        HamJet::Models::SystemModels::AVX3::ExternalControlInterfaceUnit,
        HamJet::Models::SystemModels::AVX3::ExternalInterfaceUnit>
    {
    public:
        NTUMonitorUnitHeap() :
            RestrictedUnitHeap( _unitMemory, _RequiredSizeOfUnitHeap )
        {}

    private:
        static const uint32_t _RequiredSizeOfUnitHeap =
            // Need to track cross bus units
            ACUHeapSize +
            DLUHeapSize +
            ESIUHeapSize +
            FFCUHeapSize +
            TakeControlUnitHeapSize +
            SDUHeapSize +
            XIUHeapSize +
            XCIUHeapSize +
            VDRIUHeapSize +
            // Need a VCU pool for tracking leader
            VCUHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

    };

}
