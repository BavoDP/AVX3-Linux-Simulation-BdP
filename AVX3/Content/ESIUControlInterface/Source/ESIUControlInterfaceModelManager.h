/// ESIU Control Interface Model Manager
///
/// Manages the model of the system that a ESIUControlInterface has
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"
#include "AVX3NodeRecords/ESIUControlInterfaceNodeRecord.h"

#include "SystemModelManager.h"


namespace AVX3
{
    class ESIUControlInterfaceModelManager : public SystemModelManager
    {
    public:
        ESIUControlInterfaceModelManager() :
            _sourceHeap( _sourceMemory, _RequiredSizeOfSourceHeap ),
            _sourceOwnerHeap( _sourceOwnerMemory, _RequiredSizeOfSourceOwnerHeap ),
            _unitHeap( _unitMemory, _RequiredSizeOfUnitHeap ),
            _plocalElectricalSystemInterface( nullptr )
        { }

        /// Tick the model belonging to this Manager. Used to expire sources.
        /// Ticked at BaseSource::ModelTickPeriod rate.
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
        ///
        bool FailedToAcquire() const
        {
            return AnyHeapFailedToAcquire( _sourceHeap, _sourceOwnerHeap, _unitHeap );
        }

        /// Get the local Electrical System Error Controller. May be nullptr if no System Model is built.
        HamJet::Models::SystemModels::AVX3::ElectricalSystemErrorController* LocalElectricalSystemErrorController()
        {
            if ( _plocalElectricalSystemInterface != nullptr )
            {
                return _plocalElectricalSystemInterface->ElectricalSystemErrorController();
            }
            else
            {
                return nullptr;
            }
        }

    private:
        // NOTE that this uses specific Identifiers for ElectricalSystemInterfaces rather than
        // something from the Binding Data or System Constraints:
        //  - '0' is this ESIU;
        //  - '1' is the peer ESIU ( PENDING - NOT IMPLEMENTED YET )
        //  - Anything else is illegal...
        //  PENDING - FBA2 - Would be nicer if 0 was the peer and 1 was local as that would match the VCU
        enum ESIUIdentifier : uint32_t
        {
            ThisESIU = 0,
            // PeerESIUs = 1, 2, 3
            MaximumESIUs = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumESIUs
        };

        /// @see SystemModelManager::ClearModel
        void ClearModel() override;

        /// @see SystemModelManager::BuildPropulsionLine
        HamJet::Models::SystemModels::AVX3::PropulsionLine* BuildPropulsionLine( uint32_t index ) override;
        /// @see SystemModelManager::BuildRemoteController
        HamJet::Models::SystemModels::AVX3::RemoteController* BuildRemoteController( uint32_t index ) override;
        /// @see SystemModelManager::BuildElectricalSystemInterface
        HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface* BuildElectricalSystemInterface( uint32_t index) override;

        // Source Heap
        HamJet::RTE::Memory::Heap _sourceHeap;
        static const uint32_t _RequiredSizeOfSourceHeap =
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers *
                ( HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfSyncCountSource ) ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines *
              ( HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfElectricMachineOutputSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfControlResponseSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfHybridModeLimitSources +
                HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfPowertrainLimitSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfHybridOutputSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfIndicationFeedbackSources +
                HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfCommonControlFeedbackSources ) ) +
            ( 0 );
        uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];

        // Source Owner Heap
        HamJet::RTE::Memory::Heap _sourceOwnerHeap;
        static const uint32_t _RequiredSizeOfSourceOwnerHeap =
            // Use the MaximumPropulsionLineCount from the ESIU's node record rather than SystemConstraints as the ESIU
            // doesn't need to support as many propulsion-lines as SystemConstraints defines
            ( AVX3::ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::MaximumPropulsionLineCount *
              ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionLine ) +
                sizeof( HamJet::Models::SystemModels::AVX3::PropulsionOutputController ) +
                sizeof( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface ) ) ) +
            // Just a single Electrical System Interface, Electrical System Error Controller and Electrical System are bound: the local one
            sizeof( HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface ) +
            sizeof( HamJet::Models::SystemModels::AVX3::ElectricalSystemErrorController ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface *
              ( sizeof( HamJet::Models::SystemModels::AVX3::ElectricalSystem ) +
                sizeof( HamJet::Models::SystemModels::AVX3::EnergyStorageSystem ) ) ) +
            sizeof( HamJet::Models::SystemModels::AVX3::ElectricalSystemErrorController ) +
            _MaximumElectricalSystemControllerSourceOwnerHeapSize +
            // We will either have a (pair of) bound RemoteControllers if we are in the Vessel Group,
            // or just a SyncCountTriggerProvider if we are in the PropulsionLine Group.
            _MaximumRemoteControllerSourceOwnerHeapSize +
            ( 0 );

        uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];

        // Unit Heap
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::JetControlUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlUnit,
            HamJet::Models::SystemModels::AVX3::VesselControlUnit,
            HamJet::Models::SystemModels::AVX3::CombinedControlUnit,
            HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit> _unitHeap;
        static const uint32_t _RequiredSizeOfUnitHeap =
            HamJet::Models::SystemModels::AVX3::UnitHeap::JCUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VesselAndPropulsionLineLeaderUnitHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::ESIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::ACUHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

        HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface* _plocalElectricalSystemInterface;

    };

}
