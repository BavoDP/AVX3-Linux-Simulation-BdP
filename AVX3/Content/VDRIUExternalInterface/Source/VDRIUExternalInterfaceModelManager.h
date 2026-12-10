/// VDRIU External Interface Model Manager
///
/// Manages the model of the system that a VDRIUExternalInterface has
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"

#include "SystemModelManager.h"


namespace AVX3
{
    class VDRIUExternalInterfaceModelManager : public SystemModelManager
    {
    public:
        VDRIUExternalInterfaceModelManager() :
            _sourceHeap( _sourceMemory, _RequiredSizeOfSourceHeap ),
            _sourceOwnerHeap( _sourceOwnerMemory, _RequiredSizeOfSourceOwnerHeap ),
            _unitHeap( _unitMemory, _RequiredSizeOfUnitHeap )
        { }

        /// Tick the model belonging to this Manager. Used to expire sources.
        /// Ticked at ModelTickPeriod rate.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// @see SystemModelManager::UnitHeap()
        ///
        HamJet::Models::SystemModels::AVX3::UnitHeap& UnitHeap() override { return _unitHeap; }

        /// (Re)Build the SystemModel when a new Node Record is loaded
        /// @see SystemModelManager::UpdateSystemModel
        ///
        void UpdateSystemModel() override;

        /// Check all of the Heaps we own to see if any have failed to acquire
        /// @see SystemModelManager::FailedToAcquire()
        ///
        bool FailedToAcquire() const override
        {
            return AnyHeapFailedToAcquire( _sourceHeap, _sourceOwnerHeap, _unitHeap );
        }

    private:
        /// @see SystemModelManager::ClearModel
        void ClearModel() override;

        /// @see SystemModelManager::BuildArea
        HamJet::Models::SystemModels::AVX3::Area* BuildArea( uint32_t index ) override;
        /// @see SystemModelManager::BuildControlStation
        HamJet::Models::SystemModels::AVX3::ControlStation* BuildControlStation( uint32_t index, uint32_t& areaIndex ) override;
        /// @see SystemModelManager::BuildPropulsionLine
        HamJet::Models::SystemModels::AVX3::PropulsionLine* BuildPropulsionLine( uint32_t index ) override;
        /// @see SystemModelManager::BuildRemoteController
        HamJet::Models::SystemModels::AVX3::RemoteController* BuildRemoteController( uint32_t index ) override;

        // Source Heap
        HamJet::RTE::Memory::Heap _sourceHeap;
        static const uint32_t _RequiredSizeOfSourceHeap =
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers *
              ( HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfInControlSetContextSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlMethodSource +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteDirectSurfaceDemandSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteGearboxDemandSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfFiFiDemandSources ) ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines *
              ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfIndicationFeedbackSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfCommonControlFeedbackSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfEngineOutputSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfControlResponseSources +
                HamJet::Models::SystemModels::AVX3::JetSteering::SizeOfBearingOilSources +
                HamJet::Models::SystemModels::AVX3::JetReverse::SizeOfHydraulicOilSources +
                HamJet::Models::SystemModels::AVX3::FFSController::SizeOfFFSExternalInputSources ) ) +
            ( 0 );
        uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];

        // Source Owner Heap
        HamJet::RTE::Memory::Heap _sourceOwnerHeap;
        static const uint32_t _RequiredSizeOfSourceOwnerHeap =
            _MaximumPropulsionLineSourceOwnerHeapSize +
            _MaximumPropulsionOutputControllerSourceOwnerHeapSize+
            _MaximumPropulsionErrorControllerSourceOwnerHeapSize+
            _MaximumFFSControllerSourceOwnerHeapSize +
            _MaximumJetSteeringSourceOwnerHeapSize +
            _MaximumJetReverseSourceOwnerHeapSize +
            _MaximumAreaSourceOwnerHeapSize +
            _MaximumControlStationSourceOwnerHeapSize +
            _MaximumRemoteControllerSourceOwnerHeapSize +
            _MaximumRemoteDemandControllerSourceOwnerHeapSize +
            _MaximumRemoteNotificationControllerSourceOwnerHeapSize;
        uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];

        // Unit Heap
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::CombinedControlUnit,
            HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlUnit,
            HamJet::Models::SystemModels::AVX3::VesselControlUnit,
            HamJet::Models::SystemModels::AVX3::JetControlUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlExpansionUnit,
            HamJet::Models::SystemModels::AVX3::FireFightingControlUnit,
            HamJet::Models::SystemModels::AVX3::AdvancedControlUnit,
            HamJet::Models::SystemModels::AVX3::DualLeverUnit,
            HamJet::Models::SystemModels::AVX3::HelmJoystickUnit,
            HamJet::Models::SystemModels::AVX3::HelmTillerUnit,
            HamJet::Models::SystemModels::AVX3::HelmWheelUnit,
            HamJet::Models::SystemModels::AVX3::MouseBoatUnit,
            HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit,
            HamJet::Models::SystemModels::AVX3::LocalControlUnit,
            HamJet::Models::SystemModels::AVX3::StationDisplayUnit,
            HamJet::Models::SystemModels::AVX3::SteeringJoystickUnit,
            HamJet::Models::SystemModels::AVX3::BackupInputUnit,
            HamJet::Models::SystemModels::AVX3::NetworkTeeUnit,
            HamJet::Models::SystemModels::AVX3::ExternalControlInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::ExternalInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::DirectPropulsionInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::VoyageDataRecorderInterfaceUnit> _unitHeap;
        static const uint32_t _RequiredSizeOfUnitHeap =
            HamJet::Models::SystemModels::AVX3::UnitHeap::JCUHeapSize +
            // These Units aren't for use by the System Model, and they aren't bound to SourceOwners
            // we just want to track them for the SystemFaultTracker.
            HamJet::Models::SystemModels::AVX3::UnitHeap::ACUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::TakeControlUnitHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::DLUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::SDUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::LCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::BIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::FFCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::NTUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::XIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::XCIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VDRIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::PCXUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::DPIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VesselAndPropulsionLineLeaderUnitHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

    };

}
