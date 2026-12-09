/// Backup Model Manager
///
/// Manages the model of the system that a PCUBackupControl has
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"

#include "SystemModelManager.h"


namespace AVX3
{
    class BackupModelManager : public SystemModelManager
    {
    public:
        BackupModelManager() :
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
        /// @see SystemModelManager::BuildExternalControlStation
        SystemModelManager::ExternalControlStation BuildExternalControlStation( uint32_t index,
                                                                                    uint32_t& areaIndex ) override;
        /// @see SystemModelManager::BuildBackupControlSet
        HamJet::Models::SystemModels::AVX3::BackupControlSet* BuildBackupControlSet( uint32_t stationIndex, uint32_t index ) override;
        /// @see SystemModelManager::BuildPropulsionLine
        HamJet::Models::SystemModels::AVX3::PropulsionLine* BuildPropulsionLine( uint32_t index ) override;
        /// @see SystemModelManager::BuildRemoteController
        HamJet::Models::SystemModels::AVX3::RemoteController* BuildRemoteController( uint32_t index ) override;

        // Source Heap
        HamJet::RTE::Memory::Heap _sourceHeap;
        static const uint32_t _RequiredSizeOfSourceHeap =
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers *
              ( HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfInControlSetContextSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlTransferLockedSource +
                ( HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfAreaIlluminationLevelSource *
                  HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumAreas ) ) ) +
              // Only the Propulsion-Line we care about is bound
            ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfIndicationFeedbackSources +
              HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfCommonControlFeedbackSources +
              HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfShaftEngagementControlStatusSources +
              HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfElectricMachineStatusSources +
              HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfPowertrainOutputSources ) +
            ( 0 );
        uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];

        // Source Owner Heap
        HamJet::RTE::Memory::Heap _sourceOwnerHeap;
        static const uint32_t _RequiredSizeOfSourceOwnerHeap =
            _MaximumRemoteControllerSourceOwnerHeapSize +
            _MaximumAreaSourceOwnerHeapSize +
            _MaximumControlStationSourceOwnerHeapSize +
            ( sizeof( HamJet::Models::SystemModels::AVX3::ControlStation ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumExternalControlInterfaces ) +
            // Only the Propulsion-Line we care about is bound
            ( sizeof( HamJet::Models::SystemModels::AVX3::BackupControlSet ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumControlStations ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionLine ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionOutputController ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::Gearbox ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::Engine ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionErrorController ) );
        uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];

        // Unit Heap
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::BackupInputUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlUnit,
            HamJet::Models::SystemModels::AVX3::VesselControlUnit> _unitHeap;
        static const uint32_t _RequiredSizeOfUnitHeap =
            // Only the Propulsion-Line we care about is bound, but NodeTracker tracks them ALL...
            HamJet::Models::SystemModels::AVX3::UnitHeap::BIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::PCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VCUHeapSize;
            uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

    };

}
// namespace AVX3
