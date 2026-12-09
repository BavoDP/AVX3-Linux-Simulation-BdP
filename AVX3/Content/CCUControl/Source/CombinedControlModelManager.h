/// Combined-Control Model Manager
///
/// Manages the model of the system that a CCUControl has
///

#pragma once

// Includes
#include "SystemModelManager.h"


namespace AVX3
{
    class CombinedControlModelManager : public SystemModelManager
    {
    public:
        CombinedControlModelManager() :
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

    private:

        // NOTE that this Model Manager uses specific Identifiers for Remote Controllers rather than something from the Binding Data or
        // System Constraints:
        //  - '0' is THIS (the Local) Remote Controller;
        //  - '1' is the Peer Remote Controller IF THERE IS ONE (Single-Jet AVX-DS Systems don't have a Peer Remote Controller);
        //  - Anything else is illegal...
        enum RemoteControllerIdentifier : uint32_t
        {
            Local = 0,
            Peer = 1,
            Max = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers
        };

        /// @see SystemModelManager::ClearModel
        void ClearModel() override;

        /// @see SystemModelManager::BuildArea
        HamJet::Models::SystemModels::AVX3::Area* BuildArea( uint32_t index ) override;
        /// @see SystemModelManager::BuildControlStation
        HamJet::Models::SystemModels::AVX3::ControlStation* BuildControlStation( uint32_t index,
                                                                                 uint32_t& areaIndex ) override;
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
        /// @see SystemModelManager::BuildAdvancedController
        HamJet::Models::SystemModels::AVX3::AdvancedController* BuildAdvancedController( uint32_t index ) override;
        /// @see SystemModelManager::BuildAutopilot
        HamJet::Models::SystemModels::AVX3::Autopilot* BuildAutopilot( uint32_t index) override;
        /// @see SystemModelManager::BuildVesselIOExpander
        HamJet::Models::SystemModels::AVX3::VesselIOExpander* BuildVesselIOExpander( uint32_t index ) override;
        /// @see SystemModelManager::BuildElectricalSystemInterface
        HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface* BuildElectricalSystemInterface( uint32_t index ) override;

        // Source Heap
        HamJet::RTE::Memory::Heap _sourceHeap;
        static const uint32_t _RequiredSizeOfSourceHeap =
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers *
              ( HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfSyncCountSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlMethodSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfInControlSetContextSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlTransferLockedSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfVesselPowerModeSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfCommonRemoteSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteGearboxDemandSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteDirectSurfaceDemandSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteVectoredDemandSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfBackupPropulsionDemandSources +
                HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteBackupOpenLoopControlSources ) ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumCombinedControlPropulsionLines *
              ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfEmergencyDisengageSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfInterlocksOverriddenSource +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfHybridOutputSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfElectricMachineStatusSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfControlFeedbackSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfShaftEngagementControlStatusSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfIndicationFeedbackSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfShaftStatusSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfPowertrainOutputSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfControlResponseSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfLinearWaterjetOutputSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfHydraulicPowerIsPresentSource ) ) +
            // These sources are for the local propulsion line only!
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricMachineInterfacesPerPropulsionLine *
              HamJet::Models::SystemModels::AVX3::ElectricMachineInterface::SizeOfElectricMachineSources ) +
            ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfJetSetupInProgressSource +
              HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfEngineOutputSources +
              // For Steering, we just need the Position and the RPM...
              HamJet::Models::SystemModels::AVX3::JetSteering::SizeOfLinearJetFeedbackSources +
              HamJet::Models::SystemModels::AVX3::JetReverse::SizeOfAllOptionalSources ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumOperatorHMIs *
                ( HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfAllGearboxInputSources +
                    HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfStationOverrideSources +
                    HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfElectricalSystemControlInputSources +
                    HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfRemoteBackupInputSources ) ) +
            // No Vessel Backup Control for External Station
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumExternalControlInterfaces *
                ( HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfAllGearboxInputSources +
                    HamJet::Models::SystemModels::AVX3::OperatorHMI::SizeOfStationOverrideSources ) ) +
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
                  HamJet::Models::SystemModels::AVX3::AdvancedController::SizeOfHeadingAndVelocityFeedbackSources ) );
        uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];

        // Source Owner Heap
        HamJet::RTE::Memory::Heap _sourceOwnerHeap;
        static const uint32_t _RequiredSizeOfSourceOwnerHeap =
            _MaximumPropulsionLineSourceOwnerHeapSize +
            _MaximumPropulsionOutputControllerSourceOwnerHeapSize +
            _MaximumPropulsionErrorControllerSourceOwnerHeapSize +
            _MaximumElectricMachineInterfaceSourceOwnerHeapSize +
            _MaximumGearboxSourceOwnerHeapSize +
            _MaximumEngineSourceOwnerHeapSize +
            _MaximumJetSteeringSourceOwnerHeapSize +
            _MaximumJetReverseSourceOwnerHeapSize +
            _MaximumAreaSourceOwnerHeapSize +
            _MaximumControlStationSourceOwnerHeapSize +
            _MaximumOperatingPositionSourceOwnerHeapSize +
            _MaximumOperatorHMISourceOwnerHeapSize +
            _MaximumAssociatedOperatorHMISourceOwnerHeapSize +
            _MaximumStandardControlSetSourceOwnerHeapSize +
            _MaximumDualInputSourceOwnerHeapSize +
            _MaximumThreeAxisControlSetSourceOwnerHeapSize +
            _MaximumExternalControlInterfaceSourceOwnerHeapSize +
            _MaximumRemoteControllerSourceOwnerHeapSize +
            _MaximumRemoteErrorControllerSourceOwnerHeapSize +
            _MaximumRemoteDemandControllerSourceOwnerHeapSize +
            _MaximumAutopilotControllerSourceOwnerHeapSize +
            _MaximumElectricalSystemInterfaceSourceOwnerHeapSize +
            _MaximumElectricalSystemErrorControllerSourceOwnerHeapSize +
            _MaximumEnergyStorageSystemSourceOwnerHeapSize +
            _MaximumAdvancedControllerSourceOwnerHeapSize +
            _MaximumCombinedUnitMonitorSourceOwnerHeapSize +
            // NOTE - currently limited to '1' by SystemConstraints::MaximumAutopilots
            _MaximumAutopilotSourceOwnerHeapSize +
            _MaximumVesselIOExpanderSourceOwnerHeapSize;
        uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];

        // Unit Heap
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::AdvancedControlUnit,
            HamJet::Models::SystemModels::AVX3::CombinedControlUnit,
            HamJet::Models::SystemModels::AVX3::DualLeverUnit,
            HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::ExternalControlInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::ExternalInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::HandheldRemoteJoystickUnit,
            HamJet::Models::SystemModels::AVX3::HelmJoystickUnit,
            HamJet::Models::SystemModels::AVX3::HelmTillerUnit,
            HamJet::Models::SystemModels::AVX3::HelmWheelUnit,
            HamJet::Models::SystemModels::AVX3::MouseBoatUnit,
            HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit,
            HamJet::Models::SystemModels::AVX3::StationDisplayUnit,
            HamJet::Models::SystemModels::AVX3::SteeringJoystickUnit,
            HamJet::Models::SystemModels::AVX3::SupportToolUnit,
            HamJet::Models::SystemModels::AVX3::VoyageDataRecorderInterfaceUnit> _unitHeap;
        static const uint32_t _RequiredSizeOfUnitHeap =
            HamJet::Models::SystemModels::AVX3::UnitHeap::ACUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::TakeControlUnitHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::CCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::DLUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::ESIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::SDUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::STUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::XCIUHeapSize +
            // These Units aren't in the Heap for use by the System Model and they aren't bound to SourceOwners
            // We just want to track them for Faults (etc).
            HamJet::Models::SystemModels::AVX3::UnitHeap::HRJUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VDRIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::XIUHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

        HamJet::Models::SystemModels::AVX3::RemoteController* _plocalRemoteController;
        HamJet::Models::SystemModels::AVX3::RemoteController* _ppeerRemoteController;

    };

}
// namespace AVX3
