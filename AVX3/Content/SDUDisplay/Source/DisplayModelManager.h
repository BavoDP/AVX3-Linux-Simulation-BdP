/// Display Model Manager
///
/// Manages the model of the system that a SDUDisplay has
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"

#include "SystemModelManager.h"


namespace AVX3
{
    class DisplayModelManager : public SystemModelManager
    {
    public:
        DisplayModelManager() :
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
        /// @see SystemModelManager::BuildEngineeringStation
        HamJet::Models::SystemModels::AVX3::EngineeringStation* BuildEngineeringStation( uint32_t index, uint32_t& areaIndex ) override;
        /// @see SystemModelManager::BuildOperatorSupportInterface
        HamJet::Models::SystemModels::AVX3::SupportInterface* BuildOperatorSupportInterface( uint32_t index,
                                                                                             uint32_t& areaIndex, uint32_t& stationIndex ) override;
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
        /// @see SystemModelManager::BuildElectricalSystemInterface
        HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface* BuildElectricalSystemInterface( uint32_t index) override;
        /// @see SystemModelManager::BuildPropulsionLine
        HamJet::Models::SystemModels::AVX3::PropulsionLine* BuildPropulsionLine( uint32_t index ) override;
        /// @see SystemModelManager::BuildRemoteController
        HamJet::Models::SystemModels::AVX3::RemoteController* BuildRemoteController( uint32_t index ) override;
        /// @see SystemModelManager::BuildAdvancedController
        HamJet::Models::SystemModels::AVX3::AdvancedController* BuildAdvancedController( uint32_t index ) override;

        /// @see SystemModelManager::BuildLocalDisplayController
        HamJet::Models::SystemModels::AVX3::DisplayController* BuildLocalDisplayController() override;

        /// @see SystemModelManager::BuildAssociatedAlarmAckOrSilenceHMI
        HamJet::Models::SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI* BuildAssociatedAlarmAckOrSilenceHMI() override;

        // Helper function for repeated code:

        HamJet::Models::SystemModels::AVX3::ElectricalSystem* CreateElectricalSystem( bool essIsFitted, bool shoreChargingIsFitted, HamJet::Types::HJTypes::ElectricalSystemScope scope );

        // Source Heap
        HamJet::RTE::Memory::Heap _sourceHeap;
        static const uint32_t _RequiredSizeOfSourceHeap =
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers *
              ( HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfInControlSetContextSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteNotificationLevelSources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlModeSources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlMethodSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfVesselPowerModeSources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteHybridAvailabilitySources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteElectricalSystemControlAvailabilitySources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlTransferLockedSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfVesselStatusSources +
                // We only need ONE of these for each RemoteController - the one for THIS Area...
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfAreaIlluminationLevelSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteAvailabilitySources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfCommonRemoteSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteGearboxDemandSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteBackupOpenLoopControlSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteDirectSurfaceDemandSources +
                // We track Sources from the Aggregated Electrical/Energy Storage System from the Remote Controller, as well as individual ESSs.
                // The ShoreChargingPlugLockCount source are deliberately not included here as those don't get aggregated (doing so wouldn't serve any purpose).
                HamJet::Models::SystemModels::AVX3::EnergyStorageSystem::SizeOfEnergyStorageSystemStatusSources +
                HamJet::Models::SystemModels::AVX3::ElectricalSystem::SizeOfElectricalSystemStatusSources ) ) +
             ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines *
                // PENDING:(WLF:) Switch to use INDICATION Feedback???
                ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfControlFeedbackSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfIndicationFeedbackSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfEmergencyDisengageSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfJetSetupInProgressSource +
                  HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfDirectPropulsionInControlPrioritySource +
                  HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfNextModeSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfPowertrainOutputSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfControlResponseSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfEngineOutputSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfControlResponseSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfEngineOutputSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfElectricMachineOutputSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfHybridOutputSources +
                  HamJet::Models::SystemModels::AVX3::JetSteering::SizeOfBearingOilSources +
                  HamJet::Models::SystemModels::AVX3::JetReverse::SizeOfHydraulicOilSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfElectricMachineStatusSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfShaftStatusSources +
                  HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfJetOperatingTimeSource +
                  ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricMachineInterfacesPerPropulsionLine *
                    HamJet::Models::SystemModels::AVX3::ElectricMachineInterface::SizeOfElectricMachineSources ) ) ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTargetedControlSets *
                HamJet::Models::SystemModels::AVX3::TargetedControlSet::SizeOfTargetedControlInputSources *
                HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumAdvancedControllers *
              ( HamJet::Models::SystemModels::AVX3::AdvancedController::SizeOfSetpointStatusSources +
                HamJet::Models::SystemModels::AVX3::AdvancedController::SizeOfHeadingAndVelocityFeedbackSources +
                HamJet::Models::SystemModels::AVX3::AdvancedController::SizeOfGPSStatusSources ) ) +
            // NOTE that currently we only ever build ONE DisplayController for the LOCAL Unit - it's not a per-SDU thing.
            HamJet::Models::SystemModels::AVX3::DisplayController::SizeOfButtonInputSources +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemInterfaces *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface *
                ( HamJet::Models::SystemModels::AVX3::EnergyStorageSystem::SizeOfEnergyStorageSystemStatusSources +
                  HamJet::Models::SystemModels::AVX3::ElectricalSystem::SizeOfShoreChargingPlugLockCountSources +
                  HamJet::Models::SystemModels::AVX3::ElectricalSystem::SizeOfElectricalSystemStatusSources ) );
        uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];

        // Source Owner Heap
        HamJet::RTE::Memory::Heap _sourceOwnerHeap;
        static const uint32_t _RequiredSizeOfSourceOwnerHeap =
            _MaximumPropulsionLineSourceOwnerHeapSize +
            _MaximumPropulsionOutputControllerSourceOwnerHeapSize +
            _MaximumJetSteeringSourceOwnerHeapSize +
            _MaximumJetReverseSourceOwnerHeapSize +
            _MaximumGearboxSourceOwnerHeapSize +
            _MaximumEngineSourceOwnerHeapSize +
            _MaximumFFSControllerSourceOwnerHeapSize +
            _MaximumAreaSourceOwnerHeapSize +
            _MaximumControlStationSourceOwnerHeapSize +
            _MaximumOperatorHMISourceOwnerHeapSize +
            _MaximumAssociatedOperatorHMISourceOwnerHeapSize +
            _MaximumEngineeringStationSourceOwnerHeapSize +
            _MaximumOperatingPositionSourceOwnerHeapSize +
            _MaximumStandardControlSetSourceOwnerHeapSize +
            _MaximumDualInputSourceOwnerHeapSize +
            _MaximumThreeAxisControlSetSourceOwnerHeapSize +
            _MaximumExternalControlInterfaceSourceOwnerHeapSize +
            _MaximumRemoteControllerSourceOwnerHeapSize +
            _MaximumRemoteDemandControllerSourceOwnerHeapSize +
            _MaximumRemoteNotificationControllerSourceOwnerHeapSize +
            _MaximumAutopilotControllerSourceOwnerHeapSize +
            _MaximumAdvancedControllerSourceOwnerHeapSize +
            _MaximumAggregatedElectricalSystemSourceOwnerHeapSize +
            _MaximumSupportInterfaceSourceOwnerHeapSize +
            _MaximumElectricMachineInterfaceSourceOwnerHeapSize +
            _MaximumElectricalSystemInterfaceSourceOwnerHeapSize +
            // We never build one of these for OURSELVES - only to keep track of the OTHERS
            ( sizeof( HamJet::Models::SystemModels::AVX3::SupportInterface ) *
                (HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumSupportInterfaces - 1) ) +
            // NOTE that currently we only ever build ONE of these for the LOCAL Unit - it's not a per-SDU thing.
            sizeof(HamJet::Models::SystemModels::AVX3::DisplayController);
        uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];

        // Unit Heap
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::AdvancedControlUnit,
            HamJet::Models::SystemModels::AVX3::CombinedControlUnit,
            HamJet::Models::SystemModels::AVX3::DirectPropulsionInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::DualLeverUnit,
            HamJet::Models::SystemModels::AVX3::FireFightingControlUnit,
            HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::HandheldRemoteJoystickUnit,
            HamJet::Models::SystemModels::AVX3::HelmJoystickUnit,
            HamJet::Models::SystemModels::AVX3::HelmTillerUnit,
            HamJet::Models::SystemModels::AVX3::HelmWheelUnit,
            HamJet::Models::SystemModels::AVX3::MouseBoatUnit,
            HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlExpansionUnit,
            HamJet::Models::SystemModels::AVX3::LocalControlUnit,
            HamJet::Models::SystemModels::AVX3::StationDisplayUnit,
            HamJet::Models::SystemModels::AVX3::SteeringJoystickUnit,
            HamJet::Models::SystemModels::AVX3::VesselControlUnit,
            HamJet::Models::SystemModels::AVX3::BackupInputUnit,
            HamJet::Models::SystemModels::AVX3::JetControlUnit,
            HamJet::Models::SystemModels::AVX3::NetworkTeeUnit,
            HamJet::Models::SystemModels::AVX3::ExternalControlInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::ExternalInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::VoyageDataRecorderInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit> _unitHeap;
        static const uint32_t _RequiredSizeOfUnitHeap =
            HamJet::Models::SystemModels::AVX3::UnitHeap::ACUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::TakeControlUnitHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::DLUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::FFCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::SDUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::XCIUHeapSize +
            // These Units aren't for use by the System Model, and they aren't bound to SourceOwners
            // we just want to track them for the SystemFaultTracker.
            HamJet::Models::SystemModels::AVX3::UnitHeap::HRJUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::LCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::BIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::JCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::PCXUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::DPIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::NTUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::XIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VesselAndPropulsionLineLeaderUnitHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::ESIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VDRIUHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];
    };

}
// namespace AVX3
