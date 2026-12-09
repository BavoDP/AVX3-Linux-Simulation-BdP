/// XCIU Control Interface Model Manager
///
/// Manages the model of the system that a XCIUControlInterface has
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"

#include "SystemModelManager.h"


namespace AVX3
{
    class XCIUControlInterfaceModelManager : public SystemModelManager
    {
    public:
        XCIUControlInterfaceModelManager() :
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
        /// @see SystemModelManager::BuildOperatingPosition
        HamJet::Models::SystemModels::AVX3::OperatingPosition* BuildOperatingPosition( uint32_t index,
                                                                                       uint32_t& areaIndex, uint32_t& stationIndex ) override;
        /// @see SystemModelManager::BuildStandardControlSet
        HamJet::Models::SystemModels::AVX3::StandardControlSet* BuildStandardControlSet( uint32_t index,
                                                                                         uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                         uint32_t& operatingPositionIndex ) override;
        /// @see SystemModelManager::BuildThreeAxisControlSet
        HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* BuildThreeAxisControlSet( uint32_t index,
                                                                                           uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                           uint32_t& operatingPositionIndex ) override;
        /// @see SystemModelManager::BuildExternalControlStation
        SystemModelManager::ExternalControlStation BuildExternalControlStation( uint32_t index,
                                                                                    uint32_t& areaIndex ) override;
        /// @see SystemModelManager::BuildPropulsionLine
        HamJet::Models::SystemModels::AVX3::PropulsionLine* BuildPropulsionLine( uint32_t index ) override;
        /// @see SystemModelManager::BuildRemoteController
        HamJet::Models::SystemModels::AVX3::RemoteController* BuildRemoteController( uint32_t index ) override;
        /// @see SystemModelManager::BuildAutopilot
        HamJet::Models::SystemModels::AVX3::Autopilot* BuildAutopilot( uint32_t index ) override;
        /// @see SystemModelManager::BuildAdvancedController
        HamJet::Models::SystemModels::AVX3::AdvancedController* BuildAdvancedController( uint32_t index ) override;
        /// @see SystemModelManager::BuildElectricalSystemInterface
        HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface* BuildElectricalSystemInterface( uint32_t index ) override;

        // Source Heap
        HamJet::RTE::Memory::Heap _sourceHeap;
        static const uint32_t _RequiredSizeOfSourceHeap =
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers *
              ( HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfSyncCountSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlModeSources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlMethodSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteAvailabilitySources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteHybridAvailabilitySources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteElectricalSystemControlAvailabilitySources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfInControlSetContextSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlTransferLockedSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfVesselPowerModeSources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteNotificationLevelSources +
                HamJet::Models::SystemModels::AVX3::EnergyStorageSystem::SizeOfEnergyStorageSystemStatusSources ) ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines *
              ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfIndicationFeedbackSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfSupplyABSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfCommonControlFeedbackSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfLinearWaterjetOutputSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfHydraulicPowerIsPresentSource +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfEngineOutputSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfPowertrainOutputSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfShaftStatusSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfAllNonElectricOptionalSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfExternalHybridOutputSources +
                HamJet::Models::SystemModels::AVX3::JetReverse::SizeOfAllOptionalSources +
                HamJet::Models::SystemModels::AVX3::JetSteering::SizeOfBearingOilSources ) ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumAdvancedControllers *
              ( HamJet::Models::SystemModels::AVX3::AdvancedController::SizeOfAllOptionalSources ) ) +
            ( 0 );
        uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];

        // Source Owner Heap
        HamJet::RTE::Memory::Heap _sourceOwnerHeap;
        static const uint32_t _RequiredSizeOfSourceOwnerHeap =
            _MaximumPropulsionLineSourceOwnerHeapSize +
            _MaximumPropulsionErrorControllerSourceOwnerHeapSize +
            _MaximumPropulsionOutputControllerSourceOwnerHeapSize +
            _MaximumJetReverseSourceOwnerHeapSize +
            _MaximumJetSteeringSourceOwnerHeapSize +
            _MaximumEngineSourceOwnerHeapSize +
            _MaximumGearboxSourceOwnerHeapSize +
            _MaximumAreaSourceOwnerHeapSize +
            _MaximumControlStationSourceOwnerHeapSize +
            // +1 Control Station for THIS External Control Interface...
            ( sizeof( HamJet::Models::SystemModels::AVX3::ControlStation ) ) +
            _MaximumOperatingPositionSourceOwnerHeapSize +
            _MaximumOperatorHMISourceOwnerHeapSize +
            _MaximumNotificationIndicatorSourceOwnerHeapSize +
            _MaximumStandardControlSetSourceOwnerHeapSize +
            _MaximumDualInputSourceOwnerHeapSize +
            _MaximumThreeAxisControlSetSourceOwnerHeapSize +
            _MaximumAutopilotSourceOwnerHeapSize +
            _MaximumRemoteControllerSourceOwnerHeapSize +
            _MaximumRemoteNotificationControllerSourceOwnerHeapSize +
            _MaximumAutopilotControllerSourceOwnerHeapSize +
            _MaximumAggregatedElectricalSystemSourceOwnerHeapSize +
            _MaximumAdvancedControllerSourceOwnerHeapSize +
            _MaximumElectricalSystemInterfaceSourceOwnerHeapSize +
            _MaximumElectricalSystemErrorControllerSourceOwnerHeapSize;
        uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];

        // Unit Heap
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::AdvancedControlUnit,
            HamJet::Models::SystemModels::AVX3::VesselControlUnit,
            HamJet::Models::SystemModels::AVX3::CombinedControlUnit,
            HamJet::Models::SystemModels::AVX3::JetControlUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlUnit,
            HamJet::Models::SystemModels::AVX3::StationDisplayUnit,
            HamJet::Models::SystemModels::AVX3::DualLeverUnit,
            HamJet::Models::SystemModels::AVX3::HelmJoystickUnit,
            HamJet::Models::SystemModels::AVX3::HelmTillerUnit,
            HamJet::Models::SystemModels::AVX3::HelmWheelUnit,
            HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::MouseBoatUnit,
            HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit,
            HamJet::Models::SystemModels::AVX3::SteeringJoystickUnit,
            HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit> _unitHeap;
        static const uint32_t _RequiredSizeOfUnitHeap =
            HamJet::Models::SystemModels::AVX3::UnitHeap::ACUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::JCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::SDUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VesselAndPropulsionLineLeaderUnitHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::TakeControlUnitHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::DLUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::ESIUHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

    };
}
