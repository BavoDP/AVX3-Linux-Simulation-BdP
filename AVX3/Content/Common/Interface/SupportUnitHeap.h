/// A UnitHeap class for the SDU Support Node, which doesn't have a system model, but still needs to keep track of
/// ALL Nodes in the System.
///

#pragma once

// Includes
#include "AVX3SystemModel/UnitHeap.h"
#include "AVX3SystemTracking/NodeTracker.h"


namespace AVX3
{
    class SupportUnitHeap : public HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
        // All units except HandheldRemoteJoystickUnit and SupportToolUnit
        HamJet::Models::SystemModels::AVX3::AdvancedControlUnit,
        HamJet::Models::SystemModels::AVX3::BackupInputUnit,
        HamJet::Models::SystemModels::AVX3::CombinedControlUnit,
        HamJet::Models::SystemModels::AVX3::DualLeverUnit,
        HamJet::Models::SystemModels::AVX3::DirectPropulsionInterfaceUnit,
        HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit,
        HamJet::Models::SystemModels::AVX3::FireFightingControlUnit,
        HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit,
        HamJet::Models::SystemModels::AVX3::HelmJoystickUnit,
        HamJet::Models::SystemModels::AVX3::HelmTillerUnit,
        HamJet::Models::SystemModels::AVX3::HelmWheelUnit,
        HamJet::Models::SystemModels::AVX3::JetControlUnit,
        HamJet::Models::SystemModels::AVX3::LocalControlUnit,
        HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit,
        HamJet::Models::SystemModels::AVX3::MouseBoatUnit,
        HamJet::Models::SystemModels::AVX3::NetworkTeeUnit,
        HamJet::Models::SystemModels::AVX3::PropulsionControlUnit,
        HamJet::Models::SystemModels::AVX3::PropulsionControlExpansionUnit,
        HamJet::Models::SystemModels::AVX3::StationDisplayUnit,
        HamJet::Models::SystemModels::AVX3::SteeringJoystickUnit,
        HamJet::Models::SystemModels::AVX3::VesselControlUnit,
        HamJet::Models::SystemModels::AVX3::VoyageDataRecorderInterfaceUnit,
        HamJet::Models::SystemModels::AVX3::ExternalControlInterfaceUnit,
        HamJet::Models::SystemModels::AVX3::ExternalInterfaceUnit >
    {
    public:
        SupportUnitHeap() :
            RestrictedUnitHeap( _unitMemory, _RequiredSizeOfUnitHeap )
        {}

        static void Reset()
        {
            // Clear out the NodeTracker's Node Table ready for the new Units
            // This will also call our own UnitHeap::Clear()
            HamJet::SystemAccess::AVX3::NodeTracker::Clear();
        }
    private:
        // ALL Units
        static constexpr uint32_t _RequiredSizeOfUnitHeap =
            ACUHeapSize +
            BIUHeapSize +
            DLUHeapSize +
            DPIUHeapSize +
            ESIUHeapSize +
            FFCUHeapSize +
            JCUHeapSize +
            LCUHeapSize +
            NTUHeapSize +
            PCXUHeapSize +
            SDUHeapSize +
            TakeControlUnitHeapSize +
            VesselLeaderUnitHeapSize +
            VDRIUHeapSize +
            XCIUHeapSize +
            XIUHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

    };

}
