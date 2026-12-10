/// Console Model Manager
///
/// Manages the model of the System that a SDUConsole has
///
/// Which Control Set is In-Control; which Propulsion-Lines are in Remote; and what Alarms are
/// active
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"

#include "SystemModelManager.h"


namespace AVX3
{
    class ConsoleModelManager : public SystemModelManager
    {
    public:
        ConsoleModelManager() :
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
        /// @see SystemModelManager::BuildRemoteController
        HamJet::Models::SystemModels::AVX3::RemoteController* BuildRemoteController( uint32_t index ) override;
        /// Build a DisplayController for the Local Unit GUID ready to be bound to that specific StationDisplayUnit.
        /// NOTE that currently we only ever build ONE of these for the LOCAL Unit - it's not a per-SDU thing.
        /// @see SystemModelManager::BuildLocalDisplayController
        HamJet::Models::SystemModels::AVX3::DisplayController* BuildLocalDisplayController() override;
        /// @see SystemModelManager::BuildLocalDisplayController
        HamJet::Models::SystemModels::AVX3::NotificationIndicator* BuildLocalNotificationIndicator() override;
        /// @see SystemModelManager::BuildAssociatedAlarmAckOrSilenceHMI
        HamJet::Models::SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI* BuildAssociatedAlarmAckOrSilenceHMI() override;

        // Source Heap
        HamJet::RTE::Memory::Heap _sourceHeap;
        static const uint32_t _RequiredSizeOfSourceHeap =
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers *
              ( HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfInControlSetContextSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteNotificationLevelSources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteHybridAvailabilitySources +
                // We only need ONE of each of these for each RemoteController - the one for THIS Area/Station...
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfAreaIlluminationLevelSource ) ) +
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines *
              ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfShaftEngagementControlStatusSources ) ) +
            ( HamJet::Models::SystemModels::AVX3::DisplayController::SizeOfButtonAvailabilitySources ) +
            ( 0 );
        uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];

        // Source Owner Heap
        HamJet::RTE::Memory::Heap _sourceOwnerHeap;
        static const uint32_t _RequiredSizeOfSourceOwnerHeap =
            _MaximumRemoteControllerSourceOwnerHeapSize +
            _MaximumRemoteNotificationControllerSourceOwnerHeapSize +
            _MaximumPropulsionLineSourceOwnerHeapSize +
            // NOTE that currently we only ever build ONE of each of these for the LOCAL Unit - it's not a per-SDU thing.
            sizeof( HamJet::Models::SystemModels::AVX3::DisplayController ) +
            sizeof( HamJet::Models::SystemModels::AVX3::NotificationIndicator ) +
            sizeof( HamJet::Models::SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI );
        uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];

        // Unit Heap
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::CombinedControlUnit,
            HamJet::Models::SystemModels::AVX3::PropulsionControlUnit,
            HamJet::Models::SystemModels::AVX3::StationDisplayUnit,
            HamJet::Models::SystemModels::AVX3::VesselControlUnit> _unitHeap;
        static const uint32_t _RequiredSizeOfUnitHeap =
            HamJet::Models::SystemModels::AVX3::UnitHeap::SDUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VesselAndPropulsionLineLeaderUnitHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

    };

}
// namespace AVX3
