/// PropulsionLine Model Manager
///
/// Manages the model of the system that a PCUPropulsionLine has
///

#pragma once

// Includes
#include "SystemModelManager.h"


namespace AVX3
{
    class PropulsionLineModelManager : public SystemModelManager
    {
    public:
        PropulsionLineModelManager() :
            _sourceHeap(_sourceMemory, _RequiredSizeOfSourceHeap),
            _sourceOwnerHeap(_sourceOwnerMemory, _RequiredSizeOfSourceOwnerHeap),
            _unitHeap(_unitMemory, _RequiredSizeOfUnitHeap)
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
            return AnyHeapFailedToAcquire(_sourceHeap, _sourceOwnerHeap, _unitHeap);
        }

    private:
        /// @see SystemModelManager::ClearModel
        void ClearModel() override;

        /// @see SystemModelManager::BuildRemoteController
        HamJet::Models::SystemModels::AVX3::RemoteController* BuildRemoteController(uint32_t index) override;

        /// @see SystemModelManager::BuildPropulsionLine
        HamJet::Models::SystemModels::AVX3::PropulsionLine* BuildPropulsionLine(uint32_t index) override;

        /// @see SystemModelManager::BuildAdvancedController
        HamJet::Models::SystemModels::AVX3::AdvancedController* BuildAdvancedController(uint32_t index) override;

        // Source Heap
        HamJet::RTE::Memory::Heap _sourceHeap;
        static const uint32_t _RequiredSizeOfSourceHeap =
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers *
                ( HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlMethodSource +
                  HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfInControlSetContextSource +
                  HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfDPxIsAllowedFlagsSource +
                  HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfVesselPowerModeSources +
                  HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfAutomaticShaftEngagementEnabledSource +
                  HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfCommonRemoteSources +
                  HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteGearboxDemandSources +
                  HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteDirectSurfaceDemandSources +
                  HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteVectoredDemandSources +
                  HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfBackupPropulsionDemandSources +
                  HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfRemoteBackupOpenLoopControlSources +
                  HamJet::Models::SystemModels::AVX3::RemoteDemandController::SizeOfFiFiDemandSources ) ) +
            // Only the Propulsion-Line we care about is bound
            ( HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfAllNonElectricOptionalSources +
              HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfHybridOutputSources +
              HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfCommonControlFeedbackSources +
              HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfElectricMachineStatusSources +
              HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfShaftStatusSources +
              HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfDirectPropulsionInControlPrioritySource +
              HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfJetOperatingTimeSource +
              HamJet::Models::SystemModels::AVX3::JetSteering::SizeOfLinearJetFeedbackSources +
              HamJet::Models::SystemModels::AVX3::JetReverse::SizeOfAllOptionalSources +
              HamJet::Models::SystemModels::AVX3::FFSController::SizeOfFFSExternalInputSources ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumAdvancedControllers *
              HamJet::Models::SystemModels::AVX3::AdvancedController::SizeOfHeadingAndVelocityFeedbackSources ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricMachineInterfacesPerPropulsionLine *
              HamJet::Models::SystemModels::AVX3::ElectricMachineInterface::SizeOfElectricMachineSources ) +
            ( 0 );
        uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];

        // Source Owner Heap
        HamJet::RTE::Memory::Heap _sourceOwnerHeap;
        static const uint32_t _RequiredSizeOfSourceOwnerHeap =
            _MaximumRemoteControllerSourceOwnerHeapSize +
            _MaximumRemoteDemandControllerSourceOwnerHeapSize +
            _MaximumRemoteErrorControllerSourceOwnerHeapSize +
            _MaximumRemoteElectricalSystemControllerSourceOwnerHeapSize +
            // Only the Propulsion-Line we care about is bound
            ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionLine )  +
              sizeof( HamJet::Models::SystemModels::AVX3::PropulsionOutputController ) +
              sizeof( HamJet::Models::SystemModels::AVX3::BackupDemandController ) +
              ( sizeof( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface ) *
                HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricMachineInterfacesPerPropulsionLine ) +
              sizeof( HamJet::Models::SystemModels::AVX3::IOExpander ) +
              sizeof( HamJet::Models::SystemModels::AVX3::LocalDemandController ) +
              sizeof( HamJet::Models::SystemModels::AVX3::Gearbox ) +
              sizeof( HamJet::Models::SystemModels::AVX3::Engine ) +
              sizeof( HamJet::Models::SystemModels::AVX3::PropulsionErrorController ) +
              sizeof( HamJet::Models::SystemModels::AVX3::JetSteering ) +
              sizeof( HamJet::Models::SystemModels::AVX3::JetReverse ) +
              sizeof( HamJet::Models::SystemModels::AVX3::FFSController ) +
              sizeof( HamJet::Models::SystemModels::AVX3::ExternalHybridControlInterface ) +
              ( sizeof( HamJet::Models::SystemModels::AVX3::DirectPropulsionController ) *
                HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumDPUnitsPerPropulsionLineBus ) ) +
            _MaximumAdvancedControllerSourceOwnerHeapSize;
        uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];

        // Unit Heap
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::ExternalControlInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::JetControlUnit,
            HamJet::Models::SystemModels::AVX3::LocalControlUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlExpansionUnit,
            HamJet::Models::SystemModels::AVX3::DirectPropulsionInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlUnit,
            HamJet::Models::SystemModels::AVX3::VesselControlUnit,
            HamJet::Models::SystemModels::AVX3::AdvancedControlUnit> _unitHeap;
        static const uint32_t _RequiredSizeOfUnitHeap =
            // Only the Propulsion-Line we care about is bound, but NodeTracker tracks them ALL...
            HamJet::Models::SystemModels::AVX3::UnitHeap::ESIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::XCIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::JCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::LCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::PCXUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::DPIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::PCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::ACUHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

    };

}
// namespace AVX3
