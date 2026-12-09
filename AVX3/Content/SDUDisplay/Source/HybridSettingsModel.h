#pragma once

#include "SettingsModel.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Collections/EnumMap.h"
#include "AVX3SystemModel/Layout/RemoteController.h"

namespace AVX3::SettingsModel
{
    // The values in this array correspond to the indices of _HybridVesselPowerModeLabels. So must be kept up to date.
    enum class VesselPowerModeSetting
    {
        // Invalid index, will not highlight element in the list.
        Invalid = -1,
        // Automatic only:
        Automatic = 0,
        // Series or Parallel Hybrid:
        Electric,
        // Parallel Hybrid Only:
        Diesel,
        Generation,
        Boost,
        // Series Hybrid Only:
        GensetNominal,
        GensetMaximum,

        Count,
    };

    constexpr SettingsModel::VesselPowerModeSetting AllVesselPowerModes[]
    {
        SettingsModel::VesselPowerModeSetting::Automatic,
        SettingsModel::VesselPowerModeSetting::Electric,
        SettingsModel::VesselPowerModeSetting::Diesel,
        SettingsModel::VesselPowerModeSetting::Generation,
        SettingsModel::VesselPowerModeSetting::Boost,
        SettingsModel::VesselPowerModeSetting::GensetNominal,
        SettingsModel::VesselPowerModeSetting::GensetMaximum
    };

    class PowerModeSelectionList : public SelectionList
    {
    public:
        PowerModeSelectionList();

        const char* Item( int32_t index ) const override;

        int32_t ItemCount() const override { return _powerModes.Count(); }

        void Refresh() override;

        // Always show the status. For the Vessel Power Mode setting, this is the current Power Mode
        bool ShowStatus() const override { return true; }

        void SelectItem( int32_t index ) override;

        const char* Status() const override;

        int32_t CursorPositionOnEntry() const override;

        bool PulseStatus() const override;

        bool ItemIsEnabled( int32_t index ) const override;

        void OnSystemModelUpdated();

        int32_t FindPowerModeIndex( VesselPowerModeSetting powerMode ) const;

        /// @attribute Handler(VesselPowerModeUpdated, Function)
        ///
        static void HandleVesselPowerModeUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    private:
        // Time to flash the selected item while trying to set the PowerMode demand.
        static const int32_t _SelectionTimeoutMilliseconds = 3000;

        VesselPowerModeSetting _selectedMode;
        HamJet::RTE::Timing::ExpiryTimer _selectionTimer;

        // This vector will only be populated with PowerModes that are actually fitted. Note that in practice you won't have both Series and Parallel Modes,
        // so this is slightly oversized
        using PowerModeVector = HamJet::RTE::Collections::FixedSizeVector<VesselPowerModeSetting, static_cast<uint32_t>( VesselPowerModeSetting::Count )>;
        static_assert( PowerModeVector::Capacity() <= SelectionList::MaximumListItems );
        PowerModeVector _powerModes;

        static HamJet::Models::SystemModels::AVX3::RemoteController* _pleaderRemoteController;
    };


    enum class ElectricalSystemOperationSelection
    {
        SwitchboardStart,
        GensetStart,
        Stop,
        BeginGensetWarmUp,
        CancelGensetWarmUp,

        Count
    };

    class ElectricalSystemOperationSelectionList : public SelectionList
    {
    public:
        ElectricalSystemOperationSelectionList();

        using SelectionToBoolMap = HamJet::RTE::Collections::EnumMap<ElectricalSystemOperationSelection, bool, ElectricalSystemOperationSelection::Count>;

        void Configure( HamJet::Types::HJTypes::ElectricalSystemScope scope, const SelectionToBoolMap& isFitted );

        void UpdateAvailability( const SelectionToBoolMap& isAvailable );

        void Refresh() override;

        const char* Item( int32_t index ) const override;

        int32_t ItemCount() const override { return _items.Count(); }

        // Show the status based on the Electrical System Status, but only when there's something to report.
        bool ShowStatus() const override;

        void SelectItem( int32_t index ) override;

        const char* Status() const override;

        bool PulseStatus() const override;

        bool ItemIsEnabled( int32_t index ) const override;

    private:
        HamJet::Types::HJTypes::ElectricalSystemScope _scope;
        // This vector will only be populated with Selections that are actually fitted.
        using ElectricalSystemOperationSelectionVector = HamJet::RTE::Collections::FixedSizeVector<ElectricalSystemOperationSelection, static_cast<uint32_t>( ElectricalSystemOperationSelection::Count )>;
        static_assert( ElectricalSystemOperationSelectionVector::Capacity() <= SelectionList::MaximumListItems );
        ElectricalSystemOperationSelectionVector _items;
        SelectionToBoolMap _isAvailable;
        HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus _startStopStatus;
        HamJet::Types::HJTypes::Discrete _dcLinkStatus;
        HamJet::Types::HJTypes::Discrete _gensetWarmUpStatus;
    };
}
