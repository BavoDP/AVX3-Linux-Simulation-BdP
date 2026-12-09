/// Remote Model Manager
///
/// Manages the model of the system that a VCUControl has
///

#pragma once

// Includes
#include "SystemModelManager.h"


namespace AVX3
{
    class RemoteModelManager : public SystemModelManager
    {
    public:
        RemoteModelManager();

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

        /// Get the Local Remote Vessel Controller. May be nullptr if no System Model is built.
        HamJet::Models::SystemModels::AVX3::RemoteController* LocalRemoteController() const override
        {
            return _plocalRemoteController;
        }
        /// Get the Peer Remote Vessel Controller. May be nullptr if no System Model is built.
        HamJet::Models::SystemModels::AVX3::RemoteController* PeerRemoteController() const override
        {
            return _ppeerRemoteController;
        }
        /// Get the Design Reference of the system's Voyage Data Recorder Interface (if fitted). Will be 'None' if not fitted.
        /// PENDING:(WLF:) NOTE that this is only made available here as there is no System Model entity for Voyage Data Recorder Interfaces.
        /// As soon as there is one, we should go through the System Model instead and remove this function.
        HamJet::Types::AVX3Types::DesignReference VoyageDataRecorderInterfaceReference() const override;


        // Required Heap Sizes

        // Source Heap
        static const uint32_t RequiredSizeOfSourceHeap =
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers *
              ( HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfSyncCountSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlMethodSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfInControlSetContextSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlTransferLockedSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfVesselPowerModeSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteGearboxDemandSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteDirectSurfaceDemandSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfFiFiDemandSources ) ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines *
              ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfEmergencyDisengageSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfInterlocksOverriddenSource +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfHybridOutputSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfElectricMachineStatusSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfControlFeedbackSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfShaftEngagementControlStatusSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfIndicationFeedbackSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfShaftStatusSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfDirectPropulsionInControlPrioritySource +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfPowertrainOutputSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfControlResponseSources ) ) +
            ( ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumOperatorHMIs +
                // Also need to allow for adding these Sources to External Station Operator HMIs.
                HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumExternalControlInterfaces ) *
                ( HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfAllGearboxInputSources +
                  HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfStationOverrideSources +
                  HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfHybridInputSources +
                  HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfElectricalSystemControlInputSources +
                  HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfAlarmResetSources +
                  HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfRemoteBackupInputSources ) ) +
            ( ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumAssociatedOperatorHMIs ) *
                // Associated Operator HMIs *only* have Hybrid Inputs and Clear Electrical System Faults Inputs (for now)
                ( HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfAssociatedOperatorHMIHybridInputSources +
                  HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfElectricalSystemControlInputSources ) ) +
            ( ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumThreeAxisControlSets +
                // Also need to allow for adding these Sources to External Station Three-Axis Control Sets
                HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumExternalControlInterfaces ) *
                HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet::SizeOfThreeAxisButtonInputSources ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTargetedControlSets *
                HamJet::Models::SystemModels::AVX3::TargetedControlSet::SizeOfTargetedControlInputSources *
                HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumAdvancedControllers *
                ( HamJet::Models::SystemModels::AVX3::AdvancedController::SizeOfInputSources +
                  HamJet::Models::SystemModels::AVX3::AdvancedController::SizeOfSetpointStatusSources +
                  HamJet::Models::SystemModels::AVX3::AdvancedController::SizeOfHeadingAndVelocityFeedbackSources ) ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemInterfaces *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface *
                ( HamJet::Models::SystemModels::AVX3::EnergyStorageSystem::SizeOfEnergyStorageSystemStatusSources +
                  HamJet::Models::SystemModels::AVX3::ElectricalSystem::SizeOfElectricalSystemStatusSources ) );

        // Source Owner Heap
        static const uint32_t RequiredSizeOfSourceOwnerHeap =
            _MaximumPropulsionLineSourceOwnerHeapSize +
            _MaximumPropulsionOutputControllerSourceOwnerHeapSize +
            _MaximumPropulsionErrorControllerSourceOwnerHeapSize +
            _MaximumPropulsionLineUnitMonitorSourceOwnerHeapSize +
            _MaximumElectricMachineInterfaceSourceOwnerHeapSize +
            _MaximumBackupUnitMonitorSourceOwnerHeapSize +
            _MaximumGearboxSourceOwnerHeapSize +
            _MaximumEngineSourceOwnerHeapSize +
            _MaximumFFSControllerSourceOwnerHeapSize +
            _MaximumAreaSourceOwnerHeapSize +
            _MaximumControlStationSourceOwnerHeapSize +
            _MaximumEngineeringStationSourceOwnerHeapSize +
            _MaximumSharedGearboxInputSourceOwnerHeapSize +
            _MaximumOperatingPositionSourceOwnerHeapSize +
            _MaximumOperatorHMISourceOwnerHeapSize +
            _MaximumAssociatedOperatorHMISourceOwnerHeapSize +
            _MaximumEngineerHMISourceOwnerHeapSize +
            _MaximumStandardControlSetSourceOwnerHeapSize +
            _MaximumDualInputSourceOwnerHeapSize +
            _MaximumThreeAxisControlSetSourceOwnerHeapSize +
            _MaximumExternalControlInterfaceSourceOwnerHeapSize +
            _MaximumRemoteControllerSourceOwnerHeapSize +
            _MaximumRemoteDemandControllerSourceOwnerHeapSize +
            _MaximumAutopilotControllerSourceOwnerHeapSize +
            _MaximumElectricalSystemInterfaceSourceOwnerHeapSize +
            _MaximumElectricalSystemErrorControllerSourceOwnerHeapSize +
            _MaximumEnergyStorageSystemSourceOwnerHeapSize +
            _MaximumRemoteErrorControllerSourceOwnerHeapSize +
            _MaximumRemoteUnitMonitorSourceOwnerHeapSize +
            _MaximumAdvancedControllerSourceOwnerHeapSize +
            // NOTE - currently limited to '1' by SystemConstraints::MaximumAutopilots
            _MaximumAutopilotSourceOwnerHeapSize +
            _MaximumVesselIOExpanderSourceOwnerHeapSize +
            _MaximumRemoteNetworkExtenderSourceOwnerHeapSize +
            _MaximumCrossBusUnitMonitorSourceOwnerHeapSize +
            // We only bind to our Peer's RemoteNotificationController for the purposes of Synchronisation
            sizeof( HamJet::Models::SystemModels::AVX3::RemoteNotificationController );

        // Unit Heap
        static const uint32_t RequiredSizeOfUnitHeap =
            HamJet::Models::SystemModels::AVX3::UnitHeap::ACUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::TakeControlUnitHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::DLUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::ESIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::FFCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::PCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::SDUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::STUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::XCIUHeapSize +
            // These Units aren't in the Heap for use by the System Model and they aren't bound to SourceOwners
            // We just want to track them for Faults (etc).
            HamJet::Models::SystemModels::AVX3::UnitHeap::HRJUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::JCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::DPIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::NTUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VDRIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::XIUHeapSize;

    private:
        // NOTE that this uses specific Identifiers for RemoteControllers rather than
        // something from the Binding Data or System Constraints:
        //  - '0' is the Peer VCU;
        //  - '1' is THIS VCU;
        //  - Anything else is illegal...
        enum VCUIdentifier : uint32_t
        {
            PeerVCU = 0,
            ThisVCU = 1,
            MaximumVCUs = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers
        };

        /// @see SystemModelManager::ClearModel
        void ClearModel() override;

        /// @see SystemModelManager::BuildArea
        HamJet::Models::SystemModels::AVX3::Area* BuildArea( uint32_t index ) override;
        /// @see SystemModelManager::BuildControlStation
        HamJet::Models::SystemModels::AVX3::ControlStation* BuildControlStation( uint32_t index, uint32_t& areaIndex ) override;
        /// @see SystemModelManager::BuildEngineeringStation
        HamJet::Models::SystemModels::AVX3::EngineeringStation* BuildEngineeringStation( uint32_t index, uint32_t& areaIndex ) override;
        /// @see SystemModelManager::BuildSharedGearboxInput
        HamJet::Models::SystemModels::AVX3::SharedGearboxInput* BuildSharedGearboxInput( uint32_t stationIndex, uint32_t index ) override;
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

        /// @see SystemModelManager::BuildFireFightingControlSet
        HamJet::Models::SystemModels::AVX3::FireFightingControlSet* BuildFireFightingControlSet( uint32_t stationIndex,
                                                                                                 uint32_t index ) override;

        /// @see SystemModelManager::BuildExternalControlStation
        SystemModelManager::ExternalControlStation BuildExternalControlStation( uint32_t index,
                                                                                    uint32_t& areaIndex ) override;
        /// @see SystemModelManager::BuildPropulsionLine
        HamJet::Models::SystemModels::AVX3::PropulsionLine* BuildPropulsionLine( uint32_t index ) override;
        /// @see SystemModelManager::BuildRemoteController
        HamJet::Models::SystemModels::AVX3::RemoteController* BuildRemoteController( uint32_t index ) override;
        /// @see SystemModelManager::BuildAdvancedController
        HamJet::Models::SystemModels::AVX3::AdvancedController* BuildAdvancedController( uint32_t index ) override;
        /// @see SystemModelManager::BuildAutopilot
        HamJet::Models::SystemModels::AVX3::Autopilot* BuildAutopilot( uint32_t index) override;
        /// @see SystemModelManager::BuildVesselIOExpander
        HamJet::Models::SystemModels::AVX3::VesselIOExpander* BuildVesselIOExpander( uint32_t index ) override;
        /// @see SystemModelManager::BuildElectricalSystemInterface
        HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface* BuildElectricalSystemInterface( uint32_t index) override;
        /// @see SystemModelManager::BuildRemoteNetworkExtender
        HamJet::Models::SystemModels::AVX3::RemoteNetworkExtender* BuildRemoteNetworkExtender( uint32_t index,
                                                                                               HamJet::Models::SystemModels::AVX3::
                                                                                               RemoteNetworkExtender::Context context ) override;

        // Source Heap
        HamJet::RTE::Memory::Heap _sourceHeap;
        // Source Owner Heap
        HamJet::RTE::Memory::Heap _sourceOwnerHeap;
        // Unit Heap
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::AdvancedControlUnit,
            HamJet::Models::SystemModels::AVX3::DirectPropulsionInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::DualLeverUnit,
            HamJet::Models::SystemModels::AVX3::ExternalControlInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::ExternalInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::FireFightingControlUnit,
            HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::HandheldRemoteJoystickUnit,
            HamJet::Models::SystemModels::AVX3::HelmJoystickUnit,
            HamJet::Models::SystemModels::AVX3::HelmTillerUnit,
            HamJet::Models::SystemModels::AVX3::HelmWheelUnit,
            HamJet::Models::SystemModels::AVX3::JetControlUnit,
            HamJet::Models::SystemModels::AVX3::MouseBoatUnit,
            HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit,
            HamJet::Models::SystemModels::AVX3::NetworkTeeUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlUnit,
            HamJet::Models::SystemModels::AVX3::StationDisplayUnit,
            HamJet::Models::SystemModels::AVX3::SteeringJoystickUnit,
            HamJet::Models::SystemModels::AVX3::SupportToolUnit,
            HamJet::Models::SystemModels::AVX3::VesselControlUnit,
            HamJet::Models::SystemModels::AVX3::VoyageDataRecorderInterfaceUnit> _unitHeap;

        HamJet::Models::SystemModels::AVX3::RemoteController* _plocalRemoteController;
        HamJet::Models::SystemModels::AVX3::RemoteController* _ppeerRemoteController;

    };

}
// namespace AVX3
