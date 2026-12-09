/// HRU Model Manager
///
/// Manages the model of the system that a HRIURemoteInterface has
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"

#include "SystemModelManager.h"


namespace AVX3
{
class HRUModelManager : public SystemModelManager
{
public:
    HRUModelManager() :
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

    /// @see SystemModelManager::BuildRemoteController
    HamJet::Models::SystemModels::AVX3::RemoteController* BuildRemoteController( uint32_t index ) override;

    /// @see SystemModelManager::BuildLocalNotificationIndicator
    HamJet::Models::SystemModels::AVX3::NotificationIndicator* BuildLocalNotificationIndicator() override;

    // Source Heap
    HamJet::RTE::Memory::Heap _sourceHeap;
    static const uint32_t _RequiredSizeOfSourceHeap =
        (HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers *
           (HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfSyncCountSource +
            HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteNotificationLevelSources +
            HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfInControlSetContextSource +
            HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlModeSources +
            HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfTakeControlAvailableSource +
            HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlTransferLockedSource +
            HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfRemoteAvailabilitySources +
            // We only need ONE of these for each RemoteController - the one for THIS Area...
            HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfAreaIlluminationLevelSource)) +
        (0);
    uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];

    // Source Owner Heap
    HamJet::RTE::Memory::Heap _sourceOwnerHeap;
    static const uint32_t _RequiredSizeOfSourceOwnerHeap =
        _MaximumRemoteControllerSourceOwnerHeapSize +
        // We only have ONE of these - for the Notification Indicator Local to our Operating Position
        sizeof( HamJet::Models::SystemModels::AVX3::NotificationIndicator );
    uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];

    // Unit Heap
    HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
        HamJet::Models::SystemModels::AVX3::CombinedControlUnit,
        HamJet::Models::SystemModels::AVX3::HandheldRemoteJoystickUnit,
        HamJet::Models::SystemModels::AVX3::StationDisplayUnit,
        HamJet::Models::SystemModels::AVX3::VesselControlUnit> _unitHeap;
    static const uint32_t _RequiredSizeOfUnitHeap =
        HamJet::Models::SystemModels::AVX3::UnitHeap::SDUHeapSize +
        HamJet::Models::SystemModels::AVX3::UnitHeap::VesselLeaderUnitHeapSize +
        // These Units aren't in the Heap for use by the System Model and they aren't bound to SourceOwners
        // We just want to track them for Faults (etc).
        HamJet::Models::SystemModels::AVX3::UnitHeap::HRJUHeapSize;
    uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

};

}
// namespace AVX3
