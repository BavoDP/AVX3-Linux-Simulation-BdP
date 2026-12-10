/// LCU Local Control Model Manager
///
/// Manages the model of the system that a LCULocalControl has
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"

#include "SystemModelManager.h"


namespace AVX3
{
    class LCULocalControlModelManager : public SystemModelManager
    {
    public:
        LCULocalControlModelManager() :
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

        /// @see SystemModelManager::BuildPropulsionLine
        HamJet::Models::SystemModels::AVX3::PropulsionLine* BuildPropulsionLine( uint32_t index ) override;

        // Source Heap
        HamJet::RTE::Memory::Heap _sourceHeap;
        static const uint32_t _RequiredSizeOfSourceHeap =
            // Only the Propulsion-Line we care about is bound
            ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfIndicationFeedbackSources ) +
            ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfCommonControlFeedbackSources ) +
            ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfShaftEngagementControlStatusSources ) +
            ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfDirectPropulsionInControlPrioritySource ) +
            ( HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfLinearWaterjetOutputSources ) +
            ( HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfEngineOutputSources ) +
            ( HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfPowertrainOutputSources ) +
            ( HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfElectricMachineOutputSources ) +
            ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfInterlocksOverriddenSource ) +
            ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfSupplyABSources ) +
            ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfElectricMachineStatusSources )+
            ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfShaftStatusSources ) +
            ( HamJet::Models::SystemModels::AVX3::JetSteering::SizeOfBearingOilSources ) +
            ( HamJet::Models::SystemModels::AVX3::JetReverse::SizeOfHydraulicOilSources ) +
            ( 0 );
        uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];

        // Source Owner Heap
        HamJet::RTE::Memory::Heap _sourceOwnerHeap;
        static const uint32_t _RequiredSizeOfSourceOwnerHeap =
            // Only the Propulsion-Line we care about is bound
            ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionLine ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionErrorController ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionOutputController ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::BackupDemandController ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::Gearbox ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::Engine ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::FFSController ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::LocalDemandController ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::JetSteering ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::JetReverse ) ) +
            ( sizeof( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface ) );
        uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];

        // Unit Heap
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::BackupInputUnit,
            HamJet::Models::SystemModels::AVX3::DirectPropulsionInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::JetControlUnit,
            HamJet::Models::SystemModels::AVX3::LocalControlUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlExpansionUnit> _unitHeap;
        static const uint32_t _RequiredSizeOfUnitHeap =
            // Only the Propulsion-Line we care about is bound, but NodeTracker tracks them ALL...
            // BIU, DPIU, ESIU, JCU, LCU and PCXU exist solely for System Fault Tracker convenience
            // PENDING - Is the bit about tracking them all really true? NodeTracker uses Heartbeats to track nodes, and the PCU filters out
            // heartbeats that aren't from the local Propulsion-Line. If so, we're wasting quite a lot of memory here.
            HamJet::Models::SystemModels::AVX3::UnitHeap::BIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::DPIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::ESIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::JCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::LCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::PCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::PCXUHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];
    };
}
